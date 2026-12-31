#pragma once

#include <array>
#include <cstdint>

namespace nfs::game {

/* Horizontal projection factor that keeps square pixels when a 4:3 logical
 * frame is mapped to the window aspect. It is 1 for 4:3 and portrait windows
 * and shrinks as the window gets wider. */
float widescreenProjectionScale(float windowWidth, float windowHeight);

/* The horizon is a cylinder drawn with a flat projection, so it only reaches
 * radius / distance from the center, where 1 is the edge of a 4:3 window.
 * Returns how much to stretch it to fill the window. */
float horizonScale(float windowWidth, float windowHeight, float radius, float distance);

/* The game hides a chunk when all four corners of its outline are further to
 * the same side than they are deep, which fits a 4:3 window only.
 * projectionScale is the value of widescreenProjectionScale. */
bool chunkOutsideView(const std::array<std::int32_t, 4>& side, const std::array<std::int32_t, 4>& depth, float projectionScale);

/* The game leaves out a road marking, skid mark, particle or car shadow when
 * all of its points are further to a side than they are deep, which fits a 4:3
 * window only. projectionScale is the value of widescreenProjectionScale. */
bool polygonOutsideView(const std::array<std::int32_t, 4>& side, const std::array<std::int32_t, 4>& depth, float projectionScale);

/* Vertical projection factor that keeps square pixels for portrait windows.
 * It is 1 for 4:3 and wider windows and shrinks as the window gets narrower. */
float widescreenVerticalProjectionScale(float windowWidth, float windowHeight);

}
