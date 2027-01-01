#pragma once

#include <cstdint>

/* Where traffic comes onto the track and where it leaves it. The original put it down 200 to 240 m from a player and
 * took it away at 244 m, which was out of sight with its short view distance. In front of a player both are now much
 * farther away. Behind a player they stay as they were, so that the few traffic cars soon come back in front.
 * Every computer of a network race works this out for itself, so only whole numbers are used. */
namespace nfs::game {

/* Least distance in track points (4 m each) between a player and a traffic car put on the track. direction: 1 towards
 * higher track points, -1 towards lower ones. playerSpeed: along the track points, m/s in 16.16. */
std::int32_t trafficStartDistance(std::int32_t direction, std::int32_t playerSpeed, bool trackBackwards);

/* Whether a second player is so near to the places where a traffic car of the first one would start in this
 * direction that the car has to start from the second player instead. */
bool trafficStartsFromOtherPlayer(std::int32_t direction, std::int32_t playerPoint, std::int32_t otherPoint,
    std::int32_t trackPoints, std::int32_t playerSpeed, bool trackBackwards);

/* Whether a traffic car is near enough to a player to stay on the track. Both are car records of the game. */
bool trafficStaysNear(const void* car, const void* player, std::int32_t trackPoints, bool trackBackwards);

}

extern "C" std::int32_t traffic_start_distance_wrap(std::int32_t direction, std::int32_t playerSpeed, std::int32_t trackBackwards);
extern "C" std::int32_t traffic_other_player_wrap(std::int32_t direction, std::int32_t playerPoint, std::int32_t otherPoint,
    std::int32_t trackPoints, std::int32_t playerSpeed, std::int32_t trackBackwards);
extern "C" std::int32_t traffic_stays_wrap(const void* car, const void* player, std::int32_t trackPoints, std::int32_t trackBackwards);
