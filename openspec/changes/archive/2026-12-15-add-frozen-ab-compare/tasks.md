# Tasks

Every verification runs in one short City Isle run (Save 9, 60 fps cap, sound off, `vibctl start`, hard 10-minute
limit), numbers first; a screenshot only where the task says so.

## 1. World hold

- [x] 1.1 BSTimer hold (design D1): `BSTimer::SetHold(bool)`; while held `UpdateHiRes` gives `fDelta` 0 and keeps
  `iLastTime` and the FaceGen times; the release moves `iFirstTime` on by the held time. Commands `freeze world` and
  `unfreeze world` in World.cpp, `world` checked before reference lookup (design D3); `world_frozen` in `state`, the
  status line, and the release at a load with an event. Verify: `state` twice 10 s apart while held gives the same
  `hour`; `console "set gamehour to 13"` while held changes `hour` and the sun (`probe` `sunVis` on the dock's shadow
  goes as in probes.chk); a walking NPC's `ref` position stays within 0.5 units over 5 s while held; after 60 s held,
  `unfreeze world` gives a `hour` that continues from the held value (no jump above 0.01 h), the NPC moves within 5 s,
  and no validation or warning events.
  Done (runs freeze-1, freeze-4, ab-gpu, 2026-12-15): hour 13.0325 at both `state`s 10 s apart; the mud crabs
  FF000810/FF000811 moved 0.0 units over 5 s held. `set gamehour` moves the sun while held, no fallback needed: sunlit
  grass (region 1200 1000 1400 1150) sunVis 0.977 at 13:00, 0.025 at 15:30, 0.976 back at 13:00; dock shadow 0.030,
  0.066, 0.030. Held 60 s: hour 13.1514139 throughout, 13.1518307 right after `unfreeze world` (+0.0004 h), the crab
  moved 4.1 units within 5 s, no validation or warning event. Also found and held (design D1 note): the water's own
  clock (`WaterParams::fTime`, real seconds) and the cascade/point-shadow redraw cadence (every frame while held).
- [x] 1.2 Renderer inputs (design D2): `rhi::Device::SetWorldFrozen(bool)` (no-op default, front-end Emit,
  `W_SetWorldFrozen`); while frozen the lens pass's grain seed and the volumetric jitter index stay at their value.
  Verify: with grain and volumetric fog on, `temporal full final --frames 60` while held reports 0% changed; with the
  world released it reports grain changing as before (render-probes 2.2: every pixel of `world` changes).
  Done (run freeze-3): film grain 50, volumetric quality 3: `temporal 0 0 512 512 final --frames 30` held
  0.01% (26 px, contact noise), released 100% (262144 of 262144 px). Volumetric quality 3 against 0 and temporal off:
  the held `final` changes stayed the same (0.20-0.24%, all from the sources in 1.3), so the volumetric jitter is held.
- [x] 1.3 Every buffer still while held. Verify: held at City Isle at 13:00, `temporal full BUFFER --frames 60` for
  `world`, `final`, `depth`, `sunVis`, `sunRecord`, `sky`, `ao`, `contact` reports 0% changed, including a region over
  the water and one over grass; any buffer that changes is named here with its source and held as in 1.2 before task 2.
  Done with measured noise (user's choice, design D5). `temporal` now takes the full screen (frames are
  streamed). Run freeze-7, held at 13:00, 60 frames: `depth`, `sunVis`, `sunRecord`, `sky`, `ao` 0 px changed;
  `world` 1137 px (0.02%, max variance 1.9e-4), `final` 907 px (0.02%), `contact` 439 px (0.01%). Water region
  0 1210 850 1510: 65 px, grass region 1300 600 1700 800: 44 px, all on contact-shadowed edges: with
  iContactShadowStrength 0 both 0 px and the full `world` 3 px (an alpha-blended fern, LandscapeFern02, by 3e-5).
  Sources found and held: water time (real seconds, Main.cpp); the sun cascades 2/3 and point-shadow faces redrawn on
  a cadence (`world` changed with period 4 at the Ayleid tower, 20 more draws in those frames): redrawn every frame
  while held, `draw` then 0 changed. Not held: contact shadows flip ~450 px between 0 and 1 at random (a clear of
  their image and a barrier between dispatches changed nothing; reverted); `ab` counts those pixels as unstable.
