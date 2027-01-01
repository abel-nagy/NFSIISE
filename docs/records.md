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
computer and `rankedCars` both kinds together. `raceResults` holds copies. The size is 684h.

| Offset | Size | Meaning |
|---|---|---|
| +4 | 2 | Track point at which `updateLapCount` last looked for a crossing of the start line |
| +8 | 80h | [Place on the ground](#place-on-the-ground) of the car, so +14h is its track point and +18h its ground polygon |
| +88h | 4 | Distance measure to the car of the local player, in split screen to the nearer one; 0 with more than two player cars |
| +8Ch | 1 | 1 when +88h is above 0F40000h, 0 otherwise |
| +9Ch | 0Ch | Place on the track |
| +0A8h | 0Ch | Velocity in metres per second, 16.16 |
| +0C0h | 4 | Distance sideways from the line of the track points, 16.16, looked ahead by 1/32 of the velocity |
| +0C4h | 24h | Matrix of the car: sideways, up (+0D0h) and forward (+0DCh) axis |
| +118h | 24h | Axes of the track at the track point, when the car is placed on it: sideways, up (+124h) and forward (+130h) |
| +17Ch | 4 | 0, or the track point at which the car hit a wall with more than 0A0000h (10 m/s) |
| +180h | 4 | Second byte of the surface record of the ground polygon, 1 when there is none |
| +184h | 4 | Kind of surface: the low 6 bits of +180h |
| +188h | 24h | Axes along which the speeds +2B0h, +2B4h and +2B8h are measured |
| +1DCh | | Name of the car model, "MCF1" and so on, ending with 0; used for the names of its files |
| +1E8h | 4 | Number of the car: its index in `allCars` |
| +1ECh | 4 | Number of the player: index in `playerCars`, -1 for other cars |
| +1F4h | 1 | Flags: 1 ranked (in `rankedCars`), 4 player, 8 opponent. 10h, 20h and 40h: set by the bits 4, 8 and 10h of the setup (+21Ch). 2 is set together with 8, 10h and 20h |
| +1F8h | 4 | Crossings of the start line: laps driven |
| +1FCh | 4 | Crossings to make up for before +1F8h counts again. 1 at the start, grows when the line is crossed the wrong way |
| +218h | 4 | Speed factor of the catch-up option, 16.16 |
| +21Ch | 4 | Address of the [car setup](#car-setup) |
| +220h | 4 | Progress in the race, in track points. Higher is ahead |
| +224h | 4 | Step at which +220h last changed |
| +228h | 4 | Track point for which +220h was worked out |
| +230h | 4 | Number of finished laps |
| +234h | 4 | Step at which the current lap started. After the finish 200h less; `closeRaceResults` puts an estimated race time here for cars that did not finish |
| +238h | 20h | Time of each of up to 8 laps, in steps |
| +258h | 20h | Top speed in each of up to 8 laps, 16.16 |
| +278h | 4 | Position in the race from 1, 0 when the car is not in the standings |
| +280h | 4 | 2 when the car has finished, 1 when the race was left |
| +288h | 4 | Counts up while the car of a player faces the wrong way, once per update of its sounds. 0 when it faces the right way or has finished |
| +2B0h | 4 | Speed sideways, m/s in 16.16 |
| +2B4h | 4 | Speed along the up axis |
| +2B8h | 4 | Speed forward, negative backwards |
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
| +2ECh | 4 | Address of the engine data. In it, +0F0h is the highest engine speed of the dial and +168h a table of the gear ratios, 4 bytes for each gear |
| +2F0h | 4 | Engine speed in revolutions per minute |
| +590h | 4 | Number of contact sounds that follow |
| +594h | 18h each | Contact sounds of this step, six numbers as given to `addContactSound`. The second (+4) is the sound channel, the fifth (+10h) the strength |
| +60Ch | 4 | Colour, index in `mapCarColors` |
| +660h | 4 | Angle of the moving part of the body |
| +664h | 4 | Pitch of the body, added to +0C4h for drawing |
| +668h | 4 | Roll of the body, the same |

Proof: `addCarToLists`, `updateCarProgress`, `updatePositionsAndCatchUp`, `closeRaceResults`, `updateHudValues`, `updateLapCount`,
`updateCarDistanceToPlayers`, `placeCarOnTrack`, `updateCarGround`, `collideCarWithTrackSide`, `updateArcadeCarPhysics`, `updatePlayerControls`, `applyCarControls`, `recomputeSpeedAndClearSlide`, `getCarInstrumentValues`,
`sub_452F30`, `resetCarByButton`, `updateHitsAndBodySway`, `addContactSound`, `playPlayerCarSounds`, `buildMapCars`, `tiltCameraInCar`,
`animateCarBody`, `sub_46EA80`, `drawCar`.

## Car setup

What the menus chose for a car, found through +21Ch of the car. The first `drivenCarCount` cars have records of 40h bytes from
`carSetups`, the others records of 54h bytes from `looseObjectSetups`. Only the first two fields are proven for both.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Model of the car. 24h: the car does not take part in the standings |
| +4 | 4 | Kind of car: 1 player, 2 opponent. 4, 8 and 10h set the flags 10h, 20h and 40h of the car |
| +8 | 4 | 1: the gears are changed automatically |
| +0Ch | 4 | Colour, copied to +60Ch of the car |
| +10h | 4 | 0: the steering takes effect at once, otherwise gradually |
| +14h | 4 | 0: the accelerator moves by up to 18h per step, otherwise by up to 10h |
| +18h | 4 | 0: the brake takes effect at once, otherwise gradually |

Proof: `createCars`, `addCarToLists`, `updateCarProgress`, `checkRaceFinished`, `updateSimulationEngine`, `buildCarModel`, `applyCarControls`.

## Standings

`standingsCar`, 10h bytes per place, the leader first.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Number of the car (+1E8h), -1 when the place is empty |
| +4 | 4 | Progress (+220h) |
| +8 | 4 | Step of that progress (+224h). With equal progress the earlier one is ahead |
| +0Ch | 4 | 4 for the car of a player, 0 otherwise |

Proof: `updateCarProgress`, `getCarPosition`, `countCarsInStandings`, `updatePositionsAndCatchUp`.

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
| +0Ch | 4 | Track point, -1 unknown |
| +10h | 4 | Address of the polygon underneath, 0 when none was found |
| +14h | 4 | Address of the surface record of that polygon (see [track chunk](#track-chunk)) |
| +18h | 4 | Address of the normal of that polygon |
| +1Ch | 4 | Address of the polygon row of the track point |
| +6Ch | 2 | 1 when the last search changed the track point, 0 otherwise |
| +70h | 4 | Number of the polygon in the row, -1 not found |
| +74h | 4 | Chunk of the track |
| +78h | 4 | Number of the record of that chunk |

Proof: `sub_44A690`, `sub_44AE10`, `sub_44AF60`, `sub_44A960`, `sub_44ADA0`, `sub_449E60`, `sub_44A720`, `getGroundSurface`.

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
| +18h | 2 | One bit for each lane, compared with the lanes of a car by `sub_439400` |
| +1Ah | 2 | Distance from the point to the limit against the side direction, in 1/256 m |
| +1Ch | 2 | Distance to the limit along the side direction, in 1/256 m |
| +1Eh | 1 | Kind of both limits: low 4 bits the one of +1Ch, high 4 bits the one of +1Ah. 0: cars are not stopped there. 2: counts as a tunnel |
| +1Fh | 1 | Number of lanes: low 4 bits along the side direction, high 4 bits against it |
| +20h | 1 | Width of a lane against the side direction, in half metres |
| +21h | 1 | Width of a lane along the side direction, in half metres |

Proof: `placeCarOnTrack`, `collideCarWithTrackSide`, `keepCameraInsideWalls`, `keepCameraAboveGround`, `isCameraUnderCover`,
`isTunnelEightPointsAway`, `sub_449490`, `sub_44A930`, `resetCarByButton`, `placeTrafficCar`, `sub_44B080`.

## Track chunk

`trackChunks` is the address of one block for the whole track:

| Offset | Size | Meaning |
|---|---|---|
| +0C8h | 2 each | Number of the record of each chunk, -1 when it is not loaded |
| +320h | 1 each | Flags of each chunk: 2 wanted, 4 loaded |
| +450h | 118h each | 300 chunk records, described below |
| +14C70h | 2 each | Chunks that the current view may draw, made for every view |

A chunk record:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Address of the data of the chunk from the track file, 0 when it is not loaded |
| +4 | 4 | Address of its model: +4 is the number of vertices of its first group, +0Ch to +14h the number of polygons in the first five of the lists below (16-bit numbers) |
| +1Ch | 4 | Address of the polygon rows, 8 bytes for each track point of the chunk, after a header of 8 bytes |
| +20h | 4 | Address of the normals, 0Ch bytes each, after a header of 8 bytes |
| +24h | 4 | Address of the surface records, 2 bytes for each polygon, after a header of 8 bytes |
| +28h | 4 | Address of the standing objects |
| +2Ch | 4 | Address of the sound object, 0 none |
| +34h | 4 each | Addresses of six polygon lists, 8 bytes for each polygon (see [model polygon](#model-polygon)). The fifth (+44h) has the polygons that are searched for the ground |
| +4Ch | 2 each | Up to 100 chunks that can be seen from this one, the rest of the list is filled with -1 |
| +114h | 4 | First track point of the chunk |

A polygon row: +0 first polygon (16 bits), +2 number of polygons (8 bits), +4 and +6 two other track points to search when
the
place is not in this row, -1 none (16 bits). A surface record: +0 number of the normal, +1 kind of surface in the low 6 bits
(both 8 bits).

Proof: `sub_448BD0`, `sub_447310`, `resetTrackChunks`, `listTrackPolygons`, `collectTrackPolygons`, `sub_44ADA0`,
`sub_449E60`,
`sub_44A720`, `playTrackSounds`, `drawTrackObjects`, `sub_44A960`.

## Track view

What the drawing of the track remembers for each camera. `currentTrackView` is the address of the current record; the
records have
0C0h bytes and start at `dword_50DFA0`.

| Offset | Size | Meaning |
|---|---|---|
| +4 | 80h | [Place on the ground](#place-on-the-ground) of the camera. Its track point is at +10h, its chunk at +78h |
| +88h | 4 | Chunk of the camera |
| +8Ch | 4 | Number of the record of that chunk |
| +0A4h | 4 | View distance of polygons, 16.16 |
| +0A8h | 4 | View distance of chunks, 16.16 |
| +0B4h | 4 | Number of polygons after which no more chunks are taken |
| +0B8h | 4 | Number of chunks to look at |
| +0BCh | 4 | Number of the record |

Proof: `sub_446B20`, `selectTrackView`, `locateViewOnTrack`, `collectTrackPolygons`, `listTrackPolygons`, `addModelPolygons`,
`sub_446AA0`.

## Model polygon

A polygon of the track, 8 bytes.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 2 | Number of the texture |
| +2 | 2 | Light |
| +4 | 4 | Numbers of the four vertices, 8 bits each. They are used in the order +5, +4, +7, +6 |

Proof: `addModelPolygons`, `sub_446D50`, `getGroundLight`.

## Transformed vertex

A vertex as it is seen from the camera, 30h bytes.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 0Ch | Place seen from the camera, 16.16 |
| +10h | 4 | x on the screen, float |
| +14h | 4 | y on the screen, float |
| +1Ch | 4 | 1 / depth, float, scaled |
| +20h | 4 | Colour: alpha, red, green, blue |
| +24h | 1 | Sides of the view that the vertex is outside of: 1 left, 2 right, 4 bottom, 8 top, 10h depth |
| +28h | 8 | Place in the texture, two floats |

Proof: `transformVertices`, `transformSkidMarkVertices`, `sub_42B6B0`, `sub_42B970`, `addModelPolygons`.

## Texture record

1Ch bytes, filled by `loadTexture`.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Address of a copy of the head of the picture (14h bytes in `pictureHeaders`), width at +4 and height at +6 as in a [shape](#shape) |
| +4 | 10h | For each of the four corners of a polygon the number of the texture corner it gets. 0, 1, 2, 3 after loading |
| +14h | 4 | Handle of the texture |

Proof: `loadTexture`, `getTextureSize`, `sub_42B6B0`, `sub_42AD80`, `drawImageRectangle`, `sub_446D50`.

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
| 3, 4, 5, 16h | `sub_42C4C0` | `buildHorizonList` (3), `drawInsects` (4), `drawParticle` (4 and 5) | Picture on the screen |
| 6 | `sub_42C8B0` | `drawRain`, `drawSnowflakes`, `drawLightStreaks`, `drawLensSplats` | The same, with a kind of blending of its own |
| 7 | `sub_42C0D0` | `setGouraudQuadEntry` | Quad on the screen with a colour for each corner |
| 8, 9 | `sub_42B6B0` | `addModelPolygons`, `addRoadMarkings` (8), `transformCarPart` (8) | 3D polygon with a texture |
| 0Ah | `sub_42B970` | `drawSkidMarks`, `sub_4755C0` | 3D polygon with one colour for all corners |
| 0Bh | `sub_42BBA0` | `drawParticle` | As 0Ah, with blending |
| 0Ch-0Fh | `sub_42B170` | `transformCarPart` (0Ch) | 3D triangle |
| 11h | `sub_42A8B0` | | Line in a colour of the palette |
| 12h | `sub_42A7D0` | `prepareMapTrack` | Line |
| 13h | `sub_42AAC0` | | Quad on the screen in a colour of the palette |
| 14h, 15h | `sub_42AD80` | `buildHudText`, `addReplayPanelPicture` | Rectangular picture |
| 18h | `applyClipWindowEntry` | `buildClipWindow`, `addMirrorClipWindow` | Nothing: sets the clip window |
| 1Ah | `applyPaletteEntry` | `sub_475880` | Nothing: chooses a palette |
| 1Bh | `applyDrawStateEntry` | `listDrawState`, `beginHorizonList`, `finishHorizonList` | Nothing: changes a drawing state |
| 1Dh | `drawColouredQuad` | `sub_47D1A0` | Quad on the screen in one colour |
| 1Eh | `drawImageRectangle` | `buildMapCars` | Rectangular picture in a colour |
| 1Fh, 20h | `sub_42AF00`, `sub_42B320` | `transformCarPart` | Triangle and quad of a car, drawn a second time with a light texture |
| 21h | `sub_42BCD0` | | Quad on the screen with a colour for each corner |

3D polygons, types 8 to 0Fh, 1Fh and 20h (24h bytes):

| Offset | Size | Meaning |
|---|---|---|
| +0Ah | 2 | 3: the back side is not drawn. Other values: drawn from both sides |
| +0Ch | 10h | Addresses of the four [transformed vertices](#transformed-vertex), three for a triangle |
| +1Ch | 4 | Address of the [texture record](#texture-record) |
| +20h | 4 | Types 8 and 9: light of the corners. Types 0Ah and 0Bh: colour, 0 leaves the colour as it is |

Pictures on the screen, types 3 to 6 and 16h (38h bytes):

| Offset | Size | Meaning |
|---|---|---|
| +8 | 20h | x and y of the four corners |
| +28h | 4 | Address of the texture record |
| +2Ch | 4 | Alpha, red, green, blue, one byte each |
| +34h | 4 | 1 / depth of all corners, float |

Type 7 (40h bytes): +8 x and y of the four corners, +28h a colour for each corner (alpha, red, green, blue), +3Ch 1 /
depth as
float. Type 21h has the corners and colours at the same places.

Type 12h (14h bytes): +8 x1, +0Ah y1, +0Ch x2, +0Eh y2 as 16-bit numbers, +10h alpha, red, green, blue.
Type 11h: +8 colour (8 bits), then the same four numbers from +0Ah.

Type 13h: +8 x and y of the four corners, +28h colour (8 bits). Type 1Dh (34h bytes): the corners, +28h alpha, red, green,
blue.

Types 14h and 15h (24h bytes) and 1Eh (28h bytes): +8 x, +0Ch y, +10h width, +14h height, +18h and +1Ch place in the texture,
+20h address of the texture record; type 1Eh has a colour at +24h.

Type 18h (14h bytes): 16-bit numbers. +8 is 1 to drop the drawing origin and clear the window, +0Ah left, +0Ch top, +0Eh
right,
+10h bottom. A negative +0Ah stands for the clip window of the view.

Type 1Ah (0Ch bytes): +8 number of the palette (8 bits). Type 1Bh (10h bytes): +8 value, +0Ch state.

Proof: `installDrawRoutines`, `allocDrawMemory`, `joinDrawLists` and the routines in the table of types.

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

Proof: `selectFont`, `sub_4867D8`, `findFontCharacter`, `sub_4866D0`, `getTextWidthOfLength`.

## Menu

For example `mainMenu` and `trackMenu`.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Address of the name of the art file, 0 when the menu loads none |
| +8 | 2 | Number of the menu, index in `menuRunners` |
| +0Ah | 2 | Selected item, 64h none |
| +0Ch | 4 each | Addresses of the items, 0 at the end |

Proof: `openMenu`, `sub_40F5C0`, `handleMenuKey`, `drawMenuItems`, `skipDisabledMenuItem`, `movePointerToSelectedItem`.

## Menu item

An item with a text (14h bytes):

| Offset | Size | Meaning |
|---|---|---|
| +0 | 1 | 2; with 0 the text is drawn but cannot be selected |
| +2 | 2 | Number of the text |
| +4 | 4 | What Enter does: address of the next menu, 0 stay, -1 back with the settings kept, -2 back with the old settings, -3 leave the menus |
| +8 | 1 | Flags: 1 disabled, 2 "..." behind the text, 4 ":" behind the text, 8 left one of a pair, 10h right one of a pair |
| +9 | 1 | Kind of action, 0 to 18h, chosen from in `handleMenuKey` |
| +0Ch | 4 | For most kinds the address of the setting that the item changes |
| +10h | 4 | Address of the numbers of the texts of the choices, 16 bits each, 0 at the end. `noChoices` when there are none |

An item with a picture has 1 at +0. Bit 0 of +2 hides it, +4 is the name of its shape and +8 the name of the shape when it is
selected, four letters each.

Proof: `drawMenuItems`, `handleMenuKey`, `skipDisabledMenuItem`, `movePointerToSelectedItem`.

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

## Control binding

A 32-bit number that tells which key, button or axis does something: `controlSteerLeft` to `controlShiftDown` in the
settings, and
`controlBindings` in a race. The low 8 bits are the kind:

| Kind | Name | Rest of the number |
|---|---|---|
| 0 | Null | Nothing is bound |
| 1 | Analog | Bits 24-26 axis, bits 28-31 joystick |
| 2 | Button | Bits 8-12 button, bits 24-31 joystick |
| 3 | Key | Bits 8-15 scan code |
| 4 | Intface | Bits 8-15 scan code, bits 24-31 key code |

`controlBindings` has 58h bindings: for each of two players 4 axes and 8 buttons, then 20h actions and 20h extra controls.
The kinds are described by `off_4D98A4`, 0Ch bytes each: +0 name, +4 routine that reads the control, +8 routine called
when it
is bound.

Proof: `packControlBinding`, `resetControls`, `sampleControls`, `clearControls`, `sub_45B380`, `sub_477C70`, `sub_4777B0`.

## Memory pool

`memoryPools`, 16 records of 18h bytes. Bits 8-11 of the flags of an allocation choose the pool.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | First block, a marker with the name "LOW" |
| +4 | 4 | Last block, a marker with the name "HIGH" |
| +8 | 4 | Alignment of the blocks, minus 1 |
| +0Ch | 4 | Alignment minus 1 for allocations with the flag 40h |
| +10h | 4 | What happens when the pool is full. 0: `sub_484A00` drops a block, otherwise `sub_4A4508` moves one |
| +14h | 4 | Guard bytes behind each block, 0 or 4 |

Proof: `sub_48438C`, `allocateFromPool`, `findMemoryBlock`, `sub_484B64`, `sub_4A4508`.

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

Proof: `allocateFromPool`, `releaseMemoryBlock`, `sub_48438C`, `sub_484D40`, `findMemoryBlock`, `sub_4A4110`,
`sub_4A4508`, `sub_484A00`.

## Critical section

18h bytes. In use it is a CRITICAL_SECTION of Windows. Unused ones are in the list `freeCriticalSections`:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Next unused one |
| +4 | 4 | 46524545h ("FREE") |

Proof: `createCriticalSection`, `deleteCriticalSection`, `sub_4899E0`.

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
| +0Ch | 4 | Added to the offset of every read |
| +18h | 4 | Request being handled |
| +1Ch | 1Ch | [Linked list](#linked-list) of free requests |
| +38h | 1Ch | Finished requests |
| +54h | 1Ch | Finished requests whose callback has not run |
| +70h | 1Ch | Waiting requests |

A request (28h bytes):

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Next request in the list |
| +4 | 4 | Number of the request |
| +8 | 4 | Buffer |
| +0Ch | 4 | Offset in the file |
| +10h | 4 | Size |
| +14h | 4 | Flags for the allocation of the buffer |
| +18h | 4 | [Memory block](#memory-block) of the buffer |
| +1Ch | 4 | File name |
| +20h | 4 | 1 read a whole file, 2 open, 3 read, 4 close; 0 after an error |
| +24h | 4 | Callback, 0 none |

Proof: `startAsyncReader`, `stopAsyncReader`, `getAsyncReadStatus`, `sub_485930`, `sub_485A10`, `sub_485C38`, `sub_48549C`.

## Open file

`openFiles`, 20h bytes each, `openFileLimit` records. The handle that the game passes around is the complement (NOT) of
the index.

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | Handle of Windows, -1 when the record is free |
| +4 | 4 | How the file was opened: bit 0 reading, bit 1 writing |
| +8 | 4 | Block size. `seekFile` rounds positions down to it |
| +0Ch | 2 | Index of its critical section in `dword_512160` |
| +0Eh | 2 | Not 0: the file pointer of Windows has to be set before the next read |
| +10h | 4 | Mapping object, 0 when the file is not mapped |
| +14h | 4 | Address of the mapped file |
| +18h | 4 | Position |
| +1Ch | 4 | Size |

Proof: `openFileHandle`, `readFromFileHandle`, `sub_459E40`, `seekFile`, `closeFileHandle`, `sub_45A420`, `mirrorFileThread`.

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
| +4 | 4 | Updates left |
| +8 | 4 | Angle |
| +0Ch | 4 | Spin, added to the angle on every update and slowed down |
| +10h | 0Ch | Place on the track |
| +1Ch | 0Ch | Movement per update |
| +28h | 0Ch | Place seen from the camera |

Proof: `addParticle`, `updateParticles`, `spinParticle`, `sub_4747C0`, `sub_4747E0`, `sub_433BA4`, `drawParticles`,
`drawParticle`.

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
poses of 14h bytes: place (0Ch) and turn (8).

Proof: `startAnimation`, `stopAnimation`, `getAnimationPose`, `isAnimationPlaying`, `sub_440AB0`, `sub_440A40`.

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

The sound library has its own table, `soundBanks`, 8 bytes each, with the address of the bank at +0 (0 when free).

A bank file:

| Offset | Size | Meaning |
|---|---|---|
| +0 | 4 | 6C4B4E42h ("BNKl") |
| +4 | 1 | Version |
| +6 | 2 | Number of sounds. 80h is assumed for version 0 |
| +8 or +0Ch | 4 each | Offsets of the sounds, each counted from its own place, 0Ch from version 2 on. They are changed to addresses after loading |

Proof: `loadSoundBank`, `loadRaceSoundBanks`, `freeSoundBanks`, `playOnSoundChannel`, `addSoundBank`, `removeSoundBank`,
`playBankSound`, `sub_486170`.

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
| +0Ch | 1 | 0 free, 1 plays |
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

Proof: `sub_4A80C4`, `sub_4A53BC`, `sub_4A8BF0`, `sub_4A5170`, `sub_49E020`, `sub_49DBA8`, `setSoundPan`,
`fadeSoundVolume`, `stopSound`,
`findSoundVoice`.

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
| +0 | 5B0h | Race settings, copied from `dword_5121F8`. When a replay is loaded, the 2Ch bytes from `languageNumber` keep their current values |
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
