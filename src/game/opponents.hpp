#pragma once

#include <cstdint>

/* How the opponents choose their place on the road. The original picks the lane with the highest score anew eight times a
 * second, so that they swerve to and fro, and moves the place they steer to at a constant speed that starts and stops at
 * once. Every computer of a network race works this out for itself, so only whole numbers are used. */
namespace nfs::game {

/* Where an opponent goes behind a car just ahead in its lane. */
enum class PassingSide : std::int32_t
{
    None, /* Its usual place in the lane */
    Higher, /* Beside that car, on the side of the higher places */
    Lower,
};

/* What an opponent remembers of its choices, in a new race nothing */
struct OpponentMemory
{
    std::int32_t lane = -1; /* -1 none */
    std::int32_t laneStep = 0;
    std::int32_t sidewaysSpeed = 0; /* Of the place it steers to, 16.16 m per 1/32 s */
    PassingSide passingSide = PassingSide::None;
    std::int32_t passingStep = 0;
    std::int32_t slipCauseUpdates = 0; /* So long there has been a reason to slip without a break */
    std::int32_t slipUpdatesLeft = 0;
};

/* The lane to drive in, 0 to 13. scores: for the lane one lower, the lane of the car and the one higher, 16.16. An
 * opponent stays with the lane it has chosen unless another one is clearly better. Right after a change it only
 * leaves the lane when it has to, and the longer it has been there, the less it takes. */
std::int32_t chooseOpponentLane(const void* car, OpponentMemory& memory, const std::int32_t (&scores)[3], std::int32_t step);

/* Moves the sideways place an opponent steers to now towards the wanted one, gently from start to end. updates: time
 * since the last call in 1/32 s. */
void moveOpponentSteerTarget(void* car, OpponentMemory& memory, std::int32_t updates);

/* roomHigher, roomLower: free width of the lane beside the car ahead, needed: the least to go there. The original takes
 * the wider side each time, so that it swerves from side to side and back behind a car in the middle of a wide lane. An
 * opponent stays on its side unless that gets much narrower. Called for every choice of a lane while such a car is there. */
PassingSide chooseOpponentPassingSide(const void* car, OpponentMemory& memory, const void* carAhead, std::int32_t roomHigher,
    std::int32_t roomLower, std::int32_t needed, std::int32_t step);

/* By how much the nose of an opponent is beside the way it should point, 400h is a full turn, for its turning speed. The
 * original turns the nose to a point of the road ahead, so that in bends it stands at an angle to the way of travel.
 * travel: direction of its velocity. */
std::int32_t opponentNoseError(const void* car, std::int32_t travel);

/* Turns the front wheels of an opponent as far as a player would steer for the same turning speed, where the original leaves
 * them straight. Only for drawing. */
void turnOpponentFrontWheels(void* car);

/* Gives the tyres of an opponent slip where they would have it, in very fast bends and when it brakes hard, for skid marks,
 * smoke and sound. The original has it only for a car that slides sideways at 11 m/s. Called about 32 times
 * a second while the car is in control. */
void setOpponentSlip(void* car, OpponentMemory& memory);

}

extern "C" std::int32_t opponent_reset_wrap(const void* car);
extern "C" std::int32_t opponent_lane_wrap(const void* car, std::int32_t lower, std::int32_t own, std::int32_t higher, std::int32_t step);
extern "C" std::int32_t opponent_steer_target_wrap(void* car, std::int32_t updates);
extern "C" std::int32_t opponent_passing_side_wrap(const void* car, const void* carAhead, std::int32_t roomHigher, std::int32_t roomLower,
    std::int32_t needed, std::int32_t step);
extern "C" std::int32_t opponent_nose_wrap(const void* car, std::int32_t travel);
extern "C" std::int32_t opponent_front_wheels_wrap(void* car);
extern "C" std::int32_t opponent_slip_wrap(void* car);
