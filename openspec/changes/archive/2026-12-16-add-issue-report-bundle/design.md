# Design

## Context

See proposal.md. The pieces exist: F10 > Mark spot writes a camera mark, `vibctl` has `state`, `get`, `pick`,
`freeze world`, `ab` and check files, the event ring holds the last events, and the caster inspector answers per
reference once add-caster-inspector is in. What is missing is one action that saves them together, and a way back
from the saved bundle to a run.

## Goals / Non-Goals

**Goals:** Shift+F10 and an overlay button save a bundle; `repro.chk` reproduces the case in one run; `vibctl
reports` and `vibctl start --report`. **Non-Goals:** sending bundles anywhere; editing the expectations for the user.

## Decisions

- **Bundle folder in the user folder**: `Viblivion-reports/<yyyymmdd-hhmmss>-<cell>/` next to Viblivion-marks.txt,
  so runs (which have their own user folder) and the user's game both write where `vibctl reports` can find them:
  `vibctl` looks in the user's folder and in every run folder.
- **Save through the engine's save path with a fixed name** (`vibreport-<time>`), copied into the bundle and then
  deleted from the Saves folder, so the user's save list does not grow. Frozen actors are released for the save, as
  world-control already requires.
- **Files**: `report.json` (mark, hour, weather, settings that differ from default, crosshair `pick` and `casters`
  when present, game version), `events.txt` (last 200 events), `rhi-tail.log` (last 200 RHI.log lines),
  `shot.png` (the frame before the overlay), `<save>.ess`, and `repro.chk`.
- **`repro.chk`** is generated from report.json: `start --save <bundle save> --set <settings>`, `cam` to the mark,
  `console "set GameHour to <h>"`, `console "fw <weather>"`, `freeze world`, `pick` at the crosshair with `expect`
  lines on the draw's shader and reference, commented placeholders for the fix's expectations.
- **`vibctl start --report NAME`** is `start` with the bundle's save, settings, mark and hour.
- **Input**: Shift+F10 reaches the overlay's key handler, so `vibctl key F10 --mod shift` exercises the same path.
  It acts only when a world is loaded (not in the main menu, not during a load).
- Built with `VIBLIVION_DEV_TOOLS` only.

## Risks / Trade-offs

- [Saving mid-frame stalls] → the save is queued to the safe point after the frame, as console commands are; the
  note appears when it is written.
- [Settings that only apply at restart] → recorded and passed to `start --set`, so the reproduction run starts with
  them.
