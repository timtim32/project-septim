# Design

## Context

See proposal.md (Why). The water is drawn by `WaterShader` (`src/BSShader/WaterShader.cpp`) with 16 passes over one
pixel-shader source, `water\2_ab\p\water.p.hlsl` (`water\2_0\...` below shader level 5), and its permutations by
define: WATER with REFLECTIONS, DEPTH, WADING, INTERIORWATER, LOD and FOG, plus LAVA and UNDERWATER. Its inputs:

| Sampler | Texture | Address |
|---|---|---|
| s0 | planar reflection (cube map in interiors) | clamp |
| s1 | FFT normal map, 256x256 (128 at low settings), rendered each frame by `WaterShaderHeightMap`, not set for LOD water | wrap |
| s2 | the water type's noise texture | wrap |
| s3 | top-down water depth map (`TEX_TESWATER_DEPTH`): terrain only, the inner cells, depth range `uDepthRange` (125 units) | clamp |
| s4 | rain and wading displacement normals | clamp |

Every stage uses bilinear filtering without mip filtering (`FILTER_BILERP`), so the normal map is sampled at its top
level at every distance. Pixel constants c0–c12: Scroll, EyePos, SunDir, SunColor, NormalOffset, ShallowColor,
DeepColor, ReflectionColor, VarAmounts (sun power, reflection amount, alpha, blend), FogParam, FogColor, FresnelRI,
BlendRadius. Vertex constants include `Tile` (the UV repeat) and `DepthOffset` (the depth-map atlas offset). The water
is alpha-blended (SRCALPHA) with z-write on, late in the sorted alpha list.

The replacement mechanism (`src/RHI/Vulkan/VkReplacement.cpp`) swaps the translated `shader_main()` of a listed
original for a class source with defines per permutation. Declarations (constants, samplers, varyings, fog) stay the
original's translation. Extra data reaches a class through a uniform block spliced in front of its source, as the
sun-shadow (binding 49) and sky-ambient (binding 51) blocks do. Comparison counters per registry entry prove
exactness. The SLS and land classes are done and archived (add-replacement-shaders, extend-replacement-shaders).

## Goals / Non-Goals

**Goals:**
- A water class that reproduces every water permutation that draws at City Isle exactly.
- Styles 1 and 2 on top of it, switchable within a frame and without new pipelines.

**Non-Goals:**
- The water vertex shaders keep their translation, as in the other classes.
- The FFT simulation, the reflection render and the depth-map render stay as they are. The only possible engine-side
  change is a mip chain for the normal map (decision below).
- LOD water (no normal map) and lava keep the original look in every style.

## Decisions

- **One class, one source.** `kReplaceWater` with the source `kWaterPS`, one define per original define, and one
  switch, `bReplaceWater`. It mirrors the land class. Rejected: separate sources for interior and LOD water, since they
  differ by a few lines.
- **Interface from the translation.** For each water permutation that draws, the inputs, constants and samplers come
  from its translated GLSL and CTAB (task 1.2). The registry entry records the sampler mask and constant count, so a
  mismatch falls back. The same task records which package path (`2_ab` or `2_0`) the renderer loads and whether the
  pixel stage gets a world position or an eye vector as a varying. The style code needs only UV derivatives. Large-scale
  noise uses the normal-map UV divided by a constant, so the approach works either way.
- **Style by uniform, not by define.** The style is a value in the water block. The source branches on it, so one
  pipeline per permutation serves all three styles. Switching is immediate, the prewarm manifest does not grow, and
  the comparison mode still compares style 0. Rejected: defines or specialization constants per style. They triple the
  pipelines and need a prewarm per style. The branch is uniform per draw, so its cost is negligible **[assumption]**.
- **Style 0 keeps the original's expression shape**, as the land and SLS sources do: the same order of additions and
  multiply-add grouping, and fog as `w * (fog - lit) + lit`. Exactness target: largest difference 0.000000, within the
  archived tolerance. The style 1 and 2 paths are separate branches and do not touch the style 0 path.
