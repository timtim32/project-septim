# Proposal

## Why

When the height-fog layer reaches above the hill tops (a high Falloff or Base), the fog stops at the terrain's silhouette
with a hard edge: the hills and trees turn fully fog-coloured while the sky right above them stays untouched. Both fog
passes skip every sky pixel (depth at the far plane): the analytic height fog (`VkHeightFog.cpp`, `discard` on sky) and
the volumetric apply pass (`VkVolumetric.cpp`, same `discard`), which uses the same Falloff and Base settings.
Reproduced in game on 2026-12-14 (measured, one smoke run): City Isle, 7:00, clear weather, Falloff 5076. With the
analytic fog at density 100%, the hills are a flat blue against the orange dawn sky, cut out along every tree. With
volumetric lighting (the user's settings), the same edge is weaker but visible. Falloff 600 shows no edge in either
pass. The user's own screenshot (a darker sky, pink sun glow) shows the volumetric case.

## What Changes

- Sky pixels get the fog of their own view ray instead of being skipped: the optical depth of the height-fog layer
  along the ray, up to a fixed reach. A ray just above a hill top runs on through the same layer, so the sky beside a
  silhouette gets at least as much fog as the hill, and the edge goes away. Rays that climb out of the layer collect
  little fog, so the sky higher up stays mostly as it is.
- The volumetric pass does the same: sky pixels take the integrated volume at its far end (transmittance and
  in-scattered light), which is what distant terrain beyond the volume already gets.
- A new setting, `iHeightFogSky:Display` ("Sky" in the overlay's Height fog section, 0-100%): it scales the optical
  depth used for sky pixels in both passes. 0 restores today's image exactly. Scaling optical depth rather than the blend
  keeps the low sky saturated where the layer is thick, and thins only the haze higher up.
- The sky takes the weather's fog colour, the colour the fogged terrain already has. The horizon then matches the hills;
  at dawn and dusk that colour can differ from the dome's own horizon colours. Checking that look is part of the
  in-game check.

Verify in game (smoke run, City Isle, Save 9, 7:00, clear weather `fw 38eee`, view as in the B1 scene toward the
ruins and the wooded ridge): with Falloff 5076, compare Sky 0 (today's image: hard edge along the tree line) with the
default. The tree line should show no edge, with volumetric lighting on and with the analytic height fog
(volumetric quality 0, height fog density 100). With Falloff 600, the sky above the ridge should look as it does
today. Also check that the zenith and the sun's glow stay readable at dawn.

## Capabilities

### New Capabilities

(none)

### Modified Capabilities

- `height-fog`: sky pixels get the layer's fog along their view ray, and the fog-wall rule is narrowed to scene
  geometry. A Sky setting is added.
- `volumetric-lighting`: sky pixels take the volume's integrated light and transmittance at its far end, scaled by the
  same Sky setting. This capability has no main spec yet: its spec lives in the unarchived `add-volumetric-lighting`
  change, so this delta adds a requirement and assumes that change is archived first.

## Impact

- `src/RHI/Vulkan/VkHeightFog.cpp` and `src/RHI/Vulkan/VkVolumetric.cpp` (apply shader, push constants or uniform for
  the sky scale), `src/RHI/RHI.h` (`HeightFogParams`, `VolumetricParams`), `src/Oblivion/Misc/Main.cpp` (setting,
  overlay row, parameters).
- Cost: sky pixels now run the fog math instead of discarding. That is a few ALU operations per pixel in a full-screen
  pass that already runs, so the cost should be negligible (estimate). It is checked in the smoke run (`gpu_fx_fog`,
  `gpu_fx_vol`).
- Effects reading the colour after the fog pass (screen-space reflections, sun shafts, bloom) see the fogged sky. The
  sun shafts are off while the volume runs. The SSR water reflection of the sky is looked at in the same run.
- README.md: the Height fog settings list gets the Sky row.
