# Proposal

## Why

The overlay spec says a setting change applies from the next frame. Many render settings are still read only at
startup, though: the sun cascades and their parameters, the point-light shadows, the `bReplace*` replacement classes
and several debug views. An on/off comparison of those needs two game launches. The two frames then differ in time,
weather, NPC poses and GPU clock as well as in the setting, so the comparison measures noise. The point-light-shadows
work named this as the second blocker after the live channel. Same-frame A/B (add-frozen-ab-compare) and quick
checks through `vibctl set` need every render setting to apply while the game runs.

## What Changes

- Every render setting shown in the F10 overlay applies at run time, from the next frame:
  - those that only change a constant (strengths, distances, colours);
  - those that create or free resources: shadow maps and cascade count/size, the point-shadow atlas, AO and froxel
    volumes, depth pyramid levels. They are created on first use and freed through the deferred-destruction serials;
  - those that change pipelines: the `bReplace*` classes and other shader switches. The affected pipelines are dropped
    and rebuilt from the run-time GLSL, as the shader reload of add-live-control-channel does.
- The settings that go through the Video menu's Apply (resolution, window mode, MSAA level) stay as they are. The
  overlay and `vibctl set` mark them as "needs Apply" instead of silently doing nothing.
- `vibctl set` replies once the new value has taken effect, with the frame number. An `events` entry of type
  `setting` records the change with its old and new value.
- A settings sweep check, `toolchain/tools/checks/settings-live.chk`, flips every overlay row off and back on in one
  run. It expects no validation or pipeline-error events and the value read back unchanged.
- New render settings follow the same rule: a setting that cannot apply live is a bug, unless it is an Apply setting.

Goal and check in game:
- City Isle at 13:00, newest save. In one run, `vibctl set Display:bSunShadows 0` and back to 1. The shadows go and
  come back, and the sun-shadow GPU bucket drops to zero and returns, with no restart.
- Market District: switching a `bReplace*` class off and on in one run changes the image back to the original and
  again to the replacement. `events` shows the pipelines being rebuilt, and nothing fails.
- `settings-live.chk` passes.

## Capabilities

### New Capabilities
None.

### Modified Capabilities
- `debug-overlay`: "Settings register as live controls" is tightened. Every render row applies at run time, including
  rows that create resources or rebuild pipelines. Apply-only rows are marked as such.

## Impact

- `src/Oblivion/Misc/Main.cpp` and the effects' setup code: settings that are read once at init move to a per-frame
  read (or a change callback), with resource creation and freeing on change.
- `src/RHI/Vulkan/VkReplacement.cpp`, `VkDraw.cpp`, `VkPointShadows.cpp`, the shadow and volume passes: rebuild on
  change instead of at device creation.
- `src/RHI/DebugOverlay.*`: the "needs Apply" marker for Apply-only rows.
- `vibctl`: `set` waits for the applied frame. A new check file.
- Depends on add-live-control-channel. Unblocks add-frozen-ab-compare.
