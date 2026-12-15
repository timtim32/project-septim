# Tasks

## 1. Overlay row list and dependencies

- [x] 1.1 `overlay::ForEachRow` (or an equivalent accessor), so DevTools can read each setting row's section, label,
  kind, bound value, range and choice names. Map the bound value back to its `Setting` for the `Section:Key` name.
  Verify: a debug log of all rows at the first world frame lists 88 setting rows and no buttons or text rows.
  Done 2026-12-15: `overlay::ForEachRow`/`RowInfo`; DevTools maps each bound value to its ini `Setting`. Checked with
  the `rows` reply instead of a separate log (same data): 88 setting rows, 0 rows without an ini setting, kinds only
  int/bool/choice (no text, button or toggle rows).
- [x] 1.2 `overlay::SetDependency(value, predicate, reason)`, plus greyed drawing in `BuildPanel` (rows stay editable).
  Declare it in `Main.cpp` for the Tonemapping and Bloom rows (`BSShaderManager::bHDR`, "needs HDR") and the
  Point-light shadows rows (`bReplaceSLS && bReplaceLand`, "needs Enhanced Lighting"). Verify: with HDR off, the F10
  Tonemapping rows are greyed out with the reason; turning `bReplaceLand` off greys out the Point-light shadows rows.
  Data first: the row state in task 2.2's `rows` reply. One screenshot of the panel for the look.
  Done: with HDR off (`--set BlurShaderHDR:bDoHighDynamicRange=0`) `rows` lists the 3 Tonemapping and 4 Bloom rows as
  `inactive: needs HDR`, no others; `set Display:bReplaceLand 0` makes Point-light Quality, Softness and Debug view
  `inactive: needs Enhanced Lighting` (Light log stays active: it works without the receivers), back on at 1. One window
  capture of F10 shows the greyed rows with "(needs HDR)".

## 2. Control channel

- [x] 2.1 `set` becomes pending (design D3). It replies after the frame counter has advanced and no shader or pipeline
  event has occurred for 2 frames (at most 1 s), with `applied_frame`. Verify: `vibctl set Display:iSunShadowQuality 0`
  then `vibctl shot`: the frame's sun-shadow GPU bucket and the shot both show no shadows, and `applied_frame` is not
  later than the shot's frame.
  Done: `set Display:iSunShadowQuality 0` replied `applied_frame` 406 (reply frame 408), the shot after it was frame
  >= 409. Shot pixels 15% darker than the no-shadow shot: 37326 with quality 2, 37944 after setting it back. There is
  no sun-shadow bucket of its own: the cascades are timed in `gpu_other`, median 0.525 ms at quality 2, 0.182 ms at 0,
  0.547 ms back at 2.
- [x] 2.2 `active` and `needs` in the `get`/`set` replies; the status line ends with "(inactive: needs ...)". New
  command `rows` (proposal, design D1), plus the vibctl formatter. Verify: `vibctl rows` lists 88 rows, each name
  accepted by `vibctl get`; with HDR off, `vibctl get Display:iTonemap` reports `active: false, needs: HDR`.
  Done: `vibctl rows` lists 88 rows, the sweep `get`s every name (255 steps, all read back); with HDR off
  `get Display:iTonemap` replies `active: false, needs: HDR`, and `set Display:iBloomIntensity 80` stored the value
  with status line "set Display:iBloomIntensity 100 -> 80 (inactive: needs HDR)".
- [x] 2.3 README "Live control": `rows`, the applied frame, inactive rows. Verify: the README examples match real
  replies from a run.
  Done: README "Live control" has `rows`, the applied frame and inactive rows; the examples are replies from the runs.

## 3. Contact shadow pipeline bound

