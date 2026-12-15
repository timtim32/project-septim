# Tasks

Checks are one short run each with `vibctl` (60 fps cap, sound off), from Save 9 and the mark
ICMarketDistrict-145432. Input goes through `vibctl key` (add-live-control-channel group 8).

## 1. Bundle

- [ ] 1.1 Collect report.json (mark, hour, weather, non-default settings, game version) and write it with the shot,
  the last 200 events and RHI.log lines into `Viblivion-reports/<time>-<cell>/`, queued to the frame's safe point.
  Verify: the files are there and report.json's camera equals `state`.
- [ ] 1.2 The save: through the engine's save path as `vibreport-<time>`, moved into the bundle, frozen actors
  released for it. Verify: the Saves folder listing is the same before and after, and the bundle's save loads.
- [ ] 1.3 Crosshair `pick` and, when add-caster-inspector is in, `casters crosshair` in report.json. Verify: the
  fields equal a `pick` and `casters` taken by hand on the same frame.

## 2. Hotkey, button and note

- [ ] 2.1 Shift+F10 and the overlay's Report issue button; the note names the folder; nothing outside a loaded world.
  Verify with `vibctl key F10 --mod shift`: a bundle in the world; none in the main menu (`start --menu`) and none
  during a `coc` load, and the game keeps running.

## 3. Reproduction

- [ ] 3.1 Generate `repro.chk` (start with save and settings, `cam` to the mark, hour, weather, `freeze world`,
  `pick` with `expect` on shader and reference, placeholders for the fix). Verify: `vibctl check repro.chk` passes in
  a new run.
- [ ] 3.2 `vibctl reports` and `vibctl start --report NAME`. Verify: `state` after `start --report` matches the
  bundle's cell, camera and hour.

## 4. Finish

- [ ] 4.1 Build with `ninja -C build/macos`, and with `VIBLIVION_DEV_TOOLS=OFF` (no report code, Shift+F10 does
  nothing).
- [ ] 4.2 Agent check on the ultrawide window, written as `toolchain/tools/checks/issue-report.chk`: a report at the
  mark ICMarketDistrict-145432 by `vibctl key F10 --mod shift`, then its `repro.chk` in a new run. Bundle copied to
  `build/macos/review/add-issue-report-bundle/`. A report from the user's own press while playing moves to
  review-with-user.
- [ ] 4.3 README: the hotkey, the bundle, `repro.chk`, `vibctl reports` and `start --report`. Verify: the examples run
  as written.