- **Water block** at binding 52 (free): style, wind velocity and direction (from the current water type, lerped across
  water-type blends like the original's constants), depth range, and the tuning constants of the styles. It is sent
  once per world frame through a new `rhi::Device` virtual, a front-end Emit and a `W_` method. With the class off,
  nothing reads it.
- **Style 1, multi-scale:**
  - Three taps of s1 at scales 1, 0.37 and 2.3 (non-integer ratios, so the periods rarely line up). The two extra
    octaves are rotated by small angles (about ±15°), and their normals are rotated back, so the overall wave
    direction stays the wind's. The normals are combined by adding their xy (whiteout blend).
  - A large-scale modulation (s2 noise, or a cheap value noise if s2 tiles visibly, decided in task 3.1 by eye)
    scales the normal strength between about 0.4 and 1.2 over patches tens of metres across.
  - Distance handling from the UV derivatives: `lod = log2(max(fwidth(uv)) * size)`. As `lod` rises, the fine octave
    fades out first, then the normal flattens towards up. The lost variance is added to the glint roughness
    (Toksvig-like), so the far water turns into a soft sheen. This fade also removes the shimmer of the mip-less
    taps, because a tap at zero weight cannot alias.
- **Style 2, hex tiling** (Mikkelsen, "Practical Real-Time Hex-Tiling", JCGT 2022): three taps of s1 per octave, with
  a random offset per hex cell and no rotation, so the wind direction stays coherent. One octave plus the large-scale
  modulation and the distance handling of style 1. It is the comparison point: it breaks repetition most strongly,
  but it can show blending blur between cells.
- **Fresnel and glint (styles 1 and 2):** the original's Fresnel is already Schlick with F0 = FresnelRI (survey
  below), so it stays in every style. The sun glint is a GGX lobe with roughness
  `a = clamp(a0 + k * windVelocity, ...)` plus the distance variance, times SunColor (c3) and the water type's sun
  power (VarAmounts.r). It is zero when SunDir.z <= 0. It is added before fog.
- **Shore (styles 1 and 2, DEPTH permutations only):** the depth-map value gives the water depth over the terrain.
  The output alpha is multiplied by a smoothstep over the first few units of depth, for the soft edge. A foam band
  covers a small depth range near zero, broken up by the s2 noise and moved by the scroll constant, and is tinted by
  the sun colour and the ambient (the reflection colour as a stand-in). Permutations without DEPTH, interiors and
  cells outside the depth map get no foam and keep their edge, as the spec requires. Foam fades out with distance
  before the edge of the depth map's coverage, so it does not pop at cell borders.
- **Mips only if needed.** After task 3.1 the far water is checked at City Isle. If shimmer remains with style 1, the
  normal map gets a mip chain after each FFT update (one small downsample chain on the RHI side), and the s1 stage gets
  mip filtering for the water class only. Otherwise there are no engine changes. This decision is recorded in this
  design (task 3.2).
- **Movement stays the original's.** Styles 1 and 2 use the original Scroll constant and the FFT animation as they
  are. If the per-draw scroll accumulation (`WaterShader.cpp:392`) is confirmed and fixed later, every style follows.

## Risks / Trade-offs

- [The depth map is coarse (one atlas tile per cell), so the foam line can look blocky] → bilinear sampling, the
  noise breakup and a thin band. The map's texel size is recorded in task 1.2. If it is too coarse, the foam ships
  off by default (a tuning constant), and the soft edge stays.
- [The water is alpha-blended, so a small difference shows in the blend] → the counters compare the shader output
  before blending, per permutation, as for the land layers.
- [Permutations that draw only in rare places (WADING when an actor stands in water, INTERIORWATER, UNDERWATER)] →
  the smoke run includes wading (the player walks into the shallows by harness command). Anything that does not draw
  keeps its translation by construction and is recorded with its reason.
- [The rotated octaves change the perceived wave direction] → small angles, normals rotated back, and the spec
  scenario compares the direction with style 0.
