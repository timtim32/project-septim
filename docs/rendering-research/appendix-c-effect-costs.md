# Appendix C: effect costs against their limits

**[measured]** 2026-12-16 with `bench.py cost` (measure-render-costs), commit e23f7ca plus that change, MoltenVK,
Apple M5 Pro, macOS 27.0, on mains power, no low power mode, no thermal warning. Every measured run was
representative (other processes at most 3 cores before it; the runner waited when they were busier). The rest of the
settings were the user's own (volumetric lighting Ultra, sun shadows High, reflections on, frame rate uncapped; the
display's 120 Hz refresh caps it). Sound off.

Method: per effect and scene, one warm-up run, then three pairs of runs with the effect off and on, alternated
(about a minute each: 15-24 s to settle, 30 s measured). The cost is the mean over the pairs of the effect's own
profiler column, on minus off; for an effect drawn inside other passes (sky ambient, sun shadows) it is the total GPU
time difference. Spread: max - min of the three pair differences. GPU diff: the total GPU time on minus off.
Raw data: `build/macos/bench/20261216-104009-cost-native/` (native) and
`20261216-101759-cost-ultrawide-uw/`, `20261216-114715-cost-ultrawide-uw2/` (ultrawide).

## Native 3024x1834 (where the limits apply)

| Effect | Scene | Column | Cost ms | Pair costs | Spread | GPU diff | Limit | Verdict |
|---|---|---|---|---|---|---|---|---|
| Ambient occlusion (quality high, strength 111) | B1 City Isle | gpu_fx_ao | 0.70 | 0.70 0.70 0.70 | 0.00 | +0.93 | 1.5 | pass |
| Ambient occlusion | B6 Vilverin | gpu_fx_ao | 0.83 | 0.83 0.83 0.82 | 0.01 | +0.59 | 1.5 | pass |
| Contact shadows (strength 100) | B1 City Isle | gpu_fx_cs | 1.37 | 1.37 1.37 1.37 | 0.00 | +1.40 | 0.6 | **FAIL** |
| Height fog (density 100, volumetric off) | B5 Lake Rumare, rain | gpu_fx_fog | 0.14 | 0.14 0.14 0.14 | 0.00 | -0.01 | 0.3 | pass |
| Sky ambient (strength 50 over 0) | B1 City Isle | gpu_ms | 0.65 | 0.54 0.77 0.63 | 0.23 | +0.65 | 0.5 | **FAIL** |
| Sun shadows (High over 0, sky ambient 0, volumetric off) | B1 City Isle | gpu_ms | 1.27 | 1.33 1.39 1.09 | 0.30 | +1.27 | 1.5 | pass |
| Volumetric lighting (Ultra over 0) | B3 Great Forest | gpu_fx_vol | 0.38 | 0.37 0.35 0.41 | 0.06 | +0.56 | 1.5 | pass |

The depth pyramid that ambient occlusion and contact shadows share costs 0.09-0.11 ms (`gpu_fx_depth`), not counted
in either.

Notes:
- Effects with their own column are measured to a hundredth of a millisecond (spread 0.00-0.06 ms). The two
  `gpu_ms` effects carry the scene's run-to-run variation (0.23-0.30 ms), so sky ambient's 0.65 ms lies between
  0.54 and 0.77: over its limit in every pair.
- Contact shadows at 1.37 ms agree with the earlier basic runs (1.53-1.57 ms, on battery); the 0.35 ms of one early
  battery run was the outlier.
- Height fog's total GPU difference is within noise: the pass is cheap enough that the scene's variation hides it.
- Both turn into follow-ups (below). Volumetric lighting replaces the height fog while it is on, and draws the sun
  cascades for itself, so those two rows turn it off on both sides; with it on, they measured 0.00 and 0.06 ms.

## Ultrawide 3440x1378 (the user's window; no verdict)

The 3024-wide display fits this window as 3024x1210 (3.66 Mpixels against 5.55 at native); one pair per effect.
All ultrawide runs were marked not representative (other processes above 3 cores; they ran without
`--require-mains`). Height fog and sun shadows come from the second set, with volumetric lighting off.

| Effect | Scene | Cost ms | GPU diff |
|---|---|---|---|
| Ambient occlusion | B1 / B6 | 0.47 / 0.55 | +0.75 / -2.16 (noise) |
| Contact shadows | B1 | 0.94 | +0.96 |
| Height fog (volumetric off) | B5 | 0.05 | -2.55 (noise) |
| Sky ambient | B1 | 0.32 | +0.32 |
| Sun shadows (volumetric off) | B1 | 1.43 | +1.43 |
| Volumetric lighting | B3 | 0.25 | +0.29 |

The sun-shadows spec states its limit on the user's window: 1.43 ms against 1.5 ms there.

## Where each effect draws

Difference masks of each effect on one held frame (`vibctl ab`, check `toolchain/tools/checks/cost-masks.chk`,
images in `build/macos/review/measure-render-costs/`), ultrawide window:

| Effect | Changed pixels | Open sky changed | Remark |
|---|---|---|---|
| Ambient occlusion | 28.1 % | 0.006 % | contact areas, crevices |
| Contact shadows | 17.7 % | 1.1 % (at most 5/255) | **rectangular blocks under distant trees on the hillside** |
| Sky ambient | 69.0 % | 0.9 % (at most 5/255) | all lit geometry, sky untouched |
| Sun shadows | 30.9 % | 0.03 % | shadowed areas |
| Height fog (density 100, Weye in rain) | 80.1 % | | everything before fog far; the mountains beyond it unchanged, as designed |
| Volumetric lighting (Ultra) | 92.3 % | | the whole view a little (in-scattering), sunlit faces more |

## Follow-ups

1. **Contact shadows over their limit**: 1.37 ms against 0.6 ms at native (0.94 ms on the ultrawide window).
2. **Sky ambient over its limit**: 0.65 ms against 0.5 ms (pairs 0.54-0.77), as the reduce-lighting-cost agent
   check (0.62 ms) found.
3. **Contact shadow blocks under distant trees**: the mask shows rectangles under the distant trees' billboards on
   the hill above City Isle; the billboard quads probably write depth over their whole rectangle, which the
   screen-space march takes as an occluder.
