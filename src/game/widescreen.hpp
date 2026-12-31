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
 * drop lowers the picture by that much of its height units.
 * exact receives the new x and y before rounding, and how deep each point is. */
struct HorizonEdge
{
    std::array<double, HORIZON_POINTS> x{};
    std::array<double, HORIZON_POINTS> y{};
    std::array<float, HORIZON_POINTS> depth{};
};
void projectHorizon(std::span<std::int32_t, HORIZON_POINTS * 3> points, float radius, float distance, float drop, HorizonEdge& exact);

/* How much to lower the horizon of a track file. The far edge of a sea or a plain is always
 * seen at eye level, but some pictures have it higher, so the water seems to climb in the
 * distance and its line bends upwards beside the middle. Measured on the pictures. */
float horizonDrop(std::int32_t trackFile);

/* The four corners of the picture of segment `index` (below 16), which the game places between
 * the upper and lower edge of the horizon: the top upperPart of the way up from the lower edge,
 * the bottom lowerPart of the way. The game only keeps whole pixels of the 640x480 screen, which
 * makes the picture jump while the track moves smoothly; these are the places without rounding.
 * The order is that of the game: top of the first end, top of the second end, bottom of the
 * second end, bottom of the first end, and a mirrored picture starts at the second end.
 * scale is what to multiply the 1/depth of a corner by, for texturing in perspective. */
struct HorizonCorners
{
    std::array<float, 4> x{};
    std::array<float, 4> y{};
    std::array<float, 4> scale{};
};
HorizonCorners horizonCorners(
    const HorizonEdge& upper, const HorizonEdge& lower, std::size_t index, bool mirrored, double upperPart, double lowerPart);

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