- [Uniform branching on MoltenVK costs more than expected] → measured in the basic cost check (style 0 against the
  class off). If it costs more, the style moves to a specialization constant and the prewarm records it.
- [Tuning constants (scales, roughness, foam width) are taste] → they live in the water block and get overlay rows
  under the water section while the change is in progress. The final values are written here, and the rows can stay
  as debug rows.

## Migration Plan

`bReplaceWater` defaults to 0 until style 0 passes the exactness check, then 1. `iWaterStyle` defaults to 0 (the
original look) until the in-game check on the ultrawide window, after which the user picks the default. Rollback is
`iWaterStyle 0` or `bReplaceWater 0`, or removing the registry entries, since unlisted shaders keep their
translation.

## Verification

Every check is one short smoke run at City Isle (Save 9, 60 fps cap, about 30 s; the game hour, the style and the
class switched by harness console commands within the run). No multi-scene suites in this change.

## Survey (task 1.1)

One City Isle smoke run (`20261213-212622-water-survey`, commit c337d9e, `bShaderUsageLog`, 60 fps cap, 13:00 then
19:00 from 28 s, Save 9 standing at the pier, cell 11,20) [measured]. Package 010 is the one the game loads (the
`2_ab` path); the water entries have the same bytecode in packages 003–019.

| Shader | Defines | Draws | Frames | Per frame |
|---|---|---:|---:|---:|
| WATER000 | WATER REFLECTIONS DEPTH FOG | 16392 | 2732 | 6 |
| WATER001 | WATER REFLECTIONS FOG | 13660 | 2732 | 5 |
| WATER012 | WATER REFLECTIONS LOD FOG | 10932 | 2733 | 4 |
| WATER007 | WATER REFLECTIONS WADING DEPTH FOG | 2182 | 2182 | 1 |
| WATER004 | WATER INTERIORWATER REFLECTIONS FOG | 20 | 1 | (one frame while loading) |

WADING drew without a harness step (an actor in the water near the pier). The FFT and displacement shaders
(WATERHMAP*, WATERDISPLACE*) are the simulation passes, not the surface, and are not part of the class.

## Water interfaces (task 1.2)

From the package 010 translations (scratch `dumpglsl` over `DxsoTranslator`). All are ps_2_x (ps_2_b).

| Shader | Hash (010) | Samplers (mask) | Float consts | Defined constants |
|---|---|---|---:|---|
| WATER000 | 9a8b3ecb02535001 | reflection, normal, s2, depth (0x0F) | 12 | c4 (0.1, 0.0002, 2496, 4), c12 (2.857143, 1, 0, 0), c13 (0.25, -0.2, -0.55, 0), c14 (2, -1, 0, -1/8192) |
| WATER001 | d7bdd3b9bc457e42 | reflection, normal, s2 (0x07) | 12 | c4 as above, c12 (2, -1, 0, -1/8192) |
| WATER007 | de23dfa951c9b4e4 | reflection, normal, s2, depth, displacement (0x1F) | 13 | c4 (-0.5, 0.1, 0.0002, 0.25), c13 (2496, 4, -0.2, -0.55), c14 (2.857143, 1, 0, 0), c15 (2, -1, 0, -1/8192) |
| WATER012 | be984529ed19b339 | reflection (0x01) | 12 | c0 (1, 1, -1, 0) |

Varyings: t0.xyz the surface point for the reflection projection, t1.xyz the surface point in the space of EyePos
(c1), t2–t5 the projection rows for the reflection, t6.xy the normal-map UV (WADING: the displacement UV, with the
normal-map UV in t7.zw), t6.zw the depth-map UV. There is no screen-space derivative of distance in the originals;
the varyings give the eye distance directly.

What the original does (WATER000; the others drop the parts they lack) [from the translation]:
- **One normal-map tap** at `t6.xy + Scroll`, unpacked to [-1, 1]; its xy is scaled by `(1 - d / 8192)^2`, with `d`
  the horizontal eye distance, so the waves already flatten over the first 8192 units (about 117 m).
