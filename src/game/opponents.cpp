#include "game/opponents.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdlib>
#include <cstring>

namespace nfs::game {

namespace {

/* Offsets in the structure of a car. */
constexpr std::size_t CAR_NUMBER = 0x1E8;
constexpr std::size_t CAR_FORWARD_SPEED = 0x2B8;
constexpr std::size_t CAR_TURNING_SPEED = 0x2C0; /* Turns per second */
constexpr std::size_t CAR_BRAKE = 0x2D8; /* One byte */
constexpr std::size_t CAR_STEERING = 0x2E4;
constexpr std::size_t CAR_SLIP = 0x324; /* Two numbers */
constexpr std::size_t CAR_WANTED_PLACE = 0x394;
constexpr std::size_t CAR_TARGET_SPEED = 0x398;
constexpr std::size_t CAR_SPEED_ALONG_TRACK = 0x39C;
constexpr std::size_t CAR_SPEED = 0x3A0;
constexpr std::size_t CAR_PLACE = 0x3AC;
constexpr std::size_t CAR_LANE = 0x500;
constexpr std::size_t CAR_NOSE_ERROR = 0x510; /* From the steer direction */
constexpr std::size_t CAR_FORWARDS = 0x524;
constexpr std::size_t CAR_NOSE = 0x52C;
constexpr std::size_t CAR_STEER_DIRECTION = 0x530;
constexpr std::size_t CAR_CHASE = 0x53C;
constexpr std::size_t CAR_STEER_TARGET = 0x548;

constexpr std::int32_t FIXED_ONE = 65536;
constexpr std::int32_t FULL_TURN = 0x400;
constexpr std::int32_t LAST_LANE = 13;

constexpr std::int32_t STAY_STEPS = 96; /* 1.5 s after a change only MUST_LEAVE counts, */
constexpr std::int32_t SETTLE_STEPS = 288; /* in the 4.5 s after that the limit goes down to BETTER. */
constexpr std::int32_t BETTER = 1 * FIXED_ONE;
constexpr std::int32_t MUST_LEAVE = 10 * FIXED_ONE; /* Closed or ending lanes, objects, the roadside, much slower cars */

constexpr std::int32_t OTHER_SIDE_WIDER = 3 * FIXED_ONE;
constexpr std::int32_t PASSING_MEMORY = 64; /* Steps without a car just ahead */

constexpr std::int32_t SIDEWAYS_SPEED = 9830; /* 4.8 m/s */
constexpr std::int32_t SIDEWAYS_ACCELERATION = 448; /* 7 m/s^2 */

constexpr std::int32_t STEERED_SPEED = 8 * FIXED_ONE;
constexpr std::int32_t NOSE_LEAD = 5; /* Eighths of the angle to the point ahead. In a bend the nose lags behind by about as much. */
constexpr std::int32_t MOST_NOSE_LEAD = 57; /* 20 degrees */

constexpr std::int32_t TURNS_PER_STEERING = 61; /* Measured with the arcade driving of a player */
constexpr std::int32_t MOST_STEERING = 124;
constexpr std::int32_t STEERING_PER_UPDATE = 12;

constexpr std::int32_t TWO_PI = 411775; /* 16.16 */
constexpr std::int32_t SLIPPING_SPEED = 15 * FIXED_ONE;
constexpr std::int32_t GRIP = 40 * FIXED_ONE; /* m/s^2 across the way of travel. The cars of this game hold a lot. */
/* The brake goes on and off for a few updates at a time. */
constexpr std::int32_t SLIP_START_UPDATES = 4;
constexpr std::int32_t SLIP_END_UPDATES = 12;
constexpr std::int32_t HARD_BRAKING = 4 * FIXED_ONE; /* m/s above the target speed */

std::int32_t field(const void* car, std::size_t offset)
{
    std::int32_t value = 0;
    std::memcpy(&value, static_cast<const std::uint8_t*>(car) + offset, sizeof(value));
    return value;
}

void setField(void* car, std::size_t offset, std::int32_t value)
{
    std::memcpy(static_cast<std::uint8_t*>(car) + offset, &value, sizeof(value));
}

/* An angle in the range of half a turn to both sides */
std::int32_t halfTurn(std::int32_t angle)
{
    return ((angle + FULL_TURN / 2) & (FULL_TURN - 1)) - FULL_TURN / 2;
}

std::int32_t squareRoot(std::int64_t value)
{
    std::int64_t root = 0;
    for (std::int64_t bit = std::int64_t{1} << 24; bit != 0; bit >>= 1)
    {
        if ((root + bit) * (root + bit) <= value)
        {
            root += bit;
        }
    }
    return static_cast<std::int32_t>(root);
}

}

std::int32_t chooseOpponentLane(const void* car, OpponentMemory& memory, const std::int32_t (&scores)[3], std::int32_t step)
{
    const std::int32_t own = field(car, CAR_LANE);
    std::int32_t best = 0;
    if (scores[0] > scores[1])
    {
        best = -1;
    }
    if (scores[2] > scores[best + 1])
    {
        best = 1;
    }

    const std::int32_t since = step - memory.laneStep;
    const std::int32_t kept = memory.lane - own;
    if (memory.lane >= 0 && since >= 0 && std::abs(kept) <= 1)
    {
        const std::int32_t gain = scores[best + 1] - scores[kept + 1];
        const std::int32_t settled = std::clamp(since - STAY_STEPS, 0, SETTLE_STEPS);
        if (gain < MUST_LEAVE - (MUST_LEAVE - BETTER) / SETTLE_STEPS * settled)
        {
            best = kept;
        }
    }

    const std::int32_t lane = std::clamp(own + best, 0, LAST_LANE);
    if (lane != memory.lane || since < 0)
    {
        memory.lane = lane;
        memory.laneStep = step;
    }
    return lane;
}

void moveOpponentSteerTarget(void* car, OpponentMemory& memory, std::int32_t updates)
{
    const std::int32_t wanted = field(car, CAR_WANTED_PLACE);
    const std::int32_t place = field(car, CAR_PLACE);
    std::int32_t target = field(car, CAR_STEER_TARGET);
    std::int32_t speed = memory.sidewaysSpeed;
    if ((target < place && place < wanted) || (wanted < place && place < target))
    {
        target = place;
    }
    for (; updates > 0; --updates)
    {
        const std::int32_t way = wanted - target;
        const std::int32_t direction = way < 0 ? -1 : 1;
        /* No faster than it can stop at the wanted place */
        const std::int32_t stopping = squareRoot(2 * std::int64_t{SIDEWAYS_ACCELERATION} * std::abs(std::int64_t{way}));
        speed = std::min({speed * direction + SIDEWAYS_ACCELERATION, SIDEWAYS_SPEED, stopping}) * direction;
        if (std::abs(way) <= SIDEWAYS_ACCELERATION || (speed * direction > 0 && std::abs(speed) >= std::abs(way)))
        {
            target = wanted;
            speed = 0;
            break;
        }
        target += speed;
    }
    setField(car, CAR_STEER_TARGET, target);
    memory.sidewaysSpeed = speed;
}

PassingSide chooseOpponentPassingSide(const void* car, OpponentMemory& memory, const void* carAhead, std::int32_t roomHigher,
    std::int32_t roomLower, std::int32_t needed, std::int32_t step)
{
    const std::int32_t since = step - memory.passingStep;
    PassingSide side = since >= 0 && since <= PASSING_MEMORY ? memory.passingSide : PassingSide::None;
    const bool isHigher = side == PassingSide::None ? field(car, CAR_STEER_TARGET) > field(carAhead, CAR_PLACE) : side == PassingSide::Higher;
    const std::int32_t here = isHigher ? roomHigher : roomLower;
    const std::int32_t there = isHigher ? roomLower : roomHigher;
    const std::int32_t enough = side == PassingSide::None ? needed : needed * 2 / 3;
    if (here > enough && (there - here < OTHER_SIDE_WIDER || there <= needed))
    {
        side = isHigher ? PassingSide::Higher : PassingSide::Lower;
    }
    else if (there > needed)
    {
        side = isHigher ? PassingSide::Lower : PassingSide::Higher;
    }
    else
    {
        side = PassingSide::None;
    }
    memory.passingSide = side;
    memory.passingStep = step;
    return side;
}

std::int32_t opponentNoseError(const void* car, std::int32_t travel)
{
    if (field(car, CAR_FORWARDS) != 1 || field(car, CAR_CHASE) > 0 || field(car, CAR_SPEED) < STEERED_SPEED)
    {
        return field(car, CAR_NOSE_ERROR);
    }
    const std::int32_t lead = halfTurn(field(car, CAR_STEER_DIRECTION) - travel) * NOSE_LEAD / 8;
    return halfTurn(field(car, CAR_NOSE) - travel - std::clamp(lead, -MOST_NOSE_LEAD, MOST_NOSE_LEAD));
}

void turnOpponentFrontWheels(void* car)
{
    const std::int32_t turning = field(car, CAR_FORWARD_SPEED) < 0 ? -field(car, CAR_TURNING_SPEED) : field(car, CAR_TURNING_SPEED);
    const std::int32_t wanted = std::clamp(turning / TURNS_PER_STEERING, -MOST_STEERING, MOST_STEERING);
    const std::int32_t steering = field(car, CAR_STEERING);
    setField(car, CAR_STEERING, steering + std::clamp(wanted - steering, -STEERING_PER_UPDATE, STEERING_PER_UPDATE));
}

void setOpponentSlip(void* car, OpponentMemory& memory)
{
    const std::int32_t speed = std::abs(field(car, CAR_FORWARD_SPEED));
    if (speed < SLIPPING_SPEED)
    {
        memory.slipCauseUpdates = memory.slipUpdatesLeft = 0;
        return;
    }
    const std::int64_t turning = std::int64_t{std::abs(field(car, CAR_TURNING_SPEED))} * TWO_PI / FIXED_ONE;
    const std::int32_t sideways = static_cast<std::int32_t>(turning * speed / FIXED_ONE);
    const bool brakes = static_cast<const std::uint8_t*>(car)[CAR_BRAKE] != 0
        && std::abs(field(car, CAR_SPEED_ALONG_TRACK)) - std::abs(field(car, CAR_TARGET_SPEED)) > HARD_BRAKING;
    const bool isCause = brakes || sideways > GRIP;
    memory.slipCauseUpdates = isCause ? memory.slipCauseUpdates + 1 : 0;
    memory.slipUpdatesLeft = std::max(memory.slipUpdatesLeft - 1, 0);
    if (isCause && (memory.slipUpdatesLeft > 0 || memory.slipCauseUpdates >= SLIP_START_UPDATES))
    {
        memory.slipUpdatesLeft = SLIP_END_UPDATES;
    }
    if (memory.slipUpdatesLeft == 0)
    {
        return;
    }
    /* Marks begin at 0.3 m/s and an eighth of the speed (updateTyreEffects). */
    const std::int32_t slip = speed / 8 + FIXED_ONE + std::max(sideways - GRIP, 0) / 4;
    setField(car, CAR_SLIP, std::max(field(car, CAR_SLIP), slip));
    setField(car, CAR_SLIP + 4, std::max(field(car, CAR_SLIP + 4), slip));
}

}

