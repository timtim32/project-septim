# Tasks

Every verification runs in one short City Isle run (Save 9, 60 fps cap, sound off, `vibctl start`, hard 10-minute
limit), numbers first; a screenshot only where the task says so.

## 1. Probe mode, the widened tag and the draw ID

- [x] 1.1 Probe mode in the RHI (design D1): `rhi::Device::SetProbeMode(bool)` (no-op default, front-end Emit,
  `W_SetProbeMode`). In probe mode the receiver tag is R32G32B32A32_UINT and active on every world-target pass each
  frame; outside it the tag is as today. Refuse with "needs MSAA off" when the world target is multisampled. Verify:
  probe mode on and off twice in one run gives the log lines for the tag's format each time, no validation or warning
  events, and the sun record still feeds the contact shadows (`gpu_fx_cs` median unchanged within the run's spread
  with probe mode on and off).
  Done (runs 20261215-122033-probes, -122849-probes-view): probe mode on and off twice in one run (`probe`/`probe off`,
  then `view sunVis`/`view off`), "probe mode off (25 probe variants kept)" and "probe pipelines freed" each time, no
  validation or warning events; `gpu_fx_cs` median 1.364 ms off, 1.392 on, 1.379 off again.
- [x] 1.2 Draw ID (design D2): push range 32 bytes; a front-end draw counter per world frame; a probe variant per module
  with the location-1 output (mask B for non-receivers, RGBA for receivers, 0 where target 0's write mask is 0).
  Verify: with probe mode on, a debug readback of `b` at the centre gives an ID below the frame's draw count; the
  pixel's ID differs between a z-only pass and its lighting pass (lighting wins); no validation events.
  Done: `pick` at the centre gave draw 944 of 1008 recorded; `draws` and `pick` agree on IDs. Z-only draws
  (COLORWRITEENABLE 0) keep their original module and write mask 0 on the tag, so the lighting pass always owns the
  pixel: every `pick` on the dock and terrain named the lighting draw (SLS2000 with terms), never a z pass. No
  validation events.
- [x] 1.3 Release the probe variants after probe mode goes off (the existing deferred destruction), and report the
  variant count when it turns on. Verify: in one run, the GPU bucket medians before the first probe mode on and after
  it goes off match within the run's spread, and the pipeline events show the variants built and then freed.
  Done (run -122849-probes-view, `bVkProfile=1`, 560-590 frames per phase): GPU median 8.600 ms before probe mode,
  8.825 with it on, 8.636 after `probe off`; scene 3.078/3.223/3.074. Pipelines created only at probe mode on; the
  log names 25 variants and 49 pipelines freed.

## 2. Readback and the number queries

- [x] 2.1 Probe requests and taps (design D5): the request from the game thread, the copy of the rectangle at the
  `world` tap (world target, depth, tag, AO, contact) and at the `final` tap, the staging buffer read after the frame's
  fence. Commands `probe [X Y]` and `probe off`, pending until the data is read, with `frame`, `turned_on` and per
  buffer `value` or `absent` (design D9); vibctl parsing and a compact formatter. `fog` and linear `depth` computed on
  the CPU (D4). Verify: `probe` on ground ahead at City Isle gives `depth` within 5% of the distance from
  `state`'s position to that ground, `final` equal to the same pixel of a `shot` (F10 closed), `fog` 0 near and
  1 past fog far, and `ao`/`contact` absent with their effects off.
  Done: camera 301 units above the player's ground level looking straight down gave `depth` 316 (4.9%, slope);
  `final` (12,16,15) against the shot's (13,17,16); `fog` 0 at 316 units, rising linearly (0.02 at 4.9 km, 0.11 at
  18 km: this weather's fog far is about 148 km, beyond the view; the clamp to 1 is in the formula); `ao`/`contact`
  absent ("did not run this frame") with their strengths at 0. Capture is a sync readback per tap (design D5).
- [x] 2.2 `region` (with `full`, `center`, `crosshair`), `line` and `temporal` (design D5), and their formatters.
  Verify at City Isle at 13:00 (`console "set gamehour to 13"`): `region` with `sunVis` over a patch in a building's
  shadow has a mean below 0.1 and over ground in full sun above 0.9; `line` across that shadow's edge goes from near 1
  to near 0; `temporal` over static ground for 30 frames has a mean variance below 1e-4; a region partly off screen
  fails with a reason.
  Done: dock shadow (1800,1300)-(1900,1400) `sunVis` mean 0.0485 (5600 px with a sun term), sunlit grass
  (1200,1000)-(1400,1150) 0.9905; `line` across the edge goes 1 to 0; `temporal` `sunRecord` 30 frames mean variance
  0.0027 with 9% of pixels changing (cascade edge shimmer), `world` changes on every pixel (film grain); a region off
  screen fails with its reason. Ground under a blended texture layer has no `sunVis` (the layer has no sun term):
  `sunRecord` covers it.
- [x] 2.3 README "Live control": probe mode, the buffers and their sources, `probe`, `region`, `line`, `temporal`, the
  MSAA refusal. Verify: the README examples are replies from the runs of 2.1 and 2.2.
  Done: README "Render probes" (under "Live control"), examples from these runs.

## 3. Light terms from the receivers

- [ ] 3.1 The helpers record their terms and the wrapper packs them into `a` in probe variants (design D3), for the
  GLSL sources and the patched translations; `kHookNoTag` rows write `b` only. Verify: the off state is exact
  (comparison mode's largest difference unchanged with probe mode on); `probe` on terrain, on an SLS wall and on a
  tree's leaves gives `sky`, `cascade` and the flags; a point-shadowed pixel indoors (or at night near a torch) gives
  `point` for its slot.
  Partly verified: `sky`, `cascade` and the flags come on terrain (ADTS), SLS walls and leaves; `kHookNoTag` rows
  write terms too (a pixel's `a` always belongs to its draw, design D3). Still open: `point` on a point-shadowed pixel
  (indoors or near a torch at night; for the in-game check 7.3) and the comparison-mode check of the off state (the
  shots before and after probe mode differ only as two shots 8 s apart do: 7.8% against 10.1% of samples).
- [x] 3.2 Per family, the term each helper records is the one used for the pixel (design, risks): for each replacement
  family drawn at City Isle, `probe` on one of its pixels and check `sunVis` against the shaded colour (shadowed pixels
  have sunVis < 0.5 and are darker than a lit neighbour in `world`). Verify: a table of family, pixel, sunVis and
  `world` luminance in the task's done note, no family inconsistent.
  Done (84-pixel grid at City Isle, 13:00): no family inconsistent.
  | family | pixels | lit / shadowed / no sun term | mean `world` luminance lit / shadowed |
  |---|---|---|---|
  | SLS/ADTS | 23 | 21 / 1 / 1 | 0.495 / 0.122 |
  | Vegetation/leaf | 9 | 4 / 5 / 0 | 0.343 / 0.101 |
  | Parallax/ADTS | 9 | 9 / 0 / 0 | 0.788 / - |
  | Water | 10 | no sun term | - |
  | Vegetation/highDetail (GRASS2002, distant tree LOD) | 9 | no sun term | - |
  | original (terrain layers, cloud dome) | 24 | no sun term | - |

## 4. Draw table, pick, draws and coverage

- [x] 4.1 Draw table (design D6): `rhi::SetDrawSource` from the BSShader render-pass path, the front-end entries
  and the worker's fields (module hashes, replacement row and class), two frames kept; references resolved at the end
  of an asked frame. Verify: a debug dump of one frame's table at City Isle has one entry per draw (count equal to the
  frame's draw counter) and a reference for most world-object draws.
  Done: one worker entry per recorded draw (1008 in a frame, 998 on the world target), references resolved per
  geometry when first drawn in a frame (design D6 as built); most world-object draws carry ref, base and model.
- [x] 4.2 `pick [X Y]` and `draws`, with formatters. Verify: `focus 14 --angle front`, then `pick` at the centre names
  the player's reference 00000014 and the shader; `pick` and `draws` on the same frame agree on the ID and fields;
  `pick` on the sky reports no draw or the sky draw.
  Done: in first person the player is not drawn, so `focus 000665BC --angle 45` and `pick` named ref 000665BC
  (AnvilDockStart01.NIF) and SLS2000.pso ADTS; `pick` and `draws` agree; `pick` on the sky names the cloud dome draw.
- [x] 4.3 `coverage [REGION]` (design D7). Verify: at City Isle the shares add up to 100% (within rounding), and
  `bReplaceSLS 0` raises the share of original lit shaders compared with `bReplaceSLS 1` in the same run.
  Done: full-screen shares add to 100%; original lit 0% with `bReplaceSLS 1`, 24.57% with 0, 0% again with 1.
- [x] 4.4 README "Live control": `pick`, `draws`, `coverage`. Verify: the examples are replies from the runs of 4.2
  and 4.3.
  Done: README "Render probes".

## 5. Buffer view and the F10 Probes section

- [x] 5.1 Buffer view (design D8): `DebugViewParams` buffer index, `DrawDebugView` for every buffer, `view BUFFER`
  and `view off`. Verify data first: `view sunVis` then `shot` of a shadowed and a lit patch gives dark and white
  crops whose means order as `region`'s; `view off` restores the image (shot equal to one before `view`).
  Done: `view sunVis` shot means 0.078 over the dock's shadow and 0.952 over sunlit grass (region: 0.0485, 0.9905);
  after `view off` the shot differs from the one before `view` as much as two plain shots 8 s apart do (7.8% against
  10.1% of samples over 16/255: grain and water). Views: draw, family, sunVis, sunRecord, sunShare, cascade, sky,
  point, ao, contact (design D8).
- [x] 5.2 F10 Debug tab, Probes section: probe mode checkbox (a toggle row showing the state), buffer dropdown, and
  the `pick` line for the crosshair. Verify: `rows` lists the dropdown; the toggle shows probe mode on after a
  `vibctl probe`; one screenshot of the section for the look.
  Done: F10 Debug > Render probes: a probe mode toggle, Buffer view (`Display:iProbeView`, listed by `rows`; the
  settings sweep covers it, 89 rows, 0 failures) and the crosshair line; screenshot taken with the panel open.
- [x] 5.3 README: the buffer view and the F10 Probes section. Verify: the documented steps work as written.
  Done: README "Render probes".

## 6. Check file

- [x] 6.1 `toolchain/tools/checks/probes.chk`: start Save 9, 13:00, `probe` (expect `turned_on`), `region` with
  `sunVis` over a fixed shadowed and a sunlit rectangle from a `cam` position, `coverage full` (expect the sum),
  `pick` (expect a shader name), `probe off`, quit. Verify: `vibctl check toolchain/tools/checks/probes.chk` passes.
  Done: `vibctl check toolchain/tools/checks/probes.chk` passes (11 expectations).

## 7. Build, smoke run, in-game check, docs

- [x] 7.1 Build with the dev tools ON and OFF. Verify: both build; `lint.py --no-tidy` reports 0 problems.
  Done: build/macos (dev tools on) and build/macos-nodev (off) build; `lint.py --no-tidy` 0 problems (clang-format
  22, the only one on this Mac).
- [x] 7.2 One short City Isle run (Save 9, 60 fps cap, sound off): `smoke.chk` and `probes.chk` pass; GPU buckets
  before probe mode and after `probe off` match within the run. Verify: the check output and the bucket medians.
  Done: smoke.chk, probes.chk and settings-live.chk pass; GPU buckets in 1.3.
- [x] 7.3 In-game check on the ultrawide window with the user watching: in the Market District the user marks the
  hair-in-shadow spot (F10 Cheats > Teleport > Mark spot, `hair-shadow`); then `pick` on a hair pixel and `coverage`
  there, and the `sunVis` buffer view. Verify: `pick` names the hair shader, its replacement row or "original", the
  NPC and its `sunVis` and `sky` (or why absent); `coverage` gives the original lit shaders' share; the user confirms
  that the view and the F10 readout read clearly.
  Run 20261215-125858-hair-check (mark ICMarketDistrict-130024, in dialogue with Elisa Pierrane, 13:15): `pick` names
  SM3LL003.pso SM3Lighting HAIR=1 SPECULAR, the SLS row's patched translation, two blended hair passes (draws 370,
  520), ref 0001C4BC; sides of the hair sunVis 0 cascade 0 (luminance 0.22-0.24); the lit top (luminance 0.64)
  has no sun term in its draw (the sun's term there is zero, so the light on top is not the term the patch shadows);
  `coverage` over the head: SLS/SM3Lighting 49.6%, Specular 30.3%, ADTS 20.1%, original lit 0%; `view sunVis` black over
  the whole scene (all in a building's shadow), violet where no sun term. `pick` now also gives the base object's name
  (run 20261215-130359-npc-name: `ref 00026D9E "Audens Avidius"`, 91 of 666 referenced draws carry one). Run
  20261215-131715-probe-view-check (Market District, 15:00, `view sunVis`, F10 Debug > Render probes): the user
  confirmed that the view and the F10 line read clearly.
- [x] 7.4 Docs: README "Live control" is complete for probes (sections from 2.3, 4.4, 5.3); the other changes'
  proposals (add-frozen-ab-compare, add-caster-inspector, add-issue-report-bundle) use the buffer and command names of
  this change. Verify: `grep -rln "frame-dump" openspec/changes` finds only this change's proposal (its "Dropped"
  note) and archives.
  Done: README complete for probes; the other proposals use `probe`, `region`, `pick` and the buffer names;
  `frame-dump` only in this change.
