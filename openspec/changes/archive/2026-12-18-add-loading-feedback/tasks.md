# Tasks

## 1. Pipeline cache that never blocks

- [x] 1.1 `InitDrawResources` creates the pipeline cache empty; a thread reads the saved file (header check as now,
  skip over 256 MB) into a second cache, merges the start-up cache into it and switches to it (design 5).
- [x] 1.2 Cache file name `pipelines-<version>.bin` for a release build, `pipelines.bin` otherwise; the save uses the
  same name. Log which file was read, skipped (other version, too large) or merged, and how long the load took.

## 2. Boot screen

- [x] 2.1 `Fonts.cpp`: `Fonts::Embedded` hands out the embedded launcher fonts' data; WinMain passes it to the RHI
  (`rhi::SetBootFont`), no second copy.
- [x] 2.2 `VkBootScreen.cpp`: own ImGui context, font texture, pipeline and buffers made at device init; the
  launcher's background, title, step line, bar with count, moving ornament, the 20-second hint (design 1).
- [x] 2.3 The worker presents a boot frame when idle for 100 ms and the last one is older than 200 ms, until the game's
  first Present, through the normal frame fences; no black frame between the last boot frame and the game's first.
- [x] 2.4 `rhi::BootStep(step, done, total)` and the calls in WinMain (design 2); the shader count comes from the RHI
  itself.

## 3. Shader preparation

- [x] 3.1 The compile pool that already exists (`StartShaderWorkers`, `QueueShader`) counts queued and built shaders
  for the boot screen, and `rhi::BootDone` waits for them and the prewarm before the game's frames show (design 3).
- [x] 3.2 A draw that binds a pending shader waits for its job (`WaitShader`, existing); the prewarm waits for pending
  shaders as for missing ones (existing).
- [x] 3.3 Seed `toolchain/pipelines.manifest` on this Mac from one short City Isle run (Save 9, empty cache), commit it, ship it as
  `VkShaders/pipelines.manifest` from `package_release.py` (macOS, Linux) and `build_x64.py` (Windows, also without
  build-time SPIR-V) (design 4).
- [x] 3.4 The in-world notice: VkProfile's per-frame compile sum over `[Display] iShaderNoticeMs` (default 250, 0 off)
  shows "Preparing shaders…" bottom right for two seconds when no full-screen menu is open (design 6).

## 3b. From the user's clean run (2026-12-18)

- [x] 3b.1 The intro movies and the legal page show through the boot screen (`rhi::BootShowNextFrame` in
  MoviePlayer); boot frames fill only gaps of 250 ms without such a frame, also after `BootDone` until the main menu's
  first frame.
- [x] 3b.2 The prewarm wait after the shaders is capped at 3 s; a release records its own manifest
  (`pipelines-<version>.manifest`); "Loading initial area..." shows as "Starting the game".
- [x] 3b.3 A second clean run with the intro on, started for the user (intro shown, boot screen in the gaps, 7.4 s to
  the main menu; world stutters on a cold Metal cache remain, a follow-up).

## 4. Docs

- [x] 4.1 `src/RHI/README.md`: start-up (boot screen, parallel compiles, shipped manifest), the cache file per release
  and its background load, `iShaderNoticeMs`; `docs/settings.md` for `iShaderNoticeMs`.
- [x] 4.2 `docs/running.md`: what the first start shows and why it takes longer; `docs/building.md`: reseeding the
  manifest before a release.

## 5. Build and agent check

- [x] 5.1 Build (`ninja -C build/macos` and the release build), lint clean.
- [x] 5.2 Agent check `toolchain/tools/checks/add-loading-feedback.chk` (driver `loading_feedback.py`), without the
  user: the development build started as a release starts the first time (`VK_RHI_NO_SHIPPED_SPIRV=1`, an empty
  SPIR-V cache, a release's cache name through `VK_RHI_CACHE_TAG`, the shipped manifest) with the user's 64 MB
  development cache in the folder both as another build's `pipelines.bin` and as the "release's" own file. Numbers
  from `RHI.log`: the first boot frame within 1 s of the device, boot frames at most 260 ms apart, the steps and the
  shader count reaching its total, only the own cache file read (in the background), the manifest prewarmed. (Not an
  APFS clone with a copied binary: the switches give the same start without copying the game; the release build's
  own cache name is checked in 5.5.)
- [x] 5.3 The check's run is the one short Save 9 City Isle run at 60 fps: the longest render-thread compile frame in
  the world after the boot screen (84 ms), and the notice held on for a shot (`iShaderNoticeMs` -1). Before: the cold
  runs of the same day without the wait and the manifest (Save 10, Anvil Castle) had world frames compiling for up to
  400 ms; not the same scene, since runs are kept to one per check.
- [x] 5.4 Shots in build/macos/review/add-loading-feedback/ (the boot screen with a shader count, the notice over City
  Isle), looked at by the agent. A boot frame without a count does not occur on a cold start (shaders count from the
  first frame); it is in review-with-user 5c.1.
- [x] 5.5 CI release build for Windows and Linux (x86_64, aarch64) on the branch: run 50177494843 green on 948a8c5;
  the macOS release rebuilt and repackaged (build/dist), started from a fresh folder twice.
- [x] 5.6 review-with-user: a new item for the boot screen's look on a real first start, on the Steam Deck and on
  Windows.

## Workflow follow-up

- Archive this change, then add-mod-setup; squash-merge into main. No release or tag: that waits for the user's
  test and the videos.
