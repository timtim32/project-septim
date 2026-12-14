# Tasks

## 1. Survey

- [x] 1.1 Run the City Isle smoke run with `bShaderUsageLog` (13:00 and 19:00, the player walking into the shallows by harness command for WADING) and name the water hashes with `toolchain/tools/shader_names.py`; verify design.md lists every water pixel shader that drew, with its draw count and its package path (`2_ab` or `2_0`)
- [x] 1.2 Record the interface of each water permutation that drew (inputs and varyings, constants and samplers from its translated GLSL and CTAB, its defined constants) and the depth map's size and texel footprint in world units; verify each listed permutation has its hash, defines, sampler mask and constant count in design.md

## 2. Water class (exact)

- [x] 2.1 Add the class id `kReplaceWater`, the `bReplaceWater` setting (default 0) with its overlay row and the water registry entries, and document `bReplaceWater` in README.md; verify switching it in the overlay changes the class mask at the next frame in RHI.log while the other classes stay as set
- [x] 2.2 Write the `water.p` class source `kWaterPS` for the permutations from 1.1 in the original's expression shape; verify in comparison mode a largest difference of 0.000000 (within the archived tolerance) for every water permutation that draws in the smoke run, plus a negative control with the output offset by 1/512 showing 0.001953 on the water pixels
- [x] 2.3 Register the water pipelines in the prewarm manifest like the originals and set `bReplaceWater` to default 1; verify in a second smoke run's RHI.log that no water pipeline is created after the prewarm, and record in design.md which permutations stay on their translation and why

## 3. Water styles

- [x] 3.1 Add the water block (binding 52), the `rhi::Device` virtual with its Emit and `W_` method, `iWaterStyle` (default 0) with its overlay row and README.md entry, and filling the block from the current water type once per world frame; verify style 0 keeps the counters at 0.000000 and that the overlay shows the block's wind values changing with the water type (Lake Rumare against a river cell)
- [x] 3.2 Implement style 1 (three rotated octaves, large-scale modulation from s2 or value noise, distance fade and flattening from the UV derivatives); verify at City Isle 13:00 near, middle and far over Lake Rumare that no repeating grid is visible and the waves move in the same direction as in style 0 (screenshots of style 0 and 1 from the same spot), and record in design.md whether far shimmer remains and the decision on mips
- [x] 3.3 Only if 3.2 recorded shimmer: build a mip chain for the FFT normal map after each update and enable mip filtering on s1 for the water class; verify the far water at a still camera shows no flicker in style 1 and that style 0 still compares at 0.000000
- [x] 3.4 Implement style 2 (hex tiling with offset only, plus the distance handling of style 1); verify at the same spot as 3.2 that no grid is visible and the wave direction matches style 0, with a screenshot next to the style 1 one
- [x] 3.5 Add the Schlick Fresnel and the GGX sun glint (roughness from wind velocity and the distance variance) to styles 1 and 2; verify at City Isle 18:00 looking towards the sun that a broken sun path lies on the lake, and at 23:00 that no glint is drawn
- [x] 3.6 Add the soft shore edge and the foam band from the depth map to the DEPTH permutations in styles 1 and 2; verify at City Isle 13:00 looking down at a sand shore that the water fades out over the shallows and a foam line follows the shore, that water without depth data keeps its style 0 edge, and that the foam does not pop at cell borders while walking along the shore
- [x] 3.7 Record the final tuning values (octave scales and angles, roughness mapping, foam width) in design.md, and decide with the user which style becomes the `iWaterStyle` default; verify design.md and the ini default agree
- [x] 3.8 Add the foam looks (`iWaterFoamStyle`: off, soft line, edge, lace, lapping) and the lace and lapping tuning rows to the water block, the overlay and README.md, with the water opaque under the foam's solid rim; verify at the sand shore east of City Isle (x 51500, 13:00) that each look draws, that lace and lapping show water and not sand where they thin out, and that the lapping rows change the crests and rim
- [x] 3.9 Add foam around objects from the SSR min/max chain (pixel sampler slot s14, the projection and the chain's validity in the water block, `iWaterFoamObject` width with its overlay row and README.md entry), suppressed where the depth map says the surface behind is terrain; verify at City Isle 13:00 that a rock in the lake gets a foam ring with SSR on and none with SSR off, that the shore foam is unchanged, and that style 0 still compares at 0.000000

## 4. Finish

- [x] 4.1 Basic GPU cost from one smoke run with the water class off, style 0, style 1 and style 2 switched in turn; verify the water event's GPU time is recorded per state in design.md and style 0 matches the class off within the run's drift
- [x] 4.2 Build (`ninja -C build/macos`), check in game on the ultrawide window at City Isle (13:00 and 18:00, styles 0, 1 and 2), and complete the README.md entries for `bReplaceWater`, `iWaterStyle` and the tuning rows; verify the build has no warnings in the changed files and the README describes every new setting with its default

## Verification

- Every check is one short smoke run at City Isle (Save 9, `Display:iMaxFPS=60`, about 30 s, the game hour, the style
  and the class changed by harness console commands within the run), muted. No multi-scene benchmark suites in this
  change.

## Workflow follow-up

- Separate bug-fix change once verified: the scroll offset that may advance once per water draw instead of once per
  frame (`WaterShader.cpp:392`).
- Later change: screen-space refraction and absorption, which need a scene colour copy before the water draw (research
  W2); foam around objects without the screen-space reflections, which would need its own depth copy. (Foam around
  objects with SSR on came into this change, task 3.9.)