- [x] 1.4 Independence (frame-freeze, actor freezes): freeze an NPC (`freeze <NPC>`), hold and release the world; then
  hold the world and run `unfreeze all`. Verify: the NPC stays frozen after `unfreeze world`; `state` reports
  `world_frozen: true` after `unfreeze all`; `mark` to a mark in another worldspace releases the hold with its event.
  Done (run freeze-4): FF000810 frozen, world held and released: `ref` frozen true, processing false,
  position unchanged after 3 s. World held, `unfreeze all` released 1 actor, `state` world_frozen true. `mark
  ICMarketDistrict-130024` while held: event "world released after 13 frames (the player went to another worldspace or
  interior)", state world_frozen false. (The `cow` load did not set the loading flag, so the worldspace change is what
  releases it; a save load releases at "load started".)
- [x] 1.5 README "Live control": `freeze world` / `unfreeze world`, what is held, the load release. Verify: the README
  examples are replies from the runs of 1.1 to 1.4.
  Done: README "Frozen frames and A/B" (the hold, what is held, the cadence redraw and its 0.3 ms, the
  load release, the contact noise); examples are replies from runs freeze-1 and freeze-6/7.

## 2. The ab command

- [x] 2.1 Phases and restore (design D4): `ab` in Probes.cpp's table; the refusals (not live, bad value, MSAA, no
  world); hold, set A, set B through the `set` path; restore of the value, the hold and probe mode, also on failure.
  vibctl parsing and a compact formatter. Verify: with `iContactShadowStrength` at 50, `ab
  Display:iContactShadowStrength 0 100` leaves it at 50, the world not held and probe mode as before; `ab` on a
  `restart` setting fails with its reason and `get` shows it unchanged.
  Done (run ab-1): strength 50, `ab Display:iContactShadowStrength 0 100` → `get` 50, `state`
  world_frozen false, status line without probe mode (was off). `ab Display:bVkProfile 0 1`: "not live: it applies
  only after a restart"; `ab Display:iMultiSample 0 4`: "not live: it applies only after Apply", value still 0;
  `ab ... 0 x`: "not an integer: x". Setting values go through the `set` path (shared StoreValue/SetSetting, the
  setting event, the wait for the drawn frame and idle builds).
- [x] 2.2 Settle (design D5): captures every frame until two in a row are identical, at least 16, at most 300 frames;
  `settle_frames` and `settled` in the reply. Verify: `ab` on `Display:iContactShadowStrength 0 100` settles on both
  sides; `ab` on a setting that rebuilds pipelines (`Display:bReplaceSLS 0 1`) settles too and reports more frames.
  Done (run ab-1): contact 0 100 settled A 39, B 33 frames; bReplaceSLS 0 1 settled A 45, B 27 frames
  (A, which drops the replacements and builds pipelines, took the most). Unstable pixels (a pixel that goes back to a
  value it had) are left out of the settle test; settle is two consecutive captures the same, ≥16 frames, ≤300.
