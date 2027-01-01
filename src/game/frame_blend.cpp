#include "game/frame_blend.hpp"

#include "abi/guest.hpp"
#include "app/wrapper.hpp"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstring>
#include <iterator>
#include <unordered_map>
#include <vector>

namespace nfs::game {

namespace {

template<typename T>
T read(std::span<const std::uint8_t> bytes, std::size_t offset)
{
    T value{};
    std::memcpy(&value, bytes.data() + offset, sizeof(value));
    return value;
}

template<typename T>
void write(std::span<std::uint8_t> bytes, std::size_t offset, const T& value)
{
    std::memcpy(bytes.data() + offset, &value, sizeof(value));
}

std::int32_t blendNumber(std::int32_t from, std::int32_t to, double fraction)
{
    const std::int64_t difference = static_cast<std::int64_t>(to) - from;
    const std::int64_t factor = std::llround(fraction * 65536.0);
    return static_cast<std::int32_t>(from + ((difference * factor) >> 16));
}

double distance(const FixedVector& from, const FixedVector& to)
{
    const auto along = [&](std::size_t axis) { return (static_cast<double>(to[axis]) - from[axis]) / 65536.0; };
    return std::hypot(along(0), along(1), along(2));
}

}

FixedMatrix blendMatrix(const FixedMatrix& from, const FixedMatrix& to, double fraction)
{
    if (fraction <= 0.0)
    {
        return from;
    }
    if (fraction >= 1.0 || from == to)
    {
        return to;
    }

    FixedMatrix result{};
    for (std::size_t row = 0; row < 9; row += 3)
    {
        const auto length = [row](const auto& matrix) {
            return std::hypot(static_cast<double>(matrix[row]), static_cast<double>(matrix[row + 1]), static_cast<double>(matrix[row + 2]));
        };
        std::array<double, 9> axis{};
        for (std::size_t i = row; i < row + 3; ++i)
        {
            axis[i] = std::lerp(static_cast<double>(from[i]), static_cast<double>(to[i]), fraction);
        }
        const double shortened = length(axis);
        if (shortened < 1.0)
        {
            return to;
        }
        const double stretch = std::lerp(length(from), length(to), fraction) / shortened;
        for (std::size_t i = row; i < row + 3; ++i)
        {
            result[i] = static_cast<std::int32_t>(std::lround(axis[i] * stretch));
        }
    }
    return result;
}

void BlendedBody::recordStep(std::span<const std::uint8_t> live, const BlendLayout& layout, std::int32_t step)
{
    const auto position = read<FixedVector>(live, layout.position);
    const bool moved = m_layout == &layout && step == m_step + 1 &&
        std::equal(m_subject.begin(), m_subject.begin() + static_cast<std::ptrdiff_t>(layout.subjectSize), live.begin()) &&
        distance(m_current, position) <= LONGEST_STEP;

    m_layout = &layout;
    m_step = step;
    std::copy_n(live.begin(), layout.subjectSize, m_subject.begin());
    m_previous = moved ? m_current : position;
    m_current = position;
    for (std::size_t i = 0; i < layout.matrixCount; ++i)
    {
        const auto matrix = read<FixedMatrix>(live, layout.matrices[i]);
        Turn& turn = m_turns[i];
        if (!moved)
        {
            turn = {matrix, matrix, step - 1, step};
        }
        else if (matrix != turn.to)
        {
            turn = {turn.to, matrix, turn.toStep, step};
        }
    }
}

bool BlendedBody::blend(std::span<std::uint8_t> live, double fraction) const
{
    if (m_layout == nullptr || read<FixedVector>(live, m_layout->position) != m_current)
    {
        return false;
    }
    for (std::size_t i = 0; i < m_layout->matrixCount; ++i)
    {
        if (read<FixedMatrix>(live, m_layout->matrices[i]) != m_turns[i].to)
        {
            return false;
        }
    }

    FixedVector position{};
    for (std::size_t axis = 0; axis < position.size(); ++axis)
    {
        position[axis] = blendNumber(m_previous[axis], m_current[axis], fraction);
    }
    write(live, m_layout->position, position);
    for (std::size_t i = 0; i < m_layout->matrixCount; ++i)
    {
        /* A turn made in one step is spread over that step. Cars that turn only in every second step would turn and
         * stop by turns, so their turn is spread over two. */
        const Turn& turn = m_turns[i];
        const double sinceTurn = m_step - turn.toStep + fraction;
        write(live, m_layout->matrices[i], blendMatrix(turn.from, turn.to, sinceTurn / std::min(turn.toStep - turn.fromStep, 2)));
    }
    return true;
}

void BlendedBody::restore(std::span<std::uint8_t> live) const
{
    write(live, m_layout->position, m_current);
    for (std::size_t i = 0; i < m_layout->matrixCount; ++i)
    {
        write(live, m_layout->matrices[i], m_turns[i].to);
    }
}

double stepFraction(FrameClock::duration sinceStep)
{
    return std::clamp(std::chrono::duration<double>(sinceStep).count() * STEPS_PER_SECOND, 0.0, 1.0);
}

bool extraDrawDue(bool enabled, bool vsync, std::int32_t mode, FrameClock::duration sinceDraw, float refreshRate)
{
    const double rate = refreshRate > 0.0F ? static_cast<double>(refreshRate) : 60.0;
    return enabled && mode >= 0 && mode <= 1 && (!vsync || std::chrono::duration<double>(sinceDraw).count() >= 0.9 / rate);
}

namespace {

/* When the clock of the physics last advanced; the timer thread writes it. */
std::atomic<FrameClock::rep> g_tickTime{0};

/* The cars and cameras after the last step. Only the game thread uses the rest. */
std::unordered_map<std::uint8_t*, BlendedBody> g_bodies;
struct LiveBody
{
    std::span<std::uint8_t> bytes;
    const BlendedBody* body = nullptr;
};
std::vector<LiveBody> g_live;    /* All of the last step */
std::vector<LiveBody> g_blended; /* Those blended for the frame being drawn */
std::int32_t g_step = 0;
FrameClock::time_point g_stepTime;
FrameClock::time_point g_drawTime;

void recordLive(void* structure, std::size_t size, const BlendLayout& layout, std::int32_t step)
{
    const std::span bytes(static_cast<std::uint8_t*>(structure), size);
    BlendedBody& body = g_bodies[bytes.data()];
    body.recordStep(bytes, layout, step);
    g_live.push_back({bytes, &body});
}

}

}

