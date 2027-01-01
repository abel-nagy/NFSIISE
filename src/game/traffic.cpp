#include "game/traffic.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <cstring>

namespace nfs::game {

namespace {

/* Offsets in the structure of a car. */
constexpr std::size_t CAR_TRACK_POINT = 0x14;
constexpr std::size_t CAR_X = 0x9C;
constexpr std::size_t CAR_Z = 0xA4;
constexpr std::size_t CAR_SPEED_ALONG_TRACK = 0x39C;

constexpr std::int32_t FIXED_ONE = 65536;
constexpr std::int32_t DRIVING_SPEED = 4 * FIXED_ONE; /* The original takes a slower player as standing. */

constexpr std::int32_t START_AHEAD = 150; /* Track points */
constexpr std::int32_t START_BEHIND = 50;
constexpr std::int32_t START_MARGIN = 60; /* The original keeps about this far from the other players. */
constexpr std::int32_t START_BESIDE = 10; /* A player at most this far ahead counts as beside. */
constexpr std::int32_t STAY_AHEAD = 732 * FIXED_ONE;
constexpr std::int32_t STAY_BEHIND = 244 * FIXED_ONE;

std::int32_t field(const void* car, std::size_t offset)
{
    std::int32_t value = 0;
    std::memcpy(&value, static_cast<const std::uint8_t*>(car) + offset, sizeof(value));
    return value;
}

std::int32_t drivingDirection(std::int32_t speed, bool trackBackwards)
{
    if (std::abs(speed) >= DRIVING_SPEED)
    {
        return speed > 0 ? 1 : -1;
    }
    return trackBackwards ? -1 : 1;
}

/* From one track point to another, the shorter way round. */
std::int32_t pointsBetween(std::int32_t from, std::int32_t to, std::int32_t trackPoints)
{
    const std::int32_t points = to - from;
    if (std::abs(points) * 2 <= trackPoints)
    {
        return points;
    }
    return points > 0 ? points - trackPoints : points + trackPoints;
}

}

std::int32_t trafficStartDistance(std::int32_t direction, std::int32_t playerSpeed, bool trackBackwards)
{
    return direction == drivingDirection(playerSpeed, trackBackwards) ? START_AHEAD : START_BEHIND;
}

bool trafficStartsFromOtherPlayer(std::int32_t direction, std::int32_t playerPoint, std::int32_t otherPoint,
    std::int32_t trackPoints, std::int32_t playerSpeed, bool trackBackwards)
{
    const std::int32_t lead = pointsBetween(playerPoint, otherPoint, trackPoints) * direction;
    return lead > START_BESIDE && lead <= trafficStartDistance(direction, playerSpeed, trackBackwards) + START_MARGIN;
}

bool trafficStaysNear(const void* car, const void* player, std::int32_t trackPoints, bool trackBackwards)
{
    const std::int32_t lead = pointsBetween(field(player, CAR_TRACK_POINT), field(car, CAR_TRACK_POINT), trackPoints);
    const bool ahead = lead * drivingDirection(field(player, CAR_SPEED_ALONG_TRACK), trackBackwards) > 0;
    /* The game's own rough measure of distance */
    const std::int32_t x = std::abs(field(car, CAR_X) - field(player, CAR_X));
    const std::int32_t z = std::abs(field(car, CAR_Z) - field(player, CAR_Z));
    return std::max(x, z) + std::min(x, z) / 4 <= (ahead ? STAY_AHEAD : STAY_BEHIND);
}

}

extern "C" std::int32_t traffic_start_distance_wrap(std::int32_t direction, std::int32_t playerSpeed, std::int32_t trackBackwards)
{
    return nfs::game::trafficStartDistance(direction, playerSpeed, trackBackwards != 0);
}

extern "C" std::int32_t traffic_other_player_wrap(std::int32_t direction, std::int32_t playerPoint, std::int32_t otherPoint,
    std::int32_t trackPoints, std::int32_t playerSpeed, std::int32_t trackBackwards)
{
    return nfs::game::trafficStartsFromOtherPlayer(direction, playerPoint, otherPoint, trackPoints, playerSpeed, trackBackwards != 0) ? 1 : 0;
}

extern "C" std::int32_t traffic_stays_wrap(const void* car, const void* player, std::int32_t trackPoints, std::int32_t trackBackwards)
{
    return nfs::game::trafficStaysNear(car, player, trackPoints, trackBackwards != 0) ? 1 : 0;
}
