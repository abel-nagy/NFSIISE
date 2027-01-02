#include "game/opponents.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <cstring>

namespace nfs::game {

namespace {

/* Offsets in the structure of a car. */
constexpr std::size_t CAR_WANTED_PLACE = 0x394;
constexpr std::size_t CAR_PLACE = 0x3AC;
constexpr std::size_t CAR_LANE = 0x500;
constexpr std::size_t CAR_STEER_TARGET = 0x548;
/* Not used by the original, cleared by resetComputerDriving. */
constexpr std::size_t CAR_CHOSEN_LANE = 0x4A0; /* Lane + 1, 0 none */
constexpr std::size_t CAR_CHOSEN_STEP = 0x4A4;
constexpr std::size_t CAR_STEER_TARGET_SPEED = 0x4A8; /* 16.16 m per 1/32 s */

constexpr std::int32_t FIXED_ONE = 65536;
constexpr std::int32_t LAST_LANE = 13;

constexpr std::int32_t STAY_STEPS = 96; /* 1.5 s after a change only MUST_LEAVE counts, */
constexpr std::int32_t SETTLE_STEPS = 288; /* in the 4.5 s after that the limit goes down to BETTER. */
constexpr std::int32_t BETTER = 1 * FIXED_ONE;
constexpr std::int32_t MUST_LEAVE = 10 * FIXED_ONE; /* Closed or ending lanes, objects, the roadside, much slower cars */

constexpr std::int32_t OTHER_SIDE_WIDER = 3 * FIXED_ONE;

constexpr std::int32_t SIDEWAYS_SPEED = 9830; /* 4.8 m/s */
constexpr std::int32_t SIDEWAYS_ACCELERATION = 448; /* 7 m/s^2 */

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

std::int32_t chooseOpponentLane(void* car, const std::int32_t (&scores)[3], std::int32_t step)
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

    const std::int32_t since = step - field(car, CAR_CHOSEN_STEP);
    const std::int32_t kept = field(car, CAR_CHOSEN_LANE) - 1 - own;
    if (field(car, CAR_CHOSEN_LANE) != 0 && since >= 0 && std::abs(kept) <= 1)
    {
        const std::int32_t gain = scores[best + 1] - scores[kept + 1];
        const std::int32_t settled = std::clamp(since - STAY_STEPS, 0, SETTLE_STEPS);
        if (gain < MUST_LEAVE - (MUST_LEAVE - BETTER) / SETTLE_STEPS * settled)
        {
            best = kept;
        }
    }

    const std::int32_t lane = std::clamp(own + best, 0, LAST_LANE);
    if (lane + 1 != field(car, CAR_CHOSEN_LANE) || since < 0)
    {
        setField(car, CAR_CHOSEN_LANE, lane + 1);
        setField(car, CAR_CHOSEN_STEP, step);
    }
    return lane;
}

void moveOpponentSteerTarget(void* car, std::int32_t updates)
{
    const std::int32_t wanted = field(car, CAR_WANTED_PLACE);
    const std::int32_t place = field(car, CAR_PLACE);
    std::int32_t target = field(car, CAR_STEER_TARGET);
    std::int32_t speed = field(car, CAR_STEER_TARGET_SPEED);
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
    setField(car, CAR_STEER_TARGET_SPEED, speed);
}

bool opponentPassesHigher(const void* car, const void* carAhead, std::int32_t roomHigher, std::int32_t roomLower, std::int32_t needed)
{
    const bool isHigher = field(car, CAR_STEER_TARGET) > field(carAhead, CAR_PLACE);
    const std::int32_t here = isHigher ? roomHigher : roomLower;
    const std::int32_t there = isHigher ? roomLower : roomHigher;
    return (here > needed && there - here < OTHER_SIDE_WIDER) == isHigher;
}

}

extern "C" std::int32_t opponent_lane_wrap(void* car, std::int32_t lower, std::int32_t own, std::int32_t higher, std::int32_t step)
{
    return nfs::game::chooseOpponentLane(car, {lower, own, higher}, step);
}

extern "C" std::int32_t opponent_steer_target_wrap(void* car, std::int32_t updates)
{
    nfs::game::moveOpponentSteerTarget(car, updates);
    return 0;
}

extern "C" std::int32_t opponent_passing_side_wrap(const void* car, const void* carAhead, std::int32_t roomHigher, std::int32_t roomLower,
    std::int32_t needed)
{
    return nfs::game::opponentPassesHigher(car, carAhead, roomHigher, roomLower, needed) ? 1 : 0;
}
