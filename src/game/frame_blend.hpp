#pragma once

#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <span>

/* Draws the race more often than it is simulated. The physics makes 64 steps
 * per second. A frame drawn between two steps shows cars and cameras between
 * the places they had after the last two steps, so the picture is up to one
 * step (16 ms) late. The game's own values are put back right after drawing:
 * the simulation never sees a blended value. */
namespace nfs::game {

/* All numbers of the game below are 16.16 fixed point; lengths are in metres. */
using FixedVector = std::array<std::int32_t, 3>;
using FixedMatrix = std::array<std::int32_t, 9>;

constexpr double STEPS_PER_SECOND = 64.0;

/* Offsets in the structure of a car. */
constexpr std::size_t CAR_POSITION = 0x9C;        /* Vector: place on the track, moves in every step */
constexpr std::size_t CAR_ORIENTATION = 0xC4;     /* Matrix: axes of the body; other cars than the players' turn in every second step */
constexpr std::size_t CAR_SHADOW_AXES = 0x188;    /* Matrix: axes along the ground, the shadow is drawn along them; every second step */
constexpr std::size_t CAR_BLENDED_SIZE = 0x1AC;   /* End of the fields above */

/* Offsets in the record of a player's camera. */
constexpr std::size_t CAMERA_SUBJECT_SIZE = 9;    /* Own car, watched car and camera mode: a change of these is a cut */
constexpr std::size_t CAMERA_POSITION = 0x10;     /* Vector: place on the track */
constexpr std::size_t CAMERA_ORIENTATION = 0x28;  /* Matrix: axes of the view */
constexpr std::size_t CAMERA_WATCHES_CAR = 0x104; /* Flag: drawing turns the camera towards the watched car */
constexpr std::size_t CAMERA_SIZE = 0x110;        /* Distance to the record of the second player */

/* Farthest a car or camera moves in one step by driving. The fastest cars make
 * about 1.7 m (390 km/h); more than this is a reset or a camera cut. */
constexpr double LONGEST_STEP = 4.0;

/* Which fields of a structure are blended. */
struct BlendLayout
{
    std::size_t subjectSize = 0; /* Leading bytes that have to stay the same */
    std::size_t position = 0;
    std::size_t matrixCount = 0;
    std::array<std::size_t, 2> matrices{};
};

constexpr BlendLayout CAR_LAYOUT{0, CAR_POSITION, 2, {CAR_ORIENTATION, CAR_SHADOW_AXES}};
constexpr BlendLayout CAMERA_LAYOUT{CAMERA_SUBJECT_SIZE, CAMERA_POSITION, 1, {CAMERA_ORIENTATION}};
/* The orientation of a camera that watches a car is a result of drawing. */
constexpr BlendLayout WATCHING_CAMERA_LAYOUT{CAMERA_SUBJECT_SIZE, CAMERA_POSITION, 0, {}};

/* Matrix between two orientations: 0 is from, 1 is to. The axes keep their lengths, and right angles stay right. They are not
 * straightened: matrices of the game itself are up to 4 degrees off the right angle, so that would show as twitching. */
FixedMatrix blendMatrix(const FixedMatrix& from, const FixedMatrix& to, double fraction);

/* A car or camera after the last two physics steps. */
class BlendedBody
{
public:
    /* Call after every step, with the bytes of the structure. */
    void recordStep(std::span<const std::uint8_t> live, const BlendLayout& layout, std::int32_t step);

    /* Writes the place between the last two steps (0: the one before, 1: the last). Returns false and leaves the bytes
     * alone when they are not those of the last step: something else than the physics moved the car or camera. */
    bool blend(std::span<std::uint8_t> live, double fraction) const;

    /* Writes back the values of the last step. Only after blend() returned true. */
    void restore(std::span<std::uint8_t> live) const;

private:
    /* The last two different values of a matrix, and the steps they appeared in. */
    struct Turn
    {
        FixedMatrix from{};
        FixedMatrix to{};
        std::int32_t fromStep = 0;
        std::int32_t toStep = 0;
    };

    const BlendLayout* m_layout = nullptr;
    std::int32_t m_step = 0;
    std::array<std::uint8_t, CAMERA_SUBJECT_SIZE> m_subject{};
    FixedVector m_previous{};
    FixedVector m_current{};
    std::array<Turn, 2> m_turns{};
};

using FrameClock = std::chrono::steady_clock;

/* How far the time is between two steps, given the time since the last one was due. */
double stepFraction(FrameClock::duration sinceStep);

/* Whether to draw again although no step was made. mode: 0 single player, 1 split screen, others network play, which
 * draws once per step. Without vsync there is no limit. */
bool extraDrawDue(bool enabled, bool vsync, std::int32_t mode, FrameClock::duration sinceDraw, float refreshRate);

}

extern "C" {

/* The clock of the physics advanced by one step. Runs on the timer thread. */
std::int32_t frame_tick_wrap();
/* A physics step is done. cars: list of guest pointers; lastCamera: 1 in split screen, else 0. */
std::int32_t frame_step_wrap(void* cars, std::int32_t carCount, void* cameras, std::int32_t lastCamera, std::int32_t step, std::int32_t mode);
/* No step is due: returns 1 to draw another frame. */
std::int32_t frame_extra_draw_wrap(std::int32_t mode);
/* Around the drawing of a frame. step: the step counter now. */
std::int32_t frame_blend_begin_wrap(std::int32_t step);
std::int32_t frame_blend_end_wrap();

}
