# Design

## Context

See proposal.md and the research (A3; Wronski 2014, Hillaire 2015). FrameParams provides camera, previous camera, sun
and weather data; the depth pyramid provides linear depth; the sun cascades are a depth array with a comparison
sampler; the sky ambient is an SH9 in FrameParams. The world colour is still pre-HDR at the AO point.

## Goals / Non-Goals

**Goals:** shadowed sun in-scattering in exteriors, ambient in-scattering, optional point lights; stable over time;
palette-locked. **Non-Goals:** volumetric clouds; shadowed point-light shafts (need point-light shadows, a later
change); volumetrics on alpha-blended geometry beyond what the pass at the AO point covers.

## Decisions

- **Froxel grid with exponential depth slices** out to a distance below the weather's fog-far (beyond it the
  analytic height fog formula takes over), sized by quality; RGBA16F scattering + extinction, two history volumes.
- **Three compute passes**: inject (density, sun through the cascades with a Henyey-Greenstein phase, SH ambient,
  point lights at Ultra), temporal blend with the reprojected previous volume (jittered slice offsets), integrate
  front to back.
- **Apply at the height fog point** by sampling the integrated volume at each pixel's depth; sky pixels are left
  untouched (they lie beyond fog-far, and the dome is authored with its own lit air), so the horizon matches.
- **Palette lock**: lit air converges to the weather's fog colour (sun-coloured only toward the sun), and the volume
  acts only on the share of each pixel the game has not fogged yet, so at fog-far the image is the game's and the
  authored fog wall does not move (task 2.2 replaced the planned extinction cap with this hand-over).
- **Interiors**: no sun term; ambient from the cell, low density by default; point lights at Ultra.
- **Off states**: quality 0 records no volume passes and leaves height fog and sun shafts as they are.

## Risks / Trade-offs

- [Ghosting on fast turns] -> history rejection by reprojected depth and a clamped history weight.
- [Light leaking through thin walls with coarse cascades] -> cascade bias and a minimum distance from geometry; tested in the castle hall scene.
- [Look drift: too hazy or too bright] -> defaults tuned against the original at dawn, noon, dusk, night, rain and an Oblivion plane.
- [Cost on the 14-inch chassis] -> quality levels; measured on the sustained run in the benchmark suite.

## Spike (task 1.1)

Built in `src/RHI/Vulkan/VkVolumetric.cpp`, called from `ApplyVolumetric` in Main.cpp right after the height fog.
Sun only so far; no temporal pass, no palette lock, no ambient or point lights.

- **Grid.** RGBA16F 3D images: inject (in-scattering rgb, extinction a) and integral (light rgb, transmittance a).
  Medium 96, High 128, Ultra 160 wide; the height follows the viewport's aspect (High on the ultrawide window:
  128x78x48); 32 / 48 / 64 exponential slices from 100 units to min(fog far / 2, 30000).
- **Inject** (compute, one thread per froxel). Extinction = haze + the height fog layer (`a * exp(-b * (h - base))`,
  same density per percent, falloff and base as the height fog). Haze = density x (3e-5 + 2 / fog far) per unit,
  about 16% over 4000 units in clear weather. Sun visibility from this frame's cascades through the comparison
  sampler (lit beyond the last cascade). Phase: 0.3 isotropic + 0.7 Henyey-Greenstein (default g = 0.4).
- **Integrate** (compute, one thread per column): energy-conserving front to back along the ray length.
- **Apply**: full-screen fragment pass, blend (ONE, SRC_ALPHA): `scene x T + L` at the pixel's depth. Sky pixels take
  the volume up to 8000 units only: at the full 30000 the forward peak washed the sky out around the sun, and the sky
  already carries its own haze. Debug view 1: the light alone; 2: one slice of the inject volume.
- **Cascades.** Main.cpp keeps the world draw's `SunShadowParams` (the receivers' "on" call); the emitted lambda holds
  the cascade surfaces (CsRef) because the receivers' "off" call releases them before the AO point.

