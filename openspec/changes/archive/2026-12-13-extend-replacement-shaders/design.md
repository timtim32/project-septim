# Design

## Context

See proposal.md (Why). The SLS class (`src/RHI/Vulkan/VkReplacement.cpp`) swaps the translated `shader_main()` of a
listed original for a hand-written class source with defines per permutation. Everything else stays the original's
translation: constant blocks, samplers, varyings, fog and alpha test. A comparison module counts the differences per
registry entry. The terrain is drawn by `ShadowLightShader` with the land pass enums (BSSM_LANDAD and its
_A/_Shp/_G variants, BSSM_LAND2x*). They use the pixel shaders `lighting\2x\p\land.p.hlsl` (SLS2048/2049 with
PROJ_SHADOW, SLS2066–2068 plain, LANDALPHA and LANDLO, SLS2069–2072 with SI and PTLIGHT) and
`lighting\2x\p\landlighting.p.hlsl` (SLS2050–2057: DIFF with PTLIGHT, SPECULAR, PROJ_SHADOW, each with and without
LANDALPHA). The package indices are from the shader tables in `src/BSShader/ShadowLightShader.cpp`. Each texture
layer beyond the first is an extra alpha-blended pass (LANDALPHA), so the sun term appears once per layer pass. The
existing permutation count is from one traced frame per scene (`m_uiTraceFrame`). That is enough to find the common
shaders, but not to prove that nothing else draws over a run.

## Goals / Non-Goals

**Goals:** a terrain class that reproduces the land shaders exactly, with the sun term in one place in each source.
Every SLS2xxx pixel shader that draws in the exterior benchmark scenes is accounted for. Coverage is visible in
comparison mode.

**Non-Goals:**
- Changing the vertex stage. The land vertex shaders keep their translation, as the SLS class does.
- The 1x land shaders (SLS1040–1045), which this renderer's 2x path does not use.
- Distant LOD terrain and the other classes (proposal: out of scope).
- Wiring the sun shadows into the terrain. That is add-sun-shadows' work once this change has landed.

## Decisions

- **Two sources in one class.** `land.p` and `landlighting.p` get their own class sources (`kLandPS`,
  `kLandLightingPS`) under one class id, `kReplaceLand`, with one switch, `bReplaceLand`. The originals were two HLSL
  files with defines, so mirroring them keeps each permutation a define set. One class keeps the switch simple: the
  user turns the terrain on or off, not individual passes. Rejected: a class per source (no use case) and folding
  terrain into the SLS source (different inputs and blending, so the define soup would hide errors).
- **Interface from the translation, not guessed.** For each land permutation, the inputs, constants and samplers come
  from its translated GLSL and CTAB before the source is written (task 1.2). The registry entry records the sampler
  mask and constant count, as for SLS, so a mismatch falls back.
- **Same expression shape** as the originals, for exactness: the order of additions, multiply-add grouping, and fog
  as `w * (fog - lit) + lit`. Exactness is proven per permutation with the comparison counters (largest difference
  0.000000 as the target, within the archived tolerance: at most 1/1024, and at most 0.5% of pixels over 1/4096).
  A negative control (the sun offset by 1/512) shows that the counters see the land pixels.
- **One sun hook per source.** Each source computes the sun's diffuse (and, in `landlighting.p`, specular)
  contribution into one variable before it combines with ambient and texture. A later change multiplies that
  variable by the shadow visibility. Without such a change it is multiplied by nothing, so exactness holds.
- **Usage over a whole run.** A counter per original pixel-shader module (draws, and in comparison mode pixels)
  is summed over the run and written to RHI.log at quit. It runs only with `bShaderUsageLog`, so normal play costs
  nothing. The per-scene table goes into this design. One-frame traces stay as they are.
- **Coverage in comparison mode.** The comparison counters already count replaced pixels per entry. The overlay sums
  them per class and divides by the frame's pixel count. With overdraw and layer passes this can exceed 100%, so it
  is labelled as shaded pixels per screen pixel, not as a share of the screen.
