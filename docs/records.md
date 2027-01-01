# Layout of the data records

This page lists the data records of the game whose layout has been worked out: where they are, how large they are and what
their fields mean. It states only what the code proves, so gaps are normal: a missing offset is a field whose meaning is
not known, not one that is unused. Names are those of `src/asm/NFS2SE.asm`.

- Offsets and sizes are hexadecimal, written as in the assembly (`1F4h`). Sizes in the tables are in bytes.
- "16.16" is a 32-bit fixed point number: 10000h is 1.0, or one metre for places and distances.
- A "step" is a physics step, counted by `stepCounter`.
- A place or vector is three 16.16 numbers: x, y (up) and z.

## Car

One record per car. `allCars` lists all of them, `playerCars` the cars of people, `opponentCars` the opponents driven by the
computer and `rankedCars` both kinds together. `raceResults` holds copies, and `prepareRaceResults` copies those once more for the result screens. The size is 684h.
Some fields have another meaning in the copies, which is said in their rows.

| Offset | Size | Meaning |
|---|---|---|
| +4 | 2 | Track point at which `updateLapCount` last looked for a crossing of the start line |
| +6 | 2 | Track points driven since the start, 0 while the car is behind the start line |
| +8 | 80h | [Place on the ground](#place-on-the-ground) of the car, so +14h is its track point and +18h its ground polygon |
| +88h | 4 | Distance measure to the car of the local player, in split screen to the nearer one; 0 with more than two player cars |
| +8Ch | 1 | 1 when +88h is above 0F40000h, 0 otherwise |
| +94h | 4 | Factor on the pull of a slope, 16.16. For opponents their speed factor +558h, but at least 1.0 |
| +9Ch | 0Ch | Place on the track |
| +0A8h | 0Ch | Velocity in metres per second, 16.16 |
| +0C0h | 4 | Distance sideways from the line of the track points, 16.16, looked ahead by 1/32 of the velocity |
| +0C4h | 24h | Matrix of the car: sideways, up (+0D0h) and forward (+0DCh) axis |
| +0E8h | 0Ch | Spin as a vector in the axes of the track |
| +108h | 4 | Half width of the collision box, 16.16 |
| +10Ch | 4 | Half height of it |
| +110h | 4 | Half length of it |
| +118h | 24h | Axes of the track at the track point, when the car is placed on it: sideways, up (+124h) and forward (+130h) |
| +148h | 4 | Direction of the track at the track point, 400h is a full turn |
| +160h | 4 | Strength of the last hit, 0 none. On the side of the track 6 times the speed into it |
| +164h | 4 | The other car of that hit, 0 when it was no car |
| +168h | 4 | What was hit: 50001h another car, 40000h with the kind of the limit (`trackSideKind`) in the low bits for the side of the track. Other values stand for other hits |
| +17Ch | 4 | 0, or the track point at which the car hit a wall with more than 0A0000h (10 m/s) |
| +180h | 4 | Second byte of the surface record of the ground polygon, 1 when there is none |
| +184h | 4 | Kind of surface: the low 6 bits of +180h |
| +188h | 24h | Axes along which the speeds +2B0h, +2B4h and +2B8h are measured: sideways, up (+194h) and forward (+1A0h) |
| +1ACh | 30h | Four corners of the shadow on the ground, 0Ch each |
| +1DCh | | Name of the car model, "MCF1" and so on, ending with 0; used for the names of its files |
| +1E8h | 4 | Number of the car: its index in `allCars` |
| +1ECh | 4 | Number of the player: index in `playerCars`, -1 for other cars |
| +1F4h | 1 | Flags: 1 ranked (in `rankedCars`), 4 player, 8 opponent. 10h, 20h and 40h: set by the bits 4, 8 and 10h of the setup (+21Ch), 10h is a traffic car. 2 is set together with 8, 10h and 20h |
| +1F8h | 4 | Crossings of the start line: laps driven |
| +1FCh | 4 | Crossings to make up for before +1F8h counts again. 1 at the start, grows when the line is crossed the wrong way |
| +218h | 4 | Speed factor of the catch-up option, 16.16 |
| +21Ch | 4 | Address of the [car setup](#car-setup) |
| +220h | 4 | Progress in the race, in track points. Higher is ahead |
| +224h | 4 | Step at which +220h last changed |
| +228h | 4 | Track point for which +220h was worked out |
| +230h | 4 | Number of finished laps. `prepareRaceResults` limits it to `lapCount` - 1 in its copies when `raceKind` is 0 |
| +234h | 4 | Step at which the current lap started. After the finish 200h less; `closeRaceResults` puts an estimated race time here for cars that did not finish. In the copies the time of the whole race in steps |
| +238h | 20h | Time of each of up to 8 laps, in steps |
| +258h | 20h | Top speed in each of up to 8 laps, 16.16 |
| +278h | 4 | Position in the race from 1, 0 when the car is not in the standings. In `raceResults`, `setResultPositions` stores it from 0. In its own copies `prepareRaceResults` sorts it again by time, from 1, in the knockout of a network game |
| +27Ch | 4 | Number of fatal crashes: hits with a strength (+160h) above `crashImpactLimit` |
| +280h | 4 | 2 when the car has finished, 1 when the race was left. 3 only in the copies of `prepareRaceResults`: a car of model 24h in a network knockout that did not leave, shown as "eliminated" |
| +288h | 4 | Counts up while the car of a player faces the wrong way, once per update of its sounds. 0 when it faces the right way or has finished |
| +28Ch | 0Ch | Acceleration in the axes of the track |
| +298h | 0Ch | Turning acceleration: first in the axes of the car, then turned into those of the track |
| +2A4h | 0Ch | Acceleration in the axes of the car: sideways, up and forward |
| +2B0h | 4 | Speed sideways, m/s in 16.16 |
| +2B4h | 4 | Speed along the up axis |
| +2B8h | 4 | Speed forward, negative backwards |
| +2BCh | 0Ch | Spin (+0E8h) around the sideways, up and forward axis of the car |
| +2C8h | 0Ch | Acceleration in the axes of the road (+118h) |
| +2D4h | 1 | Accelerator as the controls ask for it, 0-255 |
| +2D5h | 1 | Brake as the controls ask for it |
| +2D6h | 1 | Gear as the controls ask for it |
| +2D7h | 1 | Accelerator in effect: follows +2D4h gradually, 0 after the finish |
| +2D8h | 1 | Brake in effect: follows +2D5h, 0FFh before the start and after the finish |
| +2D9h | 1 | Gear before the last change |
| +2DAh | 1 | Gear: 1 neutral, 0 the one below it, 2 and up the ones that the automatic gearbox changes between. 2 when the car is put back on the road |
| +2DBh | 1 | Counts down after a change of gear |
| +2DCh | 1 | 1 while bit 8 of the input buttons is set |
| +2DDh | 1 | 1 while the horn (bit 4 of the input buttons) is used |
| +2E0h | 4 | Steering as the controls ask for it |
| +2E4h | 4 | Steering in effect: follows +2E0h, 0 after the finish |
| +2E8h | 4 | Set to 30h when the car is put back on the road, goes down by 1 per step |
| +2ECh | 4 | Address of the [car specs](#car-specs) |
| +2F0h | 4 | Engine speed in revolutions per minute |
| +324h | 8 | Two numbers, the slip of a nearby computer car: in control the sideways speed above `skidSidewaysSpeed`, out of control the whole speed from 15 m/s on, otherwise 0 |
| +568h | 4 each | Trees of [transform nodes](#transform-node) for three levels of detail |
| +590h | 4 | Number of contact sounds that follow |
| +594h | 18h each | Contact sounds of this step, six numbers as given to `addContactSound`. The second (+4) is the sound channel, the fifth (+10h) the strength |
| +60Ch | 4 | Colour, index in `mapCarColors` and in the table of the [car colours](#car-colour) |
| +614h | 4 | Number of the palette, low 8 bits |
| +660h | 4 | Angle of the moving part of the body, 10000h is a full turn |
| +664h | 4 | Pitch of the body, added to +0C4h for drawing |
| +668h | 4 | Roll of the body, the same |

Proof: `addCarToLists`, `updateCarProgress`, `updatePositionsAndCatchUp`, `closeRaceResults`, `updateHudValues`,
`updateLapCount`, `updateCarDistanceToPlayers`, `placeCarOnTrack`, `updateCarGround`, `collideCarWithTrackSide`,
`updateArcadeCarPhysics`, `updatePlayerControls`, `applyCarControls`, `recomputeSpeedAndClearSlide`,
`getCarInstrumentValues`, `getMaxRpmAndTopSpeed`, `resetCarByButton`, `updateHitsAndBodySway`, `addContactSound`,
`playPlayerCarSounds`, `buildMapCars`, `tiltCameraInCar`, `animateCarBody`, `tiltCarPartAtSpeed`, `drawCar`,
`updateTrackPointsDriven`, `getOpponentTargetSpeed`, `applySlopeGravity`, `hitCarOnTrackSide`, `turnCarAlongWall`,
`applyCarImpulse`, `findBoxContact`, `findCarContact`, `initCarBody`, `updateCarGroundAxes`, `measureComputerCarState`,
`applyDrivingAcceleration`, `setAccelerationInControl`, `setAccelerationOutOfControl`, `createCarShadowEntry`,
`projectRaisedPoints`, `createPaletteEntry`, `freeCarNodes`, `setResultPositions`, `prepareRaceResults`,
`saveBestLapRecord`, `runKnockoutStandings`, `getCarShineAlpha`, `shakeCarPartByEngine`, `handleHitsAndCrash`,
`addPersonalHistoryEntry`, `rankNetworkKnockoutResults`.

## Computer driving

Fields of the [car](#car) that belong to the computer drivers. Angles have 400h for a full turn. Speeds are in m/s, 16.16.
"Along the track" is signed: above 0 towards higher track points.

| Offset | Size | Meaning |
|---|---|---|
| +394h | 4 | Sideways place to steer to |
| +398h | 4 | Target speed along the track |
| +39Ch | 4 | Speed along the track |
| +3A0h | 4 | Estimated speed without direction |
| +3A4h | 4 | Sideways offset in the lane, 16.16 |
| +3A9h | 1 | Bit 10h: the car drives against the direction of the race |
| +3C8h | 4 | Speed factor, chosen at random when a traffic car is put on the track |
| +4F0h | 4 | Highest angle of a bend that counts for the speed |
| +4F4h | 4 | Lowest angle of it |
| +4F8h | 4 | Loss of speed for each unit of that angle, 16.16 |
| +4FCh | 4 | Set to 49h when the lanes change ahead, goes down by `laneUpdateInterval`. At 0 the lanes ahead are tested in coarser steps |
| +500h | 4 | Lane, 0 to 13. Those on the road go from 7 minus the lanes against the side direction up to 6 plus the lanes along it |
| +504h | 0Ch | Vector from the car to the place it steers to |
| +510h | 4 | +52Ch minus +530h, -200h to 200h |
| +520h | 4 | Length of the time in reverse, in steps |
| +524h | 4 | 1 drives forwards, -1 backwards |
| +528h | 4 | Step at which +524h last changed |
| +52Ch | 4 | Direction of the nose, of the tail when the car reverses |
| +530h | 4 | Direction of the vector +504h |
| +538h | 4 | Sideways speed, along the side direction of a track point ahead |
| +53Ch | 4 | Above 0: the opponent goes for the player +544h. `setTargetSpeed` counts it down |
| +540h | 4 | Hits by the player +544h so far |
| +544h | 4 | Address of the car of that player |
| +548h | 4 | Sideways place it steers to now |
| +54Ch | 4 | Time outside the lanes, in 1/32 s |
| +550h | 4 | Highest sideways acceleration of a nearby computer car |
| +554h | 4 | Highest turning acceleration of it |
| +558h | 4 | Speed factor of an opponent, 16.16 |
| +55Ch | 4 | Factor on the velocity for each 1/32 s, 0 none |
| +560h | 4 | Factor on the target speed of traffic |
| +564h | 4 | Cars other than opponents: the chance of a new offset in the lane is one in this number |

Proof: `setSteerTarget`, `setTargetSpeed`, `approachTargetSpeed`, `updateCarTrackPositions`, `getSpeedAlongTrack`, `driveComputerCar`,
`chooseLaneOffset`, `changeLaneOffsetAtRandom`, `setChaseSpeed`, `chooseSpeedFactor`, `applySpeedFactor`, `getBendSpeedFactor`,
`penalizeClosedLanes`, `penalizeEndingLanes`, `findSteerPoint`, `measureComputerCarState`, `getSidewaysSpeedAhead`, `updateReversing`,
`switchReversing`, `canKeepChasing`, `reactToCarCollision`, `moveSteerTarget`, `isOnSteepGroundOffRoad`, `setAccelerationInControl`,
`setAccelerationOutOfControl`, `getOpponentTargetSpeed`, `applyDrivingAcceleration`.

## Car specs

Engine and gears of a car, found through +2ECh of the car. Tables "for each gear" have 4 bytes for each gear, in the order of +2DAh.

| Offset | Size | Meaning |
|---|---|---|
| +4 | 4 | Number of gears, reverse and neutral included |
| +0Ch | 4 each | For each gear the engine speed for each m/s, 16.16 |
| +4Ch | 4 each | Torque by engine speed / 256, 41 entries |
| +0F0h | 4 | Highest engine speed of the dial |
| +0F4h | 4 | Top speed, m/s in 16.16 |
| +100h | 4 | Share of the brake force, 16.16. +28h of the [car setup](#car-setup) is added to it |
| +12Ch | 4 | Factor for the steering. `deriveCarSpecs` multiplies it by +24h of the car setup, only in simulation driving |
| +168h | 4 each | For each gear +0Ch divided by +0F0h, 16.16 |
| +188h | 4 each | For each gear 1 / +0Ch, 16.16 |
| +1A8h | 4 each | For each gear the factor from the torque to the drive of the car |
| +1C8h | 4 | Drag: times the cube of the speed in m/s it is taken off the drive |
| +1D8h | 4 | Highest number of the table +4Ch |

Proof: `deriveCarSpecs`, `getMaxRpmAndTopSpeed`, `updateSimulationEngine`, `updateSimulationCarPhysics`.

## Car setup

What the menus chose for a car, found through +21Ch of the car. The first `drivenCarCount` cars have records of 40h bytes from
`carSetups`, the others records of 54h bytes from `looseObjectSetups`. Only the first two fields are proven for both.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Model of the car. 24h: the car does not take part in the standings |
| +4 | 4 | Kind of car: 1 player, 2 opponent, 4 traffic. 4, 8 and 10h set the flags 10h, 20h and 40h of the car |
| +8 | 4 | 1: the gears are changed automatically |
| +0Ch | 4 | Colour, copied to +60Ch of the car |
| +10h | 4 | 0: the steering takes effect at once, otherwise gradually |
| +14h | 4 | 0: the accelerator moves by up to 18h per step, otherwise by up to 10h |
| +18h | 4 | 0: the brake takes effect at once, otherwise gradually |
| +1Ch | 4 | `carSetupFrontDownforce`: factor for the downforce at the front, 16.16: 1.0, 1.5 or 2.0 |
| +20h | 4 | `carSetupRearDownforce`: the same at the rear |
| +24h | 4 | `carSetupSteeringFactor`: factor for the steering, 16.16: 0.8, 1.0 or 1.2. Used only in simulation driving |
| +28h | 4 | `carSetupBrakeBias`: added to the share of the brake force (+100h of the car specs), 16.16: 0.2 front, 0 or -0.2 rear |
| +2Ch | 4 | `carSetupGearRatio`: factor of the gears, 16.16: 0.85, 1.0 or 1.15. The table +0Ch of the car specs is divided by it. Used only in simulation driving and when it is not 0 |
| +30h | 4 | Number of the driver of a computer car, 0 to 0Ah, index in `opponentNames`. With other numbers the result screens show "AI" |
| +34h | 0Ch | Name: of the player, of the driver or of the model of the car |

Proof: `createCars`, `addCarToLists`, `updateCarProgress`, `checkRaceFinished`, `updateSimulationEngine`, `buildCarModel`,
`applyCarControls`, `applyRaceSettings`, `getOpponentName`, `writePlayerOneSetup`, `updateAxleGripFactors`, `deriveCarSpecs`,
`updateSimulationCarPhysics`.

## List of race settings

What the menus hand over to the race, made by `buildRaceSettingsList`: numbers of 4 bytes each, one entry behind the other. An entry
starts with the number of the setting, 0 ends the list.

| Number | Rest of the entry |
|---|---|
| 1 to 21h | Value. `raceSettings` has the address of the variable for each number |
| 22h | How many places follow, then the places on the start grid |
| 23h to 7Ah | Binding for `controlBindings`, whose index is the number minus 23h (see [control binding](#control-binding)) |
| 7Bh to 87h | Number of the car, then the value: a field of the [car setup](#car-setup), from +0 for 7Bh to +30h for 87h in steps of 4 |

Proof: `buildRaceSettingsList`, `applyRaceSettings`, `writePlayerOneSetup`, `writeKnockoutGrid`.

## Settings

The settings as they stand in `config.dat`, 2ACh bytes from `settingsBlock` + 2 on. Most fields have a variable of their own. Proven by
their offset are those that `copyTournamentSettings` copies, 1 byte each:

| Offset | Size | Meaning |
|---|---|---|
| +9 | 1 | `gameType`: 0 one player, 1 split screen, 2 network |
| +0Ah | 1 | `raceType`: 0 single race, 1 tournament, 2 knockout |
| +0Bh | 1 | `drivingStyle`: 0 simulation, 1 wild, 2 arcade |
| +10h | 1 | `selectedTrack`: index of the track in the menus |
| +1Fh | 1 | `selectedCarOne`: car of player one |
| +20h | 1 | `transmissionOne`: 0 manual, 1 automatic |
| +21h | 1 each | `carColorsOne`: colour of each car of player one |
| +5Ah | 1 | `speedUnit` |

Proof: `copyTournamentSettings`.

## Standings

`standingsCar`, 10h bytes per place, the leader first.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Number of the car (+1E8h), -1 when the place is empty |
| +4 | 4 | Progress (+220h) |
| +8 | 4 | Step of that progress (+224h). With equal progress the earlier one is ahead |
| +0Ch | 4 | 4 for the car of a player, 0 otherwise |

Proof: `updateCarProgress`, `getCarPosition`, `countCarsInStandings`, `updatePositionsAndCatchUp`.

## Driver record

The character of an opponent, 0E4h bytes. `opponentPersonalities` has the address for each car number, `personalities` the address
of the list. The file `prsonal.dat` starts with 4 rows of 12 letters, which are copied to `personalityLetters`: the driver for each
place on the start grid in a knockout, in a tournament, in a single race with one opponent and in one with more. 13 records follow.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 1 | Letter of the driver, "a" for the first |
| +4 | 54h | 21 speed factors, 16.16, by the distance to the leading player in steps of 15 track points. Entry 10 is for the same place |
| +58h | 54h | 21 factors on the acceleration, chosen the same way |
| +0B0h | 4 | Factor on the loss of speed in bends |
| +0B4h | 4 | Longest distance for blocking a player, in track points, taken as 4 m each |
| +0B8h | 4 | Shortest distance for blocking, in metres, 16.16 |
| +0BCh | 4 | Highest sideways speed of a change of lane, 16.16 |
| +0C0h | 4 | That speed for each m/s along the road, 16.16 |
| +0C4h | 4 | Track points ahead at which the driver looks for cars that drive against the race |
| +0C8h | 10h | Four sideways offsets in the lane, one is taken at random |
| +0D8h | 4 | The chance of a new offset is one in this number, 0 and 1 never |
| +0DCh | 4 | Hits by a player that the driver takes before he goes for him |
| +0E0h | 4 | First value of +53Ch of the car then |

Proof: `readPersonalities`, `getPersonality`, `getPersonalityNumber`, `getGridAssignmentNumber`, `getSpeedGlue`, `getAccelerationGlue`,
`getBendSpeedFactor`, `scoreBlockingPlayer`, `getLaneChangeSpeed`, `findCarsAheadInLanes`, `chooseLaneOffset`, `changeLaneOffsetAtRandom`,
`reactToCarCollision`.

## Lane scores

`laneScores`, 18 rows of three 16.16 numbers: the lane one lower, the own lane and the lane one higher. A computer car takes the lane
with the highest sum.

| Row | Reason |
|---|---|
| 1-4 | Slow cars ahead |
| 5 | The lane ends ahead |
| 6 | The car has finished and leaves the road |
| 7 | The lane is closed at a track point ahead |
| 8 | Loose objects ahead |
| 9 | The lane is closed at the track point of the car |
| 10, 11 | The lanes 0 to 6 (10) or 7 to 13 (11) are for the other direction |
| 12 | The lane is beside the road |
| 13 | Cars beside the opponent |
| 14 | The lane is free near the opponent |
| 15 | The advised lane |
| 16 | A player to block |
| 17 | The side to drive on |
| 18 | A car that comes the other way |

Proof: `sumScoresAndPickLane`, `penalizeSlowLanes`, `penalizeEndingLanes`, `scoreShoulderAfterFinish`, `penalizeClosedLanes`,
`penalizeLanesWithLooseObjects`, `penalizeOncomingSide`, `penalizeLanesBesideRoad`, `penalizeLanesWithCarsBeside`, `rewardFreeLanes`,
`scoreAdvisedLane`, `scoreBlockingPlayer`, `resetLaneScoresAndPreferSide`, `chooseComputerCarLane`.

## Traffic settings

`trackTrafficLimit` is the first field, 1Ch bytes for each `trackFileNumber` from 0 to 8. The record of number 1 stays 0.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | `trackTrafficLimit`: highest number of traffic cars at the same time, 0Fh with the cheat for more traffic |
| +4 | 4 | `trackTrafficLongestWait`: longest wait before a car comes back, in 1/32 s, 0 with that cheat |
| +8 | 4 | `trackTrafficOneWay`: not 0 when no traffic drives against the race |
| +0Ch | 4 | `trackTrafficSide`: side to drive on. 1 along the side direction of the track points, -1 the other one, turned round for cars that drive towards lower track points |
| +10h | 4 | `trackSimulationSpeedFactor`: speed factor of the opponents in simulation driving, 16.16 |
| +14h | 4 | `trackArcadeSpeedFactor`: the same in arcade driving |
| +18h | 4 | `trackSpeedFactorStart`: track points a car has to drive before the factor counts |

Proof: `setUpTrafficSettings`, `setTrafficSettings`, `getTrackSpeedFactor`, `getTrackSpeedFactorStart`, `getTrafficCarLimit`,
`getRoadSideMiddle`, `placeTrafficCar`.

## Tournament

2C8h bytes at `tournamentData`. `tournamentRecord` is its address while a tournament runs, 0 otherwise.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 2 | 2C8h in a saved file |
| +4 | 2ACh | Copy of the [settings](#settings) |
| +2B0h | 2 each | Points of the eight racers, by car number |
| +2C0h | 2 | Number of different tracks driven. Above 6 the tournament ends |
| +2C4h | 1 | One bit for each track driven. By track index from 0 to 7: 1, 2, 10h, 4, 8, 20h, 40h, 80h |

Proof: `startTournament`, `addTournamentPoints`, `isTrackDrivenInTournament`, `runTournamentStandings`, `runTournamentSummary`,
`saveTournament`, `loadTournament`, `runResultMenus`.

## Knockout

`knockoutData`, nine 16-bit numbers: 1 for a racer who is still in, 0 for one who is out. `knockoutRecord` is the address while a
knockout runs, 0 otherwise. The first numbers belong to the players by car number. The others stand for the computer cars, but not for
certain ones: only how many of them are 1 counts.

Proof: `startKnockout`, `eliminateInKnockout`, `getKnockedOutCar`, `endKnockout`.

## Track records

A `.stf` file, 26Ch bytes: 31 entries of 14h bytes. Entry 0 is the best lap. The best ten race times follow from entry 1 for 2 laps,
from 0Bh for 4 laps and from 15h for 8 laps.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 0Ah | Name |
| +0Ah | 2 | Model of the car |
| +0Ch | 4 | Time in steps, 0 when the entry is empty |
| +10h | 2 | Driving style: 0 simulation, 1 wild, 2 arcade |

Proof: `loadTrackRecords`, `saveBestLapRecord`, `checkBestLapRecord`, `saveTotalTimeRecords`, `formatRaceRecord`, `getLapRecord`,
`formatLapRecord`.

## Personal history

The races of the player on a track, a `.stf` file with 451 records of 14h bytes, of which the last is never filled. There are ten records
for each car and number of laps, the newest first: the number of a record is 30 * model of the car + 10 * index of the number of laps +
age. When the file is missing it is made from a text file `.ssf` with the same six numbers for each record, or empty.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 2 | Model of the car |
| +2 | 2 | Number of laps |
| +4 | 2 | Fatal crashes (+27Ch of the car) |
| +8 | 4 | Best lap time in steps, 0 when the record is empty |
| +0Ch | 4 | Time of the whole race in steps |
| +10h | 4 | Top speed, 16.16 |

Proof: `createPersonalHistoryFile`, `loadPersonalHistory`, `addPersonalHistoryEntry`, `drawPersonalHistoryGraph`.

## View

The view being drawn is at `currentView`.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Kind: 0 world, 1 mirror, 2 HUD, 3 map |
| +4 | 4 | Player, which is also the number of the camera |
| +8 | 0Ch | Place of the camera |
| +14h | 24h | Axes of the camera |
| +38h | 0Ch | Translation for places on the track: the negative of +8, turned by +44h |
| +44h | 24h | Transposed matrix: turns a vector of the track into one seen from the camera |
| +68h | 4 | Shift of the view to the right on the screen |
| +6Ch | 4 | Shift of the view down |

The rectangles of the views on the screen start at `viewRectangleX`, 8 bytes each: x, y, width and height as 16-bit numbers.
Four of them, in the order of the kinds, belong to player 1, the next four to player 2.

Proof: `drawView`, `setUpView`, `placeViewCamera`, `transformModel`, `drawParticles`, `setViewClipWindow`,
`setViewProjection`,
`setViewRectangle`, `getViewRectangle`.

## Camera

`cameraCar` is the first field of the camera of player 1, the record of player 2 follows 110h bytes later. Most fields have a
name of their own, which is given here.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | `cameraCar`: the car the camera belongs to |
| +4 | 4 | `cameraTargetCar`: the car it looks at |
| +8 | 1 | `cameraMode`: 0 and 1 in the car, 2 chase, 3 near chase, 4 orbit, 5 trackside, 6 along the track, 7 beside the car, 8 above, 0Bh before the start, 0Ch after the finish |
| +0Ch | 4 | `lastCamera`: number of the last camera, 1 in split screen and 0 otherwise |
| +10h | 0Ch | `cameraPosition`: place of the camera |
| +1Ch | 0Ch | `cameraOffset`: distance from the car |
| +28h | 24h | `cameraMatrix`: axes of the camera |
| +4Ch | 4 | `cameraPitch`: extra angle up or down |
| +50h | 4 | `cameraTilt`: sideways part of the up direction, used only while a replay runs |
| +54h | 80h | [Place on the ground](#place-on-the-ground) of the camera |
| +0D4h | 4 | `cameraTracksidePlace`: last trackside place used, -1 none |
| +0D8h | 4 | `cameraFlybyStarted`: 1 once the camera before the start has begun |
| +0DCh | 4 | `cameraAnimationNumber`: animation that moves the camera before the start or after the finish |
| +0E0h | 4 | `cameraAnimationSlot`: [animation slot](#animation-slot) of it, -1 none |
| +0E4h | 4 | `cameraFinishSeen`: 1 once the camera has changed to mode 0Ch |
| +0ECh | 4 | `cameraOrbitAngle`: angle of the cameras that circle around the car |
| +0F4h | 4 | `cameraKeptInBounds`: not 0 when the camera is kept inside the walls and, except in modes 0 and 1, above the ground |
| +100h | 4 | `cameraTiltsWithCar`: 0 no, 1 the camera follows the tilt of the car more, 2 less |
| +104h | 4 | `cameraAimsAtTarget`: not 0 when the camera is turned to the target car |
| +108h | 4 | `cameraRecoverySteps`: set to 64h when the car stands at a steep angle, for `updateCameraCrashRecovery` |

Proof: `initCameras`, `updateCameras`, `setCameraMode`, `placeViewCamera`, `keepCameraInsideWalls`, `keepCameraAboveGround`,
`aimCameraAtTargetCar`, `tiltCameraInCar`, `updateCameraOrbit`, `updateCameraChase`, `updateCameraTrackside`,
`updateCameraFlyby`.

## Automatic replay camera

`replayAutoCamera`, 14h bytes per player.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | `replayAutoCamera`: not 0 when the cameras change by themselves |
| +4 | 4 | `replayCutStep`: `stepCounter` at the last cut, minus 200h |
| +0Ch | 4 | `replayAutoCameraIndex`: index in `replayAutoCameraModes`, 0 to 5 |
| +10h | 4 | `replayCutWaiting`: 1 when the time of a camera of mode 5 or 6 is over and the cut waits |

Proof: `updateReplayAutoCamera`, `cutToReplayCamera`, `replayInput`, `handleReplayControls`.

## Place on the ground

Remembers where something is on the track, so that the next search starts there. Every car has one at +8, every camera at
+54h
and every [track view](#track-view) at +4. The size is 80h.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 0Ch | Place for which the ground polygon was last searched |
| +0Ch | 4 | Track point, -1 unknown |
| +10h | 4 | Address of the polygon underneath, 0 when none was found |
| +14h | 4 | Address of the surface record of that polygon (see [track chunk](#track-chunk)) |
| +18h | 4 | Address of the normal of that polygon |
| +1Ch | 4 | Address of the polygon row of the track point |
| +20h | 30h | Places of the four corners of the ground polygon, 0Ch each |
| +50h | 18h | Corners of the polygon tested last, 6 bytes each, in 1/256 m from the origin of the chunk |
| +68h | 4 | 1 no ground polygon, 2 found |
| +6Ch | 2 | 1 when the last search changed the track point, 0 otherwise |
| +6Eh | 2 | 1 after a search for the polygon or a change of the track point, 0 when the track point stayed the same |
| +70h | 4 | Number of the polygon in the row, -1 not found |
| +74h | 4 | Chunk of the track |
| +78h | 4 | Number of the record of that chunk |
| +7Ch | 4 | What the last call of `locateOnTrack` asked for: 0 only the track point, otherwise the ground as well. `getGroundSurface` sets it to -1 |

Proof: `resetGroundPlace`, `walkToNearestTrackPoint`, `findNearestTrackPoint`, `loadPlaceChunk`, `updatePlacePolygonRow`,
`findGroundPolygon`, `locateTrackPointAndGround`, `getGroundSurface`, `storeGroundCorners`, `loadPolygonCorners`,
`stepCornersToPreviousPolygon`, `stepCornersToNextPolygon`, `locateOnTrack`.

## Track point

`trackPoints` is the address of the list, `trackPointCount` the number of points in a lap. A record has 24h bytes. The
vectors of
three bytes are signed, 128 stands for 1.0.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 0Ch | Place |
| +0Ch | 3 | Direction up from the road (normal) |
| +0Fh | 3 | Direction of the track |
| +12h | 3 | Direction to the side |
| +16h | 2 | Chunk of the track |
| +18h | 2 | One bit for each lane, compared with the lanes of a car by `penalizeClosedLanes`. A lane is closed when its bit is not set |
| +1Ah | 2 | Distance from the point to the limit against the side direction, in 1/256 m |
| +1Ch | 2 | Distance to the limit along the side direction, in 1/256 m |
| +1Eh | 1 | Kind of both limits: low 4 bits the one of +1Ch, high 4 bits the one of +1Ah. 0: cars are not stopped there. 2: counts as a tunnel |
| +1Fh | 1 | Number of lanes: low 4 bits along the side direction, high 4 bits against it |
| +20h | 1 | Width of a lane against the side direction, in half metres |
| +21h | 1 | Width of a lane along the side direction, in half metres |

Proof: `placeCarOnTrack`, `collideCarWithTrackSide`, `keepCameraInsideWalls`, `keepCameraAboveGround`,
`isCameraUnderCover`, `isTunnelEightPointsAway`, `isVectorAlongTrack`, `updatePlaceChunk`, `resetCarByButton`,
`placeTrafficCar`, `setTrackPoints`, `hasGapInBits`, `getLaneBit`.

## Track chunk

`trackChunks` is the address of one block for the whole track:

| Offset | Size | Meaning |
|---|---|---|
| +0C8h | 2 each | Number of the record of each chunk, -1 when it is not loaded |
| +320h | 1 each | Flags of each chunk: 2 wanted, 4 loaded, 40h used by a [place on the ground](#place-on-the-ground), 1 the same through `locateOnTrack`, also set by `listTrackPolygons`, and by `addLoadedChunks` for the chunk being loaded. 10h and 20h are the marks of the [track views](#track-view) |
| +450h | 118h each | 300 chunk records, described below |
| +14C70h | 2 each | Chunks that the current view may draw, made for every view |

A chunk record:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Address of the [data of the chunk](#track-file) from the track file, 0 when it is not loaded |
| +4 | 4 | Address of its [model](#track-file): +4 is the number of vertices of its first group, +0Ch to +14h the number of polygons in the first five of the lists below (16-bit numbers) |
| +0Ch | 4 | Address of the models for the places at +10h, +14h and +18h |
| +10h, +14h, +18h | 4 each | Addresses of three lists of places of objects |
| +1Ch | 4 | Address of the polygon rows, 8 bytes for each track point of the chunk, after a header of 8 bytes |
| +20h | 4 | Address of the normals, 0Ch bytes each, after a header of 8 bytes |
| +24h | 4 | Address of the surface records, 2 bytes for each polygon, after a header of 8 bytes |
| +28h | 4 | Address of the standing objects |
| +2Ch | 4 | Address of the sound object, 0 none |
| +34h | 4 each | Addresses of six polygon lists, 8 bytes for each polygon (see [model polygon](#model-polygon)). The fifth (+44h) has the polygons that are searched for the ground |
| +4Ch | 2 each | Up to 100 chunks that can be seen from this one, the rest of the list is filled with -1 |
| +114h | 4 | First track point of the chunk |

A polygon row: +0 first polygon (16 bits), +2 number of polygons (8 bits), +3 number of the section of the track (8 bits), +4 and +6 two other track points to search when
the
place is not in this row, -1 none (16 bits). A surface record: +0 number of the normal, +1 kind of surface in the low 6 bits
(both 8 bits). A polygon with 0Eh in the second byte is never taken as ground.

Proof: `addLoadedChunks`, `readVisibleChunkList`, `resetTrackChunks`, `listTrackPolygons`, `collectTrackPolygons`,
`updatePlacePolygonRow`, `findGroundPolygon`, `locateTrackPointAndGround`, `playTrackSounds`, `drawTrackObjects`,
`loadPlaceChunk`, `locateOnTrack`, `getTrackSectionAhead`.

## Track view

What the drawing of the track remembers for each camera. `currentTrackView` is the address of the current record; the
records have
0C0h bytes and start at `trackViews`.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Mark that the view sets in the flags of the chunks it wants, 10h or 20h, -1 when the record is not used |
| +4 | 80h | [Place on the ground](#place-on-the-ground) of the camera. Its track point is at +10h, its chunk at +78h |
| +88h | 4 | Chunk of the camera |
| +8Ch | 4 | Number of the record of that chunk |
| +90h | 4 | Place in the list of chunks at which the list is cut off, -1 none |
| +94h | 4 | Value of +90h before the camera entered another chunk, -1 none |
| +9Ch | 4 | Address of the texture table |
| +0A4h | 4 | View distance of polygons, 16.16 |
| +0A8h | 4 | View distance of chunks, 16.16 |
| +0ACh | 4 | Distance up to which chunks have full detail, 16.16 |
| +0B0h | 4 | Distance up to which chunks have middle detail, 16.16 |
| +0B4h | 4 | Number of polygons after which no more chunks are taken |
| +0B8h | 4 | Number of chunks to look at |
| +0BCh | 4 | Number of the record |

Proof: `initTrackView`, `selectTrackView`, `locateViewOnTrack`, `collectTrackPolygons`, `listTrackPolygons`,
`addModelPolygons`, `isTrackPolygonLimitReached`, `resetTrackViews`, `chooseChunkDetail`.

## Track file

The `.trk` file with the chunks of a track. Its head is at `trackFileHead`, 20h bytes:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | "TRAC" |
| +4 | 4 | 16h |
| +18h | 4 | Number of chunk groups |
| +1Ch | 4 | Number of chunks |

Behind it follow the offsets of the groups (4 bytes each), the centres of the chunks (`chunkCenters`, 0Ch each) and the group of each
chunk (`chunkGroups`, 2 bytes each).

A chunk group is the part of the file that is read at once: +4 number of its chunks (16 bits), from +0Ch the offsets of the data of the
chunks from the start of the group, 4 bytes each.

The data of a chunk:

| Offset | Size | Meaning |
|---|---|---|
| +8 | 2 | Number of extra blocks |
| +0Ah | 2 | First track point |
| +0Ch | 2 | Number of the chunk |
| +10h | 30h | Four corner points, 0Ch each |
| +40h | | Model |

The model:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Its size. Right behind the model are the offsets of the extra blocks from the start of the data |
| +4 | 2 | Number of vertices of the first group |
| +0Ah | 2 | Number of vertices of the second group |
| +18h | 6 each | Vertices. The polygons follow, 8 bytes each (see [model polygon](#model-polygon)) |

An extra block: +4 type, +6 number of entries (both 16 bits), +8 the entries. The type tells where the chunk record keeps it:

| Type | Goes to | Content |
|---|---|---|
| 4 | +4Ch | Chunks that can be seen |
| 5 | +24h | Surface records |
| 6 | +1Ch | Polygon rows |
| 7 | +10h | Places of objects |
| 8 | +0Ch | Models of objects |
| 9 | | Road markings, looked up by `transformRoadMarkings` |
| 0Ah | +30h | |
| 0Bh | +28h | Standing objects |
| 0Dh | +20h | Normals |
| 11h | +2Ch | Sound object |
| 12h | +18h | Places of objects |
| 13h | +14h | Places of objects |

Proof: `readTrackFileTables`, `getChunkInGroup`, `addLoadedChunks`, `readVisibleChunkList`, `findChunkBlock`, `getChunkModel`, `getChunkCorners`,
`getChunkDataNumber`, `getChunkFirstTrackPoint`, `getModelVertices`, `getModelPolygons`, `listTrackPolygons`, `drawTrackObjects`,
`transformRoadMarkings`.

## Collection file

A `.col` file with the parts that belong to the whole track.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | "COLL" |
| +4 | 4 | Version, 0Bh |
| +8 | 4 | Size of the file |
| +0Ch | 4 | Number of blocks |
| +10h | 4 each | Offset of each block, counted from +10h |

A block: +4 type, +6 number of entries (both 16 bits), +8 the entries. Types: 2 [texture definitions](#texture-definition), 7 places of
the objects of the whole track, 8 their models, 0Fh [track points](#track-point).

Proof: `openCollectionFile`, `readCollectionFile`, `getCollectionBlockCount`, `getCollectionBlock`, `loadTrackCollection`,
`listTextureDefinitions`, `setTrackPoints`, `drawTrackObjects`.

## Texture definition

What a texture number of a track polygon stands for, 0Ah bytes.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 2 | Number of the picture. The other pictures of an animation follow it |
| +2 | 1 | Flags: 4 animated, 10h and 40h choose the sides that are drawn, 20h makes a drawing list entry of type 9 |
| +3 | 1 | 10h or 40h: the picture is mirrored. After that 2, 4 or 8: it is turned |
| +7 | 1 | Number of pictures of the animation |
| +8 | 1 | Steps for each picture |

Proof: `listTextureDefinitions`, `prepareTrackTextures`, `addModelPolygons`.

## Track texture store

`trackTextureStore`, 1Ch bytes.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | -1 |
| +8 | 4 | Picture file |
| +0Ch | 4 | Number of pictures |
| +10h | 4 | Address of the [texture records](#texture-record) |
| +14h | 4 | Number of the next free record |
| +18h | 4 | Number of the first record behind those of the pictures |

Proof: `allocateTrackTextures`, `setUpTrackTextures`, `prepareTrackTextures`.

## Knocked over object

`knockedObjects`, 3 bytes for each of 256 objects of the track.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 1 | [Animation slot](#animation-slot), -1 while it stands, -2 when it was knocked over and has no animation, or no longer |
| +1 | 1 | Direction of the hit, in 1/256 of a turn |
| +2 | 1 | Direction of its model, in 1/256 of a turn |

Proof: `makeFallenObjectMatrix`, `turnFallingObjectMatrix`, `getModelHeading`.

## Model polygon

A polygon of the track, 8 bytes.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 2 | Number of the texture |
| +2 | 2 | Light |
| +4 | 4 | Numbers of the four vertices, 8 bits each. They go round the polygon and are drawn in the order +5, +4, +7, +6. In a polygon of the ground, the vertices +4 and +7 are the same as +5 and +6 of the next polygon in the row |

In the polygons of the ground, a number below the number of vertices of the first group means a vertex of the next chunk.

Proof: `addModelPolygons`, `prepareTrackTextures`, `getGroundLight`, `storeGroundCorners`, `loadPolygonCorners`,
`stepCornersToPreviousPolygon`, `stepCornersToNextPolygon`.

## Transformed vertex

A vertex as it is seen from the camera, 30h bytes.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 0Ch | Place seen from the camera, 16.16 |
| +0Eh | 2 | Only in vertices made by `projectRaisedPoints`: 1 when the depth is below 0 |
| +10h | 4 | x on the screen, float |
| +14h | 4 | y on the screen, float |
| +18h | 4 | Number for the depth buffer, float |
| +1Ch | 4 | 1 / depth, float, scaled |
| +20h | 4 | Colour: alpha, red, green, blue |
| +24h | 1 | Sides of the view that the vertex is outside of: 1 left, 2 right, 4 bottom, 8 top, 10h nearer than `clipNearReciprocal` or behind the camera. 20h stands for farther than `clipFarReciprocal`: the cutting tests it, but no routine is known that sets it |
| +28h | 8 | Place in the texture, two floats |

The 20h bytes from +10h on are the vertex that the routines for cutting and for the graphics card take. The 200 records from
`clippedVertexX` on, for the new corners of polygons that are cut, and the vertices of `drawQuads` have only this part.

Proof: `transformVertices`, `transformSkidMarkVertices`, `drawLitQuad`, `drawTintedQuad`, `addModelPolygons`,
`projectRaisedPoints`, `clipPolygon`, `clipUntexturedPolygon`, `submitTriangle`, `drawQuads`, `setClipLimits`, `shadeShinyCarVertices`.

## Texture record

1Ch bytes, filled by `loadTexture`.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Address of a copy of the head of the picture (14h bytes in `pictureHeaders`), width at +4 and height at +6 as in a [shape](#shape) |
| +4 | 10h | For each of the four corners of a polygon the number of the texture corner it gets. 0, 1, 2, 3 after loading. `copyTurnedCarTexture` and `copyTurnedTrackTexture` change the order to turn or mirror the picture |
| +14h | 4 | Handle of the texture |
| +18h | 4 | 1 when the picture has parts that can be seen through, always 1 for a picture in the shared texture (names with "paz" or "tpg") |

Proof: `loadTexture`, `getTextureSize`, `drawLitQuad`, `drawPlainImageRectangle`, `drawImageRectangle`, `prepareTrackTextures`,
`uploadPicture`, `convertPictureForTexture`, `copyTurnedCarTexture`, `copyTurnedTrackTexture`.

## Drawing list entry

A list is a pair of addresses: first and last entry. Entries of 3D polygons and effects are taken from `drawMemory` by
`allocDrawMemory`; the HUD, map and mirror frame have entries of their own.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Address of the next entry, 0 at the end |
| +4 | 4 | Type: index in `drawListRoutines` |
| +8 | | Depends on the type |

Types (an empty producer means that none is known):

| Type | Routine | Producers | What it draws |
|---|---|---|---|
| 3, 4, 5, 16h | `drawScreenPicture` | `buildHorizonList` (3), `drawInsects` (4), `drawParticle` (4 and 5) | Picture on the screen |
| 6 | `drawAdditiveScreenPicture` | `drawRain`, `drawSnowflakes`, `drawLightStreaks`, `drawLensSplats` | The same, added to the picture behind it |
| 7 | `drawGouraudQuad` | `setGouraudQuadEntry` | Quad on the screen with a colour for each corner |
| 8, 9 | `drawLitQuad` | `addModelPolygons`, `addRoadMarkings` (8), `transformCarPart` (8) | 3D polygon with a texture |
| 0Ah | `drawTintedQuad` | `drawSkidMarks`, `createCarShadowEntry` | 3D polygon with a texture, in one colour when +20h is not 0 |
| 0Bh | `drawAdditiveQuad` | `drawParticle` | As 0Ah, but added to the picture behind it and always drawn from both sides |
| 0Ch-0Fh | `drawLitTriangle` | `transformCarPart` (0Ch) | 3D triangle |
| 11h | `drawPixelValueLine` | | Line, colour as a pixel value |
| 12h | `drawColouredLine` | `prepareMapTrack` | Line |
| 13h | `drawPixelValueQuad` | | Quad on the screen, colour as a pixel value |
| 14h, 15h | `drawPlainImageRectangle` | `buildHudText`, `addReplayPanelPicture` | Rectangular picture |
| 17h | `storeType23EntryValue` | `addSettingEntriesToDepthSlots` | Nothing: stores a number that is not read |
| 18h | `applyClipWindowEntry` | `buildClipWindow`, `addMirrorClipWindow` | Nothing: sets the clip window |
| 19h | `applyPolygonRoutinesEntry` | `addSettingEntriesToDepthSlots` | Nothing: sets the routines of the types 8 to 0Bh again |
| 1Ah | `applyPaletteEntry` | `createPaletteEntry` | Nothing: chooses a palette |
| 1Bh | `applyDrawStateEntry` | `listDrawState`, `beginHorizonList`, `finishHorizonList` | Nothing: changes a drawing state |
| 1Ch | `nullsub_10` | `listNoOpEntryOnce` | Nothing |
| 1Dh | `drawColouredQuad` | `addHudQuad` | Quad on the screen in one colour |
| 1Eh | `drawImageRectangle` | `buildMapCars` | Rectangular picture in a colour |
| 1Fh, 20h | `drawShinyTriangle`, `drawShinyQuad` | `transformCarPart` | Triangle and quad of a car, drawn a second time with the light texture `carShineTexture`, which is added |
| 21h | `drawUnclippedGouraudQuad` | `addHudGradientQuad` | Quad on the screen with a colour for each corner, used by `buildTachometer`. Unlike type 7 it is not cut at the edges of the view |

3D polygons, types 8 to 0Fh, 1Fh and 20h (24h bytes):

| Offset | Size | Meaning |
|---|---|---|
| +0Ah | 2 | 3: the back side is not drawn. Other values: drawn from both sides. Type 0Bh does not read it |
| +0Ch | 10h | Addresses of the four [transformed vertices](#transformed-vertex), three for a triangle |
| +1Ch | 4 | Address of the [texture record](#texture-record) |
| +20h | 4 | Types 8, 9 and 0Ch to 0Fh: light of the corners, 3 bits each from bit 4 on. The grey is 50 + 24 * light. Types 0Ah and 0Bh: alpha, red, green, blue for all corners, 0 keeps the colours of the vertices |

Pictures on the screen, types 3 to 6 and 16h (38h bytes):

| Offset | Size | Meaning |
|---|---|---|
| +8 | 20h | x and y of the four corners |
| +28h | 4 | Address of the texture record |
| +2Ch | 4 | Alpha, red, green, blue, one byte each |
| +30h | 4 | (Depth in metres - 1) / 499, float. Not proven for type 16h |
| +34h | 4 | 1 / depth of all corners, float |

Type 7 (40h bytes): +8 x and y of the four corners, +28h a colour for each corner (alpha, red, green, blue), +3Ch 1 /
depth as
float. Type 21h has the same fields, with 0 at +38h and always 1.0 at +3Ch.

Type 12h (14h bytes): +8 x1, +0Ah y1, +0Ch x2, +0Eh y2 as 16-bit numbers, +10h alpha, red, green, blue.
Type 11h: +8 colour (8 bits), then the same four numbers from +0Ah. The colours of the types 11h
and 13h are pixel values of the draw buffer. They are numbers of the palette only when it has less than 15 bits per pixel, and the
screen has 16.

Type 13h: +8 x and y of the four corners, +28h colour (8 bits). Type 1Dh (2Ch bytes): the corners, +28h alpha, red, green,
blue.

Types 14h and 15h (24h bytes) and 1Eh (28h bytes): +8 x, +0Ch y, +10h width, +14h height, +18h and +1Ch place in the texture,
+20h address of the texture record; type 1Eh has a colour at +24h.

Type 18h (14h bytes): 16-bit numbers. +8 is 1 to drop the drawing origin and clear the window, +0Ah left, +0Ch top, +0Eh
right,
+10h bottom. A negative +0Ah stands for the clip window of the view.

Type 1Ah (0Ch bytes): +8 number of the palette (8 bits). Type 1Bh (10h bytes): +8 value, +0Ch state. Types 17h and 19h
(0Ch bytes): +8 a number (8 bits), for type 19h always 1 and not read.

Proof: `installDrawRoutines`, `allocDrawMemory`, `joinDrawLists`, `addHudQuad`, `convertDepth`, `placeRaisedParticleQuad`, `placeParticleQuad`,
`drawLensSplats`, `sub_49B2E0` and the routines in the table of types.

## .rlf file

Backgrounds of the HUD, in `huddata.viv`: entries of a [drawing list](#drawing-list-entry) one behind the other, without a head. The sizes
are those of the types: 14h for 12h, 24h for 14h, 2Ch for 1Dh, 28h for 1Eh and 40h for 21h. After loading, +0 of each entry gets
the address of the next one. In type 14h, +20h is the number of a texture in the file and becomes the address of its record.

Proof: `loadHudDrawList`.

## Places of the HUD

`hudFieldPlaces`, 8 bytes each: x and y on the screen. `hudSplitFieldPlaces` has the same for split screen, 70h bytes for each player.

| Number | Content |
|---|---|
| 0 | Lap time |
| 1 | Lap |
| 2 | Position |
| 3 | Gear |
| 4 | Speed |
| 7 | The word "LAP" |
| 8 | The word "POS" |
| 9 | Name of the rival car |
| 0Bh | Best lap time |
| 0Ch | The word "RECORD" |
| 0Dh | Message |

No text uses the numbers 5, 6 and 0Ah.

Proof: `buildInstruments`, `buildHudMessage`, `setUpHudPlaces`, `setHudPlacesFromShape`.

## Road marking

A polygon of a marking on the road, 1Ch bytes, that is cut into strips.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Kind, 0 to 9. 5 to 9 are the same shapes as 0 to 4 with other pictures |
| +4 | 4 | Light of the corners, goes to +20h of the drawing list entry |
| +8 | 4 | Flags: the bits with the values 2 and 4 choose the picture |
| +0Ch | 10h | Addresses of the four [transformed vertices](#transformed-vertex) |

| Kind | Routine | Strips |
|---|---|---|
| 0, 5 | `addMarkingCentreStrip` | One in the middle |
| 1, 6 | `addMarkingShortCentreStrip` | One in the middle over half the length |
| 2, 7 | `addMarkingSideStrips` | One on each side |
| 3, 8 | `addFullAndHalfMarking` | One on each side, the second over half the length |
| 4, 9 | `addMarkingShortFirstStrip` | One on each side, the first over half the length |

Proof: `addRoadMarkings` and the routines in the table of kinds.

## Transform node

A node of the tree that places the parts of a car, 0C8h bytes. `transformNodeSets` lists the blocks of 10 nodes.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Kind: 1 has child nodes, 2 has [car parts](#car-part) |
| +4 | 4 | Address of the parent, 0 none |
| +8 | 4 | Number of children |
| +0Ch | 4 each | Addresses of the children |
| +20h | 24h | Matrix in the axes of the parent |
| +44h | 0Ch | Place in the axes of the parent |
| +50h | 24h | Matrix with those of all parents |
| +74h | 0Ch | Place with those of all parents |
| +80h | 0Ch | Added to +44h |
| +8Ch | 4 | Number of parts |
| +90h | 4 each | Addresses of the parts |
| +0BCh | 4 | Routine called before the node is placed, for example `animateCarBody`, 0 none |
| +0C0h | 4 | Its first argument |
| +0C4h | 4 | Its second argument |

Proof: `createTransformNode`, `allocateTransformNode`, `drawTransformNode`, `tiltCarPartAtSpeed`, `shakeCarPartByEngine`,
`tiltCarPartBySpeedOrBrake`, `tiltCarPartBySpeedAndBrake`.

## Car part

The geometry of a part of a car.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Number of vertices |
| +4 | 4 | Number of polygons |
| +14h | 4 | Address of the vertices, three 16-bit numbers each |
| +18h | 4 | Address of the polygons |
| +1Ch | 4 | Address of the normals of the vertices, 0Ch bytes each, 0 none |
| +20h | 1 | Not 0: the part may be drawn a second time with a light texture |
| +22h | 2 | Number of its list in `carPartLists` |

A polygon of a part (0Ch bytes):

| Offset | Size | Meaning |
|---|---|---|
| +0 | 1 | Flags: 1 triangle, 2 quad, 4 the order of the corners is turned round. Without 10h the back side is not drawn |
| +1 | 1 | Added to the number of the texture, chooses for example the picture of a brake light |
| +2 | 2 | Number of the texture, counted from the first one of the car |
| +4 | 1 each | Numbers of the four vertices, three for a triangle |

Proof: `transformCarPart`, `drawTransformNode`, `makePartNormals`, `addNeighbourPartNormals`, `shiftFirstQuadSideways`, `animateCarBody`.

## Car colour

`carColorHues` is the first field of the table, 59h records of 10h bytes.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | `carColorHues`: hue |
| +4 | 4 | Saturation |
| +8 | 4 | Value (brightness) |
| +0Ch | 4 | `carColorThresholds`: amount of green above 80h in the texture at which the plain colour is shown |

Proof: `getCarColorHsv`, `recolorGreenPaint`, `recolorGreenPixel`, `getCarShineAlpha`.

## Draw buffer

The buffer that is drawn into. `currentDrawBuffer` holds a copy of 38h bytes of the chosen one; others are
`screenDrawBuffer` and
`dummyDrawBuffer`.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | 57494E44h ("WIND"), 57494E6Bh after the buffer was freed |
| +4 | 4 | Width |
| +8 | 4 | Height |
| +0Ch | 4 | Clip window: left |
| +10h | 4 | Top |
| +14h | 4 | Right |
| +18h | 4 | Bottom |
| +1Ch | 1 | Bits per pixel |
| +1Dh | 1 | [Shape](#shape) type of the pixels |
| +20h | 4 | Address of the head of the shape with the pixels |
| +28h | 4 | Bytes per row |
| +2Ch | 4 | Address of a table: offset of each row from +20h |
| +30h | 4 | Address of a table: offset of each column in a row |
| +34h | 4 | Surface object, 0 none |

The 8 bytes before the table of the rows hold its length and the number of its users.

Proof: `sub_492650`, `freeDrawBuffer`, `switchDrawBuffer`, `lockDrawBuffer`, `setClipRectangle`, `blitShape`,
`releaseRowTable`,
`sub_49ADB0`.

## Shape file

A file of pictures (`.fsh`, packed `.qfs`).

| Offset | Size | Meaning |
|---|---|---|
| +8 | 4 | Number of shapes |
| +10h | 8 each | Directory: name of four letters, then the offset of the shape from the start of the file |

Proof: `findShapeEntry`, `findShape`, `findOptionalShape`.

## Shape

One picture: a head of 10h bytes and the pixels.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 1 | Type of the pixels, see below |
| +4 | 2 | Width |
| +6 | 2 | Height |
| +8 | 2 | x of the hot spot |
| +0Ah | 2 | y of the hot spot |
| +0Ch | 2 | x of its own place on the screen, signed, low 12 bits |
| +0Eh | 2 | y of its own place on the screen, signed, low 12 bits |
| +10h | | Pixels. A row has whole bytes, for types 40h to 4Fh an even number of them |

Bits per pixel by type, from `byte_4DD7B0`:

| Bits | Types |
|---|---|
| 1 | 79h |
| 4 | 40h, 7Ah |
| 8 | 41h, 7Bh |
| 15 | 2Dh, 42h, 7Eh |
| 16 | 29h, 6Dh, 78h |
| 24 | 22h, 24h, 43h, 7Fh |
| 32 | 2Ah, 2Ch, 2Eh, 7Dh |

Proof: `copyShapeByHotSpot`, `copyShapeAtOwnPosition`, `grabShape`, `blitShape`, `convertShape565To1555`, `drawSmallShape`,
`sub_4A96A0`.

## Table of row routines

24h bytes, tells `blitShape` how to draw a row of a [shape](#shape).

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 each | Routines for 4, 8, 15, 16, 24 and 32 bits per pixel |
| +18h | 4 | Routine used instead of them, 0 none |
| +1Ch | 4 | Kind: 0 for `grabShape`, 2 for `copyShape`, 3 for `drawShapeBlended` and `drawShapeAlpha`. `blitShape` compares it with 1 and 2 |
| +20h | 4 | Shape type that the routine reads, 0: that of the draw buffer |

Proof: `blitShape`, `drawShapeBlended`, `drawShapeAlpha`, `grabShape`, `copyShape`.

## Font

A `.ffn` file.

| Offset | Size | Meaning |
|---|---|---|
| +0Ah | 2 | Number of characters |
| +0Eh | 1 | The low 2 bits are 2 when the codes of a text have one or two bytes |
| +10h | 1 | x of the origin, signed |
| +11h | 1 | y of the origin |
| +12h | 1 | Added to +13h it is the height of a line |
| +13h | 1 | See +12h |
| +14h | 4 | Offset of the characters |
| +1Ch | 4 | Offset of the shape with the picture of all characters |

`fontCharacters` is the address of the characters of the chosen font, `fontCharacterCount` their number. They are sorted
by code
and have 0Bh bytes:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 2 | Code |
| +2 | 1 | Width |
| +3 | 1 | Height |
| +4 | 2 | x in the picture of the font |
| +6 | 2 | y in the picture |
| +8 | 1 | Distance to the next character, signed |
| +9 | 1 | Shift to the right, signed |
| +0Ah | 1 | Shift down, signed |

`kerningPairs` can hold the address of pairs of characters with another distance, 8 bytes each: +0 character before and +2 character (16
bits each), +4 extra distance (8 bits, signed). Nothing sets it.

Proof: `selectFont`, `drawText`, `findFontCharacter`, `searchSortedRecords`, `getTextWidthOfLength`, `getKerning`.

## Menu

For example `mainMenu` and `trackMenu`.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Address of the name of the art file, 0 when the menu loads none |
| +4 | 4 | Address of the name of the shape behind the menu |
| +8 | 2 | Number of the menu, index in `menuRunners` |
| +0Ah | 2 | Selected item, 64h none |
| +0Ch | 4 each | Addresses of the items, 0 at the end |

Proof: `openMenu`, `runMenus`, `handleMenuKey`, `drawMenuItems`, `skipDisabledMenuItem`, `movePointerToSelectedItem`,
`runPlainMenu`, `drawNetworkRaceMenu`.

## Menu item

An item with a text (14h bytes):

| Offset | Size | Meaning |
|---|---|---|
| +0 | 1 | 2; with 0 the text is drawn but cannot be selected |
| +2 | 2 | Number of the text |
| +4 | 4 | What Enter does: address of the next menu, 0 stay, -1 back with the settings kept, -2 back with the old settings, -3 leave the menus |
| +8 | 1 | Flags: 1 disabled, 2 "..." behind the text, 4 ":" behind the text, 8 left one of a pair, 10h right one of a pair |
| +9 | 1 | Kind of action, 0 to 18h, chosen from in `handleMenuKey` |
| +0Ch | 4 | For most kinds the address of the setting that the item changes. For the kind 10h (colour) 1 is the first player, any other number the second. For the kind 0Dh the address of two [control bindings](#control-binding) in a row, player one and player two |
| +10h | 4 | Address of the numbers of the texts of the choices, 16 bits each, 0 at the end. `noChoices` when there are none |

An item with a picture has 1 at +0. Bit 0 of +2 hides it, +4 is the name of its shape and +8 the name of the shape when it is
selected, four letters each.

Proof: `drawMenuItems`, `handleMenuKey`, `skipDisabledMenuItem`, `movePointerToSelectedItem`, `drawCarColorSample`,
`assignControl`, `drawControlItemValue`.

## Menu text

The text files of the menus, at `menuTexts`. 0Ch bytes for each text number, the strings follow.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 1 | Size of the font |
| +1 | 1 | Number of the colour |
| +2 | 1 | Number of the colour when selected |
| +3 | 1 | Alignment: 1 and 4 right, 2 and 5 centre, others left. Above 2 with a shadow |
| +4 | 2 | x |
| +6 | 2 | y |
| +8 | 4 | Offset of the string from the start of the file |

Proof: `getTextFont`, `getTextColor`, `getTextSelectedColor`, `getTextAlignment`, `getTextX`, `getTextY`, `getText`,
`drawMenuText`.

## List of saved files

Filled by `listSavedFiles`: names of 9 bytes each, 8 characters without the ending of the file and a 0, at most 250.

Proof: `listSavedFiles`.

## Text editors

The texts of the chat, 10C8h bytes. `textEditors` is the address.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Length at which a line is full. In an editor of one line the highest column |
| +4 | 4 | Number of lines kept |
| +8 | 4 | Number of editors, one for each player: 8 or 2 |
| +0Ch | 4 | Number of visible lines: 1 or 0Ah |
| +10h | 4 | Characters in a line, 25h |
| +14h | 4 | Extra: added to +4, or to +0 when one line is visible |
| +28h | 214h each | Eight editors |

The fields +8 to +27h are a copy of the settings that `openTextEditors` gets. An editor:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | First visible line |
| +4 | 4 | Oldest line |
| +8 | 4 | Line being written |
| +0Ch | 34h each | Ten lines: +0 and +4 first column (not 0 only in an editor of one line, which is a ring), +8 column behind the last character, +0Ch text (28h bytes) |

`getTextEditorView` copies the visible text of an editor to `textEditorView`, 180h bytes: +0 number of lines (4 bytes), from +4 on ten
lines of 26h bytes.

Proof: `openTextEditors`, `getTextEditorView`, `appendEditorCharacter`, `deleteLastEditorCharacter`, `clearEditorLine`, `createChatTexts`,
`drawChatTexts`.

## Control binding

A 32-bit number that tells which key, button or axis does something: `controlSteerLeft` to `controlShiftDown` in the
settings, and
`controlBindings` in a race. The low 8 bits are the kind:

| Kind | Name | Rest of the number |
|---|---|---|
| 0 | Null | Nothing is bound |
| 1 | Analog | Bits 8-15 position of the axis at which the control has its full effect, bits 16-23 position at which the effect begins, bits 24-26 axis, bits 28-31 joystick |
| 2 | Button | Bits 8-12 button, bits 24-31 joystick |
| 3 | Key | Bits 8-15 scan code |
| 4 | Intface | Bits 8-15 scan code, bits 24-31 character, as a capital |

`controlBindings` has 58h bindings: for each of two players 4 axes and 8 buttons, then 20h actions and 20h extra controls.
The kinds are described by `controlKinds`, 0Ch bytes each: +0 name, +4 routine that reads the control, +8 routine called
when it
is bound.

Proof: `packControlBinding`, `resetControls`, `sampleControls`, `clearControls`, `applyRaceSettings`, `bindActionKeys`,
`readMenuKeyControl`, `calibrateAxisControl`, `prepareAxisControl`, `readButtonControl`,
`readJoystickBinding`, `applySteeringSensitivity`, `assignControl`, `getKeyName`.

## Joystick input

`joystickInputs`, 40h bytes for each of 16 joysticks.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 each | For each of 7 axes the address of its value (from +20h on), 0 when the axis is not used |
| +1Ch | 4 | The same for the buttons (+3Ch) |
| +20h | 4 each | Values of the 7 axes |
| +3Ch | 4 | Buttons |

What DirectInput tells about a joystick, 16 records of 5Ch bytes from `joystickButtonCount` on:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | `joystickButtonCount`: number of buttons |
| +4 | 4 | `joystickAxisMask`: one bit for each axis found |
| +8 | 1 | `joystickKind`: 4 game pad, 2 steering wheel, 1 other |
| +9 | 50h | `joystickName`: name |

The file `JOYCAL.CFG` has the number of its records at +0. A record has 14h bytes: +0 joystick, +4 axis, +8 lowest, +0Ch middle and +10h
highest value.

Proof: `prepareAxisControl`, `prepareButtonControl`, `pollJoysticks`, `calibrateAxisControl`, `sub_4217F0`, `sub_421BD0`.

## Force feedback effect

30 records of 84h bytes from `forceEffectSize` on, one for each entry of `forceFeedbackEffects`. A record begins with the
structure that DirectInput gets (DIEFFECT).

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Size of the structure, 34h |
| +4 | 4 | Flags, 22h |
| +8 | 4 | Duration in microseconds, -1 without end |
| +0Ch | 4 | Sample period, 0 |
| +10h | 4 | Gain, at most 2710h |
| +14h | 4 | Trigger button as 30h + number, -1 for none |
| +18h | 4 | Repeat interval of the trigger button |
| +1Ch | 4 | Number of axes, 1 or 2 |
| +20h | 4 | Address of the axis offsets, always `forceEffectAxisOffsets`, which all records share |
| +24h | 4 | Address of the directions, +78h of the same record |
| +28h | 4 | Address of the envelope, always 0 |
| +2Ch | 4 | Size of the type specific part: 4, 8, 10h, 18h or 30h |
| +30h | 4 | Address of the type specific part, +34h of the same record |
| +34h | 30h | Type specific part |
| +68h | 4 each | Envelope: attack level, attack time, fade level, fade time |
| +78h | 4 each | Two directions in 1/100 degree, the second always 0 |
| +80h | 4 | 1 while the effect is started |

The description that `sub_422A34` makes an effect from (edx): +0 kind (1 byte), +4 type specific part (30h bytes), +34h
duration in ms (0FFFFFFh without end), +38h gain, +3Ch axes (1 byte: 0 X, 1 Y, else both, a steering wheel always X),
+3Dh trigger button (1 byte, -1 none), +40h repeat interval, +44h direction in degrees.

Proof: `sub_422A34`, `sub_4225C0`, `sub_4229B0`, `sub_422980`, `sub_422910`.

## Key queue

`keyQueue`, a ring of 32 key presses of 4 bytes.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 1 | 1 for an extended key (bit 24 of the lParam of the window message) |
| +1 | 1 | Scan code |
| +2 | 2 | Key code, 0: worked out when it is read |

Proof: `addKeyPress`, `handleKeyDownMessage`, `handleCharacterMessage`.

## Window message handler

`messageHandlers`, up to 128 records of 8 bytes, sorted by message.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Number of the window message |
| +4 | 4 | Routine. It gets the window record, window, message, wParam, lParam and the address of the result on the stack. When it returns 0, the message goes to DefWindowProc |

Proof: `setMessageHandler`, `gameWindowProcedure`.

## Window record

The record of the game window, `gameWindowRecord`.

| Offset | Size | Meaning |
|---|---|---|
| +454h | 4 | `gameWindowHandle`: handle of the window, 0 without one |
| +45Dh | 1 | Mode given to `openGameWindow` |
| +474h | 4 | `gameWindowActive`: set to 1 when the window is opened or gets the focus. Nothing clears it |

Proof: `openGameWindow`, `runGameWindowThread`, `handleWindowDestroyed`, `handleFocusGained`.

## Memory pool

`memoryPools`, 16 records of 18h bytes. Bits 8-11 of the flags of an allocation choose the pool.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | First block, a marker with the name "LOW" |
| +4 | 4 | Last block, a marker with the name "HIGH" |
| +8 | 4 | Alignment of the blocks, minus 1 |
| +0Ch | 4 | Alignment minus 1 for allocations with the flag 40h |
| +10h | 4 | Flags of the pool in which `sub_4A4624` searches next, 0 none. When the pool is full and this is 0, `dropMemoryBlock` drops a block, otherwise `sub_4A4508` moves one |
| +14h | 4 | Guard bytes behind each block, 0 or 4 |

Proof: `initMemoryPool`, `allocateFromPool`, `findMemoryBlock`, `getLargestFreePiece`, `sub_4A4508`, `sub_4A4624`.

## Memory block

28h bytes, kept apart from the memory itself. Unused records are in the list `freeBlockRecords`.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Address of the memory, 0 when the record is free |
| +4 | 0Ch | Name |
| +10h | 4 | Size taken in the pool |
| +14h | 4 | Size asked for |
| +18h | 4 | Flags: bits 8-11 pool, 8 the block may be dropped or moved (bits 0-2 rank it among those), 20h taken from the high end, 40h second alignment, 4000h guard written, 8000h marker |
| +1Ch | 4 | Serial number, from `nextBlockNumber` |
| +20h | 4 | Next block |
| +24h | 4 | Previous block |

The guard is 42454E44h ("BEND"), written right behind the size asked for.

Proof: `allocateFromPool`, `releaseMemoryBlock`, `initMemoryPool`, `initBlockRecords`, `findMemoryBlock`, `sub_4A4110`,
`sub_4A4508`, `dropMemoryBlock`.

## Critical section

18h bytes. In use it is a CRITICAL_SECTION of Windows. Unused ones are in the list `freeCriticalSections`:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Next unused one |
| +4 | 4 | 46524545h ("FREE") |

Proof: `createCriticalSection`, `deleteCriticalSection`, `addFreeCriticalSections`.

## Linked list

1Ch bytes. The entries have the address of the next entry at +0.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Number of entries |
| +4 | 4 | Bit 0 is set by every change |
| +8 | 4 | First entry |
| +0Ch | 4 | Last entry |
| +10h | 4 | Routine that returns the sort key of an entry |
| +14h | 4 | Argument for that routine |
| +18h | 4 | Critical section that protects the list |

Proof: `initLinkedList`, `addToListHead`, `takeListHead`, `takeListTail`, `insertSortedInList`, `destroyLinkedList`.

## Periodic task

`periodicTasks`, 16 records of 10h bytes.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Routine, 0 when the record is free |
| +4 | 4 | Period in ticks |
| +8 | 4 | `totalTicks` at which it runs next |
| +0Ch | 4 | 1 while it runs |

Proof: `addPeriodicTask`, `runPeriodicTasks`, `removePeriodicTask`.

## Thread record

14h bytes, filled by `sub_489AE0` when it starts a thread.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Handle of the thread |
| +4 | 4 | Size of the stack |
| +8 | 4 | Priority, -3 to 3 |
| +0Ch | 4 | 0 |
| +10h | 4 | Number of the thread |

Proof: `sub_489AE0`, `endThread`, `isCurrentThread`, `setThreadPriority`.

## Schedule

A list of routines that run one after the other, made by `createSchedule`. 18h bytes plus 10h for each entry it can hold.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Entries it can hold |
| +4 | 4 | Entries in use |
| +8 | 10h each | Entries: +0 priority (the lowest runs first, 7FFEh when free), +4 routine (0 is skipped), +8 argument |

Proof: `createSchedule`, `addToSchedule`, `removeFromSchedule`, `runSchedule`.

## Background file reader

`asyncReaderState`, 8Ch bytes, followed by the requests.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Event that wakes the thread, 0 when it does not run |
| +4 | 4 | Not 0: the thread has to stop |
| +8 | 4 | File |
| +0Ch | 4 | Offset of the data of the opened file, added to the offset of every read |
| +10h | 4 | Size of the opened file |
| +14h | 4 | [Memory block](#memory-block) of this record |
| +18h | 4 | Request being handled |
| +1Ch | 1Ch | [Linked list](#linked-list) of free requests |
| +38h | 1Ch | Finished reads |
| +54h | 1Ch | Finished reads whose callback has not run |
| +70h | 1Ch | Waiting requests |

A request (28h bytes):

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Next request in the list |
| +4 | 4 | Number of the request, counted from 1 |
| +8 | 4 | Buffer |
| +0Ch | 4 | Offset in the file |
| +10h | 4 | Size |
| +14h | 4 | Flags for the allocation of the buffer |
| +18h | 4 | [Memory block](#memory-block) of the buffer. +14h of the reader when the caller gave the buffer, which is then not freed |
| +1Ch | 4 | File name |
| +20h | 4 | 1 read a whole file, 2 open, 3 read, 4 close; 0 after an error or `cancelCurrentAsyncRequest` |
| +24h | 4 | Callback, 0 none |

Proof: `startAsyncReader`, `stopAsyncReader`, `getAsyncReadStatus`, `queueAsyncFileOpen`, `queueAsyncRead`, `asyncReaderThread`, `runAsyncCallbacks`,
`cancelCurrentAsyncRequest`.

## Open file

`openFiles`, 20h bytes each, `openFileLimit` records. The handle that the game passes around is the complement (NOT) of
the index.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Handle of Windows, -1 when the record is free |
| +4 | 4 | How the file was opened: bit 0 reading, bit 1 writing |
| +8 | 4 | Block size. `seekFile` rounds positions down to it |
| +0Ch | 2 | Index of its critical section in `fileLocks`, always 0 |
| +0Eh | 2 | Not 0: the file pointer of Windows has to be set before the next read |
| +10h | 4 | Mapping object, 0 when the file is not mapped |
| +14h | 4 | Address of the mapped file |
| +18h | 4 | Position |
| +1Ch | 4 | Size |

Proof: `openFileHandle`, `readFromFileHandle`, `writeToFileHandle`, `seekFile`, `closeFileHandle`, `getFileDetails`, `mirrorFileThread`.

## UDFF handle

0Ch bytes, made by `openUdff`.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 1 | 1: the data is in memory, 0: it is read from a file |
| +4 | 4 | File |
| +8 | 4 | Address of the next byte in memory |

Proof: `openUdff`, `readUdffBytes`, `closeUdff`.

## .viv archive

Used for the spoken texts, the head and the directory are at `narrationDirectory`. Numbers in the file are big endian.

| Offset | Size | Meaning |
|---|---|---|
| +8 | 4 | Number of files |
| +0Ch | 4 | Size of head and directory |
| +10h | | Directory: for each file its offset (4), its size (4) and its name ending with 0. The next entry follows directly |

Proof: `readVivDirectory`, `findVivEntry`, `loadNarrationClip`.

## Film picture

A piece of a film (`.dct`) with one picture.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | 4443546Dh ("mTCD") |
| +4 | 4 | Size |
| +0Ch | 2 | Width |
| +0Eh | 2 | Height |
| +14h | 2 | Scale of the quantisation: factor for the 63 coefficients of a table |
| +18h | | Packed data |

Proof: `getNextMovieFrame`, `playMovie`, `decodeMovieFrame`, `sub_4953DC`, `sub_4929D4`.

## .hrz file

The colours and heights of sky and earth of a track, `3Tr%02d.hrz`: a text file with 27 numbers, read by `loadHorizon` in
this
order.

| Number | Goes to | Meaning |
|---|---|---|
| 1 | `cloudDomeOffset` | |
| 2 | `cloudDomeHeight` | |
| 3 | `blackHorizon` | Not 0: the screen is cleared with black instead of the colour of the sky |
| 4 | `horizonMirrored` | 1: the second half of the pictures is mirrored |
| 5 | `horizonRadius` | Radius of the circle with the points of the horizon |
| 6 | `horizonAngle` | Turn of the horizon in degrees |
| 7 | `horizonFlatDistance` | Depth with which the points are projected |
| 8 | `horizonBaseHeight` | Lower edge of the shaded area |
| 9 | `horizonShadedHeight` | Height of the shaded area |
| 10 | `horizonMiddle` | Where earth and sky meet |
| 11 | `horizonPictureTop` | Upper edge of the highest picture |
| 12 | `horizonPictureBottom` | Lower edge of the pictures |
| 13-15 | `earthTopRed` and the next two | Colour of the earth at its upper edge: red, green, blue |
| 16-18 | `earthBaseRed` and the next two | Colour of the earth at its lower edge |
| 19-21 | `skyTopRed` and the next two | Colour of the sky at its upper edge |
| 22-24 | `skyBaseRed` | First colour of the sky at its lower edge |
| 25-27 | `skyBaseRed` | Second colour: along the 16 segments of the horizon the colour goes from the first towards the second and back |

Numbers 10 to 12 are in the same unit as number 9 and are divided by it.

Proof: `loadHorizon`.

## Weather tables

`weatherKindFallSpeed` is the first field of the table of the kinds of weather, 34h bytes for each `weatherKind`: 0 none,
1 rain,
2 snow, 3 insects, 4 streaks of light.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | `weatherKindFallSpeed`: fall per update * 10, in metres, 16.16 |
| +4 | 4 | `weatherKindDropSize`: size of a drop on the screen, not used for rain |
| +8 | 4 | `weatherKindDensity`: number of drops in percent of 800 |
| +0Ch | 4 | `weatherKindRange`: distance from the camera up to which there are drops, in metres |
| +10h | 4 | `weatherKindTop`: the same upwards |
| +14h | 4 | `weatherKindBottom`: the same downwards |
| +18h | 4 | `weatherKindWindAngle`: direction of the wind in degrees |
| +1Ch | 4 | `weatherKindWindSpeed`: movement by the wind per update * 10, in metres |
| +20h | 4 | `weatherKindAlpha`: opacity of a drop, 0-255 |
| +24h | 4 | `weatherKindSplatTime`: longest time of a hit on the lens, in updates |
| +28h | 4 | `weatherKindSplatSize`: largest size of a hit |
| +2Ch | 4 | `weatherKindSplatAlpha`: opacity of a new hit |
| +30h | 4 | `weatherKindSplatDensity`: places for hits, in percent of 20 |

`trackWeatherKind` is the first field of the table of the tracks, 18h bytes for each `trackFileNumber`:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 1 | `trackWeatherKind`: kind of weather |
| +2 | 2 | `trackWeatherStart`: track point where the weather starts |
| +4 | 2 | `trackWeatherEnd`: track point where it ends |
| +6 | 2 | `trackWeatherFade`: length of the change at both ends, in track points. 0 with equal start and end: weather on the whole track |
| +8 | 4 | `trackRainFadeOutStart`: step at which the rain begins to stop, counted from the start of a cycle |
| +0Ch | 4 | `trackRainFadeOutEnd`: step at which it has stopped |
| +10h | 4 | `trackRainFadeInStart`: step at which it begins again |
| +14h | 4 | `trackRainFadeInEnd`: step at which it has its full strength and the cycle starts again |

With 0 in any of the last four numbers the rain never stops.

Proof: `initWeather`, `moveWeather`, `fadeRainOverTime`, `getDropCountAtTrackPosition`.

## Weather drop

`weatherDropX`, 800 records of 18h bytes for each player.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 0Ch | Place on the track |
| +0Ch | 8 | `weatherDropTailX`, `weatherDropTailY`: place of its tail on the screen |
| +14h | 1 | `weatherDropHidden`: 1 when it came into range while the camera was under cover |
| +15h | 1 | `weatherDropHasTail`: 0 when the place of the tail is not valid |

Proof: `initWeather`, `moveWeather`, `drawRain`.

## Hit on the lens

`lensSplats`, 20 records of 14h bytes for each player.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 8 | x and y on the screen |
| +8 | 4 | `lensSplatTimeLeft`: updates left, 0 when the record is free |
| +0Ch | 1 | `lensSplatSize`: size |
| +10h | 4 | `lensSplatAngle`: angle, 10000h is a full turn |

Proof: `addLensDrop`, `drawLensSplats`, `moveWeather`.

## Particle

`particles`, up to 120 records of 5Ch bytes, `particleCount` in use.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 1 | Kind, 1 to 9. 0: its time is over and the record is removed |
| +1 | 1 | Index of the record when it was made |
| +2 | 1 | 1: a slow movement that changes in circles is added to its speed |
| +4 | 4 | Updates left. At first 20h for the kinds 1 to 3, 8 for 4 and 5, 10h for 6, 3 for 7 and 8, 4 for 9 |
| +8 | 4 | Angle |
| +0Ch | 4 | Spin, added to the angle on every update and slowed down |
| +10h | 0Ch | Place on the track |
| +1Ch | 0Ch | Movement per update |
| +28h | 0Ch | Place seen from the camera. A depth (+30h) below 1 m is raised to 1 m when the particle is drawn |
| +38h | 4 | x on the screen, float |
| +3Ch | 4 | y on the screen, float |

Proof: `addParticle`, `updateParticles`, `spinParticle`, `setRandomParticleSpin`, `setRandomParticleVelocity`, `setParticleLifetime`, `drawParticles`,
`drawParticle`, `placeRaisedParticleQuad`, `placeParticleQuad`.

## Skid mark

`skidMarks` is the address of 40h records of 1A0h bytes, used in turn.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 0Ch | Place on the track |
| +0Ch | 4 | Number of segments, up to 10h |
| +10h | 18h each | Segments: four corners of three 16-bit numbers, relative to the place, in 1/256 m |
| +190h | 1 each | Texture of each segment, index in `skidMarkTextures` |

Proof: `resetSkidMarks`, `addSkidMark`, `drawSkidMarks`, `transformSkidMarkVertices`.

## Animation slot

`animationSlots`, 32 records of 18h bytes: the recorded movements (`.can` files) that run.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Address of the animation, 0 when the slot is free |
| +4 | 4 | `animationStartStep`: step at which it started, -1 when free |
| +0Ch | 4 | `animationPlayMode`: 2 play once, other values repeat |
| +10h | 4 | `animationFlags`: bit 0 turns the pose by a quarter |

An animation: +4 number of poses and +6 steps for each pose (16 bits each; 6 steps when it is not 1 to 400), then from +8 the
poses of 14h bytes: place (0Ch) and turn (8). The turn is a quaternion: x, y, z and w as 16-bit numbers, 4000h is 1.0.

Proof: `startAnimation`, `stopAnimation`, `getAnimationPose`, `isAnimationPlaying`, `interpolateAnimationPose`,
`getAnimationProgress`, `makeMatrixFromQuaternion`, `interpolateRotationAndPlace`.

## Sound options

10h bytes that describe how `playBankSound` starts a sound.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Number of the sound in its bank |
| +4 | 1 | Bank |
| +5 | 1 | Key, 3Ch normal. One key is 100 cents |
| +6 | 1 | Velocity, 7Fh full |
| +7 | 1 | Left and right, 40h middle |
| +8 | 1 | Volume, 7Fh full |
| +9 | 1 | Pitch, 40h normal |
| +0Ah | 1 | Share of `reverbLevel`, 7Fh full |
| +0Bh | 1 | 1: the direction at +0Ch is used |
| +0Ch | 2 | Direction of the sound |

Proof: `initSoundOptions`, `playSound`, `playBankSound`, `playPatch`, `sub_4A80C4`.

## Sound banks

`gameSoundBanks`, 9 records of 0Ch bytes: 0 car of the player, 1 second car, 2 general sounds, 3 countdown, 4 speech, 5
track,
6 and 7 speech for the winner, 8 rain.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Number of the bank in the sound library |
| +8 | 4 | `gameSoundBankData`: address of the loaded file |

The sound library has its own table, `soundBanks`, 8 bytes each, with the address of the bank at +0 (0 when free) and
the address from which the offsets of the samples are counted at +4.

A bank file:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | 6C4B4E42h ("BNKl") |
| +4 | 1 | Version |
| +6 | 2 | Number of sounds. 80h is assumed for version 0 |
| +8 | 4 | From version 2 on: size of the head |
| +8 or +0Ch | 4 each | Offsets of the sounds, each counted from its own place, 0Ch from version 2 on. They are changed to addresses after loading |

Proof: `loadSoundBank`, `loadRaceSoundBanks`, `freeSoundBanks`, `playOnSoundChannel`, `addSoundBank`, `removeSoundBank`,
`playBankSound`, `prepareBankSounds`, `getSoundBankHeadSize`, `moveSoundBankHead`.

## Sound sample

A sound that is described by a record with the name "TMpl":

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | 6C704D54h ("TMpl") |
| +4 | 1 | Version, has to be 0 |
| +5 | 1 | Bits per sample, 8 or 10h |
| +6 | 1 | Channels, 1 or 2 |
| +7 | 1 | Packing |
| +0Ah | 2 | Samples per second |
| +0Ch | 4 | Length |
| +10h, +14h | 4 each | Two numbers for the mixer, -1 none. That they are the start and end of a loop is not proven |
| +18h | 4 | Offset of the sample, changed to its address after loading |

The other kind, "PT", is a list of fields. A field has its number (1 byte), its length (1 byte; 0FFh: the length follows in 4 bytes)
and its value, big endian. 0FCh has neither length nor value, 0FEh and 0FFh end the list.

| Number | Meaning | Without the field |
|---|---|---|
| 81h | Bits per sample | 10h |
| 82h | Channels | 1 |
| 83h | Packing | 0 |
| 84h | Samples per second | 5622h |
| 85h | Length | 0 |
| 86h, 87h | As +10h and +14h above | -1 |
| 88h | Offset of the sample | |
| 8Ah | Place for the address of the sample | |
| 91h | Number that chooses the resampling, `resamplerChoiceOffset` is added | 0 |
| 92h | Mode of left and right, see [sound voice](#sound-voice) | 0 |

In packing 2, 8 bytes of head are followed by half a byte for each sample. In packing 7 they are followed by 15 bytes for each 28 samples
of a channel.

Proof: `startTmplVoice`, `setTmplSampleAddress`, `startPtVoice`, `setPtSampleAddress`, `writeSilentSamples`.

## Sound channel

`soundChannels`, 24 records of 8 bytes: what the game plays for each purpose.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Handle of the sound, -1 none |
| +4 | 4 | `soundChannelNumbers`: number of the sound in its bank, -1 none |

Proof: `playOnSoundChannel`, `stopSoundChannel`.

## Sound voice

`soundVoices`, 10h records of 60h bytes: the sounds that the sound library mixes.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Handle, the low 5 bits are the number of the voice |
| +8 | 2 | Number of the sound in its bank |
| +0Ah | 1 | Bank |
| +0Ch | 1 | 0 free, 1 plays, 2 set by `sub_4A5678` for a voice whose sound still has other voices in use |
| +0Eh | 1 | Priority: the lowest one is replaced first |
| +0Fh | 1 | Left and right, current value |
| +10h | 2 | Pitch in cents |
| +14h | 4 | Time at which it started |
| +18h | 4 | Change of the volume per tick |
| +1Ch | 4 | Volume to reach, 16.16 |
| +20h | 4 | Volume, 16.16 |
| +24h | 4 | Change of the envelope per tick |
| +28h | 4 | Envelope, 16.16 |
| +30h | 1 | Volume from the velocity |
| +31h | 1 | Resulting volume |
| +32h | 1 | Left and right as the sound itself asks for |
| +33h | 1 | Pitch, 0-7Fh |
| +39h | 1 | Share of the reverb |
| +3Bh | 1 | Number shared by the voices of one sound, 0 none |
| +42h | 2 | Range of the pitch, 0: the pitch has no effect |

The sample of each voice is described in a second table, 10h records of 10h bytes from `voiceSampleRates` on:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 2 | `voiceSampleRates`: samples per second |
| +2 | 1 | `voiceSampleBits`: bits per sample |
| +3 | 1 | `voiceSampleChannels`: channels |
| +4 | 1 | `voiceSampleFormats`: packing |
| +5 | 1 | `voicePanModes`: mode of left and right, 0 or 1 |
| +6 | 1 | 1: left and right (+0Fh of the voice) counts, 0: the direction counts |
| +8 | 1 | Level left, only in mode 1 |
| +9 | 1 | `voiceRightLevels`: level right, only in mode 1 |
| +0Ah | 2 | `voiceAzimuths`: direction of the sound |
| +0Ch | 4 | `voiceSampleLengths`: length, 0 for a stream |

Proof: `sub_4A80C4`, `sub_4A53BC`, `sub_4A8BF0`, `sub_4A5170`, `sub_49E020`, `sub_49DBA8`, `setSoundPan`,
`fadeSoundVolume`, `stopSound`,
`findSoundVoice`, `sub_4A5678`, `startTmplVoice`, `startPtVoice`, `setVoicePan`, `setVoiceAzimuth`, `setVoiceVolume`.

## Sound listener

`soundListeners`, two records of 78h bytes, one for each camera: the cars it hears.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Mode of the camera at the last choice of cars |
| +4 | 4 | Step of that choice. It is made again after 8 steps or when the mode changes |
| +0Ch | 24h | Car sound: the own car |
| +30h | 24h | Car sound: another car nearby |
| +54h | 24h | Car sound: a second other car |

A car sound:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | The car, 0 none |
| +4 | 4 | Distance at the last update, -1 unknown |
| +8 | 4 | Factor of the pitch by the movement (Doppler effect), 16.16 |
| +0Ch | 4 | Change of the distance |
| +10h | 4 | Step of the last update |
| +1Ch | 4 | Sound channel of the engine, -1 none |

Proof: `findCarsToHear`, `getDopplerFactor`, `resetCarSoundSources`, `resetCarSound`, `assignCarSound`, `playOtherCarSounds`.

## Replay

`replay.rpy` is written from `replayFile`, 1E5B4h bytes.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 5B0h | Race settings, copied from `currentRaceType`. When a replay is loaded, the 2Ch bytes from `languageNumber` keep their current values |
| +5B0h | 4 | `replayFileLength`: number of steps |
| +5B4h | 1E000h | `replayData`: packed input |

The input is packed in blocks of 32 steps for a player. A block has four rows: steering, accelerator, brake, buttons. In the
buffer `replayBlock`, 80h bytes for each player, a row has 32 bytes:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 20h | Steering / 4 + 40h |
| +20h | 20h | Accelerator / 8 |
| +40h | 20h | Brake / 8 |
| +60h | 20h | Buttons |

A packed row starts with its length, this byte included. Three or more equal values are stored as 0FFh, number, value; the
others
as they are. A length of 0 where a block should start ends the replay.

Proof: `saveReplay`, `setUpReplay`, `recordInput`, `replayInput`, `packReplayBlock`, `unpackReplayBlock`, `packRunLengths`,
`unpackRunLengths`.

## Network message

The first byte of a message is its type, index in `networkMessageHandlers`.

| Type | Size | Handler | Content |
|---|---|---|---|
| 0 | 60h | `receivePlayerList` | Player list, see below |
| 1 | 0Ch | `receiveRaceSettings` | Race settings, see below |
| 2 | 20h | `receivePlayerSettings` | [Lobby player](#lobby-player) |
| 3 | 4 | `receiveMeetingPoint` | +2 number of the meeting point that the sender has reached (16 bits). 17h ends the game for the receiver |
| 4 | up to 63h | `receiveSettingsPiece` | From +1 the next piece of the race settings that start at `currentRaceType`, 5B0h bytes in all |
| 5 | 6 or 21h | `receiveInput` | Input, see below |
| 7 | 8 | `receivePauseMessage` | +1 what to do (8 bits): 0 pause, 1 go on, 2 start again, 3 leave the race. +4 input step of the pause |
| 8 | 4 | `receiveChatKey` | Key of the chat: +1 slot of the sender, which leads to his number through `networkPlayerNumbers` (8 bits), +2 the key (16 bits) |
| 9 | | `receivePlayerDropStates` | From +2 eight 16-bit numbers for `playerDropState` |

Player list, sent by the host:

| Offset | Size | Meaning |
|---|---|---|
| +1 | 9 each | Names by player number |
| +4Ah | 2 | Number of players |
| +4Ch | 2 | Player number of the receiver |
| +4Eh | 2 each | Player numbers of the host and of its 7 connections, -1 none |
| +5Eh | 1 | `networkPlayersMode` |

Race settings, sent by the host from `raceSettingsMessage`:

| Offset | Size | Meaning |
|---|---|---|
| +1 | 1 | Race type |
| +2 | 1 | Driving style |
| +3 | 1 | Track |
| +4 | 1 | Class of the cars |
| +5 | 1 | Number of laps |
| +6 | 1 | Choice of the number of laps |
| +7 | 1 | Car of the opponent |
| +8 | 1 | Traffic |
| +9 | 1 | Mirrored track |
| +0Ah | 2 | Seed of the random numbers |

Input: a player sends 6 bytes, with his four input bytes from +2. In a game for two players the signed byte +1 is the number of steps
queued from the other player minus the own ones. In a game for up to eight it is the number of queued steps that the race has not
used yet, and the host sends 21h bytes: four input bytes for each player from +1.

Proof: `sendPlayerList`, `findSlotOfNetworkPlayer`, `sendRaceSettings`, `exchangeNetworkSettings`, `waitForAllPlayers`, `shareRaceSettings`,
`sendLocalInput`, `getInputLeadToReport`, `typeChatKey` and the handlers in the table.

## Lobby player

The settings of a player in a network game, 20h bytes: `ownPlayerMessage` is the message of this computer, `lobbyPlayers` has eight
records with the last message of each player.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 1 | 2, the type of the message |
| +4 | 4 | Slot of the player |
| +8 | 1 | 1 when the player is ready |
| +9 | 9 | Name |
| +12h | 1 | Car |
| +13h | 1 | Transmission: 0 manual, 1 automatic |
| +14h | 1 | Colour of the car |
| +15h | 1 | 1: the steering takes effect gradually |
| +16h | 1 | 1: the accelerator moves by up to 10h per step instead of 18h |
| +17h | 1 | 1: the brake takes effect gradually |
| +18h | 1 | Downforce at the front |
| +19h | 1 | Downforce at the rear |
| +1Ah | 1 | Sensitivity of the steering |
| +1Bh | 1 | Brake bias |
| +1Ch | 1 | Gear ratios |

Proof: `sendPlayerSettings`, `receivePlayerSettings`, `drawNetworkPlayers`, `startNetworkRaceWhenReady`.

## Connection

68h bytes. `connections` has seven of them for the other computers; on a computer that is not the host the first one leads to the host.

| Offset | Size | Meaning |
|---|---|---|
| +4 | 4 | 0 not connected. With TCP 1, in the packet layer the updates left until the connection counts as lost |
| +0Ch | 4 | Address of the driver, `tcpConnectionDriver` or `packetConnectionDriver`: +0 kind, then the routines +4 open, +8 send, +0Ch update, +10h close |
| +10h | 4 | Data of the driver: [TCP send buffer](#tcp-listener) or [packet layer record](#packet-layer) |
| +14h | 4 | Routine asked while the connection is being opened. Another result than 0 ends the wait |
| +18h | 4 | Routine for a lost connection |
| +1Ch | 4 | Routine called when +4 has run out, its result is the new +4. 0 none |
| +20h | 4 | Routine for a received message. It returns 0 when it does not take the message |
| +24h | 4 | Packet layer: updates until a confirmation is sent alone, first value of +2Ch of its record. `setUpConnection` sets this field and the next two to a quarter of `ticksPerSecond` |
| +28h | 4 | Packet layer: updates until a request to send a packet again is repeated |
| +2Ch | 4 | Packet layer: updates until a data packet is sent again |
| +30h | 14h | TCP: address of the other side |
| +44h | 4 | TCP: socket, -1 none |
| +48h | 4 | [Session](#network-session) |

Proof: `setConnectionCallbacks`, `openTcpConnection`, `closeTcpConnection`, `dropTcpConnection`, `receiveTcpPacket`, `addTcpConnectionToSelect`,
`openPacketConnection`, `updatePacketConnection`, `dropPacketConnection`, `getPacketConfirmation`, `sendControlPacket`, `sendDataPacket`,
`runTcpListener`, `sub_48A188`, `setUpConnection`.

## Network session

`networkSessionRecord`, 0ACh bytes: the network game that this computer has created or joined.

| Offset | Size | Meaning |
|---|---|---|
| +4 | 4 | Address of the session routines, for example `tcpSessionDriver` |
| +8 | 4 | [Network service](#network-service) |
| +0Ch | 4 | [Listener](#tcp-listener) |
| +10h | 4 | Routine asked whether a caller may stay |
| +14h | 4 | Routine asked whether a player may join the game, 0 none |
| +1Ch | 14h | Address of the game, which is that of its host |
| +44h | 33h | Text given when the session was opened |
| +78h | 13h | Name of the player |
| +8Ch | 10h | Number of the program (`networkGameGuid`), sent with every request |
| +9Ch | 4 | 1 while the session is open |
| +0A0h | 4 | Not 0 once a game is created or joined, 0 again after leaving it |
| +0A4h | 4 | The same |

The session routines:

| Offset | Size | Meaning |
|---|---|---|
| +4 | 4 | Routine: report the services to the callback of `sub_48B02C`, 0 none |
| +8 | 4 | Routine: open a session |
| +0Ch | 4 | Routine: close it |
| +10h | 4 | Routine: list the games |
| +14h | 4 | Routine: join a game |
| +1Ch | 4 | Routine: create a game |
| +24h | 4 | Routine: with edx = 0 close the game to new players, with 1 end it |
| +28h | 4 | Routine: open the game to new players |
| +2Ch | 4 | Routine: leave the game |
| +34h | 4 | Routine: a player has left |
| +38h | 4 | Routine: connect |

Proof: `sub_48B0B4`, `sub_48B1FC`, `sub_48B238`, `sub_48B244`, `sub_48B25C`, `sub_48B274`, `sub_48B280`, `sub_48B28C`, `sub_48B2C0`, `sub_48B2CC`,
`sub_48E2C8`, `sub_48E350`, `sub_48E438`, `sub_48E5A0`, `sub_48E75C`, `sub_48E844`, `askForHostAddress`, `joinNetworkGame`, `createNetworkGame`,
`listNetworkGames`.

## Network game

The description of the own game, `networkGameDescription`, 34h bytes: +0 name of the host, +30h highest number of players (8 or 2, 4
bytes).

The games found in a search, up to 20 records of 40h bytes at `foundNetworkGames`:

| Offset | Size | Meaning |
|---|---|---|
| +0 | | Name, ending with 0 |
| +1Ch | 10h | Four numbers from +20h of its description |
| +2Ch | 14h | Address of the host |

The computers that want to join, `joinRequests`, a ring of 6 records of 1Dh bytes:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 9 | Name of the player |
| +9 | 14h | Address |

Proof: `createNetworkGame`, `addFoundNetworkGame`, `listNetworkGames`, `addJoinRequest`, `takeJoinRequest`, `updateNetworkPlayers`, `sub_48E5A0`.

## Network service

`tcpService` and up to 8 addresses in `networkServices`.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Address of the name |
| +4 | 10h | Number of the service (GUID) |
| +14h | 4 | Routine: start |
| +18h | 4 | Routine: stop |
| +1Ch | 4 | Routine: open a listener |
| +20h | 4 | Routine: close a listener |
| +38h | 4 | Routine: turn the name of a computer into an address |
| +3Ch | 4 | Routine: compare two addresses |
| +40h | 4 | Routine: get the own address |

The menu chooses from a list of its own, `networkServiceList`, up to 10 records of 24h bytes:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 0Fh | Name |
| +0Fh | 1 | 0 for the own TCP, 1 for a service reported by `sub_48B02C` |
| +10h | 10h | Number of the service (GUID) |

Proof: `registerTcpService`, `openTcpListener`, `closeTcpListener`, `resolveTcpAddress`, `getTcpListenerAddress`, `sub_48E2C8`, `sub_48E350`,
`sub_48B2F0`, `sub_48B2FC`, `buildNetworkServiceList`, `addNetworkServiceEntry`.

## TCP listener

44h bytes. Its thread accepts callers and receives for all TCP connections.

| Offset | Size | Meaning |
|---|---|---|
| +4 | 14h | Record of the thread |
| +18h | 4 | Socket that listens |
| +1Ch | 4 | Accepted socket that waits to be taken, -1 none |
| +20h | 10h | Address of that caller |
| +34h | 4 | `tickCount` after which the accepted socket is closed, 4 seconds later |
| +38h | 4 | Connection that `openTcpConnection` is opening, 0 none |
| +3Ch | 4 | Session |
| +42h | 1 | 1: the thread has to end |
| +43h | 1 | 1 while the thread runs |

The send buffer at +10h of a TCP connection:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | 1 when `openTcpConnection` has allocated it, so that it must be freed |
| +4 | 2 | Largest size of the data |
| +6 | 2 | Bytes still to be sent |
| +8 | 4 | Address of them |
| +0Ch | 2 | Length of the data, high byte first |
| +0Eh | | Data |

Proof: `openTcpListener`, `closeTcpListener`, `runTcpListener`, `openTcpConnection`, `closeTcpConnection`, `sendTcpPacket`,
`sendRestOfTcpPacket`.

## Packet layer

Keeps the packets of a connection in order and sends lost ones again. Its record is at +10h of the connection, 0B0h bytes, the buffers
follow.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Connection |
| +4 | 4 | Address of the link routines |
| +8 | 4 | Largest size of the data |
| +0Ch | 1 | 1 when `openPacketConnection` has allocated it, so that it must be freed |
| +0Dh | 1 | Number for the log of the packets |
| +0Eh | 1 | 1 when a gap was looked for since the last data packet |
| +10h | 4 | Valid packets received |
| +14h | 4 | Critical section |
| +18h | 4 | Control packet |
| +1Ch | 4 | Receive buffer |
| +20h | 4 | Its size |
| +24h | 4 | Bytes in it |
| +28h | 4 | Number of pieces that were no valid packet, in the last call of `receivePackets` |
| +2Ch | 4 | Updates until a confirmation is sent alone |
| +30h | 4 | Number of the next packet to send, from 1 |
| +34h | 4 | Highest number that the other side has confirmed |
| +38h | 1Ch | [Linked list](#linked-list) of free send packets |
| +54h | 1Ch | Sent packets that are not confirmed |
| +70h | 4 | Number of the next packet to hand over, from 1 |
| +74h | 4 | Next number that a receive buffer will wait for |
| +78h | 1Ch | Free receive buffers, each with the number it waits for |
| +94h | 1Ch | Received packets that are not handed over yet |

A packet in these lists. The bytes from +0Ch on are sent:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Next packet in the list |
| +4 | 4 | Number |
| +8 | 4 | Updates until it is sent or sent again. Below 0 new, 0 due |
| +0Ch | 1 | 0FEh |
| +0Dh | 1 | Length of the data, 0 in a control packet |
| +0Eh | 1 | With data the low 7 bits of the number. Without: up to 7Fh the number to send again, 0FBh only a confirmation, 0FFh the end |
| +0Fh | 1 | Low 7 bits of the last number received without a gap |
| +10h | 2 | Checksum, high byte first |
| +12h | | Data |

The link routines: +0 connect, +4 disconnect, +8 is connected, +0Ch bytes that can be sent now, +10h is there something to read, +14h
read, +18h write. Then +1Ch largest packet (16 bits, 0 no limit), +1Eh smallest size of the data and +1Fh 1 when the link keeps packets
apart (both 8 bits).

Proof: `openPacketConnection`, `closePacketConnection`, `updatePacketConnection`, `sendReliablePacket`, `fillDataPacket`, `sendDataPacket`,
`sendControlPacket`, `getPacketConfirmation`, `confirmSentPackets`, `receivePackets`, `readPacketsFromLink`, `parseReceivedPacket`,
`setPacketChecksum`.
