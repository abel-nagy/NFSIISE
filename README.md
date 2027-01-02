# NFSIISE

![The same place in upstream (left) and in this fork (right)](docs/images/bridge.jpg)

This is a fork of [zaps166/NFSIISE](https://github.com/zaps166/NFSIISE). Left: upstream, right: this fork.

## What this fork changes

- **The whole track is drawn**, as far as it can be seen, instead of the short view distance of 1997.
- **Cars, loose objects, smoke and skid marks are seen from afar**, instead of appearing 200 m or 50 m away.
- **Traffic comes onto the track 600 m ahead** instead of 200 m, so that it no longer appears in plain sight, with twice the cars to keep the road as busy.
- **Opponents drive more naturally**: they change lanes calmly, point along the road, turn their front wheels, and leave skid marks where they brake hard.
- **Thinner fog**, so that distant parts of the track keep their textures instead of turning into a single flat colour.
- **A foggy stretch on the snowy track**, around the temples. The original does not have it; `video.extra_fog` switches it off.
- **The horizon fits wide windows**: straight, in the perspective of the track, reaching the edges of ultrawide windows.
- **Smooth motion**: races are drawn at the refresh rate of the display instead of 64 frames per second.
- **Sharper track textures**: the detail of the software version on the disc with the colours of the 3dfx version.
- **Sharper picture**: mipmaps, anisotropic filtering, optional 2x supersampling, movies in full colour.
- **No black bars**: the area beside 4:3 menus and movies shows a blurred copy of the picture.
- **Faster drawing** of the longer view.
- **Three numbers of the original restored**: the disassembly had taken them for addresses, one of them a speed limit of the simulation physics.
- **A table of hot keys restored to its size**: the disassembly had it as 86 instead of 86h bytes. No effect was found in play.

The aim is an improved, modern edition of the game: it may differ from the original where that makes it better. So far
traffic and opponents do; the physics of the player's car are those of the original. In network play all players need the same version.
Details, pictures and options: [docs/differences.md](docs/differences.md).

## Readable game code

The game code is a disassembly of the original program, `src/asm/NFS2SE.asm`, in which upstream leaves nearly every
routine and variable under a generated name such as `sub_4848FC` or `dword_5118A0`. This fork gives them real names,
part by part, with a line on what each routine does and what its arguments are. The machine code stays identical:
every renaming is checked by comparing the built program byte for byte.

A name goes in only when the code proves it, and a second reading tries to refute it first. A doubtful routine keeps
its generated name.

| | Named | Of | Share |
|---|---|---|---|
| Routines | 2341 | 2370 | 99% |
| Variables | 3129 | 3674 | 85% |

Named so far: the race loop, timing, cameras, drawing of the track, cars, weather, horizon and HUD, race sound, replay,
pause menu, the menus and their settings, the library routines for memory, files, pictures, text and sound, the car
physics, computer drivers, traffic, collisions with the roadside and between cars, force feedback, car models and
colours, the result screens, tournament, knockout and records, network play down to the TCP layer, the rest of the menus, control set-up, mouse, joystick and keyboard input, the
drawing lists, the set-up of network games, and the library routines for the timer, key queue, window messages and
sound banks, and the lower layers of the libraries: network transport, draw buffers, the film player, streams, the
sound mixer with its echo and sample readers, files, memory and threads.
Still with a generated name: 29 routines that the wrapper code refers to by that name or that nothing calls, and
variables whose meaning the code does not prove.
The record layouts worked out so far: [docs/records.md](docs/records.md).

Cross-platform wrapper for Need For Speed™ II SE with OpenGL 2.0 / OpenGL ES 2.0 rendering and TCP multiplayer.

The wrapper is written in C++20 and uses SDL3; its source is located in
`src/`. The original 32-bit game code is ported to portable C++ for 32/64-bit
little-endian CPUs and regenerated from `src/asm/NFS2SE.asm` by
`src/tools/nfs_asm_to_cpp.py` during the build.

## Requirements

- CMake 3.16 or newer and Ninja (the examples below use the Ninja generator)
- A C++20 compiler (Clang/GCC on Linux; Apple Clang on macOS; MinGW-w64 on Windows)
- SDL3 3.4 development package with CMake config files
- Python 3 (used at build time to generate `src/game/NFS2SE.cpp`)
- Git submodules: `src/asm` and `src/third_party/toml++`

Initialize submodules after cloning:

```sh
git submodule update --init src/asm src/third_party/toml++
```

## Build

Build a release binary on Linux from the repository root:

```sh
cmake -S src -B build/release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/release
```

The resulting Linux binary is `build/release/nfs2se`. On macOS, build natively
with Apple Clang and an SDL3 3.4 CMake package using the same commands.

For Windows, cross-compile with the MinGW-w64 toolchain:

```sh
cmake -S src -B build/windows-release -G Ninja \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_TOOLCHAIN_FILE="$PWD/src/cmake/toolchains/mingw64.cmake"
cmake --build build/windows-release
```

The resulting Windows binary is `build/windows-release/nfs2se.exe`. Use
`src/cmake/toolchains/mingw32.cmake` instead of `mingw64.cmake` for a 32-bit
Windows build (in a separate build directory if needed).

For Android (API 25 / Android 7.1 or newer), install Android SDK platform 36,
build-tools 35.0.0, NDK 27.3.13750724 and SDK CMake 3.31.6. Copy the SDL3 3.4
`.aar` from the SDL3 3.4 Android archive into `src/Android/app/libs/`, set
`ANDROID_HOME` and `JAVA_HOME` (JDK 17+), then build with Gradle:

```sh
cd src/Android
./gradlew assembleRelease
```

The installable APK is
`src/Android/app/build/outputs/apk/release/app-release.apk` (arm64-v8a and
armeabi-v7a).

## Run

Copy the `fedata` and `gamedata` directories from the Need For Speed™ II SE
CD-ROM (the game data is not included in this repository) into the
`Need For Speed II SE/` directory. This directory already contains the
required text files (`text.eng`, `text.fre`, `text.ger`, `text.ita`,
`text.spa`, `text.swe`). Run `nfs2se` (or `nfs2se.exe` on Windows) with the
current directory containing:

- `fedata/pc/`
- `gamedata/`
- `text.eng`, `text.fre`, `text.ger`, `text.ita`, `text.spa`, `text.swe`

Use the bundled `text.*` files from this repository, not the original ones
from the CD-ROM, because the bundled files have been modified for this port.

The wrapper resolves existing path components case-insensitively; if multiple
case variants match, it shows an error and exits. `open_config.bat` in
`Need For Speed II SE/` opens the Windows configuration file in Notepad.

On Android, long-press the app icon and use the **Import game data** shortcut
to select a ZIP file containing `fedata/` and `gamedata/`; the required `text.*`
files are bundled in the APK.

The Android back button acts as `Escape`. Configuration and saves are stored in
the app's private storage.

## Configuration

Configuration is stored in TOML v1 and is created with defaults on first run:

- Linux/macOS: `~/.nfs2se/nfs2se.toml`
- Windows: `%APPDATA%\nfs2se\nfs2se.toml`
- Android: app private storage

The available options are described in comments in the generated TOML file.
There are no command-line or environment-variable configuration overrides.

## Features and status

- Native C++ port for 32/64-bit little-endian CPUs, with the Win32/Glide
  wrapper replaced by C++20 and SDL3.
- Shader-based Glide renderer over OpenGL 2.0 or OpenGL ES 2.0, with native
  non-power-of-two texture dimensions (no downscaling/resampling) and palette
  support.
- Cockpit view.
- Night-mode cheat (hold `N` while loading a race).
- In-game "level of detail" option in Graphics Options switches between
  maximum detail and the original distance/load-based dynamic LOD mode.
  On slower hardware set it to `original` for better performance.
- Keyboard, mouse, game controller with force feedback, touch input and TCP network
  play. Serial/modem and IPX legacy paths were removed.
- Language selection for the six original game languages.
- In-game "display mode" option in Graphics Options switches between integer
  scaling (640x480), bilinear scaling (640x480), 4:3 aspect fit and the default
  any-aspect mode (3D fills the window with preserved proportions, menus stay
  4:3 with the pause menu as a centered overlay, cockpit/HUD keep proportions
  and HUD panel backgrounds stretch to the window edges).

## TODO

- Opponents, seen while playing after the change of their driving (causes not looked into yet):
  - Their wheels disappear at a rather short distance.
  - Skid marks of opponents float in the air on Pacific Spirit, on the slope right after the bridge.
  - The cars sometimes seem to float or to hop.
  - They still slide sideways: neither a change of lane nor a bend looks like steering. The measurement agrees: the time spent moving sideways hardly fell, see [docs/opponent-driving-plan.md](docs/opponent-driving-plan.md#result).
- Generate the ground between distant parts of the track, so they do not float.
- Continue the sea of a track to the horizon, so that from high places it also reaches the picture of the horizon without a gap.
- Enlarge the track textures 2x with an AI model (4x-SGI, run locally), on top of the sharper textures. Tried on one track: road, grass and wood gain detail. Leave out very small pictures, where it invents a scaly pattern, and the cars, where it hardly shows. Needs more than the 8 MB of texture memory, and a loader of its own for the files, because the game's cannot read 14 MB. Publish only the script that makes the pictures, not the pictures.
- Later: weather in general, as an option, instead of single effects: rain, snowfall up to a snowstorm, and fog, each on the tracks it suits. The game already has rain and fog that changes along the track; the foggy stretch on the snowy track is the first piece.
- Draw the clouds in the mirror too: its sky is a plain colour.
- Move smoke, sparks, rain, moving objects of the track and the HUD at the refresh rate of the display too: they still move 64 times per second. Network play still draws 64 frames per second, because drawing between steps is not tested there.
- Place the other flat elements (the gradient of the sky, smoke, sparks) without rounding to whole 640x480 pixels, as was done for the horizon.
- Find the cause of the single slow frames in races: about 8 in 4 minutes, each almost exactly 29 ms instead of 16 ms, so probably a repeating event and not the amount of track drawn. First measure without MangoHud, which may cause them itself.
- Draw the two triangles of a quad with four shared vertices and an index list, instead of six vertices. Estimated 4-6% less CPU time per frame. Best done as part of the new renderer below.
- Decide about a routine that the disassembly lacks: `dword_48DF80+8` is the address of a callback (original 48DF88h to 48DFA7h, probably a connect timeout), of which only the first 4 bytes are kept, as data. When a player leaves a TCP game, the host gets there through `disconnectNetPlayer` and `sub_48E1EC`, which looks up `eac.ea.com`; if that name resolves and the connection is pending, `openTcpConnection` calls the address and the game crashes. Read from the code, not reproduced. The name does not exist any more (no DNS record on 2027-01-01), and then the lookup fails and nothing happens, so this cannot occur unless the name is given an address again. The routine cannot be taken from the game disc: its `NFS2SEA.EXE` is an earlier version without this code. It needs the updated program that the disassembly was made from.
- Compare the data of `src/asm/NFS2SE.asm` with the program it was made from, to find more data that the disassembly lost (two bytes of the table `bitMasks` were put back, proven by the program on the game disc). The asm file comes from a later build than `NFS2SEA.EXE` of the disc, with other addresses, and no trustworthy source for that build was found. Should it turn up: `build/devtools/cmpexe.py` compares byte by byte at the addresses in the label names of the upstream file, `build/devtools/cmpdata.py` compares by content across versions and shows only candidates.
- Decide whether the control and shift keys should reach the game: `keyEvent` in `src/win32/user32.cpp` passes a scan code only for SDL scancodes below 100, and these keys have 224 and above. So their entries in `keyStates` stay 0. Typing is not affected: characters reach the game as `WM_CHAR` from the text input of SDL, so capital letters work (tried in the name entry). What is lost is only what the game reads from `keyStates` itself: the tables `shiftedKeyCodes` and `controlKeyCodes` of `translateScanCode`, and the hidden choice of more cameras with C or B and the right shift key in `initCameras`. Upstream has the same gap.
- Errors found in the game code while naming it, read from the code and left as they are:
  - With a missing or unreadable music file the game waits forever at the start of the music, holding the sound lock: `restartStreamFile` and `restartStreamFileOpen` wait in `replaceStreamRequests` for an event that the stream thread never signals when the file cannot be opened. An error of the original, not with complete game data.
  - `setSoundEchoShare` gives only the first voice of a sound the echo share that was asked for; every further voice gets the result of the voice before it. Probably an error of the original.
  - `lockWindowSurface` lacks a call that the disassembly left out (original 490738h, commented out), and `setDrawBufferPixels` behind it returns without taking four registers off the stack. Nothing reaches either of them.
  - `getShapePalette565` writes 400h bytes for a palette of type 2Dh into the 200h byte buffer of `drawShapeScaled`. An error of the original.
  - After one kind of answer `sendServerRequest` does not clear its waiting flag, and from then on every request to the game server returns at once. An error of the original, in code for a server that no longer exists.
  - `setUpMenuMouse` stops counting at 28h items but still writes the values of a further item, one word behind each of its five arrays. Matters only for a menu with more than 28h items. Whether there is one was not checked.
  - `sortCarsByTrackAndProgress` compares each car always with the one behind it instead of with the cars in front, so `carsByProgress` is not really sorted. Only `updateHiddenTrafficCar` reads the list, to see how far the race is.
  - `selectVisibleCars` tests cars against the edges of the view with the rows of the transposed camera matrix instead of its columns, so it can keep or drop the wrong cars.
  - `updateCarRoadAxes` compares a 16.16 number, read as a whole number, with 0.5, so every value above 0 passes the test.
  - `updateArcadeSteering` uses a local variable that was never set when a car of model 0Eh is in a slide of state 2 to 4.
  - The camera of mode 6 looks up a speed class in a table of eight without an end check. Above 140 m/s along the track `updateCameraAlongTrack` and `startCameraAlongTrack` read on behind the table.
  - `loadRaceSoundBanks` lets car model 0Fh through to tables of 15 names, so it would load the first name of the next table. Harmless as long as no car has this model.
  - `addTimerCallback` and `removeTimerCallback` raise the guard `timerTickBlocked` only in a register and write the old value back, so it never keeps the timer from running while they change the list.
  - The test of G and the right shift key at the end of `createCars` compares with 0 and never succeeds, so `arcadeSlopeGravityLimit` always gets the same value.
  - `readMouse` takes every result of GetDeviceData other than 0 as an error and drops the mouse events, also the result 1, which DirectInput gives for a full buffer with valid data. No effect here: our GetDeviceData returns only 0.
  - `setForceEffectParameters` can never take its start mode 3: the place that tests for it is reached only with mode 1 or 2. Only `bindVibrationToButton` asks for mode 3.
  - `addFoundJoystick` has no limit at 16 joysticks, the 17th would be written behind `joystickDevices`. When the sharing cannot be set, it also leaves the first interface unreleased and the device in the list without counting it. Cannot happen here: two joysticks are reported at most.
  - `openMouse` leaves `mouseDevice` set when a step after CreateDevice fails, so the next call takes the mouse as open.
- Later, after the points above: a renderer on SDL_GPU that lets the graphics card do the 3D work, as the base for shadows and lights. The plan: [docs/gpu-renderer-plan.md](docs/gpu-renderer-plan.md).

## Function keys in-game

- `F1` — toggle rain
- `F4` — toggle horizon
- `F5` — toggle HUD (player 1)
- `F6` — toggle HUD (player 2)
- `F7` — toggle mirror
- `F8` — toggle music
- `F9` — toggle sound effects
- `F10` — brightness
- `F11` — reset car (player 1)
- `F12` — reset car (player 2)

## License

The wrapper source code is covered by the repository `LICENSE` (MIT).
Generated game code and third-party components remain subject to their own
respective rights and licenses; Need For Speed™ II SE is a trademark of
Electronic Arts.