- **Reflection** at the projected point offset by `N.xy * (4 + 2496 * sat(d * 0.0002))`, tinted by
  `ReflectionColor` through `VarAmounts.y`.
- **Fresnel** is already Schlick: `F0 + (1 - F0)(1 - N.V)^5` with F0 = `FresnelRI.x`; the alpha is
  `max(VarAmounts.z, F)`.
- **Water colour** is `mix(DeepColor, ShallowColor, N.V)` (by view angle, not by depth), mixed with the reflection
  by F.
- **Specular**: `pow(sat(R.SunDir), VarAmounts.x) * SunColor * sat(SunDir.w)`, added.
- **s2** is sampled at the normal-map UV plus `N.xy * 0.1` and blended over the colour by
  `(1 - d / 8192) * VarAmounts.w` (the water type's texture blend, near the camera only).
- **Fog**: `sat((FogParam.x - dist) / FogParam.y)` towards FogColor.
- **Shore (DEPTH)**: the depth-map red channel `z` (0 at the shore, 1 at `uDepthRange`, 125 units, or deeper). Output
  is 0 for `z <= 0`; the alpha is 0 below `z = 0.2`, ramps by `1 - t^3` with `t = 1 - 2.857 (z - 0.2)` up to
  `z = 0.55`, then follows `mix(alpha, 0.25, 1 - z)` until `z = 1`. So the original already has a soft edge over
  about 25–69 units of depth; it is the 8-bit map's coarse plan resolution that makes it look hard.
- **WADING**: the normal is `mix(FFT normal, displacement normal (s4 at t6), w)` with `w` from the distance to the
  disc centre (`t6 - 0.5`) against `BlendRadius.x`, times `BlendRadius.y`.

The depth map (`TEX_TESWATER_DEPTH`) is 256x256 A8R8G8B8 over 3x3 cells (12288 units): about 48 units (0.7 m) per
texel in plan, 0.5 units per depth step [from the code]. Foam drawn from it follows a contour interpolated
bilinearly between texels 0.7 m apart.

Decisions from the survey:
- The class covers WATER000, WATER001 and WATER007, the surface permutations with a normal map that draw at City
  Isle. **WATER012 (LOD)** keeps its translation: it has no normal map, so no style applies, and it is far water
  that style 0 already shows. **WATER004 (interior)** and the rest keep their translation: they do not draw in the
  smoke run.
- The Fresnel term stays the original's Schlick in every style; styles 1 and 2 only add the glint lobe.
- The distance handling of styles 1 and 2 builds on the original's `(1 - d / 8192)^2` falloff and the eye
  distance from the varyings, with the UV derivatives for the per-octave fade.
- The shore of styles 1 and 2 keeps the original's alpha ramp and adds the foam band on top of it.

## Water class (tasks 2.1–2.3, smoke runs 1–3, 2026-12-13)

Three City Isle runs on the worktree build (c337d9e plus this change, 60 fps cap, muted) [measured]:
- **Run 1** (`water-smoke1`): `bReplaceWater 1`, comparison 1; 13:00, then 19:00 from 20 s; the class off at
  27 s and on at 33 s. Every logged comparison frame (one per 300 frames, 5 in the run) reports max diff 0.000000
  and no pixel over 1/4096 for WATER000 (about 2.73 M px per logged frame), WATER001 (68 k) and WATER007 (3.9 k,
  an actor wading near the pier), at 13:00 and at 19:00. The switch: RHI.log shows class mask 0x7 → 0x3 → 0x7
  at the next frame, with SLS and terrain staying replaced; water coverage 0.505 shaded pixels per screen pixel
  while on, 0.000 while off.
- **Run 2** (`water-smoke2`): the negative control from the start (comparison 2), then comparison 0 from 16 s:
  0.001953 on 100 % of the pixels of WATER000, WATER001 and WATER007. The replacement pipelines drew from 16 s, so
  the manifest recorded them (1132 entries → 1135).
- **Run 3** (`water-smoke3`): comparison 0 from the start. The prewarm built 732 pipelines (729 in run 2, so the 3
  water replacements are prewarmed) and the run reports warm-up 0: no pipeline created in the measurement window;
  the one render-thread compile is in frame 1, before the world loads. `bReplaceWater` now defaults to 1.

Not replaced, with the reason: WATER012 (LOD water, no normal map, so no style applies), WATER004 (interior water:
20 draws in one loading frame, not verifiable at City Isle), and the other `water.p` permutations (UNDERWATER, LAVA,
the editor water, the no-reflection variants WATER002/003), which did not draw in the survey.

## Water styles (tasks 3.1–3.6, smoke runs 4–8, 2026-12-13)

Worktree build, Apple M5 Pro, power state not recorded, City Isle Save 9 at the pier, 60 fps cap, muted.

- **Block (3.1).** The Water block sits at binding 52 (`kBindingWater`), pushed per draw for modules flagged `water`
  (VkWater.cpp, `PushWaterBlock`), filled by `Main::DrawWorld` once per world frame (`SetWaterStyle`) from
  `WaterShaderHeightMap::fWindVelocity/fWindDirection`. Style 0 with the block and the uniform branch still compares
  at max diff 0.000000 (WATER000 2.72 M px, WATER001 48 k px, `water-styles2`). The log follows the wind of the
  current water type (direction 90 → 100 while the cells loaded); a river cell was not visited.
- **Style 1 (3.2).** Three octaves (1, 0.37 at +15°, 2.3 at −15°) and a two-octave value noise varying the wave
  strength between 45 % and 125 % per 1/0.07 normal-map tiles. Looking over the water by the pier at 13:00 the
  regular swirl grid of style 0 is gone; the waves keep the scroll and so the wind direction. Each octave fades out as
  its texels fall below a pixel (from the UV derivatives) and its slope moves into the glint roughness.
- **Shimmer and mips (3.2 → 3.3).** The far water keeps a fine speckle in all three styles, also where styles 1 and 2
  have faded every octave to a flat normal, so it is not the normal map's aliasing: it comes with the reflection
  (`s0`). Mips on the normal map would not remove it, so 3.3 builds none.
- **Style 2 (3.4).** Hex tiling of the base octave only (no rotation, so the wind direction holds), cell 1 normal-map
  tile, three taps with cubic weights renormalised for contrast. It keeps the original's character with the grid
  broken up; less change than style 1.
- **Glint (3.5).** GGX (F0 0.02) in place of the original's Phong term. Roughness is 0.10 + 0.02 × wind velocity,
  widened by the faded octaves and the distance fade, at strength 3 and capped at 8 × the sun colour.
  - Only the game's sun visibility `c2.w` gates it, as in the original. The first version also had n·l and a fade
    over the sun's height (0 to 0.06). With the sun at the horizon, those took the path away entirely
    (`water-glint3`).
  - At 0.06 + 0.012 × wind and strength 1 the path was faint and narrow (`water-glint4`).
  - Spot: hover with `tcl` at 47450, 85500, z 300 (over the channel north of the pier), heading 285, pitch 8, 17:36.
  - Result (`water-glint5`): styles 1 and 2 draw a sun path that narrows towards the horizon and is broken up by the
    waves. It is a little narrower than the original's broad Phong path. Roughness 0.15 gives a softer, wider path.
  - At 23:00 no glint is drawn in any style.
  - The defaults are in `Main.cpp` (`iWaterRoughness` 10, `iWaterRoughnessWind` 20, `iWaterGlint` 300); they are
    tuned with the user in 3.7.
- **Shore and foam (3.6): the depth map's waterline is at 0.4, not 0.** The map is not shifted. Before the water
  draws, `TESWaterSystem` renders the terrain of the 3×3 depth cells top-down (256² over 12288 units, about 48 units a
  texel) with SLS2062/SLS2056: `(view depth − fWaterDepth) / uDepthRange`, where `fWaterDepth = 100000 − (water
  height + 50)`. A texel therefore holds `(water height + 50 − terrain height) / 125`: 0.4 at the waterline, 1 at 75
  units deep. The water's `t6.zw` is `((uv / tile + row) / 3, 1 − (uv / tile + column) / 3)` with the column and row
  counted in the same loop that renders the cells, so it lines up. Two consequences:
  - The original's ramp (alpha 0 below 0.2, `1 − t³` up to 0.55) mostly lies under the terrain: at the waterline it
    is already at 92 % of the alpha, which is why the original's shores look hard.
  - A steep bank runs from 0 to 1 within one texel, so the bilinear map can put the waterline up to a texel off. On
    the far shore from the pier the water at the sand reads 1.0 (`water-foam-dbg`).

  Styles 1 and 2 measure the shore from `50 / uDepthRange` (`WaterParams::fDepthWaterline`, the block's `style.w`,
  `TESWaterSystem::GetDepthRange`). They take the least depth of the centre and the four texels around it, so the band
  reaches a texel out on the steep side too. They fade the water in over `tune[2].x` (default 0.12, 15 units) past the
  waterline, keeping the original's deep alpha shaping. A foam band lies over the same width:
  `smoothstep(0.45, 0.8, band × (0.3 + 1.1 × noise))`, with noise at 23 and 61 per normal-map tile, strength 70 %.
  The debug view (`water-shore2`) shows the band along the near and the far shore. With the final values
  (`water-shore3`) it draws a thin, broken light line at the waterline.

  Cell border (`water-border2`): hovering at z 150 over the pool behind the pier, looking east at the far shore, in
  steps of 150 to 100 units from x 48950 to 49350 (cell 11,20 → 12,20, where the depth map is redrawn). The shoreline
  and its foam line look the same before and after the crossing; nothing pops. Water without depth data (the
  non-DEPTH permutations) has no shore code, so it keeps the original's edge by construction.

  Cost: four more depth taps in the DEPTH permutations, styles 1 and 2 only.
- **Cost seen in passing.** The overlay's frame time rose by about 2–3 ms with style 1 over the water (20.0 → 23.1 ms
  in one view, 17.6 → 19.3 ms in another); task 4.1 measures it properly.

