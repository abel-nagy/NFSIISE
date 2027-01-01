#pragma once

#include <cstdint>
#include <span>
#include <vector>

namespace nfs::game {

/* The disc holds the pictures of a track twice: with more colours for 3dfx cards, and with more pixels but 128 colours
 * for the software version. Returns the 3dfx picture file with the detail of the software pictures added, or nothing
 * when no picture could be improved. A picture stays as it is when its partner is not larger or shows something else. */
std::vector<std::uint8_t> sharpenTrackPictures(std::span<const std::uint8_t> glideFile, std::span<const std::uint8_t> softwareFile);

}

extern "C" {

std::int32_t sharper_textures_wrap();

/* Returns the picture file to use: glideFile itself or a sharper copy, which stays valid until the next call. */
void* sharpen_track_pictures_wrap(void* glideFile, void* softwareFile);

}
