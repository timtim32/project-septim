# Tasks

## 1. Overlay row list and dependencies

- [ ] 1.1 `overlay::ForEachRow` (or an equivalent accessor), so DevTools can read each setting row's section, label,
  kind, bound value, range and choice names. Map the bound value back to its `Setting` for the `Section:Key` name.
  Verify: a debug log of all rows at the first world frame lists 88 setting rows and no buttons or text rows.
- [ ] 1.2 `overlay::SetDependency(value, predicate, reason)`, plus greyed drawing in `BuildPanel` (rows stay editable).
  Declare it in `Main.cpp` for the Tonemapping and Bloom rows (`BSShaderManager::bHDR`, "needs HDR") and the
  Point-light shadows rows (`bReplaceSLS && bReplaceLand`, "needs Enhanced Lighting"). Verify: with HDR off, the F10
  Tonemapping rows are greyed out with the reason; turning `bReplaceLand` off greys out the Point-light shadows rows.
  Data first: the row state in task 2.2's `rows` reply. One screenshot of the panel for the look.

## 2. Control channel

- [ ] 2.1 `set` becomes pending (design D3). It replies after the frame counter has advanced and no shader or pipeline
  event has occurred for 2 frames (at most 1 s), with `applied_frame`. Verify: `vibctl set Display:iSunShadowQuality 0`
  then `vibctl shot`: the frame's sun-shadow GPU bucket and the shot both show no shadows, and `applied_frame` is not
  later than the shot's frame.
- [ ] 2.2 `active` and `needs` in the `get`/`set` replies; the status line ends with "(inactive: needs ...)". New
  command `rows` (proposal, design D1), plus the vibctl formatter. Verify: `vibctl rows` lists 88 rows, each name
  accepted by `vibctl get`; with HDR off, `vibctl get Display:iTonemap` reports `active: false, needs: HDR`.
- [ ] 2.3 README "Live control": `rows`, the applied frame, inactive rows. Verify: the README examples match real
  replies from a run.

## 3. Contact shadow pipeline bound

- [ ] 3.1 `m_kCsMarch` as an LRU of 4, with a last-used frame per entry. The evicted pipeline goes through `Defer`, and
  an EV_PIPELINE event reads "contact march N samples built (K kept)" (design D5). Verify: setting Contact shadows
  Length to 20 values in one run gives events with K never above 4, no validation events, and the effect still
  matches the last value (contact-shadow GPU bucket and a crop shot at the last value equal those of a fresh set of
  the same value).

## 4. Settings sweep

- [ ] 4.1 `vibctl sweep-settings`: steps built from `rows` (design D2), each as a `set` and then a `get`, with failures
  taken from the events per step (design D6). The result has `rows`, `steps`, `failures[]` and `seconds`, also as
  JSON. Verify: on a clean build, the sweep at City Isle reports 88 rows, about 250 steps, 0 failures, under 30 s.
- [ ] 4.2 Prove that the sweep detects a failure. With a deliberate fault (a temporary syntax error in a shader file
  that one swept variant builds), the sweep fails and names that row, its value and the shader event. It also sets the
  row back before moving on. Verify: the failure line names the row and the event; afterwards `get` shows the original
  value. Then remove the fault.
- [ ] 4.3 `toolchain/tools/checks/settings-live.chk` (start Save 9, sweep, expect `failures` empty and `rows` >= 88,
  quit), plus README "Check files". Verify: `vibctl check toolchain/tools/checks/settings-live.chk` passes.

## 5. Build, check in game, docs

- [ ] 5.1 Build with the dev tools ON and OFF. Verify: both build; `lint.py --no-tidy` reports 0 problems.
- [ ] 5.2 One short run at City Isle (Save 9, 60 fps cap, sound off): `settings-live.chk` passes; set
  `Display:iSunShadowQuality` to 0 and back with a shot after each (shadows gone, then back); `rows` shows the
  inactive state with HDR off. Verify: the reply values and the two shot crops (shadow pixels counted, data first).
- [ ] 5.3 In-game check on the ultrawide window with the user watching: the greyed-out "(needs HDR)" rows in F10, and
  the status line during part of a sweep. Verify: the user confirms that it reads clearly.
- [x] 5.4 Remove `openspec/changes/make-render-settings-live` (replaced by this change), and update the references to
  it in the other changes' proposals (add-frozen-ab-compare). Verify: `openspec list` no longer shows it, and
  `grep -r make-render-settings-live openspec/` finds nothing.
