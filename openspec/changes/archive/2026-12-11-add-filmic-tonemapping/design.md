# Design

## Context

See proposal.md. HDRShader::Render runs the game's HDR chain: luminance measure and eye adaptation, bright pass and
blur passes (iBlurPasses, fBlurRadius), and a final combine pass that tonemaps the scene with the adapted luminance
and adds the bloom. The scene target is floating point with HDR on.

## Goals / Non-Goals

**Goals:** replace only the final combine. **Non-Goals:** a new eye adaptation; HDR output to HDR displays.

## Decisions

- **Keep the game's final combine and tonemap its unclipped result.** The combine (HDR004.pso, disassembled:
  `scene * 0.5 / max(adaptedLum, key) + bloom * key / max(adaptedLum, key)`) draws unchanged into a float target of
  the destination's size, so nothing clips; our pass maps that into the destination. This keeps the game's eye
  adaptation, bloom weighting and per-interior settings without re-implementing the shader. Mode 0 draws straight
  into the destination as before. Alternative: re-implement the combine with our own exposure (risks drifting from
  the original's look in mode 0-like conditions).
- **ACES via the Narkowicz fit and AgX via the standard 6th-order polynomial fit**, both in GLSL; output in the
  same encoding the original pass produced, so the game's gamma path is unchanged.
- **Hook in HDRShader at the final combine (pass 9)**, through `Device::ApplyTonemap(float texture, params)`.
- **Original toe, filmic shoulder.** The game is graded for its straight output; the curves' toes crushed interiors
  (0.1 became 0.04, Vilverin went black). Below 0.3 (brightest channel) the original value is kept, from 0.3 to 0.8 it
  blends into the curve, so only highlights change. White point is limited to 2-6, where both blends stay monotonic.

## Risks / Trade-offs

- [Filmic curves look darker than the original at equal exposure] -> original toe kept; exposure slider for the rest.
- [The final combine's index differs between interior and exterior paths] -> identify it in the first task and
  assert on the expected inputs.
