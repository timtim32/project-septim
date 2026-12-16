# Design

## Context

See proposal.md. Applied at the AO point: world depth is available, the first-person view is not drawn yet, and the
scene is still pre-HDR. The engine has already applied its own linear distance fog per vertex and in fog passes, with
the weather's fog colour and near/far distances (Sky::UpdateFog).

## Goals / Non-Goals

**Goals:** analytic exponential height fog that keeps the weather's colour and fog wall. **Non-Goals:** volumetric
fog with light scattering (a later froxel change; sun shafts cover the cheap version).

## Decisions

- **Analytic integral of density along the view ray** (the closed form for exponential height fog), using camera
  height, the ray from linear depth and the inverse view matrix from FrameParams.
- **Palette lock**: colour = weather fog colour. Extinction is chosen so that the height fog alone reaches a
  transmittance of about 0.02 at the weather's fog-far distance at the base height; above it, density falls off with
  height. The base height defaults to the cell's water height.
- **No double fog**: the pass adds only the extra fog beyond what the engine's linear fog already applied at that
  distance (the engine's fog factor is reproduced from fog near/far and subtracted), so at fog-far the result equals
  the original.
- **Composite as lerp toward the fog colour after AO**, so AO does not darken fog.
- **Sky pixels get fog only near the horizon**, using a ray length cap, so the sky dome is not washed out.

## Risks / Trade-offs

- [Reproducing the engine's fog factor slightly differently] -> compare with height fog at zero falloff, which must equal the original image.
- [Fog over water in rain looking too thick] -> weather scaling tuned on the rain benchmark scene.

## Implementation notes (2026-12-12)

- Pass: `src/RHI/Vulkan/VkHeightFog.cpp`, one blended full-screen fragment pass over the full-resolution world depth
  right after contact shadows (the depth pyramid's half-resolution levels gave nothing here: one depth read per pixel
  is all the closed form needs). Profiler column `gpu_fx_fog`.
- Density a * exp(-b * (z - base)), integrated along the ray in closed form; `iHeightFogFalloff` is 1 / b in world
  units (default 600, about 8.5 m [estimate, at 1 unit ≈ 1.43 cm]); the base is the cell's water height plus
  `iHeightFogBase`, or 0 plus it where the cell has no water.
- No double fog: the engine's linear factor f = saturate((distance - fog near) / (fog far - fog near)) (radial
  distance, assumption about the original shaders) is reproduced, and the pass blends the fog colour over the scene by
  (F - f) / (1 - f) where the height fog F exceeds it, so the total is max(F, f). At and beyond fog far f = 1 and the
  pass changes nothing.
- Palette lock, changed after tuning: density 100% reaches a transmittance of 0.02 at base height at a twelfth of the
  weather's fog-far distance, not at fog far itself. With the full fog-far reach, even 300% gave at most 45% fog over
  10000 units at the water and the mist was hard to see at City Isle at 7:00 (screenshots, measured); 1200–1500% of
  that unit with falloff 600 read as morning mist on the water and the ruins with the ridge tops clear. Density still
  scales with 1 / fog far, so thicker weather fog gives thicker height fog.
- Hour factor (assumption, by eye): 0.25 by day, a Gaussian peak of +0.75 around the middle of the sunrise window and
  +0.25 around the middle of the sunset window (1.5 h wide), at least 0.5 at night.
- Sky pixels (depth at the far plane) are left alone instead of fogged near the horizon: the sky dome has its own
  horizon colours, and the proposal's check is that the horizon looks the same.
- Weathers: classified weathers (pleasant, cloudy, rainy, snow) get height fog; unclassified ones (the art-directed
  specials, among them the Oblivion plane's) do not, blended over a weather transition. In the Oblivion plane (fog
  1000..10000, measured) the 1 / fog-far scaling made the scene a brown haze that hid the lava; it is now off there.
  Rain at Weye (fog -750..10000, measured) gets a visibly thicker mist, as the proposal asks.
- Off: density 0, interiors, camera under water, no weather fog distance, unclassified weather; MSAA skips the pass
  as the other depth effects do. Default density 0 (off until tuned), as contact shadows.
- Cost (basic, one run each, on battery in low power mode, not representative): `gpu_fx_fog` 0.05 ms at City Isle at
  7:00 and 13:00 [measured]; 0.000 at density 0, in Vilverin and in the Oblivion plane [measured].

## Final check (task 2.2, 2026-12-12, 3440×1378 window, density 100, screenshots on and off)

- City Isle at 7:00 (Lake Rumare): blue-grey mist over the water, the shore and the ruins; the ridge and its trees
  against the sky clear and unchanged; the sky unchanged.
- Dragonclaw Rock at 7:00 (hilltop, no water in the cell): unchanged, the fog's base is far below.
- City Isle at 13:00: a faint haze over the water only.
- Weye in rain: the lake and the far shore sit in thicker mist; the tower and the near ground are unchanged.
- Oblivion plane (unclassified weather) and Vilverin (interior): no pass, `gpu_fx_fog` 0.000 [measured].
- Not checked in game: the Video menu row (built and wired like the AO row; the harness cannot open menus).

## Measured cost (measure-render-costs, 2026-12-16)

Density 100 with volumetric lighting off (it replaces the height fog while on): 0.14 ms in B5 Lake Rumare in rain (pairs 0.14 0.14 0.14; the total GPU difference is within noise), against the 0.3 ms estimate: pass. Native 3024x1834, mains power, representative runs, three off/on pairs; details in docs/rendering-research/appendix-c-effect-costs.md.