Check (Great Forest at 7:00, Save 9, 60 fps cap, user config, sun shadows High; Mac on the charger at 100%; one run,
settings switched by harness console within the run) [measured]:

| Window | GPU ms | fx_vol ms |
|---|---|---|
| Toward the sun, High | 8.49 | 0.246 |
| Toward the sun, off | 8.22 | 0 |
| Toward the sun, Ultra | 8.52 | 0.278 |
| Sun behind, High | 9.94 | 0.274 |
| Sun behind, off | 9.69 | 0 |

So High costs about 0.25 ms and Ultra about 0.28 ms (measured, one run; below the 0.5-1.5 ms estimate, before the
temporal pass and ambient). Image: toward the sun a warm glow around the sun in the gaps of the canopy, nearby walls
unchanged; with the sun behind, distant lit ruins slightly brighter and air under the canopy slightly darker
(extinction with no lit air; the SH ambient of task 2.3 fills that in). Shafts are faint at the default density, as
expected for clear weather.

## Temporal pass (task 2.1)

- The inject samples a jittered point in each froxel: Halton (2, 3, 5) over 16 frames, ±0.5 froxel in x, y and slice.
- A temporal compute pass reprojects each froxel's centre through `afPrevViewProj` (already re-based on this
  frame's camera) into last frame's volume. Last frame's clip w is the view depth, so the slice coordinate is the same
  log mapping. It clamps that history to the min/max of the current froxel and its six neighbours, and blends 10% of
  the new sample in. Outside last frame's volume, or when the last frame had no volume (a gap in `uiFrame`, a new
  size, a new far end), the froxel takes the new sample alone.
- Two RGBA16F history volumes swap each frame; the integrate reads the one just written. `bVolumetricTemporal`
  (default on, overlay) turns the pass off for comparisons.

