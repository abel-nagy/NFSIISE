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

float horizonScale(float windowWidth, float windowHeight, float radius, float distance)
{
    if (!(radius > 0.0F) || !(distance > 0.0F))
    {
        return 1.0F;
    }

    /* The cylinder is made of flat segments, so its sides are not quite a radius away. */
    constexpr float USABLE_RADIUS = 0.92F;
    const float needed = 1.0F / widescreenProjectionScale(windowWidth, windowHeight);
    return std::max(1.0F, needed * distance / (radius * USABLE_RADIUS));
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
    if (nfs::app::g_displayMode.load(std::memory_order_relaxed) != nfs::app::DISPLAY_MODE_WIDESCREEN ||
        !nfs::app::g_fullAspectFrame.load(std::memory_order_relaxed))
    {
        return 0;
    }

    const float scale = nfs::game::horizonScale(
        static_cast<float>(nfs::app::g_windowWidth),
        static_cast<float>(nfs::app::g_windowHeight),
        static_cast<float>(radius),
        static_cast<float>(distance));
    auto* coordinates = static_cast<std::int32_t*>(points);
    constexpr std::int32_t POINT_COUNT = 17;
    for (std::int32_t index = 0; index < POINT_COUNT; ++index)
    {
        std::int32_t& x = coordinates[index * 3];
        x = static_cast<std::int32_t>(static_cast<float>(x) * scale);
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
