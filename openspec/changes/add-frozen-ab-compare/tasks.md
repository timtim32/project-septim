# Tasks

Every verification runs in one short City Isle run (Save 9, 60 fps cap, sound off, `vibctl start`, hard 10-minute
limit), numbers first; a screenshot only where the task says so.

## 1. World hold

- [ ] 1.1 BSTimer hold (design D1): `BSTimer::SetHold(bool)`; while held `UpdateHiRes` gives `fDelta` 0 and keeps
  `iLastTime` and the FaceGen times; the release moves `iFirstTime` on by the held time. Commands `freeze world` and
  `unfreeze world` in World.cpp, `world` checked before reference lookup (design D3); `world_frozen` in `state`, the
  status line, and the release at a load with an event. Verify: `state` twice 10 s apart while held gives the same
  `hour`; `console "set gamehour to 13"` while held changes `hour` and the sun (`probe` `sunVis` on the dock's shadow
  goes as in probes.chk); a walking NPC's `ref` position stays within 0.5 units over 5 s while held; after 60 s held,
  `unfreeze world` gives a `hour` that continues from the held value (no jump above 0.01 h), the NPC moves within 5 s,
  and no validation or warning events.
- [ ] 1.2 Renderer inputs (design D2): `rhi::Device::SetWorldFrozen(bool)` (no-op default, front-end Emit,
  `W_SetWorldFrozen`); while frozen the lens pass's grain seed and the volumetric jitter index stay at their value.
  Verify: with grain and volumetric fog on, `temporal full final --frames 60` while held reports 0% changed; with the
  world released it reports grain changing as before (render-probes 2.2: every pixel of `world` changes).
- [ ] 1.3 Every buffer still while held. Verify: held at City Isle at 13:00, `temporal full BUFFER --frames 60` for
  `world`, `final`, `depth`, `sunVis`, `sunRecord`, `sky`, `ao`, `contact` reports 0% changed, including a region over
  the water and one over grass; any buffer that changes is named here with its source and held as in 1.2 before task 2.
- [ ] 1.4 Independence (frame-freeze, actor freezes): freeze an NPC (`freeze <NPC>`), hold and release the world; then
  hold the world and run `unfreeze all`. Verify: the NPC stays frozen after `unfreeze world`; `state` reports
  `world_frozen: true` after `unfreeze all`; `mark` to a mark in another worldspace releases the hold with its event.
- [ ] 1.5 README "Live control": `freeze world` / `unfreeze world`, what is held, the load release. Verify: the README
  examples are replies from the runs of 1.1 to 1.4.

## 2. The ab command

- [ ] 2.1 Phases and restore (design D4): `ab` in Probes.cpp's table; the refusals (not live, bad value, MSAA, no
  world); hold, set A, set B through the `set` path; restore of the value, the hold and probe mode, also on failure.
  vibctl parsing and a compact formatter. Verify: with `iContactShadowStrength` at 50, `ab
  Display:iContactShadowStrength 0 100` leaves it at 50, the world not held and probe mode as before; `ab` on a
  `restart` setting fails with its reason and `get` shows it unchanged.
- [ ] 2.2 Settle (design D5): captures every frame until two in a row are identical, at least 16, at most 300 frames;
  `settle_frames` and `settled` in the reply. Verify: `ab` on `Display:iContactShadowStrength 0 100` settles on both
  sides; `ab` on a setting that rebuilds pipelines (`Display:bReplaceSLS 0 1`) settles too and reports more frames.
- [ ] 2.3 Statistics (design D7): `mean_abs`, `max_abs`, `changed_pct`, `bbox`, the one-sided absences, `--eps`.
  Verify: `ab Display:iContactShadowStrength 100 100 --buffers world,final,depth,sunVis,contact` gives `max_abs` 0 and
  0% changed in every buffer; `ab Display:iContactShadowStrength 0 100 --buffers world,contact` gives `world` changed
  below 10% with a bbox inside the screen, and 0% with a region over the sky; `contact` absent on the A side with the
  effect off.
- [ ] 2.4 GPU ms when profiled (design D6): VkProfile keeps the last 512 rows in memory when profiling; `ab` turns probe
  mode off and takes A B A B windows of 60 frames; medians per bucket, or "not profiled". Verify: a run started with
  `--set Display:bVkProfile=1` gives `gpu_fx_cs` near 0 for A and above it for B; a run without it reports "not
  profiled"; the GPU buckets before and after `ab` match within the run's spread.
- [ ] 2.5 Composite (design D8): vibctl crops the two shots to the region and writes `ab-<frame>.png` through
  `imagediff.py --composite`. Verify: the PNG is three region widths wide and one high; its difference third is black
  for `ab ... 100 100`; one look at the composite of `0 100` for the layout.
- [ ] 2.6 README "Live control": `ab`, its reply, settle, GPU ms only when profiled, held exposure (`world` for
  brightness changes, design D9). Verify: the README examples are replies from the runs of 2.1 to 2.5.

## 3. Check file

- [ ] 3.1 `toolchain/tools/checks/ab.chk`: start Save 9, 13:00, the probes.chk camera, `freeze world`, `temporal full
  final --frames 30` (expect 0% changed), `ab Display:iContactShadowStrength 100 100` (expect `max_abs` 0 per buffer),
  `ab Display:iContactShadowStrength 0 100 --buffers world,contact` (expect `world` changed below 10%), `unfreeze
  world`, quit. Verify: `vibctl check toolchain/tools/checks/ab.chk` passes.

## 4. Build, smoke run, docs

- [ ] 4.1 Build with the dev tools ON and OFF. Verify: both build; `lint.py --no-tidy` reports 0 problems.
- [ ] 4.2 One short City Isle run: `smoke.chk`, `probes.chk`, `world-control.chk` and `ab.chk` pass; GPU buckets
  before the first `freeze world` and after `unfreeze world` match within the run. Verify: the check output and the
  bucket medians.
- [ ] 4.3 Docs: the other proposals that mention freezing (add-issue-report-bundle) use `freeze world` and `ab`.
  Verify: `grep -rn "freeze on\|vibctl seq" openspec/changes` finds only archives.
