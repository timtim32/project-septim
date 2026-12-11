# Design

## Context

See proposal.md. Builds on the post stage of add-post-antialiasing.

## Goals / Non-Goals

**Goals:** CAS at native resolution. **Non-Goals:** CAS upscaling mode (iSceneScale below 100 is handled by the
existing scaling path).

## Decisions

- **CAS rather than unsharp mask or LumaSharpen**: its per-pixel weight comes from local min/max, so high-contrast
  edges get little sharpening (no ringing) and it costs one 3x3 fetch pass.
- **Strength maps to CAS sharpness 0..1 linearly** (setting/100).
- **Order in the stage: AA, grading, sharpen, lens effects**: sharpening grain or vignette would amplify noise.

## Risks / Trade-offs

- [Sharpening the sky banding] -> CAS's adaptive weight keeps flat gradients nearly untouched.
