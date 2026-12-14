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
- **Found:** the distant land draws with Lighting30Shader's `SM3LL000`-`013` (packages 012/013/016/017, about 30 draws
  a frame in the Market District), which the audit's table does not list (it took Lighting30Shader as absent from
  package 010). It does not take the cascades; open question below.