- [x] 2.3 Statistics (design D7): `mean_abs`, `max_abs`, `changed_pct`, `bbox`, the one-sided absences, `--eps`.
  Verify: `ab Display:iContactShadowStrength 100 100 --buffers world,final,depth,sunVis,contact` gives `max_abs` 0 and
  0% changed in every buffer; `ab Display:iContactShadowStrength 0 100 --buffers world,contact` gives `world` changed
  below 10% with a bbox inside the screen, and 0% with a region over the sky; `contact` absent on the A side with the
  effect off.
  Done (runs ab-1, ab-check): `ab ... 100 100 --buffers world,final,depth,sunVis,contact`: max_abs 0
  and 0% in every buffer (unstable: world 12709, final 6138, contact 487). `0 100 --buffers world,contact`: world
  8.12% changed, bbox 0 0 3024 1667, mean 0.00199, max 0.43; `contact` absent_a 5545441 ("contact shadows did not run
  this frame"). Over the sky (region 1200 0 2400 300, all `depth` absent: sky): world 0% of 360000 px.
- [x] 2.4 GPU ms when profiled (design D6): VkProfile keeps the last 512 rows in memory when profiling; `ab` turns probe
  mode off and takes A B A B windows of 60 frames; medians per bucket, or "not profiled". Verify: a run started with
  `--set Display:bVkProfile=1` gives `gpu_fx_cs` near 0 for A and above it for B; a run without it reports "not
  profiled"; the GPU buckets before and after `ab` match within the run's spread.
  Done (run ab-gpu, `--set Display:bVkProfile=1`): `ab ... 0 100` gpu_fx_cs 0.000 → 1.365 ms, every
  other bucket within ±0.005 ms, gpu_total 7.507 → 8.883 (120 rows each side). Unprofiled runs: `gpu: "not profiled"`.
  VkProfile.csv medians per 120 rows before `ab`: gpu 8.66-8.72, scene 3.09-3.16, fx_cs 1.34-1.37; after: gpu
  8.66-8.81, scene 3.09-3.12, fx_cs 1.36-1.39. While held, "other" is 0.80 ms instead of 0.51 (cascades redrawn every
  frame).
- [x] 2.5 Composite (design D8): vibctl crops the two shots to the region and writes `ab-<frame>.png` through
  `imagediff.py --composite`. Verify: the PNG is three region widths wide and one high; its difference third is black
  for `ab ... 100 100`; one look at the composite of `0 100` for the layout.
  Done (run ab-1): composites 9072x1834 for the full 3024x1834 region. In `100 100` the difference
  third is black except the FPS counter (top right, 7969 px, it shows a different number in each shot) and ~650
  amplified unstable pixels. One look at `0 100`: A | B | difference, the contact shadows on the hillside trees.
  The shots are cropped to the region by the game's shot (`ShotRegion`), vibctl joins them (`imagediff.py
  --composite`).
- [x] 2.6 README "Live control": `ab`, its reply, settle, GPU ms only when profiled, held exposure (`world` for
  brightness changes, design D9). Verify: the README examples are replies from the runs of 2.1 to 2.5.
  Done: README "Frozen frames and A/B": `ab`, its reply, settle and unstable pixels, GPU ms only when
  profiled, held exposure (`world` for brightness); the example is the reply of run ab-gpu.

## 3. Check file

- [x] 3.1 `toolchain/tools/checks/ab.chk`: start Save 9, 13:00, the probes.chk camera, `freeze world`, `temporal full
  final --frames 30` (expect 0% changed), `ab Display:iContactShadowStrength 100 100` (expect `max_abs` 0 per buffer),
  `ab Display:iContactShadowStrength 0 100 --buffers world,contact` (expect `world` changed below 10%), `unfreeze
  world`, quit. Verify: `vibctl check toolchain/tools/checks/ab.chk` passes.
  Done: `vibctl check toolchain/tools/checks/ab.chk` PASS (run ab-check, again after the eps change). Two
  changes to the plan: the held frame gets `probe` and 60 frames before `temporal` (probe mode turned on by the
  `temporal` itself gave 4.65% changed while it settled), and `temporal` expects < 0.1% (contact noise, 0.02%). The off
  against on `ab` uses `--eps 0.002`: with eps 0, `world` changed 8.1 to 10.2% over five freezes (sub-step differences
  on the trees, depending on their wind pose at the freeze), which failed `< 10` once; at 0.002 it is 2.8-3.2%.

## 4. Build, smoke run, docs

- [x] 4.1 Build with the dev tools ON and OFF. Verify: both build; `lint.py --no-tidy` reports 0 problems.
  Done: build/macos (dev tools on) and build/macos-nodev (`-DVIBLIVION_DEV_TOOLS=OFF`, full build, 10978
  shaders precompiled, 0 failed) both compile; `lint.py --no-tidy --clang-format llvm@22` 0 problems in 23 files.
- [x] 4.2 One short City Isle run: `smoke.chk`, `probes.chk`, `world-control.chk` and `ab.chk` pass; GPU buckets
  before the first `freeze world` and after `unfreeze world` match within the run. Verify: the check output and the
  bucket medians.
  Done: smoke.chk, settings-live.chk, probes.chk, world-control.chk PASS; ab.chk PASS (after 3.1's eps
  change). Profiled run freeze-gpu (15 s each): GPU median before `freeze world` 8.913 ms (scene 3.187, 120-row chunks
  8.78-9.01), after `unfreeze world` 8.930 ms (scene 3.187, chunks 8.87-9.03): the same. Held: 9.046 ms, "other" 0.801
  against 0.508 (the cascades and point faces redrawn every frame).
- [x] 4.3 Docs: the other proposals that mention freezing (add-issue-report-bundle) use `freeze world` and `ab`.
  Verify: `grep -rn "freeze on\|vibctl seq" openspec/changes` finds only archives.
  Done: add-issue-report-bundle's repro.chk now holds the world with `freeze world` and names `ab`. The
  grep finds only this change's own proposal (the dropped `seq`) and this task line; no other change mentions them.