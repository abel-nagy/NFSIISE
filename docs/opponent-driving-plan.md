# Plan: opponents that drive more naturally

Status: **all steps done**, see [Result](#result). What still looks wrong is in the TODO list of the [README](../README.md#todo). Names are routines of `src/asm/NFS2SE.asm`; the fields of a car are in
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
  except for beginners. It adds to the sliding, but is not its main cause, see below.

Measured in three races of 35 s (menu slots 0, 1 and 4), with all opponents kept in the near model:

| | Result |
|---|---|
| Nose against the way of travel in bends | 4 to 5 degrees towards the inside on average, up to 19 |
| The same on straights | about 1 degree |
| Changes of sideways direction by 0.5 m or more | 0 to 12 per car in 33 s |
| Skid marks | 6 pieces from one car, none from the other 20 |

The scripted car fell behind the field in these races, and the skill level was beginner, so blocking was not measured.

Measured again behind the field, skill level advanced, 80 s each, opponents within 150 m of the player. The player's car was steered by
the test build, from side to side behind the next opponent. It aimed at 25 m, but fell back to 90 m in bends and at times to 230 m. One race each:

| | Slot 4, many bends | Slot 0, long bends |
|---|---|---|
| Time with more than 0.5 m/s sideways | 58 % | 32 % |
| Changes of sideways direction by 0.5 m or more, per car and minute | 38 | 15 |
| New wanted places more than 1 m away | 73 | 36 |
| of these taken back within 1.5 s | 25 | 11 |
| Choices of a lane with a player to block | 1 of 1481 | 169 of 1207 |
| Nose towards the inside in bends | 8 degrees, 18 in the worst 5 % | 4 degrees, 6 |

- The sliding is real, and blocking is **not** its main cause: it only starts about 2 km after the start (`isInStartPhase`), and
  `scoreBlockingPlayer` does nothing in bends to one side. On slot 0 it was the strongest reason for 6 of 58 new places.
- The main cause is indecision. `chooseComputerCarLane` scores the lanes anew about eight times a second and has no reward for staying, so a
  small difference (a slower car ahead, a lane that is free for a moment) sends the car over and back again.
- About a third of the changes of direction on slot 4 (40 of 117) come without a new wanted place.
- `changeLaneOffsetAtRandom` hardly matters: 2 new places in each race.

## Result

The same races before and after, 80 s each, opponents within 150 m. One race each, so small differences mean nothing:

| | Slot 4 | Slot 1 | Slot 5 |
|---|---|---|---|
| Time with more than 0.5 m/s sideways | 58 % to 54 % | 39 % to 37 % | 54 % to 56 % |
| Changes of sideways direction, per car and minute | 38 to 32 | 16 to 11 | 25 to 32 |
| New wanted places more than 1 m away | 73 to 47 | 38 to 23 | 64 to 60 |
| of these taken back within 1.5 s | 25 to 3 | 13 to 3 | 12 to 4 |
| Nose towards the inside in bends, degrees | 8.3 to 1.7 | 7.7 to 1.8 | 6.8 to 1.8 |
| Mean distance after 84 s, track points | 1133 to 1138 | 1304 to 1299 | 1081 to 1061 |
| Time with tyre slip | now 3 % | now 5 % | now 3 % |

- Going back and forth at once is almost gone. The time spent moving sideways fell little: in bends the cars drift, and on slot 5 the
  road changes its width and its lanes all the time.
- A race without opponents, with traffic, is identical after every physics step, in split screen too.
- Not tested: network play between two computers.

## Steps

1. **Measure behind the field.** Done, see above. `NFS_FOLLOW=25 NFS_WEAVE=192 race.sh` and `aidrive.py` repeat it.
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
