# Plan: opponents that drive more naturally

Status: **decided, not started.** Names are routines of `src/asm/NFS2SE.asm`; the fields of a car are in
[records.md](records.md#computer-driving).

## What is wrong

Seen while playing: the opponents slide left and right almost without a pause, and in bends they stand at an odd angle, as
if they did not steer at all. They also leave practically no skid marks.

## Why

An opponent has no steering and no grip. `driveNearbyComputerCar` moves it along the road and turns it separately:

- **Place:** `setAccelerationInControl` pushes the car sideways along the axes of the road towards the place +548h, whatever
  way its nose points. `moveSteerTarget` moves that place towards the wanted one (+394h, `setSteerTarget`) by up to 0.2 m
  per call.
- **Nose:** it is turned towards a point of the road ahead (`findSteerPoint`, angle +510h), not along the way the car moves.
- **Front wheels:** `animateFrontWheels` turns them by +2E4h, which only `applyCarControls` works out, for cars of players. Those
  of opponents always point straight ahead.
- **Skid marks:** the slip (+324h, +328h) is the sideways speed above `skidSidewaysSpeed`, 11 m/s in the game data. Opponents
  hardly ever reach it. `updateTyreEffects` also makes marks and smoke only for cars within 60 m.
- **Blocking:** `scoreBlockingPlayer` lets opponents move in front of a player who comes from behind at more than 20 m/s,
  except for beginners. Together with `changeLaneOffsetAtRandom` this is the likely cause of the sliding. Not proven yet.

Measured in three races of 35 s (menu slots 0, 1 and 4), with all opponents kept in the near model:

| | Result |
|---|---|
| Nose against the way of travel in bends | 4 to 5 degrees towards the inside on average, up to 19 |
| The same on straights | about 1 degree |
| Changes of sideways direction by 0.5 m or more | 0 to 12 per car in 33 s |
| Skid marks | 6 pieces from one car, none from the other 20 |

The scripted car fell behind the field in these races, so blocking was not measured.

## Steps

1. **Measure behind the field.** Log place, wanted place, lane and angles of the opponents while a player's car follows them
   closely, with the skill level above beginner. The constant sliding must show in the numbers before anything is changed.
   If it does not, ask the player for the track and the situation.
2. **Calmer changes of place.** Smooth start and end of a sideways move, and no new move right after the last one. Opponents may still
   block, but not twitch.
3. **Nose along the way of travel**, with only a small angle in fast bends.
4. **Front wheels that turn**, from the bend and the change of direction. Only for drawing.
5. **Skid marks and tyre smoke** from a slip that makes sense: hard braking and fast bends only, or the whole field draws lines
   all the time. Raise the 60 m, so that the marks of cars ahead are seen. Traffic stays without marks.

## Mind

- **Difficulty:** compare lap times of the opponents and how often they hold up a player, before and after.
- Traffic is driven by the same routines. Change it only on purpose.
- Beyond 244 m a car follows the track points only (`driveDistantComputerCar`). The change between the two must not show.
- Whole numbers only: in network play every computer works out the opponents for itself.
- `physcheck.sh` will differ for the opponents. A race without opponents and traffic must stay identical.
- Left out on purpose: the physics of a player's car for opponents. It needs a new driver that steers, and all skill levels would
  have to be tuned again.