## Foam looks and object foam (tasks 3.8–3.9, 2026-12-14)

- **Known good.** The user approved the in-game settings (water style 2, then foam look 4 lapping with band 28 and
  strength 93). Every F10 overlay row is kept as the bench settings set `toolchain/tools/bench/settings/known-good.ini`.
- **Why the soft line looked wrong.** Its cover was also its opacity (`a = max(a, foam)`), and the water itself faded
  out over the same band (`a *= smoothstep(0, 1, past)`). Where the foam thinned out there was almost transparent water
  under it, so the sand showed through: foam that looked see-through and not like foam.
- **Foam looks** (`iWaterFoamStyle`, block `foam.x`): 0 off, 1 soft line (the old one, kept for reference), 2 edge
  (a solid rim of wandering width and a detached line), 3 lace (a foam mass with round holes: Worley F1 under a hole
  radius that grows from none at the waterline to `iWaterFoamHoles` one band out, a second finer bubble scale, the
  cells warped by value noise so no grid shows), 4 lapping (lace plus crests rolling in to the shore, made of the same
  bubbles, and a solid swash rim that runs up and back). For 2–4 the cover sets the alpha (`a = mix(a, 1, cover)`) and
  the water's soft edge runs only under the foam's solid rim (0.12 of the band), so water lies under the thinning foam.
  The cells thin to their average cover where they shrink below a few pixels. A first lace from F2−F1 cell borders gave
  spiky crystals and was dropped. Time comes from `WaterParams::fTime` (real seconds, wrapped at 1024).
