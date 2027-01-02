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
| +100h | 4 | Cosine between the up axis of the car (+0D0h) and the normal of the ground under it, 16.16: 1.0 stands upright, below 0 on the roof |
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
| +2E4h | 4 | Steering in effect: follows +2E0h, 0 after the finish. Of an opponent the angle of the front wheels (`opponents.cpp`), 0 in the original |
| +2E8h | 4 | Set to 30h when the car is put back on the road, goes down by 1 per step |
| +2ECh | 4 | Address of the [car specs](#car-specs) |
| +2F0h | 4 | Engine speed in revolutions per minute |
| +2F4h | 4 | State of a slide: 0 none, otherwise 1 to 5, the sign gives the side. In arcade driving the size is the index in the tables of `arcadeSlideTurnTables` |
| +324h | 8 | Two numbers, the slip of a nearby computer car: in control the sideways speed above `skidSidewaysSpeed`, out of control the whole speed from 15 m/s on, otherwise 0. Opponents also get it in fast bends and when braking hard (`opponents.cpp`) |
| +568h | 4 each | Trees of [transform nodes](#transform-node) for three levels of detail |
| +590h | 4 | Number of contact sounds that follow |
| +594h | 18h each | Contact sounds of this step, six numbers as given to `addContactSound`. The second (+4) is the sound channel, the fifth (+10h) the strength |
| +60Ch | 4 | Colour, index in `mapCarColors` and in the table of the [car colours](#car-colour) |
| +614h | 4 | Number of the palette, low 8 bits |
| +628h | 4 | Number of the car model from `unusedCarModelNumbers`, 1 to 3. Only copied from car to car, nothing uses it |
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
`addPersonalHistoryEntry`, `rankNetworkKnockoutResults`, `applyGravityAndRoadContact`, `updateArcadeSteering`, `updateArcadeEngineAndBrakes`, `buildCarModel`.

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
| +408h | 0E0h | Acceleration for each m/s of speed, 2 bytes each, 8.8 |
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
`carSetups`, the others records of 54h bytes from `looseObjectSetups`. Of the fields in the table only
+0 to +0Ch are proven for both. For a loose object, `loadLooseObjects` sets +4 to 10h and +8 and +0Ch to 0. Behind them its record has +40h track point, +44h
place (x, y and z, 4 bytes each) and +50h angle, read from a file of the track.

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
`updateSimulationCarPhysics`, `loadLooseObjects`.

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

## Race settings

A block of variables of 5B0h bytes from `currentRaceType` on. The list above fills most of them. The block is copied as a whole into a
[replay](#replay) and sent in a network game.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | `currentRaceType`: 0 single race, 1 tournament, 2 knockout |
| +4 | 4 | `lapCount` |
| +8 | 4 | `raceSkillLevel`: 0 beginner, 1 advanced |
| +0Ch | 4 | `arcadeDriving`: 0 simulation, 1 wild or arcade |
| +10h | 4 | `playMode`: 0 single player, 1 split screen, 2 and above network play |
| +14h | 4 | `localRacer` |
| +18h | 4 | `catchUpOption` |
| +1Ch | 4 | `raceKind`: 0 race, 2 saved replay |
| +20h, +21h | 1 each | `activeCheats` and `activeCheatsHigh`, one bit each |
| +24h | 4 | `trackFileNumber` |
| +28h | 4 | `unusedRaceSetting0B` |
| +2Ch | 4 | `raceRandomSeed` |
| +30h | 4 | `trackBackwards` |
| +34h | 4 | `trackMirrored` |
| +38h | 4 | `wildDriving` |
| +3Ch | 4 | `languageNumber` |
| +40h | 4 | `metricUnits` |
| +44h | 4 | `startingBestLapTime` |
| +48h | 4 | `raceWorldViewSize` |
| +4Ch | 4 | `raceWorldViewShift` |
| +50h | 4 | `raceCarShineOff`: not 0, no car gets the shine unless `detailLevel` is 0. Nothing sets it |
| +54h | 4 | `unusedRaceSettingAfterShine`: nothing refers to it |
| +58h | 4 | `raceHorizonHidden` |
| +5Ch, +60h | 4 each | `unusedRaceSetting1A` and `unusedRaceSetting1B` |
| +64h | 4 | `raceInteractiveMusic`, never read |
| +68h | 4 | `drivenCarCount` |
| +6Ch | 4 | `playerCount` |
| +70h | 4 | `computerRacerCount` |
| +74h | 4 | `raceOpponentCar`, never read |
| +78h | 40h each | `carSetups`, see [car setup](#car-setup) |

Proof: `applyRaceSettings`, `buildRaceSettingsList`, `saveReplay`, `assignCarDetail`, and the order of the definitions.

## Settings

The settings as they stand in `config.dat`, 2ACh bytes from `settingsBlock` + 2 on. Most fields have a variable of their own. Proven by
their offset are those that `copyTournamentSettings` copies, 1 byte each. The
offsets of `displayModeStored`, `detailLevel`, `displayMode` and `serialPortSetting` follow from the order of the definitions.

| Offset | Size | Meaning |
|---|---|---|
| +9 | 1 | `gameType`: 0 one player, 1 split screen, 2 network |
| +0Ah | 1 | `raceType`: 0 single race, 1 tournament, 2 knockout |
| +0Bh | 1 | `drivingStyle`: 0 simulation, 1 wild, 2 arcade |
| +10h | 1 | `selectedTrack`: index of the track in the menus |
| +11h | 1 | `displayModeStored`: 1 when +131h holds a display mode. Otherwise the file is older and has the detail of the cars there |
| +1Fh | 1 | `selectedCarOne`: car of player one |
| +20h | 1 | `transmissionOne`: 0 manual, 1 automatic |
| +21h | 1 each | `carColorsOne`: colour of each car of player one |
| +5Ah | 1 | `speedUnit` |
| +130h | 1 | `detailLevel` |
| +131h | 1 | `displayMode`: 0 integer, 1 bilinear, 2 4:3, 3 any aspect |
| +1A4h | 1 | `serialPortSetting`: serial port for a game over a cable, 3 by default. The code that opened the port is gone |

Proof: `copyTournamentSettings`, `loadSettings`, `setDefaultSettings`.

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
| +70h | 4 | `unusedViewShift`: third number given to `drawView`, nothing reads it. All calls of `drawView` give 0 for it, for +68h and for +6Ch |

The rectangles of the views on the screen start at `viewRectangleX`, 8 bytes each: x, y, width and height as 16-bit numbers.
Four of them, in the order of the kinds, belong to player 1, the next four to player 2.

Proof: `drawView`, `setUpView`, `placeViewCamera`, `transformModel`, `drawParticles`, `setViewClipWindow`,
`setViewProjection`,
`setViewRectangle`, `getViewRectangle`.

## Car in the view

What `selectVisibleCars` works out about each car for the view being drawn. The records start at `carViewDistance`, 20h bytes for each of 16 cars, in
the order of `allCars`. Distances are 16.16.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | `carViewDistance`: rough distance from the camera on the ground, only written |
| +4 | 4 | `carEdgeTestFirst`: vector from the camera to the car times +44h to +4Ch of the [view](#view), for the test against the edges of the view |
| +8 | 4 | `carEdgeTestSecond`: the same with +50h to +58h |
| +0Ch | 4 | `carViewDepth`: distance along the viewing direction |
| +10h | 4 | `carDetail`: -1 not drawn, 0 the best model, 1, 2 the simplest |
| +14h | 4 | `unusedCarDepthNumber`: 8 for a depth up to 110 m, 9 beyond. Not set when `detailLevel` is 0 |
| +18h | 4 | `carNearCamera`: 1 when the car is so near that it is kept without the test against the edges |
| +1Ch | 4 | `carShineWanted`: 1 when the car is to be drawn a second time with the light texture |

Proof: `selectVisibleCars`, `assignCarDetail`, `drawCar`.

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
| +54h | 80h | `cameraGroundPlace`: [place on the ground](#place-on-the-ground) of the camera, so +60h (`cameraGroundTrackPoint`) is its track point |
| +0D4h | 4 | `cameraTracksidePlace`: last trackside place used, -1 none |
| +0D8h | 4 | `cameraFlybyStarted`: 1 once the camera before the start has begun |
| +0DCh | 4 | `cameraAnimationNumber`: animation that moves the camera before the start or after the finish |
| +0E0h | 4 | `cameraAnimationSlot`: [animation slot](#animation-slot) of it, -1 none |
| +0E4h | 4 | `cameraFinishSeen`: 1 once the camera has changed to mode 0Ch |
| +0E8h | 4 | `cameraOrbitWaitSteps`: updates of the camera of mode 4 since it last turned. At every third one +0ECh goes up by 1 |
| +0ECh | 4 | `cameraOrbitAngle`: angle of the cameras that circle around the car |
| +0F0h | 4 | `unusedCameraFlag`: 0 in the modes 0, 1, 8 and 0Bh, 1 in the others. Nothing reads it |
| +0F4h | 4 | `cameraKeptInBounds`: not 0 when the camera is kept inside the walls and, except in modes 0 and 1, above the ground |
| +0F8h | 4 | `cameraRecoveryWrongWay`: 1 when the car faced the wrong way (its +288h above 0) as +108h was set, otherwise 0 |
| +0FCh | 4 | `cameraSlowFollowSteps`: steps left in which the chase camera goes only 0.1 of the way to its place per step instead of 0.2. Set to 32h. Mode 3 counts it down too, but always uses 0.1 |
| +100h | 4 | `cameraTiltsWithCar`: 0 no, 1 the camera follows the tilt of the car more, 2 less |
| +104h | 4 | `cameraAimsAtTarget`: not 0 when the camera is turned to the target car |
| +108h | 4 | `cameraRecoverySteps`: set to 64h when the car stands at a steep angle, for `updateCameraCrashRecovery` |
| +10Ch | 4 | `tracksideCameraZooms`: not 0 when the trackside camera zooms in on a target more than 6 m away. 1 at the start, bit 0 changes at every new place beside the road |

Proof: `initCameras`, `updateCameras`, `setCameraMode`, `placeViewCamera`, `keepCameraInsideWalls`, `keepCameraAboveGround`,
`aimCameraAtTargetCar`, `tiltCameraInCar`, `updateCameraOrbit`, `updateCameraChase`, `updateCameraTrackside`,
`updateCameraFlyby`, `updateCameraNearChase`, `updateCameraCrashRecovery`, `updateCameraPauseOrbit`.

## Automatic replay camera

`replayAutoCamera`, 14h bytes per player.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | `replayAutoCamera`: not 0 when the cameras change by themselves |
| +4 | 4 | `replayCutStep`: `stepCounter` at the last cut, minus 200h |
| +8 | 4 | Only set to 0 |
| +0Ch | 4 | `replayAutoCameraIndex`: index in `replayAutoCameraModes`, 0 to 5 |
| +10h | 4 | `replayCutWaiting`: 1 when the time of a camera of mode 5 or 6 is over and the cut waits |

Proof: `updateReplayAutoCamera`, `cutToReplayCamera`, `replayInput`, `handleReplayControls`, `resetReplay`.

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
| +98h | 4 | Address of 24h bytes of memory for the view. `initTrackView` sets their +1Ch and +20h to 0, there is no other use |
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

The entries of the road markings (type 9) are points along a line, 4 bytes each. A marking goes from a point to the next one:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 1 | Vertex of the chunk |
| +1 | 1 | Track point, counted from the first one of the chunk |
| +2 | 1 | Kind of the [marking](#road-marking) that starts here, 0FFh none |
| +3 | 1 | Polygon of the chunk that gives the light. A marking takes its light from the polygons of both its points |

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
`clippedVertexX` on, for the new corners of polygons that are cut, and the vertices of `drawQuads` have only this part. The two ends of a
line for `submitLine` have it too: the four bytes of the colour are blue, green, red, alpha in memory.

Proof: `transformVertices`, `transformSkidMarkVertices`, `drawLitQuad`, `drawTintedQuad`, `addModelPolygons`,
`projectRaisedPoints`, `clipPolygon`, `clipUntexturedPolygon`, `submitTriangle`, `drawQuads`, `setClipLimits`, `shadeShinyCarVertices`, `submitLine`.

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

## Graphics card texture

28h bytes, made by `createTexture`. +14h of the [texture record](#texture-record) is its address.

| Offset | Size | Meaning |
|---|---|---|
| +0Ch | 4 | Format for Glide |
| +14h | 4 | First argument of `createTexture`, width |
| +18h | 4 | Second argument, height |
| +1Ch | 4 | Address in the memory of the card |
| +20h | 4 | Third argument of `grTexSource`, always 3 |
| +24h | 4 | Texture made before this one, 0 none |

Proof: `createTexture`, `selectCardTexture`, `freeAllTextures`.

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
`mapTrackLines` has 513 of them for the map: four for each of 128 points of the track, then `mapStartLine`.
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
`drawLensSplats`, `pixelToRgb`, `prepareMapTrack` and the routines in the table of types.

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

## Saved HUD settings

`hudcon.dat` has the 98h bytes from `hudSplitScreen` on, 4 bytes for each field. `setUpHud` takes only +0Ch, +1Ch, +3Ch, +40h and +80h from the
file, the other fields are the values that stood there when the file was written.

| Offset | Meaning |
|---|---|
| +0 | `hudSplitScreen`: 1 in split screen |
| +0Ch, +10h | `mapShown` for each player |
| +18h | `hudRivalCar` |
| +1Ch | `chosenCameraMode` |
| +20h | `hudMessage` |
| +24h | `hudMessageArgument`: text |
| +30h | `hudSpeedFactor` |
| +34h | `hudBestLapFlashes` |
| +38h | `hudLastLapFlashes` |
| +3Ch, +40h | `instrumentsShown` for each player |
| +44h | `unusedHudField`, always set to 0 |
| +48h, +4Ch | `wrongWayState` for each player |
| +50h | `hudLapTime` |
| +54h | `hudLap` |
| +58h | `hudLapCount` |
| +5Ch | `hudRpm` |
| +60h | `hudMaxRpm` |
| +64h | `hudGear` |
| +68h | `hudSpeed` |
| +6Ch | `hudTopSpeed` |
| +70h | `hudPosition` |
| +74h | `hudCarCount` |
| +78h | `hudBestLapTime` |
| +80h | `mirrorShown` |
| +88h | `dashboardCar` |
| +8Ch | `hudSteering`, from +2E4h of the car. This field and the next two are written and never used |
| +90h | `hudForwardAcceleration`, from +2ACh of the car |
| +94h | `hudSidewaysAcceleration`, from +2A4h of the car |

Proof: `setUpHud`, `updateHudValues`, `getCarInstrumentValues`, and the order of the definitions.

## Road marking

A polygon of a marking on the road, 1Ch bytes, that is cut into strips.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Kind, 0 to 9. 5 to 9 are the same shapes as 0 to 4 with other pictures |
| +4 | 4 | Light of the corners, goes to +20h of the drawing list entry |
| +8 | 4 | `roadMarkingFlags`: x + z of a vertex of the chunk at the marking. Only the bits with the values 2 and 4 count, they choose the picture, so a place always has the same one |
| +0Ch | 10h | Addresses of the four [transformed vertices](#transformed-vertex) |

| Kind | Routine | Strips |
|---|---|---|
| 0, 5 | `addMarkingCentreStrip` | One in the middle |
| 1, 6 | `addMarkingShortCentreStrip` | One in the middle over half the length |
| 2, 7 | `addMarkingSideStrips` | One on each side |
| 3, 8 | `addFullAndHalfMarking` | One on each side, the second over half the length |
| 4, 9 | `addMarkingShortFirstStrip` | One on each side, the first over half the length |

Proof: `addRoadMarkings`, `transformRoadMarkings` and the routines in the table of kinds.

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
| +1Eh | 1 | 1 or 2: number of a screen buffer. 0FFh: made by `initDrawBuffer`. `lockDrawBuffer` treats 0 like 0FFh |
| +20h | 4 | Address from which the row offsets count. In a buffer of `allocateDrawBufferBlock` the head of the shape with the pixels, in others the pixels themselves |
| +28h | 4 | Bytes per row |
| +2Ch | 4 | Address of a table: offset of each row from +20h |
| +30h | 4 | Address of a table: offset of each column in a row |
| +34h | 4 | Surface object, 0 none |

In a buffer of `allocateDrawBufferBlock` the head of its [shape](#shape) follows at +38h (10h bytes) and the pixels at +48h.

The 8 bytes before a table of rows or columns hold its length in entries (-8) and the number of its users (-4), 0 when the table is free.

Proof: `allocateDrawBufferBlock`, `freeDrawBuffer`, `switchDrawBuffer`, `lockDrawBuffer`, `setClipRectangle`, `blitShape`,
`releaseRowTable`,
`lockScreenDrawBuffer`, `setUpScreenDrawBuffer`, `initDrawBuffer`, `acquireRowTable`.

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
| +1 | 3 | Offset from the start of this record to the next one of its chain, signed, 0 none. The chain holds for example the palette or points |
| +4 | 2 | Width |
| +6 | 2 | Height |
| +8 | 2 | x of the hot spot |
| +0Ah | 2 | y of the hot spot |
| +0Ch | 2 | x of its own place on the screen, signed, low 12 bits |
| +0Eh | 2 | y of its own place on the screen, signed, low 12 bits |
| +10h | | Pixels. A row has whole bytes, for types 40h to 4Fh an even number of them |

Bits per pixel by type, from `shapeTypeBits`:

| Bits | Types |
|---|---|
| 1 | 79h |
| 4 | 40h, 7Ah |
| 8 | 41h, 7Bh |
| 15 | 2Dh, 42h, 7Eh |
| 16 | 29h, 6Dh, 78h |
| 24 | 22h, 24h, 43h, 7Fh |
| 32 | 2Ah, 2Ch, 2Eh, 7Dh |

Type 6Dh has 4 bits each for alpha, red, green and blue. Type 2Ch has the alpha in the top byte and 5, 6 and 5 bits for red, green and blue in the
low word. Types 23h (not in the table) and 42h have 5 bits each with red and blue exchanged. Palettes of the types 22h and 24h have
3 bytes for each colour, red first, in type 22h with 6 bits for each part.

A record of type 7Ch in the chain has points from +8 on: x and y, 4 bytes each.

Proof: `copyShapeByHotSpot`, `copyShapeAtOwnPosition`, `grabShape`, `blitShape`, `convertShape565To1555`, `drawSmallShape`,
`getShapeRowBytes`, `findShapePalette`, `findShapePoints`, `setHudPlacesFromShape`, `convertRow32To4444`, `convertRow4444To32`, `convertRow32ToAlpha565`, `convertRowAlpha565To32`, `swapRedBlueRow555`,
`getShapePalette32`, `convertPalette18To32`, `convertPalette24To32`.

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

## Font state

`currentFontState`, 2Dh numbers of 4 bytes that describe the chosen font and its colours.

| Offset | Size | Meaning |
|---|---|---|
| +4, +8 | 4 each | `textX`, `textY`: place of the next text |
| +0Ch, +10h | 4 each | `fontOriginX`, `fontOriginY`: +10h and +11h of the font |
| +14h | 4 | `fontBitsPerPixel` |
| +18h | 4 | `fontBlendingOn`, set to 1 |
| +1Ch, +20h | 4 each | `fontLineHeightPartOne`, `fontLineHeightPartTwo`: +12h and +13h of the font |
| +24h | 4 | `fontLineHeight`: their sum |
| +28h | 4 | `unusedFontLineHeight`: the same number again |
| +2Ch, +30h | 4 each | `fontTextColor`, `fontBackgroundColor` |
| +34h | 4 each | `fontShades`: 16 colours from the background to the text |
| +74h | 4 | `fontCharacterCount` |
| +78h | 4 | `fontShapeRowBytes` |
| +7Ch | 4 | `unusedFontNumber`: always 64h |
| +80h | 4 | `currentFontFile`: address of the font |
| +84h | 4 | `fontCharacters` |
| +88h | 4 | `fontShape` |
| +0A0h | 4 | `textCharacterReader`: routine that takes the next character of a text |
| +0A4h | 4 | `characterOffsetHook`, set to 0 |
| +0ACh | 4 | `kerningPairs`, set to 0 |
| +0B0h | 4 | `copyFontShades`, set to 0 |

Proof: `selectFont`.

## Font blending

`fontBlendColors` is the address of 1040h bytes for the edges of characters.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 each | 16 shades of the colour of the text: blue, green, red, alpha. The colours are already multiplied by the alpha |
| +40h | 1000h | Only with up to 8 bits per pixel: number of the resulting colour of the palette, at shade * 100h + colour of the background |

Proof: `buildFontBlendColors`, `buildPaletteBlendTable`, `blendNibblesTo8BitPixels`.

## Menu

For example `mainMenu` and `trackMenu`.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Address of the name of the art file, 0 when the menu loads none |
| +4 | 4 | Address of the name of the shape behind the menu |
| +8 | 2 | Number of the menu, index in `menuRunners` |
| +0Ah | 2 | Selected item, 64h none |
| +0Ch | 4 each | Addresses of the items, 0 at the end |

For the mouse, `setUpMenuMouse` works out a rectangle for each item that can be chosen, `menuMouseAreaCount` in all. They stand in five arrays of
28h numbers of 16 bits, one behind the other: `menuMouseAreaBottoms`, `menuMouseAreaItems` (number of the item), `menuMouseAreaRights`,
`menuMouseAreaLefts` and `menuMouseAreaTops`. The last four start 2 bytes behind their label.

Proof: `openMenu`, `runMenus`, `handleMenuKey`, `drawMenuItems`, `skipDisabledMenuItem`, `movePointerToSelectedItem`,
`runPlainMenu`, `drawNetworkRaceMenu`, `setUpMenuMouse`, `selectMenuItemUnderMouse`.

## Menu item

An item with a text (14h bytes):

| Offset | Size | Meaning |
|---|---|---|
| +0 | 1 | 2; with 0 the text is drawn but cannot be selected |
| +2 | 2 | Number of the text |
| +4 | 4 | What Enter does: address of the next menu, 0 stay, -1 back with the settings kept, -2 back with the old settings, -3 leave the menus, -4 end the knockout and leave the menus |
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

`sampleControls` turns the bindings of a player into an input packet of 4 bytes: +0 steering (signed), +1 accelerator, +2 brake, +3 one bit for each
of the 8 buttons. `localInputPacket` has the one of player 1, `secondLocalInputPacket` behind it the one of player 2 in split screen.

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

Proof: `prepareAxisControl`, `prepareButtonControl`, `pollJoysticks`, `calibrateAxisControl`, `addFoundJoystick`, `getJoystickFeatures`.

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

The description that `addForceEffect` makes an effect from (edx): +0 kind (1 byte), +4 type specific part (30h bytes), +34h
duration in ms (0FFFFFFh without end), +38h gain, +3Ch axes (1 byte: 0 X, 1 Y, else both, a steering wheel always X),
+3Dh trigger button (1 byte, -1 none), +40h repeat interval, +44h direction in degrees.

Proof: `addForceEffect`, `setForceEffectParameters`, `startForceEffect`, `stopForceEffect`, `stopAllForceEffects`.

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
| +0 | 4 | DirectDraw object, 0 none |
| +10h | 4 | `gameWindowMemory`: memory that is freed with the object |
| +1Ch | 4 | Bits per pixel. The palette is used only up to 8 |
| +24h | 4 | Palette object of DirectDraw, 0 none |
| +30h | 400h | 256 colours: red, green, blue and an unused byte each |
| +430h | 2 | First changed colour, 100h none |
| +432h | 2 | Last changed colour, -1 none |
| +43Ch | 4 | Locked surface, 0 none |
| +440h | 4 | Address of its pixels |
| +444h | 4 | Surface. In mode 0 (+45Dh) the one in which the window has the place +464h, +468h |
| +448h | 4 | Another surface, released together with it |
| +44Ch | 4 | [Draw buffer](#draw-buffer), freed together with the surfaces |
| +450h | 4 | Another one |
| +454h | 4 | `gameWindowHandle`: handle of the window, 0 without one |
| +45Dh | 1 | Mode given to `openGameWindow` |
| +464h | 4 | x of the window in the surface +444h |
| +468h | 4 | y of the window in it |
| +474h | 4 | `gameWindowActive`: set to 1 when the window is opened or gets the focus. Nothing clears it |

Nothing in this version creates the DirectDraw objects.

Proof: `openGameWindow`, `runGameWindowThread`, `handleWindowDestroyed`, `handleFocusGained`, `releaseWindowSurfaces`, `releaseWindowDirectDraw`, `sendWindowPalette`,
`lockWindowSurface`, `unlockWindowSurface`, `showPalette`.

## Memory pool

`memoryPools`, 16 records of 18h bytes. Bits 8-11 of the flags of an allocation choose the pool.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | First block, a marker with the name "LOW" |
| +4 | 4 | Last block, a marker with the name "HIGH" |
| +8 | 4 | Alignment of the blocks, minus 1 |
| +0Ch | 4 | Alignment minus 1 for allocations with the flag 40h |
| +10h | 4 | Flags of the pool in which `reclaimMemoryBlock` searches next. Always 0 in the game: there is no next pool, and `makeRoomInPool` lets `dropMemoryBlock` drop a block when the pool is full. With another value it would copy a block to another place of the same pool |
| +14h | 4 | Guard bytes behind each block, 0 or 4 |

Proof: `initMemoryPool`, `allocateFromPool`, `findMemoryBlock`, `getLargestFreePiece`, `makeRoomInPool`, `reclaimMemoryBlock`.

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

Proof: `allocateFromPool`, `releaseMemoryBlock`, `initMemoryPool`, `initBlockRecords`, `findMemoryBlock`, `writeBlockGuard`,
`makeRoomInPool`, `dropMemoryBlock`.

## Guarded memory

Memory of `allocateGuardedMemory`, checked when it is freed. The offsets count from the address that the caller gets.

| Offset | Size | Meaning |
|---|---|---|
| -8 | 4 | "GMEM", "GFRE" after it was freed |
| -4 | 4 | Size asked for |
| size | 4 | "GEND" |

Proof: `allocateGuardedMemory`, `freeGuardedMemory`.

## Critical section

18h bytes. In use it is a CRITICAL_SECTION of Windows. Unused ones are in the list `freeCriticalSections`:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Next unused one |
| +4 | 4 | 46524545h ("FREE") |

Proof: `createCriticalSection`, `deleteCriticalSection`, `addFreeCriticalSections`.

## Semaphore

A lock of the C runtime that a thread can enter more than once, 10h bytes. Nothing in the game uses it.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Critical section |
| +4 | 4 | 1 once that is set up |
| +8 | 4 | Number of the thread that is inside, 0 none |
| +0Ch | 4 | How often it has entered |

Proof: `accessSemaphore`, `releaseSemaphore`.

## Linked list

1Ch bytes. The entries have the address of the next entry at +0.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Number of entries |
| +4 | 4 | Bit 0 is set by every change. `visitListEntries` clears it before it walks through the list, stops when it is set again, and puts the old value back with OR |
| +8 | 4 | First entry |
| +0Ch | 4 | Last entry |
| +10h | 4 | Routine that returns the sort key of an entry |
| +14h | 4 | Argument for that routine |
| +18h | 4 | Critical section that protects the list |

Proof: `initLinkedList`, `addToListHead`, `takeListHead`, `takeListTail`, `insertSortedInList`, `destroyLinkedList`, `visitListEntries`.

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

14h bytes, filled by `startThread` when it starts a thread.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Handle of the thread |
| +4 | 4 | Size of the stack |
| +8 | 4 | Priority, -3 to 3 |
| +0Ch | 4 | 0 |
| +10h | 4 | Number of the thread |

Proof: `startThread`, `endThread`, `isCurrentThread`, `setThreadPriority`.

## Thread data

The variables that the C runtime keeps for a thread, 0F4h bytes at `lpTlsValue`. All threads of the game share the same record.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Lowest address of the stack, compared with the stack pointer |
| +0Ch | 4 | Last number of `rand_` |
| +10h | 4 | Place at which `strtok_` goes on |
| +0F0h | 4 | Size of the record |

Proof: `doStart`, `getSingleThreadData`, `stackavail_`, `initrandnext_`, `strtok_`.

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

## Chunk stream

Reads a file piece by piece in a thread of its own, for music, speech and films. `mainStream` is the first stream, which has the thread.
Second streams share its thread and its events and get some of its chunks. 0C0h bytes, in the first stream followed by 8 requests.

The buffer is a ring of chunks: +0 name of four letters, +4 length with these 8 bytes. The stream replaces the name by -1 (go on at the start of the
buffer), -2 (given back) or -3 (end of the stream).

| Offset | Size | Meaning |
|---|---|---|
| +4 | 4 | Start of the buffer |
| +8 | 4 | End of the buffer |
| +0Ch | 4 | Place of the next read |
| +10h | 4 | Start of the chunk being read, which is the end of the complete ones |
| +14h | 4 | Next chunk for the program |
| +18h | 4 | Oldest chunk that is still in use |
| +1Ch | 4 | File, 0 none |
| +20h | 4 | What the thread does: number of a request from the list below, 3 reads on, 7 idle, 8 ends |
| +24h | 4 | Order that breaks off the reading: 0 none, 8 end the thread, 0Fh take the next request |
| +2Ch | 4 | 0: a chunk with a length below 8 or above half of the buffer ends the reading. Not 0: it is accepted |
| +3Ch | 4 | Size of the buffer |
| +40h | 4 | Bytes for each read, a multiple of the block size of the file |
| +44h | 4 | Bytes of the present chunk still to read |
| +48h | 4 | Length of the present chunk |
| +4Ch | 4 | Bytes read from the start of the present chunk on |
| +50h | 4 | Added to the offset of a request, always 0 |
| +54h | 4 | Offset at which the file ends |
| +58h | 4 | Size of the file |
| +5Ch | 4 | Offset in the file of the next read |
| +60h | 4 | Offset at which the reading of the request starts |
| +68h | 4 | Second stream: it gets the chunks whose name, after the mask, is this one. The first letter is in the highest byte |
| +6Ch | 4 | Second stream: that mask |
| +70h | 4 | Next second stream, 0 none |
| +74h | 4 | First free request |
| +78h | 4 | First waiting request |
| +7Ch | 4 | Last waiting request |
| +80h | 4 | Request being handled |
| +84h | 4 | Size of the memory of the buffer |
| +88h | 4 | Address of that memory |
| +8Ch | 14h | [Thread record](#thread-record) |
| +0A0h | 4 | Blocks of the file for each read |
| +0A4h | 4 | Event: the thread runs, has emptied the buffers, or ends |
| +0A8h | 4 | Event that wakes the thread |
| +0ACh | 4 | Critical section |
| +0B0h | 4 | Bytes read before the wanted place, because the place in the file is rounded down |
| +0B4h | 4 | 1 while the thread waits for room in a buffer |
| +0B8h | 4 | Bytes in complete chunks that were not taken, without their heads |
| +0BCh | 4 | Bytes in chunks that were taken and whose room is not free again, without their heads |
| +0C0h | 9Ch each | First stream: the requests |

A request (9Ch bytes):

| Offset | Size | Meaning |
|---|---|---|
| +0 | 8Fh | File name, ending with 0 |
| +90h | 4 | Offset in the file, used by the numbers 2, 0Bh and 10h |
| +94h | 4 | What to do |
| +98h | 4 | Next request |

What to do:

| Number | Made by | Meaning |
|---|---|---|
| 1 | `startStreamFile` | Open the file, drop the chunks of the first stream that were not taken, read |
| 2 | `jumpInStreamFile` | Drop them, read the open file from the offset on |
| 0Bh | | Empty the buffers of all streams, read from the offset on |
| 0Dh | `restartStreamFile` | Open the file, empty all buffers, signal the event +0A4h, read |
| 10h | `queueStreamRead` | Read the open file from the offset on, keep the chunks |
| 11h | `queueStreamFile` | Open the file, read, keep the chunks |
| 12h | | Open the file, drop the chunks of the first stream, go idle |
| 13h | `queueStreamFileOpen` | Open the file, go idle |
| 14h | `restartStreamFileOpen` | Open the file, empty all buffers, signal the event +0A4h, go idle |

A chunk "SCEl" makes the thread idle without an end mark when another request waits.

Proof: `startStreamThread`, `createChunkStream`, `stopStreamThread`, `freeChunkStream`, `addStreamRequest`, `replaceStreamRequests`, `linkSecondStream`, `createSecondStream`, `chunkStreamThread`, `freeReturnedChunks`,
`getStreamRoomAhead`, `takeStreamChunk`, `giveBackStreamChunk`, `getStreamBytesReady`, `isStreamReaderWaiting`, `initStreamRequests`, `freeStreamRequest`, `takeStreamRequest`, `openFileAndGetSize`.

## Sound stream file

The chunks of a [stream](#chunk-stream) with sound, as `handleStreamChunk` handles them. The data of a chunk starts at +8.

| Name | Data |
|---|---|
| "SCHl" | Head: a [PT](#pt-sound) or [PATl](#patl-sound) sound that describes the samples. It is copied to `streamPatch`, which has room for 5Ch bytes |
| "SCCl" | Number of sound blocks of the file (4 bytes) |
| "SCDl" | Sound block: number of samples (4 bytes), then the samples |
| "SCLl" | Offset in the file at which the reading goes on (4 bytes) |
| "SCEl" | End |

In the list of the blocks that wait to be played, +0 of a block is the address of the next one, 0 when there is none, -1 when the stream ends there.

Proof: `handleStreamChunk`, `addStreamBlock`, `handleStreamHead`, `handleStreamBlockCount`, `handleStreamJump`, `handleStreamEnd`, `getNextStreamBlock`.

## Music map

A `.map` file, tells in which order the pieces of a `.mus` file are played. A node stands for a piece.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | 78444650h ("PFDx") |
| +4 | 1 | Version, has to be 0 |
| +5 | 1 | Number of the first node |
| +6 | 1 | Number of nodes |
| +7 | 1 | Number of parts, which are the columns of the part table |
| +0Bh | 1 | Number of rows of the part table |
| +0Ch | 1Ch each | Nodes |
| | 1 each | Part table, right behind the nodes: the next node when a part is asked for, at row * number of parts + part |
| | 4 each | For each node the offset of its piece in the `.mus` file, big endian |

A node:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 1 | Row of the part table |
| +1 | 1 | Number of followers, room for 8. Without followers the music ends when no part is asked for |
| +4 | 3 each | Followers: lowest level, highest level (both signed), next node. The first one whose range holds the level of `setMusicChoiceLevel` is taken |

Proof: `openMusicMap`, `startMusicMap`, `queueNextMusicPiece`, `setMusicChoiceLevel`, `requestMusicPart`.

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

## Packed data

Files and blocks that `unpackData` unpacks. The numbers are big endian.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 1 | Kind, see below. Bit 0 does not choose the kind |
| +1 | 1 | 0FBh or 32h |
| +2 | 3 | Size after unpacking |

| Kind | Routine | Packing |
|---|---|---|
| 10h | `unpackBytesAndCopies` | Bytes, and copies of what was already unpacked |
| 30h, 32h, 34h | `unpackHuffman` | Codes of variable length (Huffman). With 32h a byte is the difference to the one before, with 34h the difference of the differences |
| 46h | `unpackBytePairs` | A byte can stand for two others |
| 4Ah | `unpackRunsAndNibbles` | Runs of equal bytes, and bytes that share their upper half |

Except for 4Ah, a set bit 0 means that 3 more bytes stand before the size, which these routines skip.

Proof: `unpackData`, `getUnpackedSize`, `unpackBytesAndCopies`, `unpackHuffman`, `unpackBytePairs`, `unpackRunsAndNibbles`.

## Checksum trailer

The last 0Ch bytes of a loaded file can hold a checksum:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | "CRCF" |
| +8 | 4 | CRC of 16 bits of the file without these 0Ch bytes, little endian |

Proof: `hasCrcTrailer`, `isBlockCrcRight`, `calculateCrc16`.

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

The packed data are 16-bit words, read from the highest bit down. 16x16 pixels have six blocks of 8x8: the colour differences Cr and Cb, then the
brightness upper left, upper right, lower left and lower right. A block has 10 bits for its first coefficient (signed), then codes of
variable length up to the code 0FE00h. 1FFh instead of a first coefficient ends the picture. An unpacked code has 16 bits: the
high 6 are the number of zeros before the coefficient, the low 10 the coefficient (signed).

The codes are listed in `movieCodeLengths` and `movieLongCodeLengths`, 10h bytes each: +0 length in bits (2), +4 code (2), +0Ch the bits of the code word from bit 15
down (4).

The decoded picture has 4 bytes for two pixels, each 0 to 7Fh: +0 Cr, +1 Cb, +2 brightness of the right pixel, +3 brightness of the left one.

Proof: `getNextMovieFrame`, `playMovie`, `decodeMovieFrame`, `takeStreamChunk`, `setMovieQuantisation`, `buildMovieTables`, `decodeMovieBlock`,
`unpackMovieCodes`, `readMovieBlock`, `packMoviePixelRow`.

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

The colours of the lower edge of the sky stand at `skyBaseBlue`, 17 entries of 4 bytes (blue, green, red), one for each point of the horizon.
`loadHorizon` copies the first entry to the last one (`lastSkyBaseColour`), which closes the circle.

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

`particles`, up to 512 records of 5Ch bytes, `particleCount` in use.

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
| +34h | 2 | Set to 0 together with the place seen from the camera |
| +38h | 4 | x on the screen, float |
| +3Ch | 4 | y on the screen, float |

Proof: `addParticle`, `updateParticles`, `spinParticle`, `setRandomParticleSpin`, `setRandomParticleVelocity`, `setParticleLifetime`, `drawParticles`,
`drawParticle`, `placeRaisedParticleQuad`, `placeParticleQuad`, `transformPoints`.

## Skid mark

`skidMarks` is the address of 200h records of 1A0h bytes, used in turn.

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
| +8 | 4 | `unusedAnimationValue`: set to 0 when the slot is made free, never read |
| +0Ch | 4 | `animationPlayMode`: 2 play once, other values repeat |
| +10h | 4 | `animationFlags`: bit 0 turns the pose by a quarter |
| +14h | 4 | `animationThirdSetting`: 0 from `startAnimation`, for an object that a car knocks over the direction of the hit in 1/256 of a turn, signed. Nothing reads it |

An animation: +4 number of poses and +6 steps for each pose (16 bits each; 6 steps when it is not 1 to 400), then from +8 the
poses of 14h bytes: place (0Ch) and turn (8). The turn is a quaternion: x, y, z and w as 16-bit numbers, 4000h is 1.0.

Proof: `startAnimation`, `stopAnimation`, `getAnimationPose`, `isAnimationPlaying`, `interpolateAnimationPose`,
`getAnimationProgress`, `makeMatrixFromQuaternion`, `interpolateRotationAndPlace`, `clearAnimationSlots`, `setAnimationPlayback`, `hitChunkObject`.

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

Proof: `initSoundOptions`, `playSound`, `playBankSound`, `playPatch`, `startPatchPart`.

## Echo

`echoKind`, one record of 10h bytes.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | `echoKind`: kind, 0 none |
| +4 | 4 | `reverbLevel`: strength, 0-7Fh |
| +8 | 4 | Value of the caller of `setEcho` |
| +0Ch | 4 | Another one |

Proof: `setEcho`, `setReverbLevel`.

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
| +7 | 1 | Packing, see below |
| +0Ah | 2 | Samples per second |
| +0Ch | 4 | Length |
| +10h | 4 | First sample of the loop, -1 none |
| +14h | 4 | Last sample of the loop, which is still played. 0 or below: no loop. A stream uses neither |
| +18h | 4 | Offset of the sample, changed to its address after loading |

In a [PT sound](#pt-sound) the sample is described by fields:

| Number | Meaning | Without the field |
|---|---|---|
| 81h | Bits per sample | 10h |
| 82h | Channels | 1 |
| 83h | Packing | 0 |
| 84h | Samples per second | 5622h |
| 85h | Length | 0 |
| 86h, 87h | First and last sample of the loop, as +10h and +14h above | -1 |
| 88h | Offset of the sample | |
| 8Ah | Place for the address of the sample | |
| 91h | Number that chooses the resampling, `resamplerChoiceOffset` is added | 0 |
| 92h | Mode of left and right, see [sound voice](#sound-voice) | 0 |

Packings that the mixer knows: 0 none, 7 ADPCM, 8 and 9 linear prediction (both the same, only mono with 16 bits). It has no routine for packing 2.

In a stream, each block of packing 2 has 8 bytes of head, then half a byte for each sample. In packing 7 the 8 bytes of head are the last
sample and the one before, 16 bits each, for the first channel and then for the second. 15 bytes for each 28 samples of a channel follow:

- Mono, 15 bytes: the high half of the first byte chooses the filter, the low half is the shift. Then half a byte for each sample, the high one first.
- Stereo, 30 bytes: the filters of both channels, their shifts, then 28 bytes with half a byte for each channel. The high half is the first channel.

`getPatlSoundFormat` and `getPatchSoundFormat` tell the format of a sound in 8 bytes: +0 share of the echo (field 13h, 0 for PATl), +1 bits per sample, +2 packing, +3
channels (1 byte each), +4 samples per second (4 bytes).

Proof: `startTmplVoice`, `setTmplSampleAddress`, `startPtVoice`, `setPtSampleAddress`, `writeSilentSamples`, `startMixerVoice`, `readPcmLoopMmx`, `readPcmLoopFloat`,
`readMonoAdpcmLoopMmx`, `readMonoAdpcmStreamMmx`, `readStereoAdpcmStreamMmx`, `decodeMonoAdpcm16Bit`, `decodeStereoAdpcm16Bit`, `decodeMonoAdpcmFloat`, `decodeStereoAdpcmFloat`.

## PT sound

A sound of one or more parts. A part plays when the velocity and the key of the sound are in its range.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 2 | 5450h ("PT") |
| +3 | 1 | Bit 0: prepared, the offsets of the samples are addresses. Bit 1: the fields start at +8, otherwise at +4 |
| +4 or +8 | | Fields |

A field has its number (1 byte), its length (1 byte; 0FFh: the length follows in 4 bytes) and its value, big endian. 0FCh, 0FDh, 0FEh and 0FFh
have neither length nor value: 0FDh starts the fields of the [sample](#sound-sample), 0FEh ends a part and 0FFh the last part. 0FCh does nothing.

The fields of a part. While `playPtPatch` reads them, they are kept as 26h numbers of 4 bytes, at number * 4:

| Number | Meaning | Without the field |
|---|---|---|
| 0 | 2: the samples come from a stream. Goes to +0Dh of the [voice](#sound-voice) | 1 |
| 1, 2 | Lowest and highest velocity | 0, 7Fh |
| 3, 4 | Lowest and highest key | 0, 7Fh |
| 5 | Voices that may be taken, one bit each | -1 |
| 6 | Priority | 0 |
| 7 | Key at which the sample has its own pitch | 3Ch |
| 8 | Goes to +36h of the voice | -1 |
| 9 | Number of steps of the envelope | 1 |
| 0Ah | Range of the pitch (+33h of the voice) in keys | 0 |
| 0Bh | Number of voices to take | 1 |
| 0Ch, 0Dh | Left and right, and its random variation | 40h, 0 |
| 0Eh, 0Fh | Volume, and its random variation | 7Fh, 0 |
| 10h, 11h | Pitch in cents, and its random variation | 0, 0 |
| 12h | Offset of a table that changes the volume, +4Ch of the voice | 0 |
| 13h | Share of the echo | 0 |
| 15h | The same as 12h for left and right, +50h of the voice | 0 |
| 17h | The same for the pitch, +54h of the voice | 0 |
| 19h | Offset of the envelope, +48h of the voice | `defaultEnvelope` |
| 1Bh | Goes to +0Bh of the voice | 0Fh |
| 1Ch | Level at which the envelope starts | 7Fh |
| 1Dh, 1Eh | Offset and length of a table of volumes, +58h of the voice | 0, 0 |
| 1Fh | Not 0: that table starts at a random place | 0 |
| 20h, 21h | Offset and length of a table of pitches, +5Ch of the voice | 0, 0 |
| 22h | Depth of that table in cents | 0 |
| 23h | Not 0: that table starts at a random place | 0 |
| 24h | Random pitch in cents that all later parts of the sound share | 0 |
| 25h | Factor on left and right as the caller asks for | 1 |

The fields 0, 1Bh and 24h keep their value for the parts that follow, the others start again without a value.

Proof: `playPtPatch`, `initPatchSoundFields`, `resetPatchPartFields`, `resolvePatchTables`, `startPatchPart`, `preparePatch`, `markPatchUnprepared`, `getPatchSoundFormat`.

## PATl sound

The same in a fixed layout.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | 6C544150h ("PATl") |
| +4 | 1 | Version, has to be 1 |
| +5 | 1 | 1 once the offsets are addresses |
| +6 | 1 | 2: the samples come from a stream. Goes to +0Dh of the voice |
| +7 | 1 | Number of records |
| +8 | 2 | Pitch in cents, signed |
| +0Ah | 1 | Left and right, 40h middle |
| +0Bh | 1 | Volume |
| +0Ch | 4 | Offset of the records |

A record (44h bytes). The first one whose ranges hold the velocity and the key is played:

| Offset | Size | Meaning |
|---|---|---|
| +0, +1 | 1 each | Lowest and highest velocity |
| +2, +3 | 1 each | Lowest and highest key |
| +4 | 4 | Voices that may be taken, one bit each |
| +8 | 1 | Priority |
| +9 | 1 | Key at which the sample has its own pitch |
| +0Ah | 1 | Number of steps of the envelope |
| +0Bh | 1 | Goes to +36h of the voice |
| +0Ch | 1 | Pitch, 0-7Fh, when the caller gives none |
| +0Dh | 1 | Range of that pitch in keys |
| +0Eh | 1 | Share of the echo, 7Fh full |
| +0Fh | 1 | Number of voices to take |
| +10h, +11h | 1 each | Left and right, and its random variation |
| +12h, +13h | 1 each | Volume, and its random variation |
| +14h, +16h | 2 each | Pitch in cents, and its random variation |
| +18h | 4 | Offset of a table that changes the volume, 0 none |
| +1Ch | 4 | The same for left and right |
| +20h | 4 | The same for the pitch |
| +24h | 4 | Offset of the envelope, see +48h of the [voice](#sound-voice) |
| +28h | 1Ch | The [sample](#sound-sample), a "TMpl" record |

Each offset is counted from its own place and is changed to an address after loading.

Proof: `playPatlPatch`, `preparePatch`, `getPatlSoundFormat`.

## Sound channel

`soundChannels`, 24 records of 8 bytes: what the game plays for each purpose.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Handle of the sound, -1 none |
| +4 | 4 | `soundChannelNumbers`: number of the sound in its bank, -1 none. For the lasting sounds of a player car: 0 engine under load, 1 engine without load, and 0 in the general bank for the noise of the speed |

Proof: `playOnSoundChannel`, `stopSoundChannel`, `startEngineSounds`.

## Sound voice

`soundVoices`, 10h records of 60h bytes: the sounds that the sound library mixes.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Handle, the low 5 bits are the number of the voice. -1 in a further voice of the same sound |
| +4 | 1 each | Numbers of the further voices, only in the first voice of a sound |
| +8 | 2 | Number of the sound in its bank |
| +0Ah | 1 | Bank |
| +0Bh | 1 | Field 1Bh of the PT sound, always 0Fh for PATl. For a stream, `getStreamTimeBuffered` divides the waiting blocks * 1000 by it |
| +0Ch | 1 | 0 free, 1 plays, 2 the voice with +3Ah has ended while other parts of its sound (+3Bh) are in use |
| +0Dh | 1 | Field 0 of the PT sound or +6 of the PATl sound |
| +0Eh | 1 | Priority: the lowest one is replaced first |
| +0Fh | 1 | Left and right, current value |
| +10h | 2 | Pitch in cents, before the changes by +33h and +5Ch |
| +12h | 2 | Resulting pitch in cents |
| +14h | 4 | Time at which it started |
| +18h | 4 | Change of the volume per tick |
| +1Ch | 4 | Volume to reach, 16.16 |
| +20h | 4 | Volume, 16.16 |
| +24h | 4 | Change of the envelope per tick |
| +28h | 4 | Envelope, 16.16 |
| +2Ch | 4 | Ticks left in the present step of the envelope |
| +30h | 1 | Volume from the velocity |
| +31h | 1 | Resulting volume |
| +32h | 1 | Left and right as the sound itself asks for |
| +33h | 1 | Pitch, 0-7Fh |
| +34h | 1 | Number of steps of the envelope. The sound stops after the last one |
| +35h | 1 | Present step of the envelope |
| +36h | 1 | Field 8 of the PT sound or +0Bh of the PATl record, its use is not known |
| +37h | 1 | Factor on left and right, only for PT sounds |
| +38h | 1 | Share of the echo that the sound itself asks for, only for PT sounds. It is multiplied by +39h and `reverbLevel` |
| +39h | 1 | Share of the echo that the caller asks for |
| +3Ah | 1 | 1 in the voice of the part of a sound that was started last |
| +3Bh | 1 | Number shared by the voices of one sound, 0 none |
| +3Ch | 1 | Length of the table +58h |
| +3Dh | 1 | Length of the table +5Ch |
| +3Eh | 1 | Place in the table +58h |
| +3Fh | 1 | Place in the table +5Ch |
| +40h | 2 | Depth of the table +5Ch, in cents for 40h steps |
| +42h | 2 | Range of the pitch +33h, in cents for 40h steps. 0: the pitch has no effect |
| +44h | 1 | Number of the first voice of the sound, only in a further voice |
| +48h | 4 | Address of the envelope, 8 bytes for each step: ticks (below 0 without end) and the level to reach |
| +4Ch | 4 | Address of a table that turns the resulting volume into another one, 0 none |
| +50h | 4 | The same for left and right |
| +54h | 4 | The same for the pitch +33h |
| +58h | 4 | Address of a table of volumes that runs in a circle, one signed byte for each tick, 7Fh full, 0 none |
| +5Ch | 4 | Address of a table of pitches that runs in a circle, one signed byte for each tick, 40h is no change, 0 none |

A tick is a run of `updateSoundVoices`.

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

Proof: `startPatchPart`, `allocateSoundVoices`, `updateVoiceVolume`, `updateSoundVoices`, `applySoundPitch`, `setReverbLevel`, `setSoundPan`,
`fadeSoundVolume`, `stopSound`,
`findSoundVoice`, `releaseSoundVoice`, `startTmplVoice`, `startPtVoice`, `setVoicePan`, `setVoiceAzimuth`, `setVoiceVolume`, `playPatlPatch`, `playPtPatch`,
`updateVoicePitch`, `setSoundEchoShare`, `getStreamTimeBuffered`.

## Mixer voice

`mixerVoices`, 10h records of 0DE4h bytes: what the mixer needs for each [sound voice](#sound-voice). The mixer has two sets of routines, one that works with
numbers of 16 bits when `cpuHasMmx` is set and one that works with floats.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 1 | 1 in use |
| +1, +2 | 1 each | Present level left and right |
| +3 | 1 | Share of the echo |
| +4, +5 | 1 each | Level left and right to reach |
| +6, +7 | 1 each | Step towards it, 1 or -1 |
| +8 | 1 | Resulting level in the echo, 0 none |
| +9 | 1 | Set to 0FFh when the voice starts, meaning not known |
| +0Ch | | [Sample reader](#sample-reader), up to 0D54h bytes |
| +0D60h | 4 | Its address |
| +0D64h | | [Resampler](#resampler), up to 2Ch bytes |
| +0D90h | 18h | Mixing levels |
| +0DA8h | 4 | Routine that reads samples. Its result is below 0 when the sound is over |
| +0DACh | 4 | Routine that tells the position in the sample, 0 for a loop or a stream. Nothing calls it |
| +0DB0h | 4 | Routine that sets the step of the resampler |
| +0DB4h | 4 | Routine that tells how many samples are needed for a number of output samples |
| +0DB8h | 4 | Routine that resamples |
| +0DBCh | 4 | Routine that sets the mixing levels |
| +0DC0h | 4 | Routine that mixes |
| +0DC4h | 18h | Mixing levels for the echo |
| +0DDCh | 4 | Routine that sets them |
| +0DE0h | 4 | Routine that mixes into `echoMixBuffer` |

The mixing levels depend on the format:

| Format | Levels | Routine that mixes | Routine that sets the levels |
|---|---|---|---|
| Float, mono and stereo | +0 left, +4 right, floats, 1.0 for the level 7Fh | +8 | +0Ch |
| MMX, mono | +0 left, +8 right, each level * 100h as four 16-bit numbers | +10h | +14h |
| MMX, stereo | +0 left, right, left, right, level * 100h as 16-bit numbers | +8 | +0Ch |

The last two columns are the addresses of the fields +0DC0h and +0DBCh (or +0DE0h and +0DDCh) of the mixer voice.

Proof: `startMixerVoice`, `mixVoiceWithLevelRamp`, `mixBlock`, `stopMixerVoice`, `setMixerVoiceStep`, `updateVoiceEchoLevel`, `setMixerVoiceLevels`, `setMixerVoiceEcho`, `initMonoFloatMixer`, `setMonoFloatMixerLevels`, `initStereoFloatMixer`,
`setStereoFloatMixerLevels`, `initMono8BitMixer`, `setMono8BitMixerLevels`, `initStereo8BitMixer`, `setStereo8BitMixerLevels`, `initMono16BitMixer`, `initStereo16BitMixer`.

## Resampler

Turns the samples of a voice into those of the mix, up to 2Ch bytes in the [mixer voice](#mixer-voice). `resamplerChoiceOffset` and the sound choose between
two kinds. The one that blends neighbouring samples:

| Meaning | Mono float | Stereo float | Mono 8 bits | Stereo 8 bits | Mono 16 bits | Stereo 16 bits |
|---|---|---|---|---|---|---|
| Place in the source, whole samples | +0 | +0 | +0 | +0 | +0 | +0 |
| Fraction of it, 16 bits | +4 | +4 | +4 | +4 | +4 | +4 |
| Step: source samples for each output sample, 16.16 | +8 | +8 | +8 | +8 | +8 | +8 |
| Sample at the place, for a step below 1.0 | +0Ch | +0Ch, +10h | +0Ch | +0Ch, +0Dh | +0Ch | +0Ch, +0Eh |
| Last sample read | +10h | +14h, +18h | +0Dh | +0Eh, +0Fh | +0Eh | +10h, +12h |
| 1: the first of the two counts (1 byte) | +14h | +1Ch | +0Eh | +10h | +10h | +14h |
| 1: the second of the two counts (1 byte) | +15h | +1Dh | +0Fh | +11h | +11h | +15h |
| Place at which the next call starts, for a step above 1.0 (1 byte) | +16h | +1Eh | +10h | +12h | +12h | +16h |
| Address of the field with the routine for the step | +18h | +20h | +14h | +14h | +14h | +18h |
| The same for the routine that counts the input | +1Ch | +24h | +18h | +18h | +18h | +1Ch |
| The same for the routine that resamples | +20h | +28h | +1Ch | +1Ch | +1Ch | +20h |

The one that repeats or leaves out samples, used only without MMX:

| Meaning | Mono | Stereo |
|---|---|---|
| Fraction of the place in the source, 16 bits | +0 | +0 |
| Step, 16.16 | +4 | +4 |
| Last sample made | +8 | +8, +0Ch |
| 1: it is used again. Happens only with a step of 0 | +0Ch | +10h |
| Addresses of the fields with the three routines, in the order of the table above | +10h, +14h, +18h | +14h, +18h, +1Ch |

Proof: `initMonoPointResampler`, `resampleMonoPoint`, `initStereoPointResampler`, `resampleStereoPoint`, `initMonoFloatResampler`, `resampleFasterMonoFloat`, `resampleSlowerMonoFloat`, `initStereoFloatResampler`, `initMono8BitResampler`, `initStereo8BitResampler`, `initMono16BitResampler`, `resampleSlowerMono16Bit`,
`initStereo16BitResampler`, `resampleFasterStereo16Bit`, `resampleSlowerStereo16Bit`, `chooseMixerRoutines`.

## Sample reader

The state of the routine that reads the samples of a [mixer voice](#mixer-voice). `mono8BitSampleInitRoutine` is the first entry of a table of routines that prepare it, three for
each kind of sample: plays once, loop, stream. In all layouts the address of the data in a stream is 1 before the first block and 0 after the last, and the last sample of a loop is
still played.

Samples without packing. "Shift" is how far a number of samples is shifted to get bytes:

| Meaning | MMX once | MMX loop | MMX stream | Float once | Float loop | Float stream |
|---|---|---|---|---|---|---|
| Address of the data | +0 | +0 | +0 | +0 | +0 | +0 |
| Position | +4 | +4 | +8 | +4 | +4 | +8 |
| Length | +8 | | +4 | +8 | | +4 |
| First and last sample of the loop | | +8, +0Ch | | | +8, +0Ch | |
| Shift of the input | +0Ch | +10h | +0Ch | +0Ch | +10h | +0Ch |
| Shift of the output | | | | +10h | +14h | +10h |
| 1: 16 bits, 0: 8 bits | | | | +14h | +18h | +14h |
| 1: stereo, 0: mono | | | | +18h | +1Ch | +18h |

ADPCM (packing 7). The sizes are in brackets where they are not 4. "Kept" are samples that were decoded but not asked for yet:

| Meaning | MMX mono | MMX stereo | Float mono | Float stereo |
|---|---|---|---|---|
| Samples to decode, 1Ch less after each block | +0 | +0 | +0 | +0 |
| Last sample | +6 (2) | +6, +0Ah (2 each) | +4 | +4, +0Ch |
| The one before | +4 (2) | +4, +8 (2 each) | +8 | +8, +10h |
| Block to decode | +8 | +0Ch | +0Ch | +14h |
| Destination | +0Ch | +10h | +10h | +18h |
| Address of the data | +10h | +14h | +14h | +1Ch |
| Length, for a stream that of the block | +14h | +18h | +18h | +20h |
| Samples decoded | +18h | +1Ch | +1Ch | +24h |
| Once and stream: number of kept samples | +1Ch (2) | +20h (2, in a stream 4) | +20h | +28h |
| Once and stream: kept samples | +1Eh | +24h | +24h | +2Ch |
| Once and stream: size of the record | 54h | 90h | 90h | 104h |
| Loop: first sample | +1Ch | +20h | +20h | +28h |
| Loop: last sample | +20h | +24h | +24h | +2Ch |
| Loop: number of kept samples | +24h (2) | +28h (2) | +28h | +30h (2) |
| Loop: kept samples | +26h | +2Ch | +2Ch | +34h |
| Loop: last sample and the one before at the block with the start of the loop | +94h (4) | +108h (8) | +108h (8) | +1ECh (10h) |
| Loop: address of the field with the read routine | +98h | +110h | +110h | +1FCh |
| Loop: size of the record | 9Ch | 114h | 114h | 200h |

When a stereo sample plays once, the number of kept samples counts left and right separately.

Linear prediction (packing 8 and 9). The first 0D44h bytes belong to the decoder:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Address of the next byte |
| +4 | 4 | Bits read ahead, the lowest come first |
| +8 | 4 | Number of them |
| +0Ch | 4 | 1: only every second pulse is stored |
| +10h | 4 | When the first code of a block (6 bits) is below this number, its pulses are stored as codes of variable length |
| +14h | 100h | 64 pulse levels, floats, each one the one before times a fixed ratio |
| +114h | 30h | 12 reflection factors of the filter, floats |
| +144h | 30h | Last 12 samples, the newest first |
| +174h | 510h | Last 324 pulses |
| +684h | 6C0h | Decoded block of 432 samples |
| +0D44h | | Once: length, samples left of the block, position. Stream: address of the data, length, position, samples left of the block. 4 bytes each |

Proof: `startMixerVoice`, `readPcmSampleMmx`, `readPcmLoopMmx`, `readPcmStreamMmx`, `readPcmSampleFloat`, `readPcmLoopFloat`, `readPcmStreamFloat`, `readMonoAdpcmSampleMmx`, `initMonoAdpcmSampleMmx`, `readMonoAdpcmLoopMmx`, `readMonoAdpcmBeforeLoopMmx`, `readMonoAdpcmStreamMmx`,
`readStereoAdpcmSampleMmx`, `initStereoAdpcmSampleMmx`, `readStereoAdpcmLoopMmx`, `readStereoAdpcmBeforeLoopMmx`, `readStereoAdpcmStreamMmx`, `readMonoAdpcmSampleFloat`, `initMonoAdpcmSampleFloat`, `readMonoAdpcmLoopFloat`, `readMonoAdpcmBeforeLoopFloat`, `readMonoAdpcmStreamFloat`, `readStereoAdpcmSampleFloat`, `initStereoAdpcmSampleFloat`, `readStereoAdpcmLoopFloat`,
`readStereoAdpcmBeforeLoopFloat`, `readStereoAdpcmStreamFloat`, `takeBits`, `applyPredictionFilter`, `startLinearPredictionDecoder`, `decodeLinearPredictionBlock`, `readLinearPredictionSampleMmx`, `readLinearPredictionStreamMmx`.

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
| +0Ch | 4 | Change of the distance times 32 |
| +10h | 4 | Step of the last update |
| +1Ch | 4 | Sound channel of the engine, -1 none |

Proof: `findCarsToHear`, `getDopplerFactor`, `resetCarSoundSources`, `resetCarSound`, `assignCarSound`, `playOtherCarSounds`.

## Replay

`replay.rpy` is written from `replayFile`, 1E5B4h bytes.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 5B0h | [Race settings](#race-settings), copied from `currentRaceType`. When a replay is loaded, the 2Ch bytes from `languageNumber` keep their current values |
| +1Ch | 4 | `replayFileRaceKind`: `raceKind` in these settings. `saveReplay` always sets it to 2 |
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

## Picture of the replay panel

`replayPanelPictures`, 18h bytes for each picture that `addReplayPanelPicture` can add to the panel.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | `replayPanelPictures`: x in the texture |
| +4 | 4 | `replayPanelPictureTextureY`: y in the texture |
| +8 | 4 | `replayPanelPictureWidth`: width |
| +0Ch | 4 | `replayPanelPictureHeight`: height |
| +10h | 4 | `replayPanelPictureX`: x on the screen |
| +14h | 4 | `replayPanelPictureY`: y on the screen |

Proof: `addReplayPanelPicture`.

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
| +8 | 4 | Set to 0 by `connectPacketSession`, no use found |
| +0Ch | 4 | Address of the driver, `tcpConnectionDriver` or `packetConnectionDriver`: +0 kind, then the routines +4 open, +8 send, +0Ch update (0 none), +10h close |
| +10h | 4 | Data of the driver: [TCP send buffer](#tcp-listener) or [packet layer record](#packet-layer) |
| +14h | 4 | Routine asked while the connection is being opened. Another result than 0 ends the wait |
| +18h | 4 | Routine for a lost connection |
| +1Ch | 4 | Routine called when +4 has run out, its result is the new +4. 0 none |
| +20h | 4 | Routine for a received message. It returns 0 when it does not take the message |
| +24h | 4 | Packet layer: updates until a confirmation is sent alone, first value of +2Ch of its record. `openConnection` sets this field and the next two to 2, 4 and 6, `setUpConnection` to a quarter of `ticksPerSecond`, a [packet session](#packet-session) to 1/30, 1/15 and 1/15 of it |
| +28h | 4 | Packet layer: updates until a request to send a packet again is repeated |
| +2Ch | 4 | Packet layer: updates until a data packet is sent again |
| +30h | 14h | TCP: address of the other side: +0 the number 2, +2 port (2 bytes each), +4 (+34h of the connection) IP address |
| +44h | 4 | TCP: socket, -1 none. Packet session: 0 not connected, below 0 nothing received yet, 1 data received |
| +48h | 4 | [Session](#network-session) |

Proof: `setConnectionCallbacks`, `openTcpConnection`, `closeTcpConnection`, `dropTcpConnection`, `receiveTcpPacket`, `addTcpConnectionToSelect`,
`openPacketConnection`, `updatePacketConnection`, `dropPacketConnection`, `getPacketConfirmation`, `sendControlPacket`, `sendDataPacket`,
`runTcpListener`, `openConnection`, `updateConnection`, `setUpConnection`, `connectPacketSession`, `connectPacketLink`, `readPacketLink`, `writePacketLink`, `resolveTcpAddress`.

## Network session

`networkSessionRecord`, 0ACh bytes: the network game that this computer has created or joined. There are two kinds: with TCP, or as a
[packet session](#packet-session) of a service that only sends single packets. Nothing in this version starts the second kind.

| Offset | Size | Meaning |
|---|---|---|
| +4 | 4 | Address of the session routines, for example `tcpSessionDriver` |
| +8 | 4 | [Network service](#network-service) |
| +0Ch | 4 | [Listener](#tcp-listener) |
| +10h | 4 | Routine asked whether a caller may stay |
| +14h | 4 | TCP: routine asked whether a player may join the game, 0 none. Packet session: [game record](#packet-session) on the host, 0 on other computers |
| +18h | 4 | Packet session: [request](#packet-session) that waits for an answer, 0 none |
| +1Ch | 14h | Address of the game, which is that of its host |
| +30h | 14h | Address of this computer. The 5Ch bytes from here on are sent when a game is joined |
| +44h | 33h | Text given when the session was opened |
| +78h | 13h | Name of the player |
| +8Ch | 10h | Number of the program (`networkGameGuid`), sent with every request |
| +9Ch | 4 | 1 while the session is open |
| +0A0h | 4 | TCP: not 0 once a game is created or joined, 0 again after leaving it. Packet session: on the host the updates until it sends the next sign of life |
| +0A4h | 4 | TCP: the same. Packet session: on a computer that has joined the updates until the host counts as lost, 0 without a game |
| +0A8h | 4 | Packet session: number of open links |

The session routines:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Kind: 0 packet session, 1 TCP |
| +4 | 4 | Routine: report the services to the callback of `reportNetworkServices`, 0 none. That of TCP only returns 1. When there is none, `openNetworkSession` compares the number of the service |
| +8 | 4 | Routine: open a session |
| +0Ch | 4 | Routine: close it |
| +10h | 4 | Routine: list the games |
| +14h | 4 | Routine: join a game |
| +18h | 4 | Routine: get the description of a game. Nothing calls it |
| +1Ch | 4 | Routine: create a game |
| +20h | 4 | Routine: replace the description of the own game. Nothing calls it |
| +24h | 4 | Routine: with edx = 0 close the game to new players, with 1 end it |
| +28h | 4 | Routine: open the game to new players |
| +2Ch | 4 | Routine: leave the game |
| +30h | 4 | Routine: list the players of a game. Nothing calls it |
| +34h | 4 | Routine: a player has left |
| +38h | 4 | Routine: connect |

Proof: `openNetworkSession`, `closeNetworkSession`, `findSessionGames`, `joinSessionGame`, `createSessionGame`, `closeSessionGame`, `reopenSessionGame`, `leaveSessionGame`, `removeSessionPlayer`, `connectInSession`,
`openTcpSession`, `closeTcpSession`, `joinServerGame`, `createServerGame`, `closeServerGame`, `leaveServerGame`, `askForHostAddress`, `joinNetworkGame`, `createNetworkGame`,
`listNetworkGames`, `returnOneTcpSession`, `getServerGameDescription`, `setServerGameDescription`, `listGamePlayers`, `updatePacketSession`, `openPacketSession`, `getPacketGameDescription`, `createPacketGame`, `setPacketGameDescription`, `listPacketPlayers`,
`sendPacketSessionRequest`, `handlePacketSessionMessage`.

## Packet session

A [session](#network-session) of a service that sends single packets, with the routines `packetSessionDriver`. Nothing in this version starts one. The host keeps the
game record, 88h bytes and 64h more for each place. There is one place less than the highest number of players:

| Offset | Size | Meaning |
|---|---|---|
| +4 | 4 | Session |
| +8 | 4 | 1 while the game is closed to new players |
| +0Ch | 30h | Name made from the number of the program, by which the service finds the game. Empty while the game is closed |
| +3Ch | 10h | Text that a player must give to join, empty for none |
| +4Ch | 4 | Routine asked whether a player may join, 0 none |
| +50h | 4 | One bit for each place in use |
| +54h | 34h | Description of the game: +0 name (20h bytes), +20h four numbers, +30h highest number of players |
| +88h | 64h each | Places: +0 player record (5Ch bytes), +5Ch updates until the player counts as lost, +60h number of the place |

A player record, also at +30h of the session: +0 address (14h bytes), +14h text (33h bytes), +48h name (13h bytes).

A request for which a computer waits (50h bytes):

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Number, 0 for a search and after the answer |
| +4 | 4 | 0 until the answer comes, then 1. After joining 1, or -1 wrong text, -2 no free place, -3 refused |
| +8 | 4 | One bit for each player, from the answer |
| +0Ch | 4 | Text of a search, only stored |
| +10h | 4 | Session |
| +14h | 4 | Routine for each game found, 0 once it has returned 0 |
| +18h | 4 | Routine for each player, 0 once it has returned 0 |
| +1Ch | 34h | Description of the game, from the answer |

Proof: `createPacketGame`, `closePacketGame`, `reopenPacketGame`, `addPacketPlayer`, `findPacketPlayer`, `sendPacketSessionRequest`, `handlePacketSessionMessage`, `updatePacketSession`, `findPacketGames`, `joinPacketGame`, `getPacketGameDescription`, `listPacketPlayers`.

## Session message

What the sessions send to find, join and leave games. The code of a message is 0EAh and three letters, for example 0EA616464h for "add".

In a [packet session](#packet-session) the code goes beside the data. "srv" has only the name that is searched, "dat" only the data of the
connection, "ola", "opn" and "no!" have nothing. The others, with big endian numbers:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Number of the request |
| +4 | 14h | Address of the game |
| +18h | 10h | "add": text for joining, otherwise number of a player or result |
| +1Ch | | "ply": player record. "rsp": number of the place |
| +28h | | "dec": description of the game. "add": player record |
| +6Ch | 4 | "dec": one bit for each player |

| Code | Meaning |
|---|---|
| "add", "rsp" | Join a game, and the answer |
| "req", "srv", "dec" | Ask for the description of a game, search for games by name, and the answer to both |
| "get", "ply", "bad" | Ask for a player (-1 is the host), his record, no such player |
| "ola" | Sign of life |
| "opn", "no!" | Ask to open a connection, refused |
| "out", "bye" | The player or the game is gone |
| "dat" | Data of a connection |

With TCP the messages go to a game server and back (`gameServerConnection`, `receivedServerMessage`). What is sent starts with the number of the program (10h bytes), then follows the
message with its code at +0. Sent are "gam" (list the games), "add" (join), "req" (description), "new", "rtd", "nwa" or "rta" (create), "upd" (new description), "sht"
(close the game to new players), "alw" (open it again), "die" (end it), "bye" (leave), "rmv" (a player has left), "res" (answer to a player who wants to join) and "get" (ask for a player). A message from the server:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Code: "dec", "anp" (a player wants to join), "huh" (ends the game) and others |
| +4 | 14h | Address of the game. In "anp" it only goes back with the answer |
| +18h | 4 | Result of joining, big endian, above 0 when it worked |
| +28h | | Description of the game or player record |
| +6Ch | 40h | One bit for each player. In "anp" the number of the request is at +84h |

Proof: `sendPacketGameDescription`, `handlePacketSessionMessage`, `joinPacketGame`, `sendServerRequest`, `serveServerConnection`, `findServerGames`, `joinServerGame`, `getServerGameDescription`, `createServerGame`, `setServerGameDescription`, `closeServerGame`, `reopenServerGame`, `leaveServerGame`,
`listGamePlayers`, `removeGamePlayer`.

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

Proof: `createNetworkGame`, `addFoundNetworkGame`, `listNetworkGames`, `addJoinRequest`, `takeJoinRequest`, `updateNetworkPlayers`, `createServerGame`.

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
| +28h | 4 | Routine: make a name known, 0 when that failed |
| +2Ch | 4 | Routine: gets that name when the game is closed or left |
| +30h | 4 | Routine: start a search for a name. Returns a handle, 0 to try again |
| +34h | 4 | Routine: end the search |
| +38h | 4 | Routine: turn the name of a computer into an address |
| +3Ch | 4 | Routine: compare two addresses |
| +40h | 4 | Routine: get the own address |
| +44h | 4 | Routine: gets an address before it is used, 0 none |
| +48h | 4 | Routine: not 0 when data can be sent |
| +4Ch | 4 | Routine: not 0 when there is something to read |
| +50h | 4 | Routine: send a packet with a code, not 0 when it was sent |
| +54h | 4 | Routine: receive a packet, returns its size. The code is 0 when there was none |
| +58h | 4 | Routine called when a link is opened or closed, its meaning is not known |

Only a [packet session](#packet-session) uses +28h to +34h and +44h to +58h. In `tcpService` the first four only return 0 and the others are empty.

The menu chooses from a list of its own, `networkServiceList`, up to 10 records of 24h bytes:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 0Fh | Name |
| +0Fh | 1 | 0 for the own TCP, 1 for a service reported by `reportNetworkServices` |
| +10h | 10h | Number of the service (GUID) |

Proof: `registerTcpService`, `openTcpListener`, `closeTcpListener`, `resolveTcpAddress`, `getTcpListenerAddress`, `openTcpSession`, `closeTcpSession`,
`areSessionAddressesEqual`, `resolveSessionAddress`, `buildNetworkServiceList`, `addNetworkServiceEntry`, `sendPacketSessionRequest`, `receivePacketSessionMessages`, `findPacketGames`, `createPacketGame`,
`closePacketGame`, `connectPacketLink`, `disconnectPacketLink`, `getPacketLinkRoom`, `isPacketLinkReadable`, `readPacketLink`, `writePacketLink`.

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