Check (Great Forest at 7:00, Save 9, 60 fps cap, user config, sun shadows High, Mac on the charger at 100%; one run;
debug view 1; settings switched by harness console; turns of 180 degrees in 2 s, i.e. 90 degrees per second, as 0.1 s
steps; a Conjurer's Scamp attacked and moved the player during the run) [measured]:
- Static, toward the sun, history on and off: smooth haze with soft shafts behind the trunks; no slice bands in a
  full-resolution crop with either.
- Mid-turn screenshots with history on and off: no trails or doubled silhouettes; trunks stay sharp against the haze
  (the froxels are about 24 px wide on the 3024 px window, so the volume's own edges are soft either way).
- Cost: fx_vol 0.318 ms with the history, 0.295 ms without, in two static windows of the same view: the temporal pass
  costs about 0.02 ms.
- Not covered: a recording of the turn; the screenshots show single frames only.

## Palette lock and fog wall (task 2.2)

- **Lit air takes the weather's fog colour.** The light per unit extinction of lit air in direction d is fog colour x
  phase where the phase is below its mean of 1, and fog colour + (phase - 1) x sun colour toward the sun, times the
  sun's visibility and the scattering setting. A thick, lit medium converges to the colour the game gives fogged air;
  at sunset the fog colour and the sun colour are both orange, so the lit air is orange.
- **Hand-over at fog-far.** The game has already blended each pixel toward the fog colour by
  f = saturate((distance - fog near) / (fog far - fog near)). The volume acts on the unfogged share only:
  result = game image x T + (1 - f) x L + f x fog colour x (1 - T), so at and beyond fog-far (f = 1) the pixel is
  the game's. The planned extinction cap is not needed.
- **Sky pixels untouched.** First tried: the volume up to 8000 units in front of the sky, then only the shadows'
  share (L - c x (1 - T), exact for unshadowed air). Both changed the authored sky; at sunset, air shadowed by the
  mountains turned the pink sky purple. The spec puts everything at or beyond fog-far at the game's image, so the sky
  is left as it is; shafts show against trunks, slopes and the ground.
- **Density retuned.** The spike's haze grew as the weather's fog closed in (rain: 2.5e-4 per unit), which doubled
  the game's own fog and made the rain scene 32 luma brighter on average. Now: a haze of 6e-5 per unit x the height
  fog's hour factor (1 at dawn, 0.5 at dusk, 0.25 by day) that fades with distance from the camera (e-fold 6000 units,
  so at most 38% at dawn and 11% by day in total), plus a quarter of the height fog's layer. The game's fog stays the
  distant haze; the volume adds shafts close by.

Check (Jerall Mountains at Dragonclaw Rock, 18:00, Save 9, 60 fps cap, user config, sun shadows High, Mac on the
charger; one run; camera frozen with `tai` and `tfc`; on/off pairs 0.4 s apart within the run; luma of the
downscaled shots, off minus on) [measured]:

| Pair | Mean | p1 / p99 | What differs |
|---|---|---|---|
| Clear, facing south | -0.46 | -40 / +36 | foliage and sword motion; distant terrain slightly toward the air colour |
| Rain (fog far 8972) | -0.11 | -11 / +10 | rain streaks; the fog wall and the sky unchanged |
| Clear, facing the sun | -3.50 | -38 / +34 | a glow over the slopes toward the sun; sword motion |

The sky is unchanged in all three pairs. Earlier runs without the frozen camera showed the ground shifting between
shots (camera motion, not the volume); the frozen camera removed that. Also checked in the Great Forest (0.1 s
bursts, frame-to-frame luma over the haze region): with the history the volume light changes 0.8 levels per frame
(0.0% of pixels over 4 levels) against 2.3 (16%) without it, and the final image moves about as much as with the
volume off, so the volume adds no visible flicker.

Not covered: the horizon seam is checked by eye only (distant terrain still changes by up to (1 - f) of the volume,
the sky by nothing); dawn and noon follow in task 3.2.

## Ambient air and point lights (task 2.3)

The air's light is split by the ratio of the flat ambient to the sunlight, `a = luma(ambient) / (luma(ambient) +
luma(sun x intensity))`. The ambient share (`a x luma(fog)`) is unshadowed and takes the sky ambient's colour (the
mean of its SH, luminance 1), or the fog's hue without sky ambient. The sun share (`1 - a`) is the fog colour shaped by
the phase and is shadowed by the cascades, as in task 2.2. Shadowed air therefore converges to the ambient share
instead of black, so lit and shadowed air stay in the game's palette.

Interiors now run the volume (no "off (interior)" state): no sun term and no cascades; the air's light is the cell's
ambient; no height layer; a haze of `density x 6e-5` per unit (estimate: about 11% over the 2000-unit volume); far
8000 at most. With no fog distances the hand-over never starts (fog near and far are pushed to 1e30).

Point lights run at Ultra only: up to eight lights from the shadow scene node's light list (the sun light excluded),
nearest by distance minus radius, unshadowed, attenuation `(1 - (d / radius)^2)^2`, isotropic, colour diffuse x dimmer
x LOD dimmer, gain 4 at `iVolumetricLocalLights` 100 (estimate, tuned on a held torch). Shadowed point lights stay a
non-goal.

Checks (measured; one run each, 60 fps cap, user config, sun shadows High, sound off, camera frozen; pairs 0.4 s
apart, mean luma volume on minus off):

| Scene | Pair | Result |
| --- | --- | --- |
| Lake Rumare (Weye), 6:00, clear, High | toward the Imperial bridge | +2.9 (30% of pixels over 4 levels), haze over the tower and the far shore; sky unchanged |
| Vilverin, Ultra, no held light | four directions | within 0.03 (no light within range: the nearest is a dim blue light, 0.03 0.05 0.05) |
| Vilverin, Ultra, held torch (radius 768) | corridor | +3.3; a warm halo around the torch, the corridor walls slightly brighter |
| Market District, 22:00, clear, Ultra | street, wall | -0.2 street; -1.0 toward moonlit walls (the air's light is darker than the walls, so distant walls dim by up to 8 levels at the 99th percentile) |

Cost in Vilverin with the torch (measured, one run, windows of 4-7 s): GPU 7.39 ms at Ultra (fx_vol 0.618 ms, 2
lights), 6.89 ms at High (fx_vol 0.432 ms, no lights at High), 6.92 ms with the volume off. The interior runs a
160x97x64 volume at Ultra.

Not covered: the market at night had no lamp within range, so street lamps are untested; the night dimming of bright
walls follows the palette lock and is left for the user's check in task 3.2.

## No doubled effects (task 2.4)

The volume runs before height fog in the frame and reports whether it ran; while it does, height fog's analytic pass
records nothing and its overlay status reads "off (replaced by volumetric lighting)". When the backend failed or
skipped the volume (its last status starts with "failed" or "skipped"), height fog stays the fallback. The two passes
are exclusive, so their order does not matter. The screen-space sun shafts (add-sun-shafts, built after this task) check
the flag `s_bVolumetricRunning` in Main.cpp and stay off while the volume runs.

Check (measured; Dragonclaw Rock, 18:00, clear, height fog 96%, sun shadows High, one run, 60 fps cap, sound off,
camera frozen; volume off, High, off in 8 s windows):

| Window | GPU ms | fx_fog ms | fx_vol ms |
| --- | --- | --- | --- |
| Volume off (height fog alone) | 10.08 | 0.138 | 0.031 |
| Volume High | 10.16 | 0.018 | 0.236 |
| Volume off again | 10.08 | 0.155 | 0 |

The small cross-over in the first two windows is the window edges (the frame-to-time mapping is about a second off);
of 3344 frames none recorded both passes, and height fog switched on or off 7 times in the run (the two toggles,
the rest assumed to be loading screens and the cell change). Pairs 0.4 s apart: volume on minus height fog alone +0.67 and -0.69 mean luma (the two toggles), the
haze between the trees slightly lighter with the volume; no doubled fog.

## Settings and basic cost (task 3.1)

All settings are live from the next frame and persist in the ini ([Display]): iVolumetricQuality, iVolumetricDensity,
iVolumetricScattering, iVolumetricAnisotropy, iVolumetricLocalLights, bVolumetricTemporal, iVolumetricDebug and
iVolumetricDebugSlice; all are in the F10 overlay ("Volumetric lighting"). The Video menu gains six rows after Height
Fog: Volumetric Lighting (Off, Medium, High, Ultra), Volumetric Density (25-300%), Volumetric Scattering (25-200%),
Volumetric Anisotropy (0-80), Volumetric Local Lights (Off, 50-400%) and Volumetric Debug (Off, Light Only, Slice);
the temporal switch and the debug slice stay in the overlay. The harness cannot open the Video menu, so the rows are
checked by eye in task 3.2. The benchmark summary gains a "volumetric lighting" column (`gpu_fx_vol`).

Basic cost (measured; Great Forest at 7:00, clear, facing the sun, camera frozen, sun shadows High, one run, windows of
5-6 s, 60 fps cap, the user's ultrawide window at 3024x1834, Mac on the charger at 100%, sound off):

| Quality | Volume | GPU ms | fx_vol ms | fx_fog ms |
| --- | --- | --- | --- | --- |
| Off (height fog 96%) | - | 8.12 | 0 | 0.133 |
| Medium | 96x58x32 | 8.18 | 0.231 | 0 |
| High | 128x78x48 | 8.21 | 0.274 | 0 |
| Ultra | 160x97x64 | 8.28 | 0.340 | 0 |

No point lights were near the camera here; with a held torch in Vilverin Ultra measured 0.618 ms (task 2.3). The
1.5 ms Ultra limit and the other ms limits are verified in measure-render-costs.

## Measured cost (measure-render-costs, 2026-12-16)

Ultra over 0 in B3 Great Forest: 0.38 ms (pairs 0.37 0.35 0.41; GPU diff +0.56), against 1.5 ms: pass. Ultrawide window 0.25 ms. Native 3024x1834, mains power, representative runs, three off/on pairs; details in docs/rendering-research/appendix-c-effect-costs.md.
