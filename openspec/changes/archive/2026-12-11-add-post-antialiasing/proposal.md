# Proposal

## Why

MSAA makes the depth buffer unsampleable, so with MSAA on ambient occlusion (and every later depth effect) is skipped. Players have to choose between smooth edges and the new effects. Post-process AA removes that choice.

## What Changes

- A final post stage: one place after the game's image-space effects (HDR/bloom) and before the interface where full-screen passes run in a fixed order (AA, color grading, sharpening, lens effects). Later changes add to it.
- FXAA (quality preset) and SMAA 1x as modes of `iPostAA:Display` (0 off, 1 FXAA, 2 SMAA).
- A Video menu row "Post AA" and an overlay combo.

Verify in game: stand in Weye looking at the inn's fence and tree branches against the sky with MSAA off; compare Off, FXAA and SMAA with the overlay. Edges lose their stair steps; HUD text stays sharp; SSAO status stays "running".

## Capabilities

### New Capabilities

- `post-antialiasing`: edge anti-aliasing of the final world image without MSAA, so depth effects keep working.

### Modified Capabilities

(none)

## Impact

- src/RHI (new post stage entry point and passes), Main::DrawWorld (call after image-space effects), VideoMenu.cpp.
- SMAA needs its area and search lookup textures (MIT, vendored in src/ThirdParty/smaa).
