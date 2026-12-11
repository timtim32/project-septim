# Proposal

## Why

Light shafts through forest canopies were one of the most visible ENB and OBGE effects. The engine knows the sun's position and the depth buffer tells us what occludes it, so it is a natural screen-space pass.

## What Changes

- A radial-blur pass from the sun's screen position over a sky mask from world depth, added to the scene before the image-space effects (so HDR and bloom treat it as light).
- Shafts take the sun's colour and fade when the sun is off screen, below the horizon, at night or indoors.
- `iSunShafts:Display` intensity (0 = off), length and sample count in the overlay; on/off row in the Video menu.

Verify in game: in the Great Forest near the Imperial City on a clear morning, face the sun through the trees; turn shafts on and off in the overlay. Beams radiate from the sun through the gaps; turning away from the sun fades them out; in interiors and at night nothing changes.

## Capabilities

### New Capabilities

- `sun-shafts`: light shafts from the sun through gaps in trees, clouds and buildings.

### Modified Capabilities

(none)

## Impact

- src/RHI (shaft passes), Main::DrawWorld (sun screen position from the Sun object and the camera, call next to ambient occlusion), Main.cpp settings, VideoMenu.cpp row.
