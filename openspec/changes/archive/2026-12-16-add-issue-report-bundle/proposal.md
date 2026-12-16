# Proposal

## Why

The user finds rendering problems while playing and reports them in words ("the outer wall casts no shadow"). The
agent then has to rebuild the spot, the view, the hour, the weather and the settings, and often gets one of them wrong:
the sun direction alone decides many shadow issues. One keypress that saves everything the agent needs turns a vague
report into a reproducible case, and into a check that guards the fix.

## What Changes

- **Shift+F10, and a Report issue button in the F10 overlay**, save a bundle in `Viblivion-reports/<time>-<cell>/`:
  - a save of the current game, so NPCs, weather and quest state come back as they were;
  - the camera mark (free camera or player, cell or worldspace, heading/pitch, hour), as F10 > Mark spot writes it;
  - the pixel inspector result at the crosshair (add-render-probes), and the caster answers for the reference there
    (add-caster-inspector) when those changes are in;
  - every render setting that differs from its default;
  - the weather and game hour;
  - the last events and RHI.log lines;
  - one screenshot for context.

  The game shows a short note that the bundle was saved and where.
- **`repro.chk`** is written in the bundle: a check file that starts from the bundle's save, puts the camera at the
  mark, applies the settings, holds the world (`freeze world`) and probes the crosshair; a fix that a setting turns on
  can be pinned with `ab` (add-frozen-ab-compare). With `vibctl check` it reproduces the case in one run. Once the expectations are filled in, it becomes the regression check for the fix.
- **`vibctl reports`** lists the bundles. **`vibctl start --report NAME`** starts a run from one.

Goal and check in game:
- Market District: the agent puts the camera at the mark ICMarketDistrict-145432 and sends Shift+F10 with
  `vibctl key F10 --mod shift` (add-live-control-channel group 8). In a separate run,
  `vibctl start --report <name>` comes up with the same cell, camera and hour (the `state` matches the bundle), and
  `pick` at the crosshair gives the same draw as the bundle's own pick.
- Pressing Shift+F10 in the main menu or a loading screen does nothing and does not crash (sent the same way, in the
  main menu and during a `coc` load).
- A report from the user's own Shift+F10 press while playing is made in review-with-user.

## Capabilities

### New Capabilities
- `issue-reports`: the report hotkey and overlay button, the bundle contents, the reproduction check file, and
  starting a run from a bundle.

### Modified Capabilities
None.

## Impact

- `src/RHI/DebugOverlay.*` and the input handling: the Shift+F10 binding and the button. It works in any game state
  in which a world is loaded.
- `src/Oblivion/Misc/Main.cpp`: collecting the mark, settings and weather, and writing a named save.
- `vibctl`: reports and `start --report`; the check file generator.
- Built with `VIBLIVION_DEV_TOOLS` only, like the channel.
- Depends on add-live-control-channel. The pick and caster parts use add-render-probes and add-caster-inspector when
  they are in, and are left out of the bundle before that.
