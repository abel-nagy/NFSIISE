#include "game/movie.hpp"

#include "glide/glide.hpp"

#include <algorithm>
#include <cstddef>

namespace nfs::game {

void convertMovieFrame(const std::uint8_t* frame, std::int32_t width, std::int32_t height, std::vector<std::uint8_t>& rgba)
{
    const std::size_t pairCount = static_cast<std::size_t>(width / 2) * static_cast<std::size_t>(height);
    rgba.resize(pairCount * 8);

    const auto toByte = [](float value) {
        return static_cast<std::uint8_t>(std::clamp(value, 0.0F, 255.0F) + 0.5F);
    };

    std::uint8_t* output = rgba.data();
    for (std::size_t pair = 0; pair < pairCount; ++pair)
    {
        const std::uint8_t* input = frame + pair * 4;
        /* The decoder stores half-range samples; expand them back to 8 bits. */
        const float cr = static_cast<float>(2 * (input[0] - 64) + 1);
        const float cb = static_cast<float>(2 * (input[1] - 64) + 1);
        for (const std::uint8_t sample : {input[3], input[2]})
        {
            const float luma = static_cast<float>(2 * (sample - 64) + 129);
            *output++ = toByte(luma + 1.402F * cr);
            *output++ = toByte(luma - 0.3441F * cb - 0.7141F * cr);
            *output++ = toByte(luma + 1.772F * cb);
            *output++ = 255;
        }
    }
}

MovieRect movieRect(std::int32_t width, std::int32_t height)
{
    const float halfWidth = 240.0F * static_cast<float>(width) / static_cast<float>(height);
    return MovieRect{320.0F - halfWidth, 0.0F, 320.0F + halfWidth, 480.0F};
}

}

extern "C" std::int32_t movie_frame_draw_wrap(void* frame, std::int32_t width, std::int32_t height)
{
    if (frame == nullptr || width <= 0 || height <= 0)
    {
        return 0;
    }

    static std::vector<std::uint8_t> rgba;
    nfs::game::convertMovieFrame(static_cast<const std::uint8_t*>(frame), width, height, rgba);

    nfs::glide::Device& device = nfs::glide::device();
    const std::uint32_t texture = device.createOverlayTexture(
        static_cast<std::uint32_t>(width), static_cast<std::uint32_t>(height), rgba.data());
    if (texture == 0)
    {
        return 0;
    }

    const nfs::game::MovieRect rect = nfs::game::movieRect(width, height);
    const auto vertex = [](float x, float y, float u, float v) {
        return nfs::glide::OverlayVertex{x, y, u, v, 255, 255, 255, 255};
    };
    const nfs::glide::OverlayVertex vertices[6] = {
        vertex(rect.left, rect.top, 0.0F, 0.0F),
        vertex(rect.right, rect.top, 1.0F, 0.0F),
        vertex(rect.right, rect.bottom, 1.0F, 1.0F),
        vertex(rect.left, rect.top, 0.0F, 0.0F),
        vertex(rect.right, rect.bottom, 1.0F, 1.0F),
        vertex(rect.left, rect.bottom, 0.0F, 1.0F),
    };
    device.drawOverlay(texture, 0, vertices, 6, -1);
    device.destroyOverlayTexture(texture);
    return 0;
}
