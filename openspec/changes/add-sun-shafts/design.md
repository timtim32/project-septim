# Design

## Context

See proposal.md. Runs at the same point as ambient occlusion (world depth available, before the first-person
clear), so the weapon never occludes the sun shafts' mask and the result passes through HDR and bloom.

## Goals / Non-Goals

**Goals:** classic GPU Gems 3 style radial blur at half resolution. **Non-Goals:** volumetric (froxel) lighting.

## Decisions

- **Sun position computed on the CPU in DrawWorld** from the Sun object's direction and the camera's view and
  projection; passed as a screen position, a visibility factor (on screen, above horizon, exterior, day) and the sun
  colour. The RHI never needs the view matrix.
- **Mask from depth at far plane (sky) times scene brightness**, at half resolution; radial blur in two passes of 16
  samples (effective 256); additive composite into the scene target.
- **Ordering with SSAO: AO first, then shafts**, so shafts are not darkened by occlusion.

## Risks / Trade-offs

- [Shafts through clouds that are part of the sky dome] -> mask uses brightness too, so dark clouds block.
- [Cost at 3440 wide] -> half-resolution passes; sample count slider.
