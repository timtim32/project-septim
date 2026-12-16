# Design

## Context

See proposal.md. The current pass reconstructs view positions from six projection terms and normals from depth
gradients; it skips with MSAA. The depth pyramid and FrameParams now provide linear depth mips and the camera data.

## Goals / Non-Goals

**Goals:** GTAO at half resolution with denoise and bilateral upsample; same settings and look; under 1.5 ms on High
at native. **Non-Goals:** bent normals and indirect light (a later SSILVB change); applying AO to ambient only
(add-sky-ambient); MSAA support.

## Decisions

- **Compute, half resolution, R8 output**, slices per pixel by quality (low 2, medium 3, high 4), samples per slice
  scaled with the projected radius and clamped, so close-up interiors do not scatter reads across the screen (the
  likely cause of today's 8 ms in Vilverin).
- **Normals from depth** as today (XeGTAO's generator), until the thin G-buffer exists.
- **Denoise**: one depth-aware 5×5 pass at half resolution, then a joint-bilateral upsample in the composite.
- **Composite stays a multiply at the AO point**, inside the engine viewport, so the first-person view and HUD are
  untouched, as the spec requires.
- **Port, not copy**: XeGTAO is MIT; the GLSL port keeps its attribution in the file header.
- **Spike first**: compare the old and new debug views on fixed shots; the strength mapping is adjusted so the
  user's current strength 145 looks about the same.

## Risks / Trade-offs

- [Half resolution halos at thin geometry such as grass] -> bilateral upsample, depth threshold tuned on the Great Forest scene.
- [Look changes for users with tuned settings] -> strength mapping matched in the spike; debug view comparison recorded.

## Spike results (task 1.1, 2026-12-12)

GTAO ported to compute at half size (src/RHI/Vulkan/VkSSAO.cpp, XeGTAO attribution in the file). Near samples read
the depth buffer at full precision and far ones the pyramid's minimum levels; the R16F linear depth is used only for
the depth weights of the denoise and the upsample (its half-float steps gave false horizons on flat ground).

**Strength mapping:** visibility^(0.7 × strength / 100), so the user's strength 145 gives power 1.015. Chosen by
matching the mean occlusion of the old and new debug views at strength 145, radius 91, over the world area left of the
weapon and above the HUD, with the brightest 1% as "no occlusion" (measured, one run each, B1 City Isle / B6 Vilverin):

| | old SSAO | GTAO 1.5× | GTAO 1.1× | GTAO 0.6× | GTAO 0.7× |
|---|---|---|---|---|---|
| B1 | 0.086 | 0.113 | 0.102 | 0.083 | 0.087 |
| B6 | 0.126 | 0.186 | 0.159 | 0.115 | 0.125 |

At equal mean darkening GTAO keeps the corners and contact areas sharper and has no blotches in either scene; foliage
(the City Isle bush) is darker than with the old pass.

**Cost in the spike** (measured, one run, quality high, on battery in low power mode, so all columns are about 1.8×
the baseline machine state): AO column old 6.46 / 9.75 ms, GTAO 2.02 / 2.71 ms (B1 / B6); pyramid 0.18 ms. The cost
limit is checked on mains power in task 2.2.

## Cost and quality levels (task 2.2, 2026-12-12)

Changes after the spike to reach the cost limit, each measured in B6 on mains power: the horizon pass and the denoise
write (occlusion, linear depth) as RG16F so the denoise and the composite read one texel per tap; the denoise reads a
12×12 tile into shared memory once per 8×8 group; only samples closer than 4 half pixels read the depth buffer, the
others the R16F linear depth or the pyramid's minimum levels from log2(offset) − 2.3 on; view positions use
precomputed factors; and **high is 4 slices × at most 3 steps** (low 2 × 2, medium 3 × 3), instead of 4 steps, since
the slices set the look more than the steps. B6 high went from 1.71 to 1.43 ms; the mean occlusion of the debug view
stayed at the old SSAO's (B1 0.086 / B6 0.128 against 0.086 / 0.126, measured).

AO column of VkProfile.csv per quality level at native 3024×1834, strength 145, radius 91 (measured, mains power,
2 runs for low and medium, 3 for high; the depth pyramid adds 0.10 ms in B1 and 0.15 ms in B6 in its own column):

| | low | medium | high | old SSAO | strength 0 |
|---|---|---|---|---|---|
| B1 City Isle | 0.49 ms | 0.62 ms | 0.74 ms | 3.11 ms | 0.00 ms |
| B6 Vilverin | 1.05 ms | 1.28 ms | 1.43 ms (1.64 / 1.32 / 1.32) | 5.17 ms | 0.00 ms |

B6 high meets the 1.5 ms limit on average with little margin (single runs vary by about ±0.15 ms); the fixed part
(normals, the two barriers, the full-size composite) is about 0.7 ms of it (measured with one slice: 0.90 ms).

## Final check (task 3.2) and known limitations

Ultrawide window (iSize 3440×1378; the render target is 3024×1210 on this display), City Isle at 12:00, Vilverin,
Great Forest at Ceyatatar, each with the normal image, the debug view and strength 0: the occlusion is applied to the
world only (weapon and HUD untouched), strength 0 gives the unchanged image, no halos at the City Isle bush and grass
or at Vilverin's pillars (the Ayleid ruins on City Isle; the interior entrance has wall pilasters only). Limitations
seen: dense foliage (Great Forest canopy) is strongly occluded, as with the old pass; next to a foreground object the
canopy shows a faint lighter band in the debug view, because the coarse pyramid levels keep the nearest depth and the
far samples then see the object outside the falloff instead of the leaves. Not visible in the final image there; a
weighted mip filter as in XeGTAO would remove it. With MSAA the pass skips (log and overlay status name
multisampling); the overlay itself was not opened in these automated runs, its status text is the same string.

## Measured cost (measure-render-costs, 2026-12-16)

Quality high, strength 111: 0.70 ms in B1 City Isle and 0.83 ms in B6 Vilverin (spread 0.00-0.01; depth pyramid 0.09-0.11 ms shared), against 1.5 ms: pass. Ultrawide window 0.47 / 0.55 ms. Native 3024x1834, mains power, representative runs, three off/on pairs; details in docs/rendering-research/appendix-c-effect-costs.md.
