# Tasks

## 1. Survey

- [x] 1.1 Add whole-run usage counters per original pixel shader (draws), written to RHI.log at quit with `bShaderUsageLog`, plus `toolchain/tools/shader_names.py` to name the hashes; record per scene every SLS2xxx pixel shader that drew in the survey runs already made (B1–B5 at their scene hours), with counts, in design.md. No further survey runs: later checks use the smoke run
- [x] 1.2 Record the interface of each land permutation found (inputs, constants and samplers from its translated GLSL and CTAB) in design.md; verify each listed permutation has its hash, defines, sampler mask and constant count written down

## 2. Terrain class

- [x] 2.1 Add the class id `kReplaceLand`, the `bReplaceLand` setting (default 0 until 2.2 passes) with its overlay row and the land registry entries; verify switching it in the overlay changes the class mask at the next frame in RHI.log and the other classes stay as set
- [x] 2.2 Write the `land.p` class source (first pass, LANDALPHA layers, LANDLO, SI, PROJ_SHADOW, PTLIGHT) in the originals' expression shape; verify in comparison mode a largest difference of 0.000000 (within the archived tolerance) for every land permutation that draws in the smoke run, plus a negative control with the sun offset by 1/512
- [x] 2.3 Write the `landlighting.p` class source (DIFF with PTLIGHT, SPECULAR, PROJ_SHADOW); verify the counters as in 2.2 in the smoke run for the permutations that draw there
- [x] 2.4 Put the sun term of both sources in one hook variable with no behaviour change; verify the counters stay at 0.000000 and set `bReplaceLand` to default 1
- [x] 2.5 Register the terrain pipelines in the prewarm manifest like the originals; verify in the smoke run's RHI.log that no terrain pipeline is created after the prewarm

## 3. Remaining SLS permutations and coverage

- [x] 3.1 Replace the remaining SLS2xxx object permutations from the survey that fit `kSlsExteriorPS` (with a new define where small) and record the rest with their reason in design.md; verify the counters at 0.000000 in the smoke run for each new entry that draws there; an entry that does not draw at City Isle is added only if its source is shared with a verified entry, otherwise recorded
- [x] 3.2 Show shaded pixels per class relative to the frame's size in the comparison overlay; verify and record the numbers from the smoke run in design.md

## 4. Finish

- [x] 4.1 Basic GPU cost with the terrain class on and off, read from the smoke run (the class toggled halfway); record in design.md
- [ ] 4.2 Build, check in game on the ultrawide window (City Isle 13:00, terrain class on and off, screenshots look the same), and document `bReplaceLand` and `bShaderUsageLog` in README.md

## Verification

- Every check is one short smoke run at City Isle (Save 9, `Display:iMaxFPS=60`, about 30 s, the game hour and
  settings changed by harness console commands within the run). No multi-scene benchmark suites in this change.

## Workflow follow-up

- After this change lands, add-sun-shadows multiplies the terrain sun hook by the cascades and continues with its
  task 3.1 (actor shadows off in exteriors).
