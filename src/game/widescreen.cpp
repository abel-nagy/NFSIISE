#include "game/widescreen.hpp"

#include "app/config.hpp"
#include "app/wrapper.hpp"
#include "glide/glide.hpp"

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <numbers>
#include <span>

namespace nfs::game {

float widescreenProjectionScale(float windowWidth, float windowHeight)
{
    if (!(windowWidth > 0.0F) || !(windowHeight > 0.0F))
    {
        return 1.0F;
    }

    constexpr float GAME_ASPECT = 4.0F / 3.0F;
    const float aspect = windowWidth / windowHeight;
    if (aspect <= GAME_ASPECT)
    {
        return 1.0F;
    }

    return GAME_ASPECT / aspect;
}

float horizonDrop(std::int32_t trackFile)
{
    /* In the height units of the horizon files, which all three use with a distance of 1000:
     * 1, 1.9 and 5 degrees. The other pictures show mountains or have no clear line. */
    switch (trackFile)
    {
    case 2: return 17.0F;
    case 3: return 33.0F;
    case 4: return 88.0F;
    default: return 0.0F;
    }
}

void projectHorizon(std::span<std::int32_t, HORIZON_POINTS * 3> points, float radius, float distance, float drop, HorizonEdge& exact)
{
    for (std::size_t i = 0; i < HORIZON_POINTS; ++i)
    {
        exact.x[i] = points[i * 3];
        exact.y[i] = points[i * 3 + 1];
        exact.depth[i] = 1.0F;
    }
    if (!(distance > 0.0F) || !(radius > 0.0F))
    {
        return;
    }

    constexpr std::size_t STEPS = HORIZON_POINTS - 1;
    constexpr double STEP = 2.0 * std::numbers::pi / static_cast<double>(STEPS);
    /* Far beside a 32:9 window, and near enough to straight ahead to stay well in front of the camera. */
    constexpr double LIMIT = 87.0 * std::numbers::pi / 180.0;

    /* Every point is center + first * cos(angle) + quarter * sin(angle). */
    std::array<double, 3> center{};
    for (std::size_t i = 0; i < STEPS * 3; ++i)
    {
        center[i % 3] += static_cast<double>(points[i]) / static_cast<double>(STEPS);
    }
    std::array<double, 3> first{};
    std::array<double, 3> quarter{};
    for (std::size_t axis = 0; axis < 3; ++axis)
    {
        first[axis] = static_cast<double>(points[axis]) - center[axis];
        quarter[axis] = static_cast<double>(points[STEPS / 4 * 3 + axis]) - center[axis];
    }

    /* Lower along the axis of the cylinder, which stands on the plane of first and quarter. Its y points up. */
    std::array<double, 3> up = {
        first[1] * quarter[2] - first[2] * quarter[1],
        first[2] * quarter[0] - first[0] * quarter[2],
        first[0] * quarter[1] - first[1] * quarter[0]};
    const double upLength = std::hypot(up[0], up[1], up[2]);
    if (upLength > 0.0)
    {
        const double step = std::copysign(static_cast<double>(drop) / upLength, up[1]);
        for (std::size_t axis = 0; axis < 3; ++axis)
        {
            center[axis] -= up[axis] * step;
        }
    }

    /* The angle of the direction straight ahead, which has no x and a positive depth. */
    double ahead = std::atan2(-first[0], quarter[0]);
    if (first[2] * std::cos(ahead) + quarter[2] * std::sin(ahead) < 0.0)
    {
        ahead += std::numbers::pi;
    }

    /* The same directions on the nearer cylinder: straight ahead, and a quarter turn from it. */
    const double shrink = static_cast<double>(distance) / static_cast<double>(radius);
    std::array<double, 3> forward{};
    std::array<double, 3> side{};
    for (std::size_t axis = 0; axis < 3; ++axis)
    {
        forward[axis] = (first[axis] * std::cos(ahead) + quarter[axis] * std::sin(ahead)) * shrink;
        side[axis] = (quarter[axis] * std::cos(ahead) - first[axis] * std::sin(ahead)) * shrink;
    }

    const double limitSlope = std::tan(LIMIT);
    for (std::size_t i = 0; i < HORIZON_POINTS; ++i)
    {
        const double angle = std::remainder(static_cast<double>(i) * STEP - ahead, 2.0 * std::numbers::pi);
        const bool shown = std::abs(angle) < LIMIT;
        double alongSide = std::sin(angle);
        double alongForward = std::cos(angle);
        if (!shown)
        {
            const double sign = std::copysign(1.0, angle);
            const double inner = angle - sign * STEP;
            alongSide = sign * std::sin(LIMIT);
            alongForward = std::cos(LIMIT);
            if (std::abs(inner) < LIMIT)
            {
                /* The segment from the shown neighbour ends where it reaches the limit. */
                const double innerSide = std::sin(inner);
                const double innerForward = std::cos(inner);
                const double part = (limitSlope * innerForward - sign * innerSide) /
                    (sign * (std::sin(angle) - innerSide) - limitSlope * (std::cos(angle) - innerForward));
                alongSide = innerSide + part * (std::sin(angle) - innerSide);
                alongForward = innerForward + part * (std::cos(angle) - innerForward);
            }
        }

        /* Every height of a direction is drawn at the depth of the cylinder there. The game places
         * the picture between the upper and lower edge of the horizon in equal steps, which only
         * fits when both edges are equally deep. It also keeps the line at eye level straight. */
        const double depth = side[2] * alongSide + forward[2] * alongForward;
        const auto place = [&](std::size_t axis) {
            return static_cast<double>(distance) * (center[axis] + side[axis] * alongSide + forward[axis] * alongForward) / depth;
        };
        exact.x[i] = place(0);
        exact.y[i] = place(1);
        exact.depth[i] = static_cast<float>(depth);
        points[i * 3] = static_cast<std::int32_t>(std::lround(exact.x[i]));
        points[i * 3 + 1] = static_cast<std::int32_t>(std::lround(exact.y[i]));
        points[i * 3 + 2] = shown ? static_cast<std::int32_t>(radius) : 0;
    }
}

HorizonCorners horizonCorners(
    const HorizonEdge& upper, const HorizonEdge& lower, std::size_t index, bool mirrored, double upperPart, double lowerPart)
{
    /* The game lets the top of a picture run this far past its second end. */
    constexpr double PAST_THE_END = 0x107AE / 65536.0;

    const auto between = [&](const std::array<double, HORIZON_POINTS> HorizonEdge::* axis, std::size_t point, double part) {
        return (lower.*axis)[point] + ((upper.*axis)[point] - (lower.*axis)[point]) * part;
    };
    const auto corners = [&](const std::array<double, HORIZON_POINTS> HorizonEdge::* axis) {
        const double top = between(axis, index, upperPart);
        const double topEnd = top + (between(axis, index + 1, upperPart) - top) * PAST_THE_END;
        const double bottom = between(axis, index, lowerPart);
        const double bottomEnd = between(axis, index + 1, lowerPart);
        return mirrored ? std::array<double, 4>{topEnd, top, bottom, bottomEnd} : std::array<double, 4>{top, topEnd, bottomEnd, bottom};
    };

    HorizonCorners result;
    std::ranges::transform(corners(&HorizonEdge::x), result.x.begin(), [](double value) { return static_cast<float>(value); });
    std::ranges::transform(corners(&HorizonEdge::y), result.y.begin(), [](double value) { return static_cast<float>(value); });

    /* The nearer end keeps its 1/depth, so that nothing gets nearer than the game drew it. */
    result.scale = {1.0F, 1.0F, 1.0F, 1.0F};
    const float first = upper.depth[index];
    const float second = upper.depth[index + 1];
    if (first > 0.0F && second > 0.0F)
    {
        const float firstEnd = std::min(first, second) / first;
        const float secondEnd = std::min(first, second) / second;
        result.scale = mirrored ? std::array<float, 4>{secondEnd, firstEnd, firstEnd, secondEnd} :
                                  std::array<float, 4>{firstEnd, secondEnd, secondEnd, firstEnd};
    }
    return result;
}

bool chunkOutsideView(const std::array<std::int32_t, 4>& side, const std::array<std::int32_t, 4>& depth, float projectionScale)
{
    bool right = true;
    bool left = true;
    for (std::size_t i = 0; i < side.size(); ++i)
    {
        const double scaled = static_cast<double>(side[i]) * static_cast<double>(projectionScale);
        right = right && scaled > static_cast<double>(depth[i]);
        left = left && -scaled > static_cast<double>(depth[i]);
    }
    return right || left;
}

bool polygonOutsideView(const std::array<std::int32_t, 4>& side, const std::array<std::int32_t, 4>& depth, float projectionScale)
{
    for (std::size_t i = 0; i < side.size(); ++i)
    {
        if (std::abs(static_cast<double>(side[i])) * static_cast<double>(projectionScale) <= static_cast<double>(depth[i]))
        {
            return false;
        }
    }
    return true;
}

float widescreenVerticalProjectionScale(float windowWidth, float windowHeight)
{
    if (!(windowWidth > 0.0F) || !(windowHeight > 0.0F))
    {
        return 1.0F;
    }

    constexpr float GAME_ASPECT = 4.0F / 3.0F;
    const float aspect = windowWidth / windowHeight;
    if (aspect >= GAME_ASPECT)
    {
        return 1.0F;
    }

    return aspect / GAME_ASPECT;
}

}

