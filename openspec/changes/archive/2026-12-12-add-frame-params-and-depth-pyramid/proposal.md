# Proposal

## Why

Every planned lighting and environment effect (GTAO, contact shadows, height fog, sun shadows, sky ambient, sun
shafts, volumetric fog) needs the same inputs: the camera matrices, the sun's direction and colour, the weather's
sky, ambient and fog colours, and a fast way to read world depth at several resolutions. Today each effect gets a few
projection terms in its own parameter struct (docs/rendering-research/02-renderer-assessment.md, section 2.8), and the
SSAO reads full-resolution depth directly, which is part of why it costs 5–8 ms.

## What Changes

- One per-frame `FrameParams` block sent from Main::DrawWorld to the RHI: view and projection matrices with
  inverses, the previous frame's view-projection, camera position, sun direction, sun colour and intensity, weather
  sky upper/lower/horizon, ambient and fog colours, fog near/far, game hour, interior flag, water height.
- A compute pass after the opaque world (at the AO point, before the first-person clear) that builds linear view
  depth and a min/max mip chain from the world depth buffer, available to every later effect in the frame.
- An overlay debug view of the frame data (sun direction, colours) and of a chosen pyramid level.

Verify in game: in the overlay, the sun direction follows the sun across the day on Save 9; the fog and sky colours
change with a weather change (`fw` console command); the pyramid debug view shows a smooth, correctly oriented depth
image at each level; with no effect that uses them, the frame costs the same as before.

## Capabilities

### New Capabilities

- `frame-data`: the per-frame camera, sun and weather data and the depth pyramid shared by rendering effects.

### Modified Capabilities

(none)

## Impact

- src/RHI/RHI.h (FrameParams, SetFrameParams), VkFront.cpp, a new VkFrameData.cpp (pyramid), Main::DrawWorld
  (filling the block from NiCamera, NiD3DRenderer, Sun and Sky).
- Later changes switch from their own parameter fields to FrameParams.
