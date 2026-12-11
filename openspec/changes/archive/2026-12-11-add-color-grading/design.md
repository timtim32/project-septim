# Design

## Context

See proposal.md. Builds on the post stage. The stage works on the LDR image after the game's tonemapping, which is
what LUT tools expect.

## Goals / Non-Goals

**Goals:** standard grading controls, LUT strips compatible with common editors (ReShade LUT layout).
**Non-Goals:** per-weather or per-cell grading presets (a later change could switch LUTs by region).

## Decisions

- **One fragment pass for sliders and LUT**: sliders first (in linear space approximated by sRGB decode), then the
  LUT lookup, then blend. Alternative: bake sliders into a generated 3D LUT each time they change (cheaper per pixel,
  more complex); not needed at this cost.
- **LUT as a 2D strip texture sampled with manual trilinear blending** between slices, as ReShade does, so no 3D
  texture path is needed in the RHI. Loaded through the existing texture loading (PNG via the engine's loader or a
  small decoder), cached until the path changes.
- **Pass skipped when neutral**: the front end checks the settings and leaves the pass out.

## Risks / Trade-offs

- [Banding with strong grades on 8-bit targets] -> dither the output with the same interleaved gradient noise as SSAO.
