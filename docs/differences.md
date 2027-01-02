# Differences from upstream

This fork starts from [zaps166/NFSIISE](https://github.com/zaps166/NFSIISE) (branch `master` here) and changes how
the game is drawn. The aim is an improved, modern edition, so how the game plays may change too where that makes it better.
So far [traffic](#traffic) and [opponents](#opponents) do; the physics of the player's car stay those of the original. A local tool compares the cars of two builds after every physics step to check that.

In the pictures the left half is upstream and the right half is this fork, at the same place.

## View distance

![A coastal road: upstream cuts the sea off, this fork draws it to the horizon](images/coast.jpg)

- The whole track is drawn in single player, as far as it can be seen, with its road markings and in the rear view
  mirror too. The original drew only a short stretch, because of the hardware of 1997.
- Gaps between nearby parts of the road are filled with generated terrain.
- Polygons deeper than 620 m are kept, so distant track no longer vanishes near the centre of the screen.
- Not changed: split screen and Monolithic Studios keep their original view distance.

## Cars and effects in the distance

![A coast road: upstream shows an empty road, this fork shows the opponents 300 m ahead](images/distant-cars.jpg)

- Opponents, traffic and the loose objects on the road (crates, logs, carts) are drawn as far as the track is. The
  original drew them up to 200 m, and up to 150 m in the mirror.
- Smoke, dust, sparks and skid marks are drawn as far as the track is too, instead of 50 m.
- The last 512 pieces of skid marks stay on the road instead of 64, and there is room for 512 particles of smoke, dust and
  sparks instead of 120.
- In split screen and on Monolithic Studios they end where the track ends, at 440 and 500 m.

## Traffic

- Traffic comes onto the track 600 to 640 m ahead of the player. The original put it down at 200 to 240 m, often in plain
  sight once the whole track was drawn. It leaves the track 732 m ahead instead of 244 m.
- Behind the player both distances are those of the original.
- There are 8 traffic cars instead of 4, and the limits of the tracks that allowed only 3 or 4 at a time are doubled,
  because the cars are now spread over about twice as much road.
- In network play every computer works out the traffic for itself, so all players need the same version.

## Opponents

![An opponent with turned front wheels in a bend, and one that leaves skid marks and smoke](images/opponents.jpg)

Both halves of this picture show this fork.

- **Calmer changes of place.** The original chose the lane anew eight times a second and often went back at once. An opponent now
  stays in its lane unless another one is clearly better, and stays on its side behind a car ahead. It still avoids obstacles
  and blocks the player.
- A sideways move starts and ends gently, instead of at full speed.
- **The nose points along the way of travel**, in bends about 2 degrees to the inside instead of 7 to 8.
- **The front wheels turn** in bends. They always pointed straight ahead.
- **Skid marks, smoke and squealing tyres** in very fast bends and when braking hard. The marks are drawn up to 230 m away, the sound
  is heard up to 60 m, as before. Traffic leaves no marks.
- The pace is the same: after 80 s the opponents were within 2 % of their old distance on three tracks.
- Replays saved before this change play out differently, because a replay races again from the recorded inputs.
- In network play every computer works out the opponents for itself, so all players need the same version.

## Thinner fog

![A snowy track: with the original fog the distant road is a grey shape, with the thinner one it has its texture](images/fog.jpg)

Both halves of this picture show this fork: left with the original fog, right with the thinner one.

- The original fog hid the place where the track used to end. The thinnest of the 20 fog densities of each track is now
  0.35 times the original, so distant parts keep their textures but still look hazy.
- The denser ones, for foggy places, the rear view mirror and night, change less the denser they are. The densest,
  used in the mirror and at night, is less than 1% thinner.
- The fog also covers the sky and the pictures of the horizon, so their colours are stronger too.
- Not changed: split screen and Monolithic Studios keep the original fog.

## Foggy stretch

![The temple on the snowy track: clear without the fog, fading into it with the option on](images/foggy-stretch.jpg)

Both halves of this picture show this fork: left with the option off, right with it on.

- On the snowy track (track file 7) fog gathers step by step on the open heights with the temples and clears again
  before the tunnel. This is an addition: the original has fog only on the other mountain of that track.
- Only the picture changes. Opponents do not drive differently in the fog.
- Not in split screen.
- Option: `video.extra_fog` (default `true`).

## Horizon in wide windows

![A bridge: upstream shows a short flat backdrop, this fork shows the city and a horizon to the window edges](images/bridge.jpg)

- The pictures of the horizon are drawn in the same perspective as the track: they stay straight, turn with the
  track and reach the edges of ultrawide windows.
- Where a picture shows the far edge of a sea or a plain, that edge is at eye level.
- The pictures are placed without rounding to the 640x480 pixels of the original, so they no longer jump.

## Smooth motion

- Races are drawn at the refresh rate of the display. The physics still makes 64 steps per second; a frame between
  two steps shows cars and cameras between the places they had after those steps.
- The picture is up to one step (16 ms) later than in upstream.
- Smoke, sparks, rain, moving objects of the track and the HUD still move 64 times per second.
- Network play draws one frame per step, as upstream does.
- Option: `video.smooth_motion` (default `true`).
- `video.vsync = false` removes the limit: races are then drawn as often as the computer can, for measuring.

## Track textures

![A wooden hut: blurred planks on the left, sharp planks on the right](images/textures.jpg)

- The disc holds the textures of every track twice. The 3dfx version has more colours, the software version up to four times
  as many pixels, but only 128 colours per track. Upstream uses the 3dfx ones.
- While a track loads, this fork takes the colours from the 3dfx texture and adds the fine detail of the software one.
  No new pictures are needed, and none are invented.
- A texture stays as it was when its partner is not larger or shows something else. The horizon, cars and menus are not
  changed.
- Split screen and Monolithic Studios get the sharper textures too.
- Option: `video.sharper_textures` (default `true`).

## Picture quality

- Mipmaps and anisotropic filtering keep distant roads sharp and stable.
- Optional 2x supersampling for smooth edges. Option: `video.supersampling`.
- Movies are drawn in full colour, without the 16-bit dithering of the original.
- In the any-aspect display mode, the area beside 4:3 menus and movies shows a blurred copy of the picture instead
  of black bars.
- Road markings, skid marks, particles and car shadows are no longer cut off near the edges of wide windows.

## Speed

- Triangles with up to 16 textures go to the graphics card in one call, instead of one call per polygon.
- The translated game code writes whole registers, so the game thread no longer stalls on partial ones.
- Pictures that are drawn with several palettes keep one texture for each, instead of a new upload at every change.
- The compiler is told that the registers of the translated code are not part of the game's memory, so it no longer
  stores and reloads them around every memory access.
- Blending is chosen per vertex, and a call can use up to 16 textures: about 650 calls per frame instead of 2500.
- Polygons whose corners lie on one line after the game's rounding cover no pixel, and are left out before their
  light and texture are worked out. They are a fifth to two fifths of the triangles, most of them in the mirror.
- Together these about halve the CPU time of a frame: from 10-15 ms to 4-8 ms in a 3440x1440 window on a Ryzen 7 7700X.

## Numbers restored from the original program

The disassembly that upstream is built from took three plain numbers for addresses, because they fall into the
address range of the program. The built game then used the address of a label instead of the number, and that
address moves whenever variables are added. The relocation table of the `NFS2SEA.EXE` on the game disc shows that they are
numbers, and a search of the whole program with that table found no other such place. The disassembly was made from a
later version of the program, with other addresses and with TCP play, so the two were compared by the numbers and the
instructions around them, not by address.

- 80.0 m/s as a speed limit of the simulation physics (`updateSimulationCarPhysics`): above it a term that follows
  the turning speed of the car is multiplied by 1.5. Upstream and earlier builds of this fork used about 81.6, so
  the physics differs from them between 288 and 294 km/h in simulation mode.
- 80.0 as the distance of middle track detail (`initTrackView`) and of car detail in one camera mode
  (`selectVisibleCars`), and 90.0 as the distance up to which an effect of hits and body sway is applied
  (`updateHitsAndBodySway`).
- 5551212 as a return value of `loadSettings` that nothing reads.

## How it is built

- The game code is still the original, translated from `src/asm/NFS2SE.asm`. The changes are hooks from that code
  into C++ in `src/game`: `terrain.cpp` (view distance, filler terrain), `traffic.cpp` (where traffic starts and ends),
  `opponents.cpp` (lanes, steering, wheels and tyre slip of the opponents), `widescreen.cpp` (horizon),
  `track_pictures.cpp` (track textures), `frame_blend.cpp` (smooth motion).
- What is still open: the TODO list in the [README](../README.md#todo).