namespace {

/* By car number. Cars without a place here would share the last one, but the game has no more. */
std::array<nfs::game::OpponentMemory, 64> g_memories;

nfs::game::OpponentMemory& memoryOf(const void* car)
{
    return g_memories[std::min<std::size_t>(static_cast<std::uint32_t>(nfs::game::field(car, nfs::game::CAR_NUMBER)), g_memories.size() - 1)];
}

}

extern "C" std::int32_t opponent_reset_wrap(const void* car)
{
    memoryOf(car) = {};
    return 0;
}

extern "C" std::int32_t opponent_lane_wrap(const void* car, std::int32_t lower, std::int32_t own, std::int32_t higher, std::int32_t step)
{
    return nfs::game::chooseOpponentLane(car, memoryOf(car), {lower, own, higher}, step);
}

extern "C" std::int32_t opponent_steer_target_wrap(void* car, std::int32_t updates)
{
    nfs::game::moveOpponentSteerTarget(car, memoryOf(car), updates);
    return 0;
}

extern "C" std::int32_t opponent_passing_side_wrap(const void* car, const void* carAhead, std::int32_t roomHigher, std::int32_t roomLower,
    std::int32_t needed, std::int32_t step)
{
    return static_cast<std::int32_t>(nfs::game::chooseOpponentPassingSide(car, memoryOf(car), carAhead, roomHigher, roomLower, needed, step));
}

extern "C" std::int32_t opponent_nose_wrap(const void* car, std::int32_t travel)
{
    return nfs::game::opponentNoseError(car, travel);
}

extern "C" std::int32_t opponent_front_wheels_wrap(void* car)
{
    nfs::game::turnOpponentFrontWheels(car);
    return 0;
}

extern "C" std::int32_t opponent_slip_wrap(void* car)
{
    nfs::game::setOpponentSlip(car, memoryOf(car));
    return 0;
}
