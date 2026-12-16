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

## Spike results (task 1.1, 2026-12-12)

Port: `src/RHI/Vulkan/VkContactShadows.cpp`, from Bend's `bend_sss_cpu.h` and `bend_sss_gpu.h` (downloaded from the
blog's "example code" zip, Apache-2.0, notice kept in the file). The dispatch list is computed on the CPU each frame
from `float4(afSunDir, 0) * afViewProj` over the engine's viewport; the march reads the depth buffer with `texelFetch`
and a viewport bounds test (far depth outside, Bend's clamp-to-border sampler); Bend's defaults (thickness 0.5%,
bilinear threshold 2%, contrast 4, 4 hard and 8 fade-out samples, IgnoreEdgePixels and the offset mode off). The term
is R8 at full size. The debug view (`bContactShadowDebug`) writes the term as the composite applies it at strength 1.

Decision on original-shader pixels: **a plain multiply of the lit colour, `1 - strength * share * facing * (1 - s)`,
reads well**, with three parts each checked in City Isle at 16:00 and the Market District at 13:00 (screenshots,
measured):

- `share` is the sun's share of the light, luma(sun colour × dimmer) / (that + luma(ambient)): 0.63–0.68 on a clear
  day in City Isle, so a full shadow at strength 100 removes about two thirds of the colour, close to the share of
  the light it stands for. At strength 60 the shadows were too faint to see; 100 reads like a shadow.
- `facing` = smoothstep(0.1, 0.35, N·L) from a depth-reconstructed normal: surfaces turned away from the sun or
  grazed by it already get little sunlight, so they are not darkened again.
- `s` is averaged over 3×3 pixels weighted by depth similarity before use. Without it, faces and other small curved
  shapes showed single-pixel speckle and ragged lines from Bend's hard samples. Dropping the hard samples and halving
  the contrast also cleaned faces but lost most of the rock and boat shadows; the 3×3 average alone kept them.
- A luminance weight was not needed; a distance fade was tried and dropped: distant trees cast the most convincing
  new shadows (the game has none there), and a fade that removed the streaks below also removed those.

Night: the engine's directional light at night is the moon's and the "sun" disc stays high (elevation 75° at 0:00,
measured), so the pass is gated on the climate's sunrise and sunset windows (`Sky::GetSunriseBegin` … `GetSunsetEnd`),
ramping in and out over them, not on the disc height.

Weather: the weather's sun colour stays bright under rain clouds (luma 0.91, share 0.71 at Weye in rain, measured),
so the share alone kept full-strength shadows in the rain, with dark streaks on the distant hills. The share is
therefore also scaled by the weather's classification, blended over a transition: clear 1, cloudy 0.5 (assumption,
not tuned), rain and snow 0.

Known limitations: low sun on distant terrain gives a few thin streaks along the light (small bumps of the terrain
LOD; neither IgnoreEdgePixels nor a stricter facing threshold removed them, and in the final image they read as
cracks); the term only knows on-screen casters, as every screen-space effect.

## Final check (task 3.2, 2026-12-12, 3440×1378 window, strength 100, screenshots)

- Chorrol (`coc ChorrolExterior`, 15:00, clear 38EEE, share 0.68): shadows at the fountain rim, steps, kerbs and
  window recesses; grass by the gate unchanged in character. Cloudy 38EF0: the same at half the share (0.32).
- Market District crates and statue (13:00): shadows at the crate bases, the statue plinth and the kerb.
- Great Forest ruins (15:00): grass, ferns and ruin blocks get shadows toward the sun.
- Rain (Weye, 38EF2): off; before the weather scaling it drew dark streaks on the distant hills.
- Night (City Isle, 0:00): off, `gpu_fx_cs` 0.000.

## Cost (task 2.1, basic)

Basic measurement only, by agreement: a dedicated later change (measure-render-costs) measures every effect properly against its limit.
`gpu_fx_cs` mean, one run each, measured on battery in low power mode with other work on the machine, so not
representative: City Isle at native 3024×1834 and 16:00 1.53–1.57 ms (two runs); the spike version without the 3×3
average measured 0.35 ms in the same scene earlier, on battery as well. On the 3440×1378 window: Chorrol 0.42 ms,
Market District 0.24 ms. The Cost requirement (0.6 ms in City Isle) is therefore not yet verified;
measure-render-costs does that.

## Moved to add-sun-shadows (2026-12-12)

Sampling the term in the replacement shaders for the sun term only, combined with the cascades (former task 2.2), and
its requirement "Sunlight only on replaced surfaces" moved to add-sun-shadows, which first samples the cascades in
those shaders. This change covers the pass and the composite on original-shader pixels.

## Measured cost (measure-render-costs, 2026-12-16)

1.37 ms at strength 100 in B1 City Isle (pairs 1.37 1.37 1.37; GPU diff +1.40; depth pyramid 0.11 ms shared), against the 0.6 ms limit: **FAIL**, a follow-up. Ultrawide window 0.94 ms. The difference mask also shows rectangular blocks under distant tree billboards (follow-up). Native 3024x1834, mains power, representative runs, three off/on pairs; details in docs/rendering-research/appendix-c-effect-costs.md.
