# Plan: a renderer on SDL_GPU

Status: **decided, not started.** The OpenGL version comes first: the open points of the [TODO list](../README.md#todo)
are worked on before this. Only step 1 below is done.

## Goal

A base for better graphics than the original (shadows, lights, better materials), in which the graphics card does the 3D
work that the processor does today. Physics, lap times, split screen and network play stay as they are.

## Why

- Today the game works out every corner on the processor and hands over finished 2D triangles. Shadows and lights need the
  3D places, which the graphics card never sees.
- On the heaviest place measured, about 84% of the game thread's time was the game's own code and our Glide layer, and OpenGL took
  at most 1-1.5 ms of a frame of 8.5 ms. That was before the last speed-ups, so the numbers are a rough guide. **A new graphics API
  alone therefore brings little speed; moving the 3D work does.** How much is not known yet: step 3 measures it.
- OpenGL has had no new version since 2017, so a new renderer should not be built on it.

## Decisions

| Question | Decision | Reason |
|---|---|---|
| API | SDL_GPU | Part of SDL3, which the game already uses. Runs on Vulkan, Direct3D 12 and Metal, with much less code than Vulkan itself |
| Ray tracing | No | SDL_GPU does not offer it. Wanting it later means replacing the SDL_GPU layer with Vulkan; the 3D data of step 3 stays useful |
| OpenGL | Stays, and stays the default | The two pictures can be compared at any time, and the game stays playable during the work |
| Choosing | A new value of `video.renderer` in `nfs2se.toml` | The option exists already (`auto`, `opengl2`, `gles2`) |

The price: two layers to look after until OpenGL goes. Whether it goes is decided after step 4. Removing it
drops computers and phones without Vulkan, Direct3D 12 or Metal.

## Steps

Each step gets its own branch, ends in a playable game and can be the last one for a while.

### 1. Prove that the 3D data can be taken out (done)

Result, data layout and the list of what is not 3D: [scene-data.md](scene-data.md).

### 2. The same picture on SDL_GPU

A second implementation of `IGlideBackend` (`src/glide/glide.hpp`) beside `gl_backend.cpp`. The game still sends 2D triangles.
Nothing looks better or runs noticeably faster after this step; it is the base for the others.

In this order, so that there is something to see early:

1. Window and start: `window.cpp` always asks for an OpenGL window and `wrapper.cpp` always makes an OpenGL context. Both have to follow the
   chosen renderer. When SDL_GPU does not start, the game falls back to OpenGL and says so.
2. Triangles, textures with palettes, depth, fog and blending: menus and a race.
3. The rest of the layer: clip areas, display modes, supersampling, gamma, blurred picture beside menus, mirror, cockpit overlay.
4. Resizing, full screen, vsync, and suspending on Android.

Done when:

- with `NFS_SEED=1`, pictures of both renderers match on all tracks, in menus, in the cockpit with its mirror, in rain and in split screen. Small
  differences from filtering are allowed, but each kind has to be explained;
- `physcheck.sh` finds the same physics, and `framecpu.sh` shows no slower frame than OpenGL.

### 3. The track, then the cars, as 3D data

1. Upload the track once per race and draw it with the camera matrix. Then standing and moving objects, road markings, cars and shadows,
   one kind at a time. Each kind can be switched back to the 2D way, to compare.
2. Skip the processor's work for a kind once its picture matches: transforming, cutting at the edge of the view, sorting. Only this brings the speed.
3. Horizon, rain, sparks, glows and the HUD stay 2D, drawn before or after the 3D part in the order of today.

Done when the pictures match as in step 2, and the time saved per frame is measured and written down.

### 4. New graphics

Each effect is a separate decision, and can be switched off so that the original look stays available. Candidates:

- shadows of the sun from cars, trees and buildings, instead of the flat shadow below the cars;
- lights: headlights and street lamps at night;
- better materials: reflections on the paint and on wet roads;
- fog and sky that fit the long view distance.

Not worked out yet: the track has no surface directions (normals) for lighting, so they have to be calculated, and its textures already have light
and shadow painted in.

## Known difficulties

- **Order of drawing.** The game sorts polygons by depth, and transparent ones rely on it. With 3D data, opaque ones can go in any order, transparent ones not.
- **Mid-frame uploads.** The game changes textures between triangles. SDL_GPU copies textures only outside a drawing pass, so uploads have to be
  collected before it, or the pass split.
- **Textures per call.** One call uses up to 16 textures today. That is also the most SDL_GPU is expected to allow per shader: check before step 2.
- **Shaders.** They are GLSL text compiled at start today. SDL_GPU wants them compiled beforehand, in another format for Vulkan, Direct3D 12 and Metal. Start
  with Vulkan only, and choose the build tool (for example SDL_shadercross) then.
- **Depth and direction.** Vulkan counts depth from 0 to 1 and OpenGL from -1 to 1, and pictures start at the top instead of the bottom. Mirror and clip areas are
  where this goes wrong first.
- **Cars.** Their 3D data is relative to the camera. Shadows and lights need the place on the track, so it has to be calculated back or taken earlier.
- **Two views in a frame.** Mirror and split screen each have a camera and clip area of their own.

## What this means for work on the OpenGL version

- Changes in the game code and `src/game` (ground, sea, clouds in the mirror, smooth motion) carry over unchanged.
- Changes in `glide.cpp` mostly carry over: both renderers sit below it.
- Changes in `gl_backend.cpp` and its shaders have to be made a second time in step 2. Worth it for a visible gain, not for tidying up.

## Before starting

1. Read the numbers above again with a current build: where does the time of a frame go now?
2. Check the three points that may have changed: the limits of SDL_GPU, the shader tools, and whether ray tracing is still unwanted.
3. Start with step 2, point 1.