/* The upper and lower edge of the horizon of the view that is being drawn, in pixels of the 640x480 screen. */
static std::array<nfs::game::HorizonEdge, 2> g_horizonEdges{};
static std::size_t g_horizonEdge = 0;
static bool g_horizonInPerspective = false;
static bool g_horizonFlatDepth = false;

static float viewProjectionScale()
{
    const bool wide = nfs::app::g_displayMode.load(std::memory_order_relaxed) == nfs::app::DISPLAY_MODE_WIDESCREEN &&
        nfs::app::g_fullAspectFrame.load(std::memory_order_relaxed);
    return wide ?
        nfs::game::widescreenProjectionScale(static_cast<float>(nfs::app::g_windowWidth), static_cast<float>(nfs::app::g_windowHeight)) : 1.0F;
}

extern "C" {

std::int32_t widescreen_scale_wrap(std::int32_t scaleBits)
{
    if (nfs::app::g_displayMode.load(std::memory_order_relaxed) != nfs::app::DISPLAY_MODE_WIDESCREEN ||
        !nfs::app::g_fullAspectFrame.load(std::memory_order_relaxed))
    {
        return scaleBits;
    }

    float scale = 0.0F;
    std::memcpy(&scale, &scaleBits, sizeof(scale));
    scale *= nfs::game::widescreenProjectionScale(
        static_cast<float>(nfs::app::g_windowWidth),
        static_cast<float>(nfs::app::g_windowHeight));
    std::memcpy(&scaleBits, &scale, sizeof(scaleBits));
    return scaleBits;
}

std::int32_t widescreen_scale_y_wrap(std::int32_t scaleBits)
{
    if (nfs::app::g_displayMode.load(std::memory_order_relaxed) != nfs::app::DISPLAY_MODE_WIDESCREEN ||
        !nfs::app::g_fullAspectFrame.load(std::memory_order_relaxed))
    {
        return scaleBits;
    }

    float scale = 0.0F;
    std::memcpy(&scale, &scaleBits, sizeof(scale));
    scale *= nfs::game::widescreenVerticalProjectionScale(
        static_cast<float>(nfs::app::g_windowWidth),
        static_cast<float>(nfs::app::g_windowHeight));
    std::memcpy(&scaleBits, &scale, sizeof(scaleBits));
    return scaleBits;
}

std::int32_t chunk_outside_view_wrap(void* corners)
{
    /* Transformed points are 48 bytes each and start with x, y and depth. */
    std::array<std::int32_t, 4> side{};
    std::array<std::int32_t, 4> depth{};
    for (std::size_t i = 0; i < side.size(); ++i)
    {
        std::memcpy(&side[i], static_cast<const std::uint8_t*>(corners) + i * 48, sizeof(std::int32_t));
        std::memcpy(&depth[i], static_cast<const std::uint8_t*>(corners) + i * 48 + 8, sizeof(std::int32_t));
    }
    return nfs::game::chunkOutsideView(side, depth, viewProjectionScale()) ? 1 : 0;
}

std::int32_t polygon_outside_view_wrap(void* first, void* second, void* third, void* fourth)
{
    /* Transformed points start with x, y and depth. */
    const std::array<const void*, 4> points = {first, second, third, fourth};
    std::array<std::int32_t, 4> side{};
    std::array<std::int32_t, 4> depth{};
    for (std::size_t i = 0; i < points.size(); ++i)
    {
        std::memcpy(&side[i], points[i], sizeof(std::int32_t));
        std::memcpy(&depth[i], static_cast<const std::uint8_t*>(points[i]) + 8, sizeof(std::int32_t));
    }
    return nfs::game::polygonOutsideView(side, depth, viewProjectionScale()) ? 1 : 0;
}

std::int32_t horizon_points_wrap(void* points, std::int32_t radius, std::int32_t distance, void* projection, void* offset, std::int32_t trackFile)
{
    /* Called for the upper and then for the lower edge of each view. */
    nfs::game::HorizonEdge& edge = g_horizonEdges[g_horizonEdge];
    g_horizonEdge ^= 1;

    /* Windows up to 4:3 show the original horizon. */
    g_horizonInPerspective = viewProjectionScale() < 1.0F && distance > 0;
    if (!g_horizonInPerspective)
    {
        return 0;
    }

    nfs::game::projectHorizon(
        std::span<std::int32_t, nfs::game::HORIZON_POINTS * 3>(static_cast<std::int32_t*>(points), nfs::game::HORIZON_POINTS * 3),
        static_cast<float>(radius),
        static_cast<float>(distance),
        nfs::game::horizonDrop(trackFile),
        edge);

    /* What the game does next with the points, without its rounding: x and y times a scale over
     * the distance, plus the middle of the view, plus where the view is on the screen. */
    std::array<float, 4> scaleAndMiddle{};
    std::array<std::int32_t, 2> viewPlace{};
    std::memcpy(scaleAndMiddle.data(), projection, sizeof(scaleAndMiddle));
    std::memcpy(viewPlace.data(), offset, sizeof(viewPlace));
    for (std::size_t i = 0; i < nfs::game::HORIZON_POINTS; ++i)
    {
        edge.x[i] = edge.x[i] * static_cast<double>(scaleAndMiddle[0]) / distance + static_cast<double>(scaleAndMiddle[2]) + viewPlace[0];
        edge.y[i] = edge.y[i] * static_cast<double>(scaleAndMiddle[1]) / distance + static_cast<double>(scaleAndMiddle[3]) + viewPlace[1];
    }
    return 0;
}

/* A picture of the horizon in the drawing list: the game leaves 0 at MARK, and the
 * list entry was made 48 bytes longer to hold its HorizonCorners. */
constexpr std::size_t HORIZON_NODE_MARK = 0x30;
constexpr std::size_t HORIZON_NODE_CORNERS = 0x38;
constexpr std::uint32_t HORIZON_MARK = 0x5A524F48;
static_assert(sizeof(nfs::game::HorizonCorners) == 48);

std::int32_t horizon_node_wrap(void* node, std::int32_t index, std::int32_t mirror, std::int32_t upperPart, std::int32_t lowerPart)
{
    g_horizonEdge = 0;
    if (!g_horizonInPerspective || index < 0 || static_cast<std::size_t>(index) + 1 >= nfs::game::HORIZON_POINTS)
    {
        return 0;
    }

    /* With the mirror flag the second half of the pictures is drawn mirrored. The parts are 16.16 fixed point. */
    const nfs::game::HorizonCorners corners = nfs::game::horizonCorners(
        g_horizonEdges[0], g_horizonEdges[1], static_cast<std::size_t>(index), mirror != 0 && index > 7, upperPart / 65536.0, lowerPart / 65536.0);
    auto* bytes = static_cast<std::uint8_t*>(node);
    std::memcpy(bytes + HORIZON_NODE_CORNERS, &corners, sizeof(corners));
    std::memcpy(bytes + HORIZON_NODE_MARK, &HORIZON_MARK, sizeof(HORIZON_MARK));
    return 0;
}

std::int32_t horizon_vertex_wrap(void* node, void* vertices, std::int32_t listX, std::int32_t listY)
{
    auto* bytes = static_cast<std::uint8_t*>(node);
    std::uint32_t mark = 0;
    std::memcpy(&mark, bytes + HORIZON_NODE_MARK, sizeof(mark));
    if (mark != HORIZON_MARK)
    {
        return 0;
    }
    /* The list's memory is used again in the next frame, by other kinds of entries too. */
    std::memset(bytes + HORIZON_NODE_MARK, 0, sizeof(mark));
    nfs::game::HorizonCorners corners;
    std::memcpy(&corners, bytes + HORIZON_NODE_CORNERS, sizeof(corners));

    /* Vertices are 32 bytes: x and y, 1/depth at 12, which also divides the texture coordinates,
     * and a flag at 20 for the game's clipping. That clipping would not keep the perspective of
     * the texture, so the picture is left to the renderer to clip. */
    constexpr std::size_t VERTEX_SIZE = 0x20;
    constexpr std::size_t VERTEX_Y = 0x4;
    constexpr std::size_t VERTEX_INVERSE_DEPTH = 0xC;
    constexpr std::size_t VERTEX_CLIP_FLAG = 0x14;

    /* All four corners have the 1/depth of the flat horizon. Depth test and fog keep using it. */
    float flat = 0.0F;
    std::memcpy(&flat, static_cast<const std::uint8_t*>(vertices) + VERTEX_INVERSE_DEPTH, sizeof(flat));
    nfs::glide::device().flatInverseDepth(flat);
    g_horizonFlatDepth = true;

    for (std::size_t corner = 0; corner < 4; ++corner)
    {
        std::uint8_t* vertex = static_cast<std::uint8_t*>(vertices) + corner * VERTEX_SIZE;
        /* The drawing list has its own place on the screen, which the game added to its whole pixels. */
        const float x = corners.x[corner] + static_cast<float>(listX);
        const float y = corners.y[corner] + static_cast<float>(listY);
        const float inverseDepth = flat * corners.scale[corner];
        std::memcpy(vertex, &x, sizeof(x));
        std::memcpy(vertex + VERTEX_Y, &y, sizeof(y));
        std::memcpy(vertex + VERTEX_INVERSE_DEPTH, &inverseDepth, sizeof(inverseDepth));
        vertex[VERTEX_CLIP_FLAG] = 0;
    }
    return 0;
}

std::int32_t horizon_vertex_end_wrap()
{
    /* Called after every picture in the drawing list, not only those of the horizon. */
    if (g_horizonFlatDepth)
    {
        nfs::glide::device().flatInverseDepth(0.0F);
        g_horizonFlatDepth = false;
    }
    return 0;
}

std::int32_t any_aspect_frame_wrap()
{
    g_horizonEdge = 0;
    nfs::app::g_pauseMenuOverlay.store(false, std::memory_order_relaxed);
    nfs::app::g_fullAspectFrame.store(
        nfs::app::g_displayMode.load(std::memory_order_relaxed) == nfs::app::DISPLAY_MODE_WIDESCREEN,
        std::memory_order_relaxed);
    return 0;
}

std::int32_t any_aspect_frame_end_wrap()
{
    nfs::app::g_pauseMenuOverlay.store(false, std::memory_order_relaxed);
    nfs::app::g_fullAspectFrame.store(false, std::memory_order_relaxed);
    return 0;
}

std::int32_t pause_menu_begin_wrap()
{
    if (nfs::app::g_displayMode.load(std::memory_order_relaxed) == nfs::app::DISPLAY_MODE_WIDESCREEN &&
        nfs::app::g_fullAspectFrame.load(std::memory_order_relaxed))
    {
        /* Flush queued full-aspect HUD geometry before switching to 4:3. */
        nfs::glide::device().flushBatch();
        nfs::app::g_pauseMenuOverlay.store(true, std::memory_order_relaxed);
    }
    return 0;
}

std::int32_t pause_menu_end_wrap()
{
    if (nfs::app::g_pauseMenuOverlay.load(std::memory_order_relaxed))
    {
        /* Flush queued 2D menu geometry while the centered 4:3 layout is active. */
        nfs::glide::device().flushBatch();
        nfs::app::g_pauseMenuOverlay.store(false, std::memory_order_relaxed);
    }
    return 0;
}

}