- **Remaining SLS object permutations** found by the run-long survey are added to `kSlsExteriorPS` when they fit its
  defines, or with a new define when the change is small. Anything else is recorded here with its reason (draw
  count, what it would need).

## Risks / Trade-offs

- [Terrain layer passes blend with the framebuffer, so a small difference in one layer shows in the blend] → the
  counters compare each pass's output before blending, per permutation. Screenshots are only a sanity check.
- [Permutations that only appear in rare cells (SI, LANDLO near distant terrain, PTLIGHT at night)] → the survey
  covers B1–B5 at their scene hours only (dusk and the travel scene were not run). Anything unlisted keeps its
  translation by construction, so a missed permutation costs coverage, never correctness.
- [Pipeline count grows with a second class] → the replacement modules are registered and prewarmed like the
  originals. The smoke run's log must show no terrain pipeline created after the prewarm.
- [MoltenVK compiles the GLSL differently from the translation's shape] → the same shape rule that gave 0.000000 for
  SLS. If a permutation does not reach the tolerance, it stays unlisted and the reason is recorded.

## Migration Plan

`bReplaceLand` defaults to 1, like `bReplaceSLS`, once task 2.2 meets the tolerance. Until then it defaults to 0.
Rollback is the switch, or removing the registry entries: unlisted shaders keep their translation.

## Verification

All checks in this change are one short smoke run at City Isle (Save 9, 60 fps cap, about 30 s; game hour and
settings switched by harness console commands within the run). Decided with the user on 2026-12-12: the
multi-scene survey took too long. Coverage beyond City Isle rests on the survey below.

## Survey (task 1.1)

Draws per SLS2xxx pixel shader over a whole scene run (measured, one run each, 2026-12-12, `bShaderUsageLog`,
60 fps cap, scene hours: B1 13:00, B2 13:00, B3 07:00, B4 18:00, B5 10:00). B1 at 19:00 and B9 were not run (the
survey was stopped). Hashes are of the package 010–019 bytecode, the one the game loads; names from
`toolchain/tools/shader_names.py`. "Repl." = replaced in the run (class 1 = SLS; the terrain entries were not
registered yet in these runs).

| Shader | B1 City Isle | B2 Market | B3 Great Forest | B4 Jerall | B5 Rumare rain | Repl. |
|---|---:|---:|---:|---:|---:|---|
| SLS2000 | 34 | 196038 | 34 | 61246 | 195817 | SLS |
| SLS2001 | 11003 | 11554 | 16695 | 17583 | 18795 | SLS |
| SLS2003 | 990197 | 816714 | 1094126 | 1171225 | 506847 | SLS |
| SLS2005 | 0 | 4946 | 2103 | 0 | 0 | SLS |
| SLS2006 | 19276 | 1668 | 158862 | 17903 | 13480 | SLS |
| SLS2009 | 0 | 2 | 0 | 0 | 0 | - |
| SLS2012 | 0 | 0 | 26793 | 7788 | 0 | SLS |
| SLS2013 | 0 | 0 | 1460 | 0 | 0 | - |
| SLS2018 | 13751 | 36712 | 42239 | 31231 | 32957 | SLS |
| SLS2019 | 0 | 0 | 1792 | 0 | 0 | - |
| SLS2031 | 0 | 6 | 0 | 0 | 0 | - |
| SLS2033 | 0 | 0 | 871 | 0 | 0 | - |
| SLS2035 | 0 | 1 | 0 | 0 | 0 | - |
| SLS2036 | 0 | 1 | 0 | 0 | 0 | - |
| SLS2039 | 5500 | 81019 | 26867 | 2276 | 24473 | - |
| SLS2041 | 0 | 0 | 15468 | 472 | 0 | - |
| SLS2045 | 0 | 2493 | 2488 | 0 | 0 | - |
| SLS2046 | 0 | 0 | 10151 | 0 | 0 | - |
| SLS2048 | 101850 | 37534 | 99911 | 118387 | 146909 | land |
| SLS2049 | 330436 | 137205 | 404387 | 554548 | 612165 | land |
| SLS2050 | 0 | 0 | 1843 | 472 | 0 | landlighting |
| SLS2053 | 0 | 0 | 3587 | 2596 | 0 | landlighting |
| SLS2066 | 44000 | 22407 | 4562 | 3760 | 63505 | land |
| SLS2067 | 145750 | 95046 | 14821 | 12455 | 285875 | land |
| SLS2068 | 101850 | 37534 | 99911 | 118387 | 146909 | land |
| SLS2076 | 0 | 0 | 21778 | 275 | 1 | - |
| SLS2080 | 0 | 617654 | 94835 | 2268 | 80900 | - |
| SLS2081 | 0 | 81 | 458 | 0 | 0 | - |

Observations (from the table):
- The land shaders draw in every scene; SLS2049 (shadowed texture layers) is the largest after SLS2003. SLS2068
  (LANDLO) draws exactly as often as SLS2048 in every scene, so it is the low-detail pass paired with the first pass.
- No SI (SLS2069/2070) or PTLIGHT-only (2071/2072) land permutation drew; landlighting drew only in B3 and B4.
- Largest unreplaced object permutations: SLS2080 (B2 617654 draws), SLS2039, SLS2076, SLS2041 — candidates for
  task 3.1.

## Land interfaces (task 1.2)

From the package 010 translations and their CTAB (the bytecode the game loads; `dumpglsl` scratch tool over
`DxsoTranslator`). All are ps_2_b. Inputs: t0.xy base map, t1.xy normal map, t2 vertex colour (a: alpha in
LANDLO), t3.xyz sun direction in tangent space (packed 0..1, except SLS2068), t4 canopy shadow map (xy) and mask
(zw), v0 and v1 layer weights. Constants: c1 AmbientColor, c2 PSLightColor, c3 and c4 select the layer weight.
`c0_def` is the original's own defined constant and stays in the spliced source.

| Shader | Hash (010) | Defines | Samplers (mask) | Float consts | c0_def | Drew in survey |
|---|---|---|---|---:|---|---|
| SLS2048 | d68cb3e6a2e887af | PROJ_SHADOW ALPHA=c0_def.z | BaseMap, NormalMap, ShadowMap, ShadowMaskMap (0x0F) | 3 | (-0.5, -1, 1, 0) | all |
| SLS2049 | 938efae6b3250190 | PROJ_SHADOW LANDALPHA | as SLS2048 (0x0F) | 5 | (-0.5, -1, 1, 0) | all |
| SLS2066 | e4b3988129d509b9 | ALPHA=c0_def.y | BaseMap, NormalMap (0x03) | 3 | (-0.5, 1, 0, 0) | all |
| SLS2067 | 7ed80b9a1aa98530 | LANDALPHA | BaseMap, NormalMap (0x03) | 5 | (-0.5, 0, 0, 0) | all |
| SLS2068 | cd8c6ebe1c7d28f4 | LANDLO LIGHT_UNPACKED | BaseMap, NormalMap, noise in s2 (0x07) | 3 | (-0.5, 20, 0.5, 0) | all |
| SLS2050 | 010c941bc548049b | landlighting, 3 point lights | BaseMap, NormalMap (0x03) | 5 | - | B3, B4 |
| SLS2053 | e7b0a9f118d02ca4 | landlighting, point lights + glow | BaseMap, NormalMap (0x03) | 7 | - | B3, B4 |

Not listed in the registry: SI (SLS2069, 2070) and the ambient-free SLS2071/2072 never drew in the survey, so
they cannot be verified; SLS2050 and SLS2053 (landlighting) drew only in B3 and B4, outside the smoke run (see
task 2.3). They keep their translations.

## Terrain class (tasks 2.1–2.2, smoke run 1, 2026-12-12)

One City Isle run (`land-smoke1`, 60 fps cap): 13:00, the negative control, 13:00 again, 19:00, terrain off and on.
- **Switch (2.1)**: RHI.log shows class mask 0x3 → 0x1 → 0x3 at the switch (measured); SLS stays replaced in
  between, the land entries draw their originals while off (replaced 94598 of 101258 SLS2048 draws over the run).
- **Exactness (2.2)**: every logged comparison frame (one every 300 frames, 9 in the run) reports max diff
  0.000000 and no pixel over 1/4096 for SLS2048 (about 3.57 M px per frame), SLS2049 (16.9 M), SLS2066 (0.17 M),
  SLS2067 (0.34 M) and SLS2068 (3.57 M) [measured].
- **Negative control**: comparison mode 2 adds 1/512 to every replacement output before the comparison (the offset
  sits in a slot after the entries in the counter buffer, so it switches within the run): 0.001953 on 100% of the
  pixels of every land entry [measured].
- 19:00 at City Isle also draws SLS2050 (2988 draws) and SLS2053 (16434) [measured], the landlighting point-light
  passes, so task 2.3 is verified in the smoke run too. landlighting has no sun term: the sun hook (task 2.4) is
  `sun` in the land source only.

## Remaining SLS permutations (task 3.1)

Not replaced, with the reason [from the translations and the survey]:
- **SLS2039** (5468 draws at City Isle, 81019 in B2): the sun specular pass (normal map in s0, specular power, the
  canopy shadow map and mask, saturated output). A separate pass with its own shape, not a variant of the first
  pass in `kSlsExteriorPS`. Candidate for a specular class when the sun shadows should darken specular.
- **SLS2041** (2988 at City Isle 19:00): the point-light specular pass with an attenuation map; no sun term.
- **SLS2076, SLS2080** (B2: 617654 draws of SLS2080; not at City Isle): the original shadow-map projection passes
  (filtered actor and canopy shadow receivers). add-sun-shadows switches the actor shadows off in exteriors, so
  these are retired, not replaced.
- **SLS2009, 2013, 2019, 2031, 2033, 2035, 2036, 2045, 2046, 2081**: under 16000 draws per scene and none at City
  Isle, so not verifiable in the smoke run; they keep their translations.

## Smoke runs 2 and 3 (tasks 2.3–4.1, 2026-12-13)

Run 2 (`land-smoke2`): comparison at 13:00 and 19:00, then comparison off with the terrain class on, off and on.
Run 3 (`land-smoke3`, 14 s): comparison off from the start, for the prewarm.
- **landlighting (2.3)**: SLS2050 (2.05 M px per logged frame) and SLS2053 (13.3 M) at 19:00: max diff 0.000000, no
  pixel over 1/4096 [measured]. All 33 logged comparison lines of the run are 0.000000 [measured].
- **Sun hook (2.4)**: `sun` in `kLandPS` is the sun's term (N·L times PSLightColor, times the canopy shadow under
  PROJ_SHADOW) before the ambient is added; landlighting has no sun term. The counters above are with the hook in
  place. `bReplaceLand` now defaults to 1.
