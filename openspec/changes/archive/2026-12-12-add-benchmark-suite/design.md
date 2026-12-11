# Design

## Context

See proposal.md and docs/rendering-research/09-benchmarking-methodology.md. The profiler already writes one CSV row
per frame with GPU time per engine event (water, offscreen, scene, post, other). On MoltenVK timestamps resolve at
the end of the Metal pass, so effect timing must sit at pass boundaries, which our effects already are.

## Goals / Non-Goals

**Goals:** repeatable numbers per scene and per effect on this Mac; a visual diff; a summary a person can read.
**Non-Goals:** per-draw GPU timing (impossible on MoltenVK); CI integration; Windows runner changes.

## Decisions

- **Effect timestamps as extra categories** in the existing profiler (an effect name pushed like an engine event),
  so no second timing system exists. Columns are added at the end of the CSV, keeping old columns stable.
- **Scenes as ini fragments** using the existing harness keys (sHarnessLoadSave, fHarnessGameHour, sHarnessConsole,
  fHarnessQuitAfter, sHarnessShots). Saves the suite needs but the user does not have are created once with console
  commands and documented, not committed (save files are user data).
- **Runner never edits the user's ini in place without a backup**; it restores from the backup at exit, also on
  failure.
- **Summary skips warm-up**: frames with pipeline creations or shader compiles are reported separately, as are
  load spikes.
- **Portability guard**: wrap the vulkan_beta.h include and the portability-subset feature query in a check for the
  header macro, so builds work with and without the provisional extension.

## Risks / Trade-offs

- [coc right after a load can fail for some city cells] -> delay console commands; verify each scene once by screenshot.
- [Profiling ends render passes at events, slightly pessimistic] -> documented; large decisions cross-checked with Metal System Trace.
