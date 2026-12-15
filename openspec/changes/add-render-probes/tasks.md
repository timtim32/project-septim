# Tasks

Every verification runs in one short City Isle run (Save 9, 60 fps cap, sound off, `vibctl start`, hard 10-minute
limit), numbers first; a screenshot only where the task says so.

## 1. Probe mode, the widened tag and the draw ID

- [ ] 1.1 Probe mode in the RHI (design D1): `rhi::Device::SetProbeMode(bool)` (no-op default, front-end Emit,
  `W_SetProbeMode`). In probe mode the receiver tag is R32G32B32A32_UINT and active on every world-target pass each
  frame; outside it the tag is as today. Refuse with "needs MSAA off" when the world target is multisampled. Verify:
  probe mode on and off twice in one run gives the log lines for the tag's format each time, no validation or warning
  events, and the sun record still feeds the contact shadows (`gpu_fx_cs` median unchanged within the run's spread
  with probe mode on and off).
- [ ] 1.2 Draw ID (design D2): push range 32 bytes; a front-end draw counter per world frame; a probe variant per module
  with the location-1 output (mask B for non-receivers, RGBA for receivers, 0 where target 0's write mask is 0).
  Verify: with probe mode on, a debug readback of `b` at the centre gives an ID below the frame's draw count; the
  pixel's ID differs between a z-only pass and its lighting pass (lighting wins); no validation events.
- [ ] 1.3 Release the probe variants after probe mode goes off (the existing deferred destruction), and report the
  variant count when it turns on. Verify: in one run, the GPU bucket medians before the first probe mode on and after
  it goes off match within the run's spread, and the pipeline events show the variants built and then freed.

## 2. Readback and the number queries

- [ ] 2.1 Probe requests and taps (design D5): the request from the game thread, the copy of the rectangle at the
  `world` tap (world target, depth, tag, AO, contact) and at the `final` tap, the staging buffer read after the frame's
  fence. Commands `probe [X Y]` and `probe off`, pending until the data is read, with `frame`, `turned_on` and per
  buffer `value` or `absent` (design D9); vibctl parsing and a compact formatter. `fog` and linear `depth` computed on
  the CPU (D4). Verify: `probe` on ground ahead at City Isle gives `depth` within 5% of the distance from
  `state`'s position to that ground, `final` equal to the same pixel of a `shot` (F10 closed), `fog` 0 near and
  1 past fog far, and `ao`/`contact` absent with their effects off.
- [ ] 2.2 `region` (with `full`, `center`, `crosshair`), `line` and `temporal` (design D5), and their formatters.
  Verify at City Isle at 13:00 (`console "set gamehour to 13"`): `region` with `sunVis` over a patch in a building's
  shadow has a mean below 0.1 and over ground in full sun above 0.9; `line` across that shadow's edge goes from near 1
  to near 0; `temporal` over static ground for 30 frames has a mean variance below 1e-4; a region partly off screen
  fails with a reason.
- [ ] 2.3 README "Live control": probe mode, the buffers and their sources, `probe`, `region`, `line`, `temporal`, the
  MSAA refusal. Verify: the README examples are replies from the runs of 2.1 and 2.2.

## 3. Light terms from the receivers

- [ ] 3.1 The helpers record their terms and the wrapper packs them into `a` in probe variants (design D3), for the
  GLSL sources and the patched translations; `kHookNoTag` rows write `b` only. Verify: the off state is exact
  (comparison mode's largest difference unchanged with probe mode on); `probe` on terrain, on an SLS wall and on a
  tree's leaves gives `sky`, `cascade` and the flags; a point-shadowed pixel indoors (or at night near a torch) gives
  `point` for its slot.
- [ ] 3.2 Per family, the term each helper records is the one used for the pixel (design, risks): for each replacement
  family drawn at City Isle, `probe` on one of its pixels and check `sunVis` against the shaded colour (shadowed pixels
  have sunVis < 0.5 and are darker than a lit neighbour in `world`). Verify: a table of family, pixel, sunVis and
  `world` luminance in the task's done note, no family inconsistent.

## 4. Draw table, pick, draws and coverage

- [ ] 4.1 Draw table (design D6): `rhi::SetDrawSource` from the BSShader render-pass path, the front-end entries
  and the worker's fields (module hashes, replacement row and class), two frames kept; references resolved at the end
  of an asked frame. Verify: a debug dump of one frame's table at City Isle has one entry per draw (count equal to the
  frame's draw counter) and a reference for most world-object draws.
- [ ] 4.2 `pick [X Y]` and `draws`, with formatters. Verify: `focus 14 --angle front`, then `pick` at the centre names
  the player's reference 00000014 and the shader; `pick` and `draws` on the same frame agree on the ID and fields;
  `pick` on the sky reports no draw or the sky draw.
- [ ] 4.3 `coverage [REGION]` (design D7). Verify: at City Isle the shares add up to 100% (within rounding), and
  `bReplaceSLS 0` raises the share of original lit shaders compared with `bReplaceSLS 1` in the same run.
- [ ] 4.4 README "Live control": `pick`, `draws`, `coverage`. Verify: the examples are replies from the runs of 4.2
  and 4.3.

## 5. Buffer view and the F10 Probes section

- [ ] 5.1 Buffer view (design D8): `DebugViewParams` buffer index, `DrawDebugView` for every buffer, `view BUFFER`
  and `view off`. Verify data first: `view sunVis` then `shot` of a shadowed and a lit patch gives dark and white
  crops whose means order as `region`'s; `view off` restores the image (shot equal to one before `view`).
- [ ] 5.2 F10 Debug tab, Probes section: probe mode checkbox (a toggle row showing the state), buffer dropdown, and
  the `pick` line for the crosshair. Verify: `rows` lists the dropdown; the toggle shows probe mode on after a
  `vibctl probe`; one screenshot of the section for the look.
- [ ] 5.3 README: the buffer view and the F10 Probes section. Verify: the documented steps work as written.

## 6. Check file

- [ ] 6.1 `toolchain/tools/checks/probes.chk`: start Save 9, 13:00, `probe` (expect `turned_on`), `region` with
  `sunVis` over a fixed shadowed and a sunlit rectangle from a `cam` position, `coverage full` (expect the sum),
  `pick` (expect a shader name), `probe off`, quit. Verify: `vibctl check toolchain/tools/checks/probes.chk` passes.

## 7. Build, smoke run, in-game check, docs

- [ ] 7.1 Build with the dev tools ON and OFF. Verify: both build; `lint.py --no-tidy` reports 0 problems.
- [ ] 7.2 One short City Isle run (Save 9, 60 fps cap, sound off): `smoke.chk` and `probes.chk` pass; GPU buckets
  before probe mode and after `probe off` match within the run. Verify: the check output and the bucket medians.
- [ ] 7.3 In-game check on the ultrawide window with the user watching: in the Market District the user marks the
  hair-in-shadow spot (F10 Cheats > Teleport > Mark spot, `hair-shadow`); then `pick` on a hair pixel and `coverage`
  there, and the `sunVis` buffer view. Verify: `pick` names the hair shader, its replacement row or "original", the
  NPC and its `sunVis` and `sky` (or why absent); `coverage` gives the original lit shaders' share; the user confirms
  that the view and the F10 readout read clearly.
- [ ] 7.4 Docs: README "Live control" is complete for probes (sections from 2.3, 4.4, 5.3); the other changes'
  proposals (add-frozen-ab-compare, add-caster-inspector, add-issue-report-bundle) use the buffer and command names of
  this change. Verify: `grep -rln "frame-dump" openspec/changes` finds only this change's proposal (its "Dropped"
  note) and archives.
