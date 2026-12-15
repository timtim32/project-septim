# Design

## Context

See proposal.md for the motivation. The current state:

- **Registry** (VkReplacement.cpp `kEntries`): one row per original bytecode (FNV-1a 64), with a class, defines and
  a source. Hand-written sources today: `kSlsExteriorPS` (ADTS.p one light, with `SHADOW_MAP`, `SPECULAR`, `GLOW`,
  `POINT_LIGHT`, `FADE_NOISE`, `SUN_SCALE`), `kSlsPointSpecPS` (SLS2021), `kSlsAmbDiffPS` (SLS2031), `kDiffusePtPS`
  (SLS2035/2036), land, landlighting and water. A source is spliced after the translation's declarations and must
  reproduce the translation exactly when the new features are off (comparison mode, max diff 0.000000).
- **Hooks per source**: `SUN_SHADOWS` (`ssh_sun_visibility_for(term)`), `POINT_SHADOWS` (`psh_visibility_for(term,
  slot)`), `SKY_AMBIENT` (`sky_ambient(flat)`), chosen in the define logic per class and source.
- **The audit** (audit.md in this change, 133 rows, from the macro tables in src/BSShader/*Shader.cpp, the presets and
  the disassembly) [verified by reading the code; draw counts measured]:
  - The parallax (PAR), FaceGen skin (SKIN) and SLS permutations come from the same four HLSL files: ADTS.p, AD.p,
    DiffusePt.p and Specular.p. They differ only by macros (`PARALLAX`, `FACEGENBLEND`, `SI`, `HAIR`, `PROJ_SHADOW`,
    `LIGHTS`, `SPECULAR`, `POINT`).
  - SLS2015 is SLS2018 without the shadow-map lines (diffed). The engine picks it for a near specular mesh with no
    point light while the canopy mask is off, which is the Imperial City cobblestone street.
  - Hair (HAIR2000–2002, one bytecode) lights its primary light per pixel and the others per vertex.
  - SpeedTree leaves and fronds are lit per vertex: the pixel shader sees one summed colour.
  - Grass and distant LOD hand the sun term to the pixel shader alone (t5), and DISTLOD2001 is GRASS2002's bytecode.
- **Receiver audit** (the light log, add-point-light-shadows): per pixel shader, draws with the sun cascades or a
  shadowed point light on and how many looked them up.

## Goals / Non-Goals

**Goals:**
- One source per original HLSL file, covering every permutation the macro tables define, so the coverage does not
  depend on which permutations a survey happened to see.
- Each light term shadowed by its own visibility. The sun's diffuse and specular terms take the cascades, each point
  light's terms take its slot's row, and the flat ambient takes the sky ambient.
- The off state stays exact per permutation.

**Non-Goals:**
- Changing the engine's pass structure (lights split over passes, additive specular, texture multiply passes). A
  single-pass lighting model is a later, separate decision.
- Per-vertex lights becoming per-pixel. Hair's secondary lights and SpeedTree's point lights stay as they are; only
  the terms the pixel shader gets separately are shadowed.
- Shader level 1 and below (the 1x family), and the land specular and point permutations that the 2x pass builder
  never emits (SLS2051/2054/2056/2057, SLS2071/2072). These are recorded in audit.md.

## Decisions

### D1. Sources mirror the original HLSL files, with the original macros
The family sources are: ADTS, AD, DiffusePt, Specular, EnvMap (EYE), hair, tallgrass, and the SpeedTree leaf and
frond. Each takes the macros of its HLSL file (`PARALLAX`, `FACEGENBLEND`, `SI`, `HAIR`, `PROJ_SHADOW`, `LIGHTS`,
`SPECULAR`, `POINT`, `MODELSPACENORM`, `LODLANDCLIP`, `STBB`, `FOG`) and writes the expression shape of the
translation for each combination.
- `kSlsExteriorPS`, `kSlsPointSpecPS`, `kSlsAmbDiffPS` and `kDiffusePtPS` fold into these. Their permutations stay
  exact; comparison mode checks each again.
- *Alternative:* one hand-written source per permutation (today's way). Rejected: about 130 sources, and every
  unsurveyed permutation stays a gap.
- *Alternative:* one modern uber-shader per object. Rejected for now: the engine's passes split the lights, so a
  single pass needs the pass structure rebuilt (non-goal).

### D2. The registry is generated from the macro tables
A tool (toolchain/tools/) reads the macro tables in src/BSShader/*Shader.cpp and the package-010 bytecode. It writes
a table: hash, package name, family, macros, sampler mask and constant count. That table is checked in as a
generated include for `kEntries`.
- The macro tables are the engine's own truth, so a permutation cannot be left out.
- *Alternative:* hashing the packages at run time. Rejected: the registry would then depend on the installed data
  set, and the off-state check would be harder to tie to a known list.

### D3. Each term takes its own visibility, at the term
The sources keep the translation's terms apart and multiply each by its own visibility, as the current sources do:
- the sun's diffuse and specular terms by `ssh_sun_visibility_for(sun + specular)`;
- each point light's diffuse and specular terms by `psh_visibility_for(term, slot)`;
- the flat ambient through `sky_ambient`.

The additive Specular passes shadow their single term: the sun (SLS2037–2040, PAR2023/2024) or the point in slot 0
(SLS2041/2042, PAR2025). EnvMap EYE scales its reflection by the sun's visibility. With every feature off, each
visibility is exactly 1 and is skipped, so the shape stays the translation's.

### D4. Classes and switches
SLS and land keep their classes. Parallax, skin and hair (SKIN, HAIR, EnvMap EYE), and vegetation (grass, distant
LOD, SpeedTree) are new classes with ini switches (`bReplaceParallax`, `bReplaceSkin`, `bReplaceVegetation`, in
`[Display]` like `bReplaceSLS`). They take the existing per-class mask bits and the overlay's shaded-pixel count.
Every class defaults to on, because its off-features image is the original.

### D5. SpeedTree leaves and fronds get a vertex-side split
The leaf and frond vertex shaders sum the lights. A replacement vertex shader for each (the registry has `bPixel`
rows) hands the sun's term to the pixel shader in a free varying, apart from the ambient and points. The pixel
shader then shadows only that term. If MoltenVK's varying budget or the translation's layout gets in the way, the
leaves take the cascades on the summed colour scaled by the sun's share. That shortcut is recorded with its measured
difference.

### D7. Lighting30Shader: the translation with the sun's visibility patched in
SM3Lighting.p loops over up to 4 (SM3LL) or 7–9 (SM3) lights in one pass. The compiled code unrolls the loop and picks
each light's constants with compare chains, and the light count gates every term. A hand-written source per
permutation would have to repeat that selection exactly. Instead its replacement is the translation's own
`shader_main`, run as `repl_main`, with the sun's visibility multiplied in right after the instructions that form the
sun's terms. Those are the multiplies by c9, the sun's colour: the first is the diffuse term, the second (SPECULAR
permutations) the highlight. The point lights' colours are selected with `cmp`, never multiplied by c9 directly.
- Exact by construction with the features off: the code is the translation's.
- *Alternative:* a hand-written loop source. Rejected: 40 permutations of generated selection logic for no gain in
  the off state.
- The point lights of Lighting30 stay unshadowed: its light list is set by Lighting30Shader's own update, not
  `SetLight1x2x`, so it has no slot rows. Recorded as a gap; a later change can add the slots.
- The rows belong to the SLS class (`bReplaceSLS`): they light the same objects SLS lights at other shader levels.

### D6. Order of work
Most drawn and cheapest first, so each step closes a visible gap:
1. ADTS family (SLS2015 the street, SLS2002/2016/2019, the HAIR and SI variants).
2. Specular (SLS2037, SLS2041).
3. Parallax.
4. Skin and EnvMap EYE.
5. AD and DiffusePt variants.
6. Grass and distant LOD.
7. Hair.
8. SpeedTree.

Each step ends with the receiver audit and comparison mode.

## Risks / Trade-offs

- [An inexact off state in some macro combination] → Comparison mode per class at City Isle and in the Market
  District with the features off. A permutation that differs is dropped from the registry (it falls back to its
  translation), and the drop is logged.
- [More pipelines, and stutter on first use] → Every registered permutation goes through the prewarm manifest. The
  "no pipeline after warm-up" check of the benchmark suite runs in measure-render-costs.
- [Cost: more draws sample the cascades and the atlas] → The lookups already skip where the term is zero. The basic
  cost check per step (one City Isle run) records the scene bucket before and after, and the full measurement waits
  for measure-render-costs.
- [Descriptor limits for the new classes on MoltenVK] → The new classes reuse the bindings of the SLS class (cascade
  slots, atlas s13/s14, sky occlusion s15). The push descriptor count is logged and checked against the device limit,
  as for add-point-light-shadows.
- [Hair and SpeedTree keep unshadowed per-vertex lights] → They are recorded as such in audit.md. The receiver audit
  reports them as "per vertex" rather than as gaps.

## Migration Plan

The new classes default to on with no visible change while the features are off. Rollback is the class switch, or a
revert; no data changes.

## Open Questions

- Whether the PROJ_SHADOW permutations should still apply the original canopy texture while the cascades are on.
  Today the cascades turn the canopy mask off, so those permutations do not draw then. This does not change the
  sources: the macro stays.

## Implementation notes (2026-12-14)

- **Generator** (`toolchain/tools/gen_replacement_table.py`, task 1.1): 131 rows from the macro tables (SLS 76, PAR 30,
  SKIN 10, HAIR 3, GRASS 7, DISTLOD 1, SpeedTree 4) [verified]. The hashes match the audit's extraction for all 131;
  the sampler masks and constant counts (read from the bytecode by the translator's rules) match the 11 hand-written
  rows; every lit row of audit.md is in it. `--check` compares with the checked-in include.
- **Registry** (task 1.2): `Entries()` builds the rows from the include: class by package prefix, source and hooks from
  `FamilyRow` (the family sources) or `kHandRows` (the hand-written sources not yet folded: AD, DiffusePt, land,
  landlighting); water stays in `kExtraRows`. Each row carries explicit hooks (`kHookSun`, `kHookSky`, `kHookPoint`,
  `kHookWater`) instead of the per-source checks. New classes 4-6 with `bReplaceParallax`, `bReplaceSkin`,
  `bReplaceVegetation`, overlay rows and coverage. Run `rlsf1` [measured]: "36 rows (SLS 26, terrain 7, water 3, ...)
  from 131 generated shaders"; switching parallax off and on mid-run logged mask 0x3F → 0x37 → 0x3F.
- **Receiver audit** (task 1.3): lines carry the package entry, "per-vertex lights" for hair and SpeedTree, and "GAP"
  where draws did not look up a shadow that was on.
- **ADTS source** (`kAdtsPS`, task 2.1): folds `kSlsExteriorPS` and `kSlsPointSpecPS`, takes the original macros
  (PROJ_SHADOW, SI, HAIR with the hair layer and its strand highlight, LIGHTS=2, SPECULAR, STBB, LODLANDCLIP) for
  SLS2000-2022. Offline: all 23 permutations compile with the hooks off, on, and as the comparison module (glslc).
  - Run `rlsf1` (quicksave, Market District, 13:00, comparison, features off): SLS2000/2001/2003/2005/2018 and the
    terrain 0.000000 in every window. With the features on the street (SLS2015) takes the cascades on every draw
    (12 686/12 686) [measured].
  - Run `rlsf2` (the same with `bDoCanopyShadowPass=0`, then `coc Vilverin`): SLS2000/2001/2002/2015 0.000000 in the
    Market District, SLS2000/2009/2031 0.000000 in Vilverin; with point shadows on SLS2009 and SLS2021 look up the
    atlas on every draw [measured].
  - Not drawn in these runs, so not yet measured: SLS2004, 2006-2008, 2010-2014, 2016, 2017, 2019-2022.
- **Found:** the game loads shader package 013 (RendererInfo.txt: 3.0 shaders yes, HDR yes), not 010; the SLS, PAR,
  SKIN and other rows have the same bytecode in 010–019. With 3.0 shaders on, Lighting30Shader draws hair,
  alpha-blended objects and morphing meshes (BSShaderPPLightingProperty picks shader 0x1A for them): `SM3LL000`–`013`
  drew about 30 times a frame in the Market District without the cascades. The audit's table missed it (it looked
  only at package 010, which has no SM3 entries). Added as D7 and task group 9 (2026-12-14, the user agreed).
- **Lighting30Shader** (tasks 9.1, 9.2): the generator reads package 013 and adds the 40 SM3Lighting.p rows (171 in
  all; the other 131 rows unchanged). `PatchSm3Lighting` turns the translation's `shader_main` into `repl_main` and
  multiplies the sun's visibility in after each c9 multiply; FACEGENBLEND skips its first one (the rim factor, which
  feeds the sun's diffuse term). Offline: all 40 compile with the hooks off, on and as the comparison module; one sun
  site per permutation, two with SPECULAR.
  - Run `rlsf3` (quicksave, Market District, 13:00, comparison, features off, then sun shadows at 30 s): registry
    "76 rows (SLS 66, ...) from 171 generated shaders"; SM3LL010/011/013 0.000000 in all four windows with the
    features off; with the sun shadows on SM3LL000 (96 346 draws), 001, 003, 010, 011, 013 look up the cascades on every
    draw and differ where the shadows fall [measured]. SM3LL000/001/003 draw only once the canopy mask is off, so
    their off state was not measured; with the features off their code is the translation's (only oC0 renamed).
- **Specular, EnvMap EYE, parallax ADTS, FaceGen skin, hair** (tasks 3.1, 3.2, parts of 4.1 and 5.1, 5.2 in code):
  `kSpecularPS` (SLS2037–2042, PAR2023–2025: the light's visibility scales the highlight before the canopy and the
  attenuation), `kEnvMapEyePS` (SLS2045), `PARALLAX` in `kAdtsPS` (PAR2000–2011, PAR2026–2029: base and normal maps at
  the shifted coordinates; the output alpha is c1.w alone, since the base map's alpha is the height), `kSkinPS`
  (SKIN2000–2003: the sun's term with its rim takes the sun's visibility), and hair (HAIR2000–2002, one bytecode) as a
  patched translation that reads c2 as the sun's colour times its visibility (`PatchSunColour`). The additive and
  blended passes (Specular, EYE, SM3Lighting, hair) write no sun record or sky mark (`kHookNoTag`): the receiver tag
  stays the opaque pass's. Offline: all compile off, on and as the comparison module.
  - Runs `rlsf5`/`rlsf6` (quicksave, Market District, 16:30, comparison, features off, then sun 2, sky 50, point 2 at
    30 s): registry "107 rows (SLS 72, terrain 7, water 3, parallax 19, skin and hair 6)". `rlsf5` found PAR2002 and
    PAR2010 off by 1.0 (the alpha, fixed above); in `rlsf6` every row drawn with the features off is 0.000000:
    PAR2002, PAR2010, PAR2024, SKIN2001, SLS2000/2001/2003/2005/2018/2039/2048/2049/2066–2068, SM3LL010/011/013
    [measured]. With the features on PAR2000/2002/2008/2010/2023/2024, SKIN2000/2001, SLS2037/2039/2045 look up the
    cascades on every draw. Not drawn with the features off (off state unmeasured): PAR2000, PAR2008, PAR2023,
    SKIN2000, SLS2037, SLS2045 in this run; hair (HAIR2000–2002) not at all: with 3.0 shaders the game draws hair with
    Lighting30Shader.
  - Remaining receiver gaps in the Market District: GRASS2002, STLEAF2001 (tasks 7.1, 7.2) and SLS2080/2081, the
    engine's own SimpleShadow actor-shadow pass (not a lit receiver; out of scope).
- **AD and DiffusePt families** (task 6.1, and with it the AD/DiffusePt parts of 4.1 and 5.1): the rows without a
  hand source (SLS2027–2030, 2032–2034, PAR2012–2021, SKIN2004–2009) are patched translations by light colour
  (`PatchLightColours`, which also takes hair's c2): every read of c2–c4 becomes the colour times its light's
  visibility (c2 the sun, in DiffusePt point slot 0; c3, c4 point slots 1, 2). In all 23 translations c2–c4 are read
  only as light colours (checked), so the patch is exact by construction with the features off; the cost is lookups
  on pixels facing away from a light. These rows write no record or sky mark (`kHookNoTag`); SLS2031/2035/2036 keep
  their hand sources. Offline: all compile off, on and as the comparison module.
  - Run `rlsf7` (quicksave, then Vilverin at 14 s, features off, then on at 42 s): registry "130 rows (SLS 79, terrain
    7, water 3, parallax 29, skin and hair 12)"; with the features off every drawn row 0.000000: PAR2002/2010/2024,
    SKIN2000–2002, SLS2000/2001/2003/2005/2009/2018/2031/2039/2041/2048/2049/2066–2068, SM3LL003/010/011/013
    [measured]. With point shadows on SKIN2002, SKIN2006 (patched AD), SLS2009/2021/2031/2041 look up their slots'
    rows on every draw. The patched AD/DiffusePt rows did not draw with the features off (off state unmeasured).
- **Tall grass** (task 7.1 in code): GRASS2002–2005 (and DISTLOD2001, the same bytecode as GRASS2002) are the
  translation with t5.xyz, the sun's per-vertex term, read as that term times its visibility, and c2 (the _1pt
  permutations' point light) as point slot 0 (`kGrassPatch`). GRASS2006–2008 (SHADOWMAP) are the engine's own shadow
  receive passes and stay unreplaced. Run `rlsf8` (quicksave, Market District, 16:30): registry "134 rows (...,
  vegetation 4)"; GRASS2002 0.000000 with the features off, and with them on it looks up the cascades on every draw
  but differs nowhere: what draws there is the distant LOD grass, beyond the cascades [measured]. Grass under a tree
  is not yet checked.
- **SpeedTree leaves** (task 7.2, D5 as designed): the registry takes vertex rows (STLEAF000–003.vso and
  STFROND000–003.vso from the generator; 179 entries). The backend now replaces vertex shaders: the leaf vertex
  shader is the translation with its body run a second time with the sun's colour c6 at zero (T1 is linear in c6,
  which it reads once) and the difference, the sun's share of T1, written to the unused T3 (`PatchLeafVertex`); the
  original outputs come from the unchanged code. The leaf pixel shader reads T1 + sun × (visibility − 1)
  (`PatchLeafPixel`), and VkDraw draws it only with the replaced vertex shader (`readsSunVarying`), so a vertex
  replacement that fails cannot pair it with the original. Fronds: their 2.x pixel shader reads t1 as the fog colour,
  not as the frond vertex shader's light, and no frond drew in any run, so they are registered for the vertex side
  only and stay unverified.
  - Run `rlsf9` (quicksave, Market District, 16:30): registry "140 rows (..., vegetation 10) from 179"; STLEAF2001
    0.000000 with the features off, and with the sun shadows on every leaf draw looks the cascades up (max diff 0.48
    where the shadows fall) [measured]; the receiver audit has no STLEAF gap any more. The vertex outputs' identity
    with the original is by construction (the comparison compares pixel shaders on the same vertex outputs).
- **Market District outer wall** (reported by the user): the wall is a single-sided mesh whose faces look into the
  city. From the sun outside the city only its back shows, and the cascade pass culled back faces, so the sun shone
  through it; only the crenellations (closed meshes) cast. The casters now draw both faces in the sun cascades and
  the point-light faces (`bShadowTwoSided`, F10 Lighting > Sun shadows > Two-sided casters). The switch goes through
  the RHI command stream (`Device::SetTwoSidedCasters`, replayed by the worker before the cascade's draws and marking
  the dynamic state dirty): a first version set a global on the game thread, which the worker read late, so at
  uncapped frame rates the wall dropped out of most frames (the user saw its shadow flicker; reproduced with vibctl
  at 83 fps: street sunVis mean 0.57 with single frames at 0.25; with the stream command 0.30 on every frame at
  76 fps, 24 samples and 60 consecutive frames) [measured].
  - At the user's mark ICMarketDistrict-145432 (15:00) `ab Display:bShadowTwoSided 0 1`: sunVis changes on 77% of the
    receivers, the street goes into the wall's shadow [measured]. At the noon mark ICMarketDistrict-130024 and in
    Vilverin at night (point visibility on 86% of the screen): 0 pixels change [measured]: closed meshes keep their
    sun-facing faces nearest, so their maps are the same.
  - Cost (bVkProfile, `ab` both ways, every cascade redrawn while held): GPU total −0.07 and +0.33 ms, the
    shadow bucket +0.03/+0.07: within the noise [measured].
  - A cascade colour-write cut (the receivers read only the depth; about 1.1 ms less GPU time with every cascade
    redrawn) was tried and dropped: on frames that redrew the third cascade the whole frame darkened (street
    0.32 → 0.19, every light term unchanged). It used the same kind of game-thread global, so it was most likely the
    same race: the worker still had it set for the first draws of the main pass, which then wrote no colour. Through
    the command stream it could come back.
  - `sweep-settings`: 90 rows, 268 steps, 0 failures [measured].
- **Task 2.2** (vibctl, same run family): at the noon mark in front of the Merchants Inn `coverage` gives replacement
  98.54%, original lit 0% (the rest is the sky); the street's sunVis over the lower third: mean 0.63, p5 0, p50 1, the
  buildings' shadows on the cobblestones (shot checked) [measured].
- **Comparison with the features off** (sun 0, point 0, sky ambient 0) on the current main, at Mandil in the Market
  District: GRASS2002, PAR2002/2010, SKIN2001, SLS2000/01/03/18/39/48/49/66/67/68, SM3LL010/011/013 all 0.000000
  [measured]. A second pass at Elisa (with SM3LL003, whose patch #24 changed) is void: the sun shadows were switched
  to Ultra by hand during it.
- **Task 5.2** (run `hair5`, the user's mark ICMarketDistrict-145432, Elisa Pierrane 0001C4BC frozen in view): `pick`
  on her hair names SM3LL003 (SM3Lighting MAXLIGHTS=4 HAIR=1 SPECULAR, the patched translation, blended). With the
  features off, `ab Display:bReplaceSLS 0 1` over the hair (1380 240 1560 360) changes 0 of 21 543 pixels in world and
  final [measured]: the replacement is exact there. The darkening in shadow was measured by the add-render-probes fix
  (#24: hair top sunVis 0, luminance 0.14-0.23 against 0.64 before). The comparison counters never list SM3LL003
  (other SM3LL rows in the same frames do, and its comparison module compiles); not yet explained.
- **Task 7.1** (run `grass3`, the user's mark Tamriel-154257 at -2541 62121, set to 12:00 and held): `coverage` gives
  Vegetation/highDetail 52.5%, Vegetation/leaf 12.5%, original lit 0%. `pick` on grass in a tree's shadow names
  GRASS2002 (the patched translation) with sunVis 0, cascade 0; over the grass under the tree (1600 900 3000 1500)
  sunVis mean 0.37, p50 0.095 [measured]. The off state of GRASS2002 is 0.000000 (comparison, `rlsf8` and today at
  Mandil). What `pick` showed there as the original ps cf9adac663942577 over the terrain ("Block (0,0)") is not a
  texture layer: it is SLS1030 (`lighting\1x\p\base.p` with FOG, `mov oC0, v0`, the same bytecode as SKY.pso),
  the engine's separate fog pass (`BSSM_FOG`: blended src_alpha over the lit terrain, z-equal), which has no light to
  shadow. The receiver audit's "unnamed class-0 gap" was this pass and the sky. The audit now only calls a lighting
  shader (one of the generated table's families) a gap and lists the others as "not a lighting family", as coverage
  already counted them; at the grass mark (run `audit`, 12:00, 1300 frames) it lists no gap [measured].
- **Task 8.2**: Save 9 (City Isle) no longer exists, so the smoke runs are the ones above: comparison with the
  features off at Mandil and Elisa (every drawn row 0.000000 but WATER000, the water style, outside this change),
  sun shadows at noon (Merchants Inn street, grass mark), point shadows at 22:00 in the Market District and in
  Vilverin, coverage without lit originals. Basic cost (run `grasscost`, grass mark at 12:00, bVkProfile, `ab` both
  ways): `bReplaceVegetation` 0 → 1 costs +1.19 ms in the scene bucket (5.26 → 6.45 ms; back 6.45 → 5.25), the
  per-pixel cascade lookups on blended grass and leaves with heavy overdraw [measured]. A cheaper grass path (the
  lookup per vertex, or only within cascade 0) is left to the cost change.
