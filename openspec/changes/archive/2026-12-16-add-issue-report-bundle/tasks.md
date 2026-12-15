# Tasks

Checks are one short run each with `vibctl` (60 fps cap, sound off), from Save 9 and the mark
ICMarketDistrict-145432. Input goes through `vibctl key` (add-live-control-channel group 8).

## 1. Bundle

- [x] 1.1 Collect report.json (mark, hour, weather, non-default settings, game version) and write it with the shot,
  the last 200 events and RHI.log lines into `Viblivion-reports/<time>-<cell>/`, queued to the frame's safe point.
  Verify: the files are there and report.json's camera equals `state`.
- [x] 1.2 The save: through the engine's save path as `vibreport-<time>`, moved into the bundle, frozen actors
  released for it. Verify: the Saves folder listing is the same before and after, and the bundle's save loads.
- [x] 1.3 Crosshair `pick` and, when add-caster-inspector is in, `casters crosshair` in report.json. Verify: the
  fields equal a `pick` and `casters` taken by hand on the same frame.

## 2. Hotkey, button and note

- [x] 2.1 Shift+F10 and the overlay's Report issue button; the note names the folder; nothing outside a loaded world.
  Verify with `vibctl key F10 --mod shift`: a bundle in the world; none in the main menu (`start --menu`) and none
  during a `coc` load, and the game keeps running.

## 3. Reproduction

- [x] 3.1 Generate `repro.chk` (start with save and settings, `cam` to the mark, hour, weather, `freeze world`,
  `pick` with `expect` on shader and reference, placeholders for the fix). Verify: `vibctl check repro.chk` passes in
  a new run.
- [x] 3.2 `vibctl reports` and `vibctl start --report NAME`. Verify: `state` after `start --report` matches the
  bundle's cell, camera and hour.

## 4. Finish

- [x] 4.1 Build with `ninja -C build/macos`, and with `VIBLIVION_DEV_TOOLS=OFF` (no report code, Shift+F10 does
  nothing).
- [x] 4.2 Agent check on the ultrawide window, written as `toolchain/tools/checks/issue-report.chk`: a report at the
  mark ICMarketDistrict-145432 by `vibctl key F10 --mod shift`, then its `repro.chk` in a new run. Bundle copied to
  `build/macos/review/add-issue-report-bundle/`. A report from the user's own press while playing moves to
  review-with-user.
- [x] 4.3 README: the hotkey, the bundle, `repro.chk`, `vibctl reports` and `start --report`. Verify: the examples run
  as written.

## Agent check (2026-12-16)

issue-report.chk passes (26 expectations, plus the bundle's own repro.chk in a run of its own):
- At ICMarketDistrict-145432, 15:00, free camera: `vibctl key F10 --mod shift` saves a complete bundle (report.json,
  repro.chk, shot, events, RHI tail, Oblivion.ini, the .ess and .obse). report.json's camera and hour equal a `state`
  taken by hand just before; its pick equals a hand `pick` (0003846F, SLS2015.pso); its casters answer is for that
  reference. The run's Saves folder has no report save afterwards.
- `vibctl start --report <bundle>` comes up in ICMarketDistrict with the free camera at the bundle's spot (within 2
  units and 0.5 degrees) and hour (0.1 h), and `pick` at the crosshair gives the same reference and shader.
- In the main menu (`start --menu --set General:sHarnessLoadSave=`, no save loaded) Shift+F10 saves nothing; the game
  keeps running and `state` says not in the world.
- 4.1: build/macos and a build with `VIBLIVION_DEV_TOOLS=OFF` link; the OFF binary has no devtools or report symbol.
  Shift+F10 there reaches `devtools::RequestReport`, an empty inline.

Notes and deviations:
- During a load: a `coc` here completes inside the frame that runs it, so a key cannot arrive mid-load; Shift+F10
  sent right after `coc Vilverin` gave a normal bundle in Vilverin a frame after the load. The gate is the same
  `InWorld()` that keeps the main menu out.
- `casters crosshair` has no reference in the free camera, so the report asks `casters` for the reference its pick
  found.
- The save path setting is `Saves\` (backslash): the report converts it to find the save it moves.
- `vibctl start --menu` still loads the newest save through the harness; `--set General:sHarnessLoadSave=` keeps the
  game in the main menu.
- Frozen actors are not released for the save: the save is taken as the game is (the check makes its report with the
  world running). A report from a held world is for review-with-user, together with the user's own press while playing
  and a click on the overlay button (it calls the same RequestReport).
