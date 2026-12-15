# Proposal

## Why

Same-frame comparisons (add-frozen-ab-compare) and quick checks with `vibctl set` rely on every render setting taking
effect while the game runs. An inventory of the code on 2026-12-15 found that this already holds for all 88 rows of the
F10 overlay:
- 72 rows only change a constant.
- 16 rows recreate resources or pipelines when their value changes: sun cascades, the point-shadow atlas, froxels, the
  AO, sun-shaft and contact-shadow variants, and the `bReplace*` mask.

No row is read only at startup. This replaces the earlier proposal make-render-settings-live, which assumed the
opposite.

What is missing is a guarantee that it stays this way, plus three rough edges:
- A `vibctl set` reply can arrive before any frame has been drawn with the new value.
- Some rows do nothing while another setting is off (Tonemap and Bloom without HDR; point shadows without
  `bReplaceSLS` or `bReplaceLand`), and nothing says so.
- Every Contact shadows Length value builds a compute pipeline that is never freed. A full slider sweep leaves up to
  109 of them, and each new value causes a hitch.

## What Changes

- A settings sweep, `vibctl sweep-settings`, and the check file `toolchain/tools/checks/settings-live.chk`:
  - In one run it sets every overlay setting row to its extremes and back: a checkbox off and on; a slider to min, max
    and its original value; a choice list through every choice and back.
  - It waits until each value has been drawn.
  - It fails on any validation event, pipeline or shader failure, or warning event during the sweep, and on any value
    that does not read back as set.
- A new control-channel command, `rows`, lists the overlay's setting rows with their key, kind, range or choices, and
  current value. The sweep is driven from this list, so a new row is covered without editing the check.
- `vibctl set` replies only after a frame with the new value has been drawn, and names that frame. A `shot` sent right
  after it shows the change.
- Dependent rows: a row can name the setting it depends on.
  - While that setting is off, the F10 row is drawn greyed out with the reason, for example "(needs HDR)".
  - `vibctl get` and `set` reply with `active: false` and `needs: ...`, and the status line names the reason.
- Contact shadows: at most 4 march pipelines are kept, one per Length value. Building a fifth frees the least recently
  used one through the deferred destruction.
- The debug-overlay spec gets two requirements: every render row applies at run time, and new rows must too
  (enforced by the sweep).

Goal and how to check it in game:
- City Isle, Save 9, 60 fps cap, sound off, in one short run:
  - `vibctl check toolchain/tools/checks/settings-live.chk` passes. It runs the full sweep, which reports the number
    of rows and steps, and nothing fails.
  - `vibctl set Display:iSunShadowQuality 0`, then `shot`: the shadows are gone in that shot. Back to the original
    value, then `shot`: they are back.
  - With HDR off, `vibctl get Display:iTonemap` replies `active: false, needs: HDR`, and the F10 Tonemapping rows are
    greyed out with "(needs HDR)".
  - Sweep Contact shadows Length over 20 values, then read the pipeline count from the events: at most 4 march
    pipelines are alive.

## Capabilities

### New Capabilities
None.

### Modified Capabilities
- `debug-overlay`:
  - "Settings register as live controls" now also requires that every render row applies at run time, including rows
    that recreate resources or pipelines.
  - New requirement: dependent rows are shown as inactive.
  - New requirement: the settings sweep.
- `live-control` (added by add-live-control-channel):
  - "Settings by name" now has `set` reply after the applied frame, and `get`/`set` report whether the row is active.
  - New command: `rows`.

## Impact

- `src/RHI/DebugOverlay.*`: the row list for `rows`, a dependency per row, greyed drawing.
- `src/Oblivion/Misc/Main.cpp`: the dependencies of the Tonemapping, Bloom and Point-light-shadow rows.
- `src/DevTools/Commands.cpp`: `rows`; `set` waits for the next drawn frame; `active`/`needs` in `get`/`set`.
- `src/RHI/Vulkan/VkContactShadows.cpp`: the march pipeline cache is capped at 4.
- `toolchain/tools/vibctl/vibctl.py`: `sweep-settings`, `rows`. New check file `settings-live.chk`.
- README: the sweep, `rows`, inactive rows.
- Depends on add-live-control-channel. Unblocks add-frozen-ab-compare.
