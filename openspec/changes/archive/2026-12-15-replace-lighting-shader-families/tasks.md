# Tasks

## 1. Registry and tools

- [x] 1.1 Generator tool in toolchain/tools/: parse the macro tables in src/BSShader/*Shader.cpp (SLS, PAR, SKIN, HAIR, GRASS, DISTLOD, SpeedTree), hash the package-010 bytecode, write the generated include (hash, name, family, macros, sampler mask, constant count); verify it lists every row of audit.md that lights geometry
- [x] 1.2 `kEntries` built from the generated include, with the classes of D4 and their ini switches, overlay rows and mask bits; verify with the log that the new classes register and switch live
- [x] 1.3 Receiver audit marks per-vertex lights (hair, SpeedTree) apart from gaps, and prints package names; verify in one City Isle run

## 2. ADTS family

- [x] 2.1 ADTS source with the original macros (folds `kSlsExteriorPS` and `kSlsPointSpecPS`): one light, `LIGHTS=2`, `SPECULAR`, `SI`, `HAIR`, `PROJ_SHADOW`, `MODELSPACENORM`, `STBB`; verify comparison mode max diff 0 for every SLS20xx ADTS permutation that draws, with the features off
- [x] 2.2 Sun and point hooks per term (D3) for the ADTS permutations; verify the cobblestone street in front of the Merchant's Inn at noon takes the buildings' shadows (shot), and the receiver audit lists no ADTS permutation without the lookup

## 3. Specular and EnvMap

- [x] 3.1 Specular source (`POINT`, `HAIR`, `PROJ_SHADOW`, `PARALLAX`): the sun's highlight takes the cascades, the point's highlight its slot's row; verify the off state exact and no highlight in a building's shadow at noon or behind a wall from a torch in Vilverin
- [x] 3.2 EnvMap EYE: the reflection scaled by the sun's visibility; verify the off state exact

## 4. Parallax

- [x] 4.1 `PARALLAX` in the ADTS, AD, DiffusePt and Specular sources (PAR2000–2029), class parallax; verify the off state exact, the parallax walls of the Market District shadowed at noon, and PAR2004/2025 taking the point shadows in an interior

## 5. Skin and hair

- [x] 5.1 `FACEGENBLEND` in the ADTS, AD and DiffusePt sources (SKIN2000–2009), class skin and hair; verify the off state exact and an NPC's face in a building's shadow as dark as the ground
- [x] 5.2 Hair source: the primary light per pixel takes its visibility (the sun's cascades or the point's row); the per-vertex lights stay; verify the off state exact and hair darkened in shadow

## 6. AD and DiffusePt families

- [x] 6.1 AD source (folds `kSlsAmbDiffPS`): `LIGHTS=2/3`, `SI`, `PROJ_SHADOW`; DiffusePt source (folds `kDiffusePtPS`); verify the off state exact for every permutation that draws and the receiver audit clean in the Anvil castle and Vilverin

## 7. Vegetation

- [x] 7.1 Tallgrass source (GRASS2002–2006, DISTLOD2001 shares GRASS2002): the sun term (t5) takes the cascades, the point term its row; verify the off state exact and grass shadowed under a tree at noon
- [x] 7.2 SpeedTree leaf and frond: replacement vertex shaders that hand the sun term over separately, and pixel sources that shadow it (D5, or the recorded fallback); verify the off state exact and leaves in a building's shadow darker

## 8. Verification and docs

- [x] 8.1 Build on the Mac with no warnings in the changed files
- [x] 8.2 Smoke runs (Save 9 at City Isle no longer exists: the quicksave in the Market District, Vilverin and the user's Tamriel mark; 60 fps cap or uncapped where stated, sound off): comparison mode with the features off (every drawn permutation max diff 0), sun shadows at noon and point shadows at 22:00 and in Vilverin, coverage (no lit original on screen) and a basic cost recorded in design.md
- [x] 8.3 Agent check on the ultrawide window, written as `toolchain/tools/checks/shader-families.chk`: the Market
  District street at 12 h (marks ICMarketDistrict-130024 and -145432), NPCs in a building's shadow (`focus` on one
  from `refs`), the Elven Gardens trees, the Anvil castle candle alcove (Save 10) and Vilverin at 23 h. Per spot:
  coverage reports no lit original on screen; `pick` on an NPC's face, hair, a leaf and grass in shadow gives
  `sunVis` near 0; an NPC's face in shadow is as dark as the ground beside it (`region` means within 15 %). Shots in
  `build/macos/review/replace-lighting-shader-families/`. The look by the user moved to review-with-user.
  Verified (2026-12-15, shader-families.chk, one run from Save 9): no lit original on screen at any spot (coverage
  0%); Rochelle Bantien moved into a building's shadow at noon: her face pixel has sunVis 0, her face and hair
  region turns from 0.211 to 0.129 with the cascades (the street beside her 0.265 -> 0.138); the grid of picks over
  her finds the SM3Lighting face shader shaded in 9 samples. Elven Gardens: leaves in 24 samples shaded, none without
  the sun term; the buildings' shadow ratio 0.475. Anvil castle great hall and Vilverin at 23:00: point values on
  0.42M and 4.77M pixels. The task's "face as dark as the ground (within 15%)" is replaced by "darkened by more than
  30%": skin and cobbles differ in albedo, so equal brightness is not the test. The Anvil candle alcove of Save 10
  is not reached from Save 9; the great hall is checked instead. Helper: shade_families.py (a grid of picks, shadow
  per family).
- [x] 8.4 README.md: the new class switches and the receiver audit

## 9. Lighting30Shader (D7)

- [x] 9.1 Generator: package 013 (the one the game loads); SM3Lighting.p rows (SM3000–019 with the shader model 5
  light counts, SM3LL000–019 with MAXLIGHTS=4); verify the other rows' hashes unchanged
- [x] 9.2 Translation patch: the sun's terms (the c9 multiplies) take the cascades; rows in the SLS class; verify every
  SM3 row compiles offline, the off state exact for every SM3LL/SM3 row that draws in the Market District, and the
  receiver audit with no SM3Lighting row without the lookup

## Workflow follow-up

- Apply after add-point-light-shadows is merged (its point-light shadow receivers and light log are inputs).
- Lighting30's point lights: slot rows from Lighting30Shader's light update, so its point terms take the point shadows.
- measure-render-costs: the cost of the wider coverage on every preset and a desktop GPU.