- **Foam tuning** (block `ftune[0..2]`, overlay rows under Water): cells and bubbles per normal-map tile, hole radius,
  opacity, drift (lace and lapping); crests per band, crest speed, crest width, crest breakup, rim width, swash reach
  and swash speed (lapping). Defaults reproduce the look the user approved.
- **Object foam.** The terrain depth map has no objects. The screen-space reflections already break the main pass at
  the first reflective exterior water draw and build a half-resolution min/max chain of `z / far` from the opaque
  depth (`VkSSR.cpp`, left in GENERAL with a barrier to fragment reads). The water samples that chain's level 0 (max:
  the farthest of the 2x2, so a rock's silhouette does not bleed onto the water beside it) in pixel sampler slot s14
  (free in the water shaders; no extra push descriptor) and compares it with its own view depth from
  `gl_FragCoord.z` and the projection's P22 and P32, which the device puts into the water block with a valid flag
  when SSR ran this frame. The distance from the surface point to the surface behind it along the view ray, scaled by
  `iWaterFoamObject`, drives the same foam cover as the shore. It is suppressed where the surface behind is as deep as
  the terrain from the depth map (the lake bed: the shore foam covers that), so only objects shallower than the bed
  get it. Without SSR the chain is not bound (the 2D dummy) and the flag is 0.
