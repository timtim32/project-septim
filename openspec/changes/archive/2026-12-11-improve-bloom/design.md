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
- **Mip chain of 6 levels below the bright-pass target**, RGBA16F.
- **Keep the game's bright pass** (HDR005: `max(scene - BrightClamp, 0) * BrightScale`, tuned per interior and
  exterior); mode 1 replaces only the blur passes, in place on the bright-pass target (512 high, wider on
  ultrawide), which the final combine already reads. An optional soft-knee threshold on top (iBloomThreshold, 0 by
  default) runs in the copy that starts the chain.
- **Energy-conserving upsample**: each level is `mix(this level, tent(wider level), scatter)`, so intensity 100%
  matches the game's bloom in total energy; the radius sets the scatter (0.35-0.9).

## Risks / Trade-offs

- [Fireflies from single bright pixels] -> Karis average on the first downsample.
