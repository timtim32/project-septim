# Proposal

## Why

Two frames of the running game are never the same. The sun moves with the game hour, weather transitions run, NPCs
and animations move, and water, clouds, grass and leaves animate with shader time. A comparison of a setting off and on
therefore measures that motion as well as the setting, and the agent has to guess which differences matter. Bench
shots from different runs are worse still: they differ in camera too. Settings are live (all F10 rows are;
check-render-settings-live guards it), and render probes read every buffer as numbers (add-render-probes). What is
missing is a still world and one command that compares a setting at A and at B as numbers.

What the code already has (checked 2026-12-15):
- Every world clock runs through `appTimer` (`BSTimer::UpdateHiRes`, Main.cpp's frame start): the calendar
  (`appCalendar.Update(fDelta)`, so the sun and weather), AI and the player (`pPlayer->Update(fDelta)`), Havok
  (`bhkWorld::SetDeltaTime`), cell animations, particles and wind (`TES::UpdateCellAnimations`, `fCellAppTime`),
  SpeedTree wind (`BSTreeManager::Update`, `g_fSpeedTreeTime += GetSeconds()`), and the shader timer
  (`ShaderTimer`: `fDelta`, the game hour, or `GetTime()` for water and the sky).
- Two exceptions: FaceGen animation (blinks, lips) reads `GetTickCount` directly (`iCurrentFaceGenTime`), and
  `GetTime()` (`iLastTime`) follows `GetTickCount` too. `fGlobalTimeMultiplier` scales `fDelta` only, so setting it
  to 0 leaves both running. `BSTimer::Disable` swaps `iLastTime` for a difference while disabled, so the water's time
  jumps.
- Two renderer inputs change every frame on their own: the film-grain seed (VkPost.cpp, `m_uiSerial`) and the
  volumetric fog's Halton jitter (VkVolumetric.cpp, `f.uiFrame & 15`, with a temporal history).
- HDR eye adaptation moves by the frame delta (HDRShader.cpp, `GetTimer(1, 1)`): with the world still, exposure holds.
- Sun cascades 2 and 3 are redrawn every 4 and 8 frames (Main.cpp `kauiEvery`); the sky occlusion reprojects the
  previous frame. Both settle within a few frames of a change.
- world-control already has `vibctl freeze REF` / `unfreeze REF|all` for single actors (bProcessMe).
- render-probes' `temporal REGION BUFFER --frames N` gives per-pixel variance and the changed share over N frames.
- GPU bucket times exist only as VkProfile.csv rows, and only when the run started with `Display:bVkProfile=1`.
- Contact shadows are `Display:iContactShadowStrength` (0 = off); there is no `bContactShadows`.
- vibctl's `expect` already tests any path of a reply, so check files need no change to test A/B results.

## What Changes

- **`vibctl freeze world` / `vibctl unfreeze world`** holds the world still while the game keeps rendering. The
  world-control verbs get `world` as a reserved target; `unfreeze all` still releases actors only. Held:
  - `appTimer`: the frame delta is 0 and `GetTime()` stands still, so game time, the sun, weather transitions, AI,
    animation, physics, particles, wind, SpeedTree and the shader time all stop;
  - FaceGen animation time;
  - the film-grain seed and the volumetric jitter index;
  - HDR eye adaptation (it follows the frame delta).

  The camera stays where `cam` or `mark` put it and can still be moved by them; console commands such as
  `set gamehour to 13` still apply. A load screen releases the hold. Two `probe`s of a frozen frame are identical.
- **`vibctl ab Section:Key A B [--region R] [--buffers B,...]`** holds the world, sets the setting to A, waits until
  the frame settles (two consecutive captures identical), captures the requested probe buffers and a shot, does the
  same for B, then restores the setting, the hold and probe mode as they were. Per buffer it reports:
  - mean and max absolute difference;
  - percentage of changed pixels and the bounding box of the changes;
  - for a run started with `Display:bVkProfile=1`, the GPU ms per bucket for A and B, from timing frames with probe
    mode off; otherwise "not profiled".

  It also writes one composite PNG of the final image (A | B | amplified difference), cropped to the region. The
  numbers are the result; the image is for looking where the numbers point.
- `expect` in check files tests A/B results unchanged (for example
  `expect ab.buffers.sunVis.changed_pct < 0.5`), so a fix can be pinned by a check that compares off and on.
- **Dropped:** the proposed `vibctl seq N`. `temporal` already gives the statistics over N frames; frames as images
  can come in a later change if a motion artefact needs looking at.

Goal and check in game:
- City Isle at 13:00, world frozen: `temporal full final --frames 60` and `temporal full world --frames 60` report no
  changed pixels, also over water and grass.
- `ab Display:iContactShadowStrength 0 100` reports changes in `contact` and `world` only in a small share of the
  screen (object bases), none over the sky, plus the contact-shadow GPU cost (`gpu_fx_cs`) when profiled.
- `ab` with the same value for A and B reports exactly zero difference in every buffer. This is the determinism check.

## Capabilities

### New Capabilities
- `frame-freeze`: `freeze world` / `unfreeze world`, holding game time, weather, AI, animation, physics, particles,
  wind, shader time, FaceGen, film grain, the volumetric jitter and exposure still while rendering continues.
- `render-comparison`: the `ab` command with per-buffer statistics, GPU ms when profiled and the composite image, and
  A/B results in check files.

### Modified Capabilities
- `world-control`: `unfreeze all` releases the actors vibctl froze and leaves the world hold alone.

## Impact

- `src/TESShared/BSTimer.cpp`/`.h`: a hold that keeps `fDelta` 0, `iLastTime` and the FaceGen times still, and
  rebases on release so nothing jumps.
- `src/RHI`: `rhi::Device::SetWorldFrozen(bool)` holding the grain seed (VkPost.cpp) and the volumetric jitter index
  (VkVolumetric.cpp); a ring of the last frames' profile rows (VkProfile.cpp) when profiling.
- `src/DevTools`: `freeze world`/`unfreeze world` (World.cpp), `ab` (Probes.cpp, on the probe captures), the hold in
  `state` and the status line (Commands.cpp).
- `vibctl`: `ab` parsing and formatter; the composite through `toolchain/tools/bench/imagediff.py` (a new
  `--composite` output).
- README "Live control"; `toolchain/tools/checks/ab.chk`.
- Depends on add-live-control-channel, check-render-settings-live, add-render-probes and add-world-control (all done).
