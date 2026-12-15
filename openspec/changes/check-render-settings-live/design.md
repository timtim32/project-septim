# Design

## Context

See proposal.md, Why, for the inventory. Overlay rows are registered in `Main.cpp` by `overlay::AddInt/AddBool/
AddChoice`, each bound to a `SettingT` global's `uValue`. The registering functions run every world frame:
- `SetReplacementShaders` and `SetWaterStyle` at the start of `DrawWorld`;
- the shadow passes;
- `SendFrameParams` and the effects;
- `ApplyPostProcess`.

So a section only exists after the first world frame. Commands run at the frame's safe point, before `DrawWorld`: a
value set there is read by that same frame's passes.

Two dependencies exist today:
- `BSShaderManager::bHDR` (Video menu, `Renderer.cpp:1399`) gates Tonemapping and the Bloom rows.
- `PointShadowsEnabled()` requires `bReplaceSLS` and `bReplaceLand`.

## Goals / Non-Goals

**Goals:**
- A sweep that proves every row applies at run time, cheap enough to run in one short run (under 30 s).
- Replies and the F10 panel that show when a value has taken effect and when it cannot.

**Non-Goals:**
- Making Video-menu settings (resolution, MSAA, HDR) live: they keep the Apply path. `vibctl set` already reports
  them as `applies: apply`.
- Rows that are not settings (cheat toggles, buttons, status text): the sweep skips them.
- Removing the hitch on a new Contact shadows Length value. Only the pipeline count is bounded.

## Decisions

### D1. The sweep is driven by a `rows` command, not a hand-written list
`rows` returns each setting row: section, label, setting key (the external `Section:key`), kind, min/max or choice
names, current value, and `active`/`needs`. `vibctl sweep-settings` builds its steps from that list.

`settings-live.chk` is short (`start`, `sweep-settings`, expectations on its result, `quit`) and covers rows added
later.

Alternative: a generated `.chk` with 250 `set`/`get` lines. Rejected because it goes stale with every new row, and a
failure in line 140 says less than a sweep report.

### D2. Steps: the extremes
- A checkbox: the other value, then the original.
- A slider: min, max, the original.
- A choice list: every other choice, then the original.

Each step is a `set`, which waits for the drawn frame (D3), then a `get` that must read the value back. Inactive rows
are still swept, because their value must still be stored. They are reported as inactive and expect no visible effect.

This gives about 250 steps at 2–3 frames each, about 10 s at 60 fps.

Alternatives:
- On and back only: misses the largest atlas or sample count.
- Every slider step: thousands of steps.

### D3. `set` replies after the next drawn frame
`set` becomes a pending command. It finishes once a frame has been drawn after the frame it ran in, and its reply
carries `applied_frame`.

The `rhi::ScreenshotsDone`-style counter is not needed: Tick runs once per frame after the previous frame was
submitted, so "the frame counter has advanced by one" means the frame that read the value has been presented.

For settings that rebuild something lazily, the reply waits until the queue is idle as well. A new shader module,
pipeline or image would otherwise appear a frame later. The rule: no shader or pipeline event for 2 frames, at most 1 s,
the same idle rule as the reload job uses. The sweep measures with these replies.

### D4. Dependencies are a predicate and a reason on the row
`overlay::SetDependency(const void* apValue, bool (*apfnActive)(), const char* apReason)` attaches to the row bound to
`apValue`:
- the Tonemapping rows and the Bloom rows: `bHDR`, reason "needs HDR";
- the Point-light shadows rows: `bReplaceSLS && bReplaceLand`, reason "needs Enhanced Lighting".

While inactive, the F10 row is drawn with ImGui's disabled style plus the reason. It can still be edited, so the value
is ready when the gate opens. `get`/`set`/`rows` report `active` and `needs`. The `set` status line ends with
"(inactive: needs HDR)".

A predicate rather than a setting pointer, because `bHDR` is a derived flag, not a `Setting`.

### D5. Contact shadows: an LRU of 4 march pipelines
`m_kCsMarch` keeps a last-used frame per entry. When a fifth sample count is needed, the least recently used pipeline
goes through `Defer`, because it may still be in flight.

An EV_PIPELINE event "contact march N samples built (K kept)" makes the bound visible in data. The default slider
range stays the same.

Alternatives:
- The sample count as a push constant: one pipeline, but the march loop is no longer unrolled, with an unknown GPU
  cost.
- A stepped slider: changes the setting's meaning.

### D6. What counts as a failure in the sweep
After each step, from the events since the step started:
- any `validation` event;
- any `warning` event;
- any `shader` event starting with "failed".

Also a `get` that does not return the value set, or a `set` that fails or times out.

The sweep reports each failure as `section / label = value: <event text>`. Its result has `rows`, `steps`,
`failures[]` and `seconds`. The check expects `failures` to be empty.

## Risks / Trade-offs

- [The sweep sets extreme values (ultra shadows, maximum volumetric quality), so a run may hit memory limits or slow
  frames] → One row at a time, back to the original before the next row. The sweep's time is reported, and a slow
  step is not a failure.
- [Warning events from unrelated causes during the sweep, such as streaming, fail it] → The failure names the event
  text. If it turns out to be noise, an allow-list in the check file (`allow-warning <substring>`) is a small follow-up.
  It is not built up front.
- [The idle wait in D3 makes `set` slower, up to 1 s for a pipeline rebuild] → Only rows that actually build
  something wait. A constant row replies after one frame.
- [Deferred pipeline destruction in D5 while a frame still uses it] → `Defer` is the same path the shader reload uses.

## Migration Plan

None. The earlier change directory `make-render-settings-live` is removed: this change replaces it.
