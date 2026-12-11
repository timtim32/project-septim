# Design

## Context

See proposal.md. HDRShader::Render runs the game's HDR chain: luminance measure and eye adaptation, bright pass and
blur passes (iBlurPasses, fBlurRadius), and a final combine pass that tonemaps the scene with the adapted luminance
and adds the bloom. The scene target is floating point with HDR on.

## Goals / Non-Goals

**Goals:** replace only the final combine. **Non-Goals:** a new eye adaptation; HDR output to HDR displays.

## Decisions

- **Replace the final combine pass, keep the rest of the game's chain.** The game's adapted luminance and bloom
  textures are inputs; our pass computes `exposure = key / adaptedLum * 2^bias`, applies the curve to scene + bloom
  and writes the same target the original pass writes. Mode 0 skips our pass and runs the original. Alternative:
  a full replacement chain (more work, loses the game's tuned adaptation and its per-interior settings).
- **ACES via the Narkowicz fit and AgX via the standard 6th-order polynomial fit**, both in GLSL; output in the
  same encoding the original pass produced, so the game's gamma path is unchanged.
- **Hook in HDRShader at the pass index of the final combine**, through a new Device call receiving the source,
  luminance and bloom textures as RHI textures.

## Risks / Trade-offs

- [Filmic curves look darker than the original at equal exposure] -> exposure bias slider; tuned default.
- [The final combine's index differs between interior and exterior paths] -> identify it in the first task and
  assert on the expected inputs.
