# NFSIISE

![The same place in upstream (left) and in this fork (right)](docs/images/bridge.jpg)

This is a fork of [zaps166/NFSIISE](https://github.com/zaps166/NFSIISE). Left: upstream, right: this fork.

## What this fork changes

- **The whole track is drawn**, as far as it can be seen, instead of the short view distance of 1997.
- **The horizon fits wide windows**: straight, in the perspective of the track, reaching the edges of ultrawide windows.
- **Smooth motion**: races are drawn at the refresh rate of the display instead of 64 frames per second.
- **Sharper track textures**: the detail of the software version on the disc with the colours of the 3dfx version.
- **Sharper picture**: mipmaps, anisotropic filtering, optional 2x supersampling, movies in full colour.
- **No black bars**: the area beside 4:3 menus and movies shows a blurred copy of the picture.
- **Faster drawing** of the longer view.

Physics, lap times, split screen and network play are those of the original game.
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
| Routines | 1322 | 2370 | 56% |
| Variables | 1618 | 3674 | 44% |

Named so far: the race loop, timing, cameras, drawing of the track, cars, weather, horizon and HUD, race sound, replay,
pause menu, the menus and their settings, the library routines for memory, files, pictures, text and sound, the car
physics, computer drivers, traffic, collisions with the roadside and between cars, force feedback, car models and
colours, the result screens, tournament, knockout and records, and network play down to the TCP layer.
Still to do: the rest of the menus, input devices, movies, and the lower layers of the libraries.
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

- Generate the ground between distant parts of the track, so they do not float.
- Continue the sea of a track to the horizon, so that from high places it also reaches the picture of the horizon without a gap.
- Tune the fog to the longer view distance: far parts of the track are now a single flat colour, because the fog was made to hide where the track used to end.
- Smooth the colour steps in the textures, and try enlarging the car and track textures with an AI model. Only the tool can be published, not the pictures.
- Draw the clouds in the mirror too: its sky is a plain colour.
- Move smoke, sparks, rain, moving objects of the track and the HUD at the refresh rate of the display too: they still move 64 times per second. Network play still draws 64 frames per second, because drawing between steps is not tested there.
- Place the other flat elements (the gradient of the sky, smoke, sparks) without rounding to whole 640x480 pixels, as was done for the horizon.
- Find the cause of the single slow frames in races: about 8 in 4 minutes, each almost exactly 29 ms instead of 16 ms, so probably a repeating event and not the amount of track drawn. First measure without MangoHud, which may cause them itself.
- Draw the two triangles of a quad with four shared vertices and an index list, instead of six vertices. Estimated 4-6% less CPU time per frame. Best done as part of the new renderer below.
- Decide about two constants that the disassembly took for addresses: `dword_500000` is 80.0 and `dword_5A0000` is 90.0 (16.16), but the built game uses the addresses of these labels, at present 81.62 and 88.97, and the values move whenever the variables before them change size. Four places: a speed limit in `updateSimulationCarPhysics`, the distance of body sway in `updateHitsAndBodySway`, the distance of middle detail in `initTrackView` and the car detail of camera mode 5 in `selectVisibleCars`. Left as it is for now, because it changes physics. The original `NFS2SEA.EXE` has the plain numbers there: its relocation table does not list these places as addresses. A search of all labels that the code uses as plain numbers (396 candidates, each use read twice) found only one more: `dword_54B46C` is the return value 5551212 of `loadSettings`, which nobody reads. A second search, of every number in the original program that equals the address of a label and is not in its relocation table, found no further place. Not covered: numbers that equal the address of a text label (`a...`), whose name does not hold its address.
- Decide about a routine that the disassembly lacks: `dword_48DF80+8` is the address of a callback (original 48DF88h to 48DFA7h, probably a connect timeout), of which only the first 4 bytes are kept, as data. When a player leaves a TCP game, the host gets there through `disconnectNetPlayer` and `sub_48E1EC`, which looks up `eac.ea.com`; if that name resolves and the connection is pending, `openTcpConnection` calls the address and the game crashes. Read from the code, not reproduced.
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
