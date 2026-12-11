# Design

## Context

See proposal.md. HDRShader::Render runs a bright pass, iBlurPasses blur passes with fBlurRadius, and the final
combine that adds the blurred texture. Only the blur stages change here.

## Goals / Non-Goals

**Goals:** Call of Duty: Advanced Warfare style bloom (13-tap down, 3x3 tent up). **Non-Goals:** lens dirt;
bloom with HDR off (the game's separate Bloom mode stays as it is).

## Decisions

- **Produce the bloom texture the final combine already reads**, so this composes with add-filmic-tonemapping in
  either order of landing.
- **Mip chain of 6 levels from half resolution**, R11G11B10F or RGBA16F, radius as the upsample tent scale.
- **Threshold with a soft knee** applied on the first downsample when mode 1 is used, instead of the game's bright
  pass.

## Risks / Trade-offs

- [Fireflies from single bright pixels] -> Karis average on the first downsample.