- [x] 3.1 `m_kCsMarch` as an LRU of 4, with a last-used frame per entry. The evicted pipeline goes through `Defer`, and
  an EV_PIPELINE event reads "contact march N samples built (K kept)" (design D5). Verify: setting Contact shadows
  Length to 20 values in one run gives events with K never above 4, no validation events, and the effect still
  matches the last value (contact-shadow GPU bucket and a crop shot at the last value equal those of a fresh set of
  the same value).
  Done: Length set to 16, 21, ..., 111 (20 values): events "contact march N samples built (K kept)" with K 2, 3, then 4
  for all others, no validation or warning events. At 111: `gpu_fx_cs` median 2.026 ms (114 frames) vs 2.062 ms
  after 111 was evicted and built again (131 frames); shadow-term crops (debug view, 1000x600) differ in 8.8% of
  samples, mean 235.7 vs 236.0, against a noise floor of 7-8% between two shots with no change; Length 16 moves the
  mean by 11.7.

## 4. Settings sweep

- [x] 4.1 `vibctl sweep-settings`: steps built from `rows` (design D2), each as a `set` and then a `get`, with failures
  taken from the events per step (design D6). The result has `rows`, `steps`, `failures[]` and `seconds`, also as
  JSON. Verify: on a clean build, the sweep at City Isle reports 88 rows, about 250 steps, 0 failures, under 30 s.
  Done: run 1 at City Isle: 88 rows, 255 steps, 0 failures, 23.6 s (run 3: 21.4 s).
- [x] 4.2 Prove that the sweep detects a failure. With a deliberate fault (a temporary syntax error in a shader file
  that one swept variant builds), the sweep fails and names that row, its value and the shader event. It also sets the
  row back before moving on. Verify: the failure line names the row and the event; afterwards `get` shows the original
  value. Then remove the fault.
  Done: a line `this is not glsl;` appended to post/fxaa.glsl (FXAA is not the current AA mode):
  `sweep-settings --only "Post processing"` failed with "Image/Post processing / Anti-aliasing = 1: shader failed
  post/fxaa.glsl:83: 'this' : Reserved word. (post_ps); the previous version is kept" (plus the matching warning
  event), went on to Sharpening, and `get Display:iPostAA` read 2 (the original). File restored, `git status` clean.
- [x] 4.3 `toolchain/tools/checks/settings-live.chk` (start Save 9, sweep, expect `failures` empty and `rows` >= 88,
  quit), plus README "Check files". Verify: `vibctl check toolchain/tools/checks/settings-live.chk` passes.
  Done: `vibctl check toolchain/tools/checks/settings-live.chk` passes (rows 88, failures []); README "Check files"
  and "Settings sweep".

## 5. Build, check in game, docs

- [x] 5.1 Build with the dev tools ON and OFF. Verify: both build; `lint.py --no-tidy` reports 0 problems.
  Done: build/macos and build/macos-nodev (`-DVIBLIVION_DEV_TOOLS=OFF`) build; `lint.py --no-tidy`: 0 problems.
- [x] 5.2 One short run at City Isle (Save 9, 60 fps cap, sound off): `settings-live.chk` passes; set
  `Display:iSunShadowQuality` to 0 and back with a shot after each (shadows gone, then back); `rows` shows the
  inactive state with HDR off. Verify: the reply values and the two shot crops (shadow pixels counted, data first).
  Done, over three short runs rather than one (HDR off needs its own start, the check starts its own run):
  settings-live.chk passes (run 3); sun shadows off and back with shot counts as in 2.1 (run 1); `rows` inactive with
  HDR off as in 1.2 (run 2).
- [x] 5.3 In-game check on the ultrawide window with the user watching: the greyed-out "(needs HDR)" rows in F10, and
  the status line during part of a sweep. Verify: the user confirms that it reads clearly.
  Done 2026-12-15: run with HDR off, F10 open on Image; the user watched the greyed "(needs HDR)" rows and the
  status line during `sweep-settings --only "Image/"` (23 rows, 67 steps, 0 failures) and slow sets, and confirmed
  that it reads clearly.
- [x] 5.4 Remove `openspec/changes/make-render-settings-live` (replaced by this change), and update the references to
  it in the other changes' proposals (add-frozen-ab-compare). Verify: `openspec list` no longer shows it, and
  `grep -r make-render-settings-live openspec/` finds nothing.
