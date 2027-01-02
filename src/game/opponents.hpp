#pragma once

#include <cstdint>

/* How the opponents choose their place on the road. The original picks the lane with the highest score anew eight times a
 * second, so that they swerve to and fro, and moves the place they steer to at a constant speed that starts and stops at
 * once. Every computer of a network race works this out for itself, so only whole numbers are used. The state is kept in
 * fields of the car that the original does not use. */
namespace nfs::game {

/* The lane to drive in, 0 to 13. scores: for the lane one lower, the lane of the car and the one higher, 16.16. An
 * opponent stays with the lane it has chosen unless another one is clearly better. Right after a change it only
 * leaves the lane when it has to, and the longer it has been there, the less it takes. */
std::int32_t chooseOpponentLane(void* car, const std::int32_t (&scores)[3], std::int32_t step);

/* Moves the sideways place an opponent steers to now towards the wanted one, gently from start to end. updates: time
 * since the last call in 1/32 s. */
void moveOpponentSteerTarget(void* car, std::int32_t updates);

/* Whether an opponent passes the car just ahead in its lane on the side of the higher places. roomHigher, roomLower: free
 * width of the lane beside that car, needed: the least that is enough, at least one side has more. The original takes the
 * wider side each time, so that with a car in the middle of a wide lane it swerves from side to side behind it. */
bool opponentPassesHigher(const void* car, const void* carAhead, std::int32_t roomHigher, std::int32_t roomLower, std::int32_t needed);

}

extern "C" std::int32_t opponent_lane_wrap(void* car, std::int32_t lower, std::int32_t own, std::int32_t higher, std::int32_t step);
extern "C" std::int32_t opponent_steer_target_wrap(void* car, std::int32_t updates);
extern "C" std::int32_t opponent_passing_side_wrap(const void* car, const void* carAhead, std::int32_t roomHigher, std::int32_t roomLower,
    std::int32_t needed);
