# Design

## Context

See proposal.md. FrameParams provides the sun direction and the view and projection matrices; the depth pyramid
provides linear depth. Surfaces drawn by original shaders only exist as a final lit colour, so there the result has to
be an approximation applied to the colour, like SSAO today.

## Goals / Non-Goals

**Goals:** cheap short-range sun occlusion with the Bend wavefront algorithm. **Non-Goals:** replacing the sun
cascades; shadows from point lights.

## Decisions

- **Bend screen-space shadows as the algorithm**: the light's screen-space position defines wavefronts; each compute
  group marches a line of 64 pixels sharing depth samples in group memory. Port the HLSL header to GLSL and keep the
  Apache-2.0 notice in the file.
- **Sun only, daytime exteriors**, strength scaled by the sun's intensity from FrameParams so overcast weather
  weakens it.
- **Two application paths**: for original-shader pixels a luminance-weighted multiply at the AO point; for pixels drawn
  by replacement shaders the term is sampled in the shader (previous frame, reprojected, like AO in add-sky-ambient)
  and multiplies the sun term only. The stencil bit from add-sky-ambient tells the composite which pixels to skip.
- **Spike first** to judge whether the multiply on original-shader pixels reads well; the result is recorded here.

## Risks / Trade-offs

- [Double darkening where the sun cascades already shadow] -> on replaced surfaces it is combined with the cascade term by minimum, not multiplied.
- [Halos at silhouettes] -> thickness setting and the Bend depth-bias parameters, tuned on the Chorrol grass.