- **Object foam filtering.** One chain texel per 2x2 pixels showed as steps along the ring, so the distance is
  filtered bilinearly from a `textureGather` of the four nearest texels; a texel whose surface is in front of the
  water, or the sky, counts as far (10^4 units), so no halo forms beside a rock's silhouette above the water.
- **Check (runs objfoam1–2, 2026-12-14, 860 px window).** At the sand shore east of City Isle (x 51500, 13:00) both
  rocks in the water get a foam ring with SSR on and none with iSSR 0; the shore foam is the same in both. From a
  low angle (z 90) and at mid distance (x 50700) the rings follow the rocks. Style 0 with comparison on: every
  water permutation 0.000000.
- **Scalloped foam edge (user report, run edge-before/after2).** With the user's lace settings (opacity 45) the foam
  band's outer edge showed regular scallops one depth-map texel apart: the least of five shifted bilinear taps gives a
  contour that jumps between the taps' contours. The shore depth is now the depth map with a cubic B-spline (four
  bilinear taps) minus 0.75 x the slope from central differences (the same reach onto steep banks, no creases); the
  foam's own edge wanders by world-fixed value noise (none at the waterline), while the water's soft edge keeps the
  terrain. The edge no longer shows the texels; the rock rings are unchanged.
- **Final tuning and defaults (task 3.7, 2026-12-14).** The user approved style 2 (hex tiling) with lapping foam;
  these became the ini defaults, the same as `known-good.ini`: iWaterStyle 2, iWaterOctave2 82, iWaterOctave3 89,
  iWaterOctaveAngle 10, iWaterVariationScale 127, iWaterVariationLow 49, iWaterVariationHigh 88, iWaterRoughness 17,
  iWaterRoughnessWind 31, iWaterGlint 99, iWaterFoamBand 29, iWaterFoam 85, iWaterHexCell 125, iWaterFoamStyle 4. The
  foam tuning rows and the object foam width were removed from the overlay and the ini once approved; their values are
  fixed in `Main.cpp` (SetWaterStyle): cells 13, bubbles 31, holes 1.02, opacity 0.45, crests 0.8 per band, crest
  speed 0.15, crest width 0.27, swash reach 0.09, rim 0.11, swash speed 0.66, drift 0, crest breakup 0.32, object foam
  55 units.
- **Basic cost (task 4.1, run water-cost, 2026-12-14, 60 fps cap, known-good settings, the save's view over Lake
  Rumare at 13:00).** The water event's GPU time (VkProfile `gpu_water`, 330 frames per state, mean / p50): class off
  0.92 / 0.89 ms, style 0 1.01 / 0.94 ms, style 1 0.92 / 0.92 ms, style 2 0.98 / 0.93 ms. All within about 0.1 ms
  of each other, the run's drift at the cap; the SSR pass stays at 0.21-0.24 ms. The cost of 2-3 ms seen in passing
  earlier did not show here.

## Open Questions

- The final tuning values (octave scales and angles, roughness mapping, foam width) are chosen by eye during tasks
  3.1–3.4 and recorded here.
