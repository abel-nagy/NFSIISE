# 3D data behind the picture

The game works out on the processor where every corner of a polygon is on the screen, and hands finished 2D triangles to
the graphics layer (`src/glide`). This page tells where the 3D data is before that, for a renderer that lets the
graphics card do this work. Names are those of `src/asm/NFS2SE.asm`.

## Checked

A test build worked out every corner again in 32-bit float from the place on the track, the model matrix and the camera, as a
vertex shader would, and compared it with the game's own result while racing:

- On all eight tracks and in split screen, the corners of the track, objects, road markings, cars and shadows agree within
  0.016 units of the 640x480 screen, 0.09 pixels in a 3440 pixels wide window.
- Drawn from these values, pictures of track slots 2 and 4 differ from the game's pictures by no more than two runs of the game differ from
  each other (pixels more than 8 of 255 apart: 0.01% against 0.16%, and 0.52% against 0.52% in snow).
- In races of one player on the seven normal tracks these polygons are 93-98% of all triangles.

Polygons that reach over the edge of the view were compared by their place in front of the camera, not on the screen: the game
cuts them (`clipPolygon`), and the graphics card would do that itself.

## Where the data is

| What | Routine | Place on the track |
|---|---|---|
| Track and standing objects | `transformModel` | position + vertex |
| Turned or moving objects | `transformTurnedModel` | position + vertex * matrix of the object |
| Cars | `transformCarPart` | only as matrix and offset relative to the camera |
| Road markings | `transformRoadMarkings`, `addRoadMarkings` | as the track; near ones are split further in front of the camera |

- Vertices of models are three 16-bit numbers in 1/256 m. Positions and matrices are 16.16 fixed point.
- Camera record: position at +8, matrix at +44h. Seen from the camera: (place - camera) * matrix, with the vector on the left.
- Screen: x / depth * `projectionScaleX` + `projectionMiddleX`, the same for y. Depth is the third number.
- Vertices of the track come from the track file and do not change during a race, apart from objects that move.
- A polygon in the drawing list: +4 type, +0Ch four pointers to transformed vertices, +1Ch texture, +20h light of the corners.

## What is not in 3D

- Types 3, 4, 5 and 22: the picture of the horizon, which has a flat projection of its own (`src/game/widescreen.cpp`).
- Types 6 and 7 and a few of 11: sparks, rain, lens drops, glows. The game places them on the screen itself.
- The HUD, mirror frame and menus.
