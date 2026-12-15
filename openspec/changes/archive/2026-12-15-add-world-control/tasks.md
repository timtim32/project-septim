# Tasks

Runs follow the house rules: one short run per check (`vibctl start`, newest save = Save 9 at City Isle, 60 fps cap,
sound off, the 10-minute limit), numbers before screenshots. Groups 1 to 5 are checked together in the run of task
6.1, and group 4 in the Market District run of 6.2. Every task names the reply fields that prove it.

## 1. Reference resolution and queries

- [x] 1.1 Factor `focus`'s reference lookup into a shared resolver in `src/DevTools/Commands.cpp` that accepts hex,
  `player` and `crosshair` (`HUDInfoMenu`'s last object, as `Cmd_GetCrosshairRef_Execute` reads it) and fails with
  the spec's reasons. Make `focus` use it. Verify: `smoke.chk` still passes (`focus 14`), and `focus crosshair` in
  the free camera fails with "nothing under the crosshair".
- [x] 1.2 Add `ref REF`: ids, base, name, position, heading, cell or worldspace, disabled, `processing`, `frozen`, and
  `head` (world translate of `Bip01 Head` when present). Verify in the run: `ref 14` gives the same position as
  `state.player`, and an idle NPC's `head` differs between two calls 1 s apart while its position does not.
- [x] 1.3 Add `refs [--radius R] [--all]`: references of the loaded cells (interior cell or `GridCellArray`), actors
  only unless `--all`, nearest the camera first, capped at 100 with a `skipped` count. Verify in the run: an NPC in
  view at City Isle is listed, and its form ID works in `ref`.
- [x] 1.4 `vibctl.py`: parse `ref`, `refs`, and compact one-line output (`ref`: id, name, x y z, heading, frozen;
  `refs`: one line per entry). Verify: `vibctl --json ref 14` and `vibctl ref 14` both print.

## 2. Move

- [x] 2.1 Add `move REF x y z [heading]`: position as `SetPosFunction` sets it (location, character controller, 3D
  translate, `ResetSim`, `Update`), heading as `SetAngle z`, and `MoveRefToNewSpace` when the target cell differs.
  For `player`, use `ApplyMark`'s setpos/setangle lines. Verify in the run: `move <NPC> x y z 90` then `ref <NPC>`
  matches within 1 unit and 1 degree, and `move player ...` then `state.player` matches.
- [x] 2.2 Add `--to player`, `--to mark NAME` (same place only; another place fails, nothing moves) and `--to
  crosshair` (`TES::Pick` along the camera's centre ray, 10000 units, skipping the moved reference; heading faces the
  camera; the reply gives the hit point). Verify in the run: each target, then `ref` reports the expected position,
  and a mark in another worldspace fails.
- [x] 2.3 `vibctl.py`: `move REF X Y Z [HEADING] | move REF --to player|crosshair | move REF --to mark NAME`, and
  compact output. The reply notes when an actor is not frozen. Verify: usage errors print the usage line.

## 3. Freeze and the save guard

- [x] 3.1 Add `freeze REF` and `unfreeze REF|all`: `bProcessMe = 0` with the previous value kept in a list by form
  ID; fail for non-actors and the player; `freeze on|off` answers that the global freeze is add-frozen-ab-compare's.
  Verify in the run: a walking NPC, frozen, gives the same position and `head` (within 0.5) in two `ref` calls 2 s
  apart. After `unfreeze`, its position changes within 5 s. `unfreeze all` lists every frozen actor.
- [x] 3.2 If 3.1 shows `head` drifting while frozen, find the update path that ignores `bProcessMe` (face animation
  or idle blend), skip it for frozen actors, and note the path in design.md. Verify: the 3.1 check passes.
- [x] 3.3 Save guard: `devtools::BeforeSave()` / `AfterSave()` around the write in `TESSaveLoadGame::SaveGame` (under
  the development-tools define), restoring and re-clearing the flag. `HarnessQuit` releases all. Verify in the run:
  freeze an NPC, `console "save WorldControlTest"`, and `ref` still says frozen. In a second short run that loads
  WorldControlTest, `ref` says not frozen with processing on. Delete the test save afterwards.

## 4. Console reference and marks

- [x] 4.1 `FpsUnlock::RunCommand(const char*, TESObjectREFR* = nullptr)` passing the reference to `CompileAndRun`.
  `CmdConsole` takes `ref` (resolved as in 1.1; unknown fails without running), else `pPickRef`, and the reply names
  the calling reference. Harness callers are unchanged. Verify in the run: `console "prid <NPC>"`, then `console
  "getpos x"` prints the NPC's x, equal to `console --ref <NPC> "getpos x"` and to `ref <NPC>`'s x. `console --ref
  <NPC> "moveto player"` succeeds, or the failure is recorded (moveto note). `smoke.chk` passes.
- [x] 4.2 `vibctl.py`: `console [--ref REF] "COMMAND"`. Verify: `vibctl console --ref 14 "getpos z"` prints the
  player's z.
- [x] 4.3 `CmdMark`: for a world mark in another worldspace, `cow <world> <floor(x/4096)> <floor(y/4096)>` instead of
  `player.positionworld`, with a 30 s load limit. Then settle and `ApplyMark` as today. Verify in task 6.2.

## 5. Documentation

- [x] 5.1 README "Live control": the new commands and `console --ref`, with one line each in the command block, and
  a short "Setting up a still scene" example (`refs`, `move --to mark`, `freeze`, `focus`, `pick`, `unfreeze all`).
  Update the vibctl.py header comment. Verify: every command in the README runs as written in the run of 6.1.

## 6. Build and in-game checks

- [x] 6.1 Build (`ninja -C build/macos`). Then one City Isle run on the ultrawide window, 13:00, with the commands of
  groups 1 to 4 in this order: `refs`, `ref`, `move` (each target), `freeze`, two `ref` calls 2 s apart, `unfreeze`,
  `console` with prid and `--ref`, save guard. Record the reply values in the change's notes. Write
  `toolchain/tools/checks/world-control.chk` from the parts with fixed values (player moves, a known City Isle NPC if
  `refs` shows a persistent one) and verify it passes with `vibctl check`.
- [x] 6.2 One Market District run: `vibctl start --mark ICMarketDistrict-130024` from Save 9. `state` shows
  ICMarketDistrict at the mark within 30 s (the hair-sun stall is gone). Then `refs`, `move <NPC> --to mark
  ICMarketDistrict-130024`, `freeze`, `focus <NPC> --angle 45`, and two `ref` calls 3 s apart with the same `head`.
  With add-render-probes in the build, also two `pick`s on her hair 3 s apart that name the same reference at the
  same pixel. One `shot` at the end for the user.

## Results (2026-12-15)

Runs 20261215-133120-world-control (City Isle), 20261215-133433-world-control-2 (the test save, then the Market
District), 20261215-133559-world-control (world-control.chk: all PASS); smoke.chk PASS.
- Move: `move FF000811 47500 83100 199 90` then `ref` gives 47500.0 83100.0 199.0 h 90.0; `--to player`, `--to
  crosshair` and `move player` match; `--to mark` in another worldspace fails with the reason.
- Freeze: a walking bandit bowman (FF00081A) gives the same position and head bone (47524.29 82964.79 276.35) in two
  `ref` calls 2 s apart; unfrozen it moved 130 units in 1 s. 3.2 needed no change: no drift while frozen.
- Console: `prid FF000819` then `getpos x` printed the bandit's 47600.00, the same as `--ref FF000819`. `--ref FF000811
  "moveto player"` moved the crab to the player.
- Save guard: two actors frozen at `save WorldControlTest`; still frozen after it. Loaded in the next run, both had
  processing on and the crab walked. The test save was copied into the shared Saves folder for that run and deleted.
- Mark: `mark ICMarketDistrict-130024` from City Isle arrived in about 1 s via `cow ICMarketDistrict 7 16` (before:
  over 60 s on the load screen with `positionworld`).
- Market District: Elisa Pierrane (0001C4BC) moved under the crosshair, frozen, `focus --angle 45`. Two `pick 1512 280`
  3 s apart: FaceGenHair, SM3LL003 HAIR row, depth 100.7, colour 0.2047 0.1981 0.2095 both times.
- Seen: `--to crosshair` from the mark's view put her at z 3634, about 120 above the street, on what the ray hit
  first (likely a stall or awning). After `unfreeze` she walked down to 3511.
