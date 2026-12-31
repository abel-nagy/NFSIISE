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

/* The horizon is a cylinder drawn with a flat projection: a point is placed by
 * x / distance, where 1 is the edge of a 4:3 window. Further out the cylinder
 * bends back, so its picture is squeezed, curves and ends at radius / distance.
 * This unrolls the part beside the 4:3 view into a plane, which continues the
 * picture straight and at the same scale, wide enough for 32:9 windows.
 * points holds x, y and depth in camera space. The new depth only tells the
 * game whether to draw a point: it must reach a quarter of the radius. */
void unrollHorizon(std::span<std::int32_t, HORIZON_POINTS * 3> points, float radius, float distance);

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
