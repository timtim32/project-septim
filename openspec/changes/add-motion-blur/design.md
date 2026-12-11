# Design

## Context

See proposal.md. Only camera motion is handled: per-object velocities would need a velocity buffer written by every
shader, which the translated D3D9 shaders do not provide.

## Goals / Non-Goals

**Goals:** camera-only motion blur. **Non-Goals:** per-object motion blur; TAA.

## Decisions

- **Velocity from depth reprojection**: world position from the depth copy, projected with the previous frame's
  view-projection; DrawWorld passes both matrices (current and previous) and a cut flag when the camera jumps.
- **Gather along velocity with 8-16 samples, clamped length**, in the post stage after AA and before grading.

## Risks / Trade-offs

- [Large jumps (loads, teleports) blur the frame] -> cut detection by camera distance and a cell change flag.
