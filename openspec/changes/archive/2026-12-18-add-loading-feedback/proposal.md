# Proposal

## Why

Between Play and the main menu the game window stays black, with nothing that shows the game is working. In the
release test on 2026-12-17 the player closed the game after minutes of black: MoltenVK was loading a 64 MB pipeline
cache written by development runs and compiled every shader in it before the first frame. A new player meets a
shorter version of the same: the desktop releases ship neither the build-time SPIR-V nor a pipeline manifest
(`prewarm: ... (0 shipped)` in the release log), so a first start compiles about 657 package shaders on the render
thread before the first present (23 s measured, src/RHI/README.md "Start-up"), and in the world new pipelines still
freeze single frames (a 7.1 s frame with 42 pipelines in the same test).

## What Changes

- A loading screen in the game window from the moment the device exists until the game shows its own first image
  (intro movie or main menu). It uses the launcher's look (dark background, Project Septim, its fonts), names the
  current step ("Starting the renderer", "Preparing shaders", "Loading game data"), shows a progress bar where the
  step has a count ("Preparing shaders: 340 of 657") and always has something that moves, so it never looks frozen.
- Shader preparation moves out of the black screen and out of play:
  - the package shaders the engine creates at start-up are compiled on worker threads in parallel, while the loading
    screen counts them, instead of one by one on the render thread;
  - the desktop releases ship a seeded pipeline manifest (pipeline descriptions only, no game data), so the prewarm
    has work on the first start and builds those pipelines during loading;
  - when a frame in the world still waits for new pipelines for longer than a short threshold, a small "Preparing
    shaders…" notice shows in a corner for a moment.
- The pipeline cache never blocks start-up: the device starts with an empty cache, the saved one is loaded on a
  background thread and merged when ready. A release keeps its cache in a file of its own version, so a new release
  (or a development build in the same folder) starts fresh instead of reading an old one.

How to verify: start the release with the user's 64 MB `pipelines.bin` present and an empty SPIR-V cache: the loading
screen shows within a second, counts the shaders, and the main menu comes without a black wait; the log shows the old
cache skipped (other version) or loaded in the background. In the world at City Isle (Save 9), the longest
render-thread compile frame is shorter than before, and a forced cold pipeline shows the corner notice.

## Capabilities

### New Capabilities

- `loading-screen`: what the game window shows from device creation until the game's first own image, and the
  in-world "Preparing shaders…" notice.
- `shader-preparation`: when and where shaders and pipelines are compiled and cached at start-up: parallel package
  shader compiles, the shipped manifest, and the pipeline cache's background load and per-release file.

### Modified Capabilities

None. The launcher hands over to the game as before; the loading screen starts in the game window.

## Impact

- `src/RHI/Vulkan`: a boot-screen pass the RHI worker presents while the game has not presented yet
  (`VkBootScreen.cpp`, new), the pipeline cache load (`VkDraw.cpp`), parallel shader compiles
  (`ShaderCompiler.cpp`, the package shader path in `VkDraw.cpp`), the prewarm (`VkPrewarm.cpp`), the render-thread
  compile notice (`VkProfile.cpp` and the overlay).
- The engine's start-up steps report to the RHI (`src/Oblivion/Misc/Main.cpp`, WinMain): renderer, shaders, game data.
- Packaging: `toolchain/tools/package_release.py` and `toolchain/build_x64.py` ship `VkShaders/pipelines.manifest`
  for every desktop platform from a committed `toolchain/pipelines.manifest` (seeded on this Mac).
- Docs: `src/RHI/README.md` (start-up, cache), `docs/running.md` (first start).
- A new check `toolchain/tools/checks/add-loading-feedback.chk`.