- **Prewarm (2.5)**: run 2 recorded the 5 terrain replacement pipelines in the manifest (675 entries, 5 new); run 3
  prewarmed 530 pipelines (525 before) and created none in the measurement window (warm-up 0) [measured]. The 22
  pipelines created in the first frames after loading took 4.5 ms in total (pipeline cache hits) [measured].
- **Coverage (3.2)**: overlay row and log line "shaded per screen pixel" per class (3024×1834 window): City Isle
  13:00 SLS 1.93, terrain 4.42; 19:00 SLS 1.93, terrain 7.19 (the point-light passes add to it) [measured]. Over 1
  because of overdraw and the alpha-blended layer passes.
- **Cost (4.1, basic, one run, comparison off, 60 fps cap, frames from the mode-change log lines)**: terrain on
  8.44 ms GPU mean (scene 3.36 ms), off 8.65 ms (scene 3.44 ms), on again 6.34 ms (scene 2.58 ms) [measured]: no
  difference beyond the run's own drift. The proper measurement belongs to measure-render-costs.
- **Screenshots** (13:00, terrain on vs off, 3024×1834): the two look the same; image diff |diff| 6.2 5.6 4.7, p99
  50.4, mean RGB equal to 0.1 [measured], within the scene's motion (water, clouds, the weapon sway).
