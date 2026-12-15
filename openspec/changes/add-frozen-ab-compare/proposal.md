# Proposal

## Why

Two frames of the running game are never the same. The sun moves with the game hour, weather transitions run, NPCs
and animations move, and water, clouds, grass and leaves animate with shader time. A comparison of a setting off and on
therefore measures that motion as well as the setting, and the agent has to guess which differences matter. Bench
shots from different runs are worse still: they differ in camera too. With settings live (all F10 rows are; check-render-settings-live guards it),
the remaining step is a frozen frame and one command that compares the setting off and on as numbers.

## What Changes

- **`vibctl freeze on|off`** holds the world still while the game keeps rendering:
  - game time and time scale, so the sun stays where it is;
  - weather transitions, AI and animation (as `tai`/`tcai`), particles;
  - wind on grass and trees;
  - the shader time used by water, clouds and other animated effects.

  The camera stays where `cam` or `mark` put it. Two probes of a frozen frame are identical.
- **`vibctl ab Section:Key A B [--region R] [--buffers ...]`** freezes the frame and renders it with the setting at A,
  then at B, waiting until temporal effects and cascades settle. Per buffer (from add-render-probes) it reports:
  - mean and max absolute difference;
  - percentage of changed pixels and the bounding box of the changes;
  - the GPU ms per bucket for A and B.

  It also writes one composite PNG (A | B | amplified difference) next to the numbers. The numbers are the result;
  the image is for looking where the numbers point.
- **`vibctl seq N [--region R]`** writes N cropped frames in a row with the temporal statistics. This is for motion
  artefacts that a single frame cannot show.
- `expect` in check files can test A/B results (for example `expect ab.sunVis.changed_pct < 0.5`), so a fix can be
  pinned by a check that compares off and on.

Goal and check in game:
- City Isle at 13:00, frozen. Two `probe`s and a `region` over water and grass, taken a second apart, are identical.
- `ab Display:bContactShadows 0 1` reports changes only near contact points (small changed-pixel share, bounding boxes
  at object bases), plus the contact-shadow GPU cost.
- `ab` with the same value for A and B reports exactly zero difference. This is the determinism check.

## Capabilities

### New Capabilities
- `frame-freeze`: holding game time, weather, AI, animation, particles, wind and shader time still while rendering
  continues.
- `render-comparison`: the A/B command with per-buffer statistics, GPU ms and the composite image, the frame sequence,
  and A/B expectations in check files.

### Modified Capabilities
None.

## Impact

- Game loop (`src/Oblivion/Misc/Main.cpp`, `src/FpsUnlock.cpp`): a freeze state that stops world time, AI and
  animation updates and holds the time the renderer hands to shaders.
- Sky, water, grass and SpeedTree time inputs: they read the held time while frozen.
- `src/RHI/Vulkan`: rendering the same frozen frame twice with a setting change between, and settle frames for
  temporal effects and rarely redrawn cascades.
- `vibctl`: freeze, ab and seq. The composite and diff reuse `toolchain/tools/bench/imagediff.py`.
- Depends on add-live-control-channel, check-render-settings-live and add-render-probes.
