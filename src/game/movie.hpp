#pragma once

#include <cstdint>
#include <vector>

namespace nfs::game {

struct MovieRect
{
    float left = 0.0F;
    float top = 0.0F;
    float right = 0.0F;
    float bottom = 0.0F;
};

/* Converts a decoded movie frame to RGBA. Every 4 bytes hold two pixels as
 * Cr, Cb, right luma and left luma: 7-bit samples centered on 64. */
void convertMovieFrame(const std::uint8_t* frame, std::int32_t width, std::int32_t height, std::vector<std::uint8_t>& rgba);

/* Centered rect in 640x480 game coordinates that fills the screen height. */
MovieRect movieRect(std::int32_t width, std::int32_t height);

}

extern "C" std::int32_t movie_frame_draw_wrap(void* frame, std::int32_t width, std::int32_t height);
