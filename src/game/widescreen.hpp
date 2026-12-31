#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

namespace nfs::game {

/* Horizontal projection factor that keeps square pixels when a 4:3 logical
 * frame is mapped to the window aspect. It is 1 for 4:3 and portrait windows
 * and shrinks as the window gets wider. */
float widescreenProjectionScale(float windowWidth, float windowHeight);

/* Points of one edge of the horizon: 16 steps around the camera, and the first one again. */
constexpr std::size_t HORIZON_POINTS = 17;

/* The horizon is a cylinder around the camera that the game draws with a flat
 * projection: a point is placed by x / distance and y / distance, whatever its
 * depth. That magnifies the middle, squeezes the sides, bends the picture
 * when the camera tilts and turns it at another rate than the track.
 * This replaces x and y so that the flat projection shows a cylinder that is
 * `distance` away in perspective: as high in the middle as before, straight,
 * and turning with the track.
 * points holds x, y and depth in camera space. The new depth only tells the
 * game whether to draw a point: it must reach a quarter of the radius. A point
 * further to a side than any window shows ends its segment beside the view.
 * depths receives how deep each point is, for texturing in perspective. */
void projectHorizon(
    std::span<std::int32_t, HORIZON_POINTS * 3> points, float radius, float distance, std::span<float, HORIZON_POINTS> depths);

/* What to multiply the 1/depth of the four corners of a segment's picture by.
 * The game stores the corners as first end, second end, second end, first end,
 * and a mirrored picture the other way round. */
std::array<float, 4> horizonCornerScales(std::span<const float, HORIZON_POINTS> depths, std::size_t index, bool mirrored);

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