extern "C" std::int32_t frame_tick_wrap()
{
    using namespace nfs::game;

    g_tickTime.store(FrameClock::now().time_since_epoch().count(), std::memory_order_relaxed);
    return 0;
}

extern "C" std::int32_t frame_step_wrap(void* cars, std::int32_t carCount, void* cameras, std::int32_t lastCamera, std::int32_t step, std::int32_t mode)
{
    using namespace nfs::game;

    g_live.clear();
    if (!nfs::app::g_smoothMotion || mode > 1)
    {
        return 0;
    }

    g_step = step;
    g_stepTime = FrameClock::time_point(FrameClock::duration(g_tickTime.load(std::memory_order_relaxed)));
    for (std::int32_t i = 0; i < carCount; ++i)
    {
        std::uint32_t car = 0;
        std::memcpy(&car, static_cast<const std::uint8_t*>(cars) + static_cast<std::size_t>(i) * sizeof(car), sizeof(car));
        recordLive(nfsGuestPtr(car), CAR_BLENDED_SIZE, CAR_LAYOUT, step);
    }
    for (std::int32_t i = 0; i <= lastCamera; ++i)
    {
        std::uint8_t* camera = static_cast<std::uint8_t*>(cameras) + static_cast<std::size_t>(i) * CAMERA_SIZE;
        const bool watches = read<std::int32_t>({camera, CAMERA_SIZE}, CAMERA_WATCHES_CAR) != 0;
        recordLive(camera, CAMERA_SIZE, watches ? WATCHING_CAMERA_LAYOUT : CAMERA_LAYOUT, step);
    }
    return 0;
}

extern "C" std::int32_t frame_extra_draw_wrap(std::int32_t mode)
{
    using namespace nfs::game;

    return extraDrawDue(nfs::app::g_smoothMotion, nfs::app::g_vsync != 0, mode, FrameClock::now() - g_drawTime, nfs::app::g_refreshRate.load(std::memory_order_relaxed)) ? 1 : 0;
}

extern "C" std::int32_t frame_blend_begin_wrap(std::int32_t step)
{
    using namespace nfs::game;

    g_drawTime = FrameClock::now();
    g_blended.clear();
    /* Another step counter: a race that has just started, whose cars are not recorded yet. */
    if (step == g_step)
    {
        const double fraction = stepFraction(g_drawTime - g_stepTime);
        std::copy_if(g_live.begin(), g_live.end(), std::back_inserter(g_blended), [fraction](const LiveBody& live) { return live.body->blend(live.bytes, fraction); });
    }
    return 0;
}

extern "C" std::int32_t frame_blend_end_wrap()
{
    using namespace nfs::game;

    for (const LiveBody& live : g_blended)
    {
        live.body->restore(live.bytes);
    }
    return 0;
}
