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

void unrollHorizon(std::span<std::int32_t, HORIZON_POINTS * 3> points, float radius, float distance)
{
    if (!(distance > 0.0F) || !(radius > distance))
    {
        return;
    }

    constexpr std::size_t STEPS = HORIZON_POINTS - 1;
    constexpr double STEP = 2.0 * std::numbers::pi / static_cast<double>(STEPS);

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

    /* The angle of the direction straight ahead, which has no x and a positive depth. */
    double ahead = std::atan2(-first[0], quarter[0]);
    if (first[2] * std::cos(ahead) + quarter[2] * std::sin(ahead) < 0.0)
    {
        ahead += std::numbers::pi;
    }

    const double edgeSine = static_cast<double>(distance) / static_cast<double>(radius);
    const double edge = std::asin(edgeSine);
    const double edgeCosine = std::cos(edge);
    for (std::size_t i = 0; i < HORIZON_POINTS; ++i)
    {
        const double angle = std::remainder(static_cast<double>(i) * STEP - ahead, 2.0 * std::numbers::pi);
        const double beside = std::abs(angle) - edge;
        if (beside > 0.0)
        {
            const double side = std::copysign(edgeSine + edgeCosine * beside, angle);
            const double alongFirst = edgeCosine * std::cos(ahead) - side * std::sin(ahead);
            const double alongQuarter = edgeCosine * std::sin(ahead) + side * std::cos(ahead);
            for (std::size_t axis = 0; axis < 2; ++axis)
            {
                points[i * 3 + axis] = static_cast<std::int32_t>(
                    std::lround(center[axis] + first[axis] * alongFirst + quarter[axis] * alongQuarter));
            }
        }

        /* Both ends of the segment behind the camera are hidden, as it would cross the whole view.
         * The margin keeps rounding from showing an end that is exactly one step away. */
        points[i * 3 + 2] = std::abs(angle) < std::numbers::pi - STEP * 1.01 ? static_cast<std::int32_t>(radius) : 0;
    }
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

std::int32_t horizon_stretch_wrap(void* points, std::int32_t radius, std::int32_t distance)
{
    /* Windows up to 4:3 show the original horizon. */
    if (viewProjectionScale() < 1.0F)
    {
        nfs::game::unrollHorizon(
            std::span<std::int32_t, nfs::game::HORIZON_POINTS * 3>(static_cast<std::int32_t*>(points), nfs::game::HORIZON_POINTS * 3),
            static_cast<float>(radius),
            static_cast<float>(distance));
    }
    return 0;
}

std::int32_t any_aspect_frame_wrap()
{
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
