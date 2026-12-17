# Design

## Context

See proposal.md for why. What exists:

- Start-up order (WinMain): the game window, `Renderer::Init` → `VulkanDevice::Init` → `InitDrawResources`, which
  reads `VkShaderCache/pipelines.bin` and hands it to `vkCreatePipelineCache` (VkDraw.cpp:184-224). MoltenVK compiles
  every Metal library in the cache inside that call; with the user's 64 MB development cache the call did not return
  in five minutes (sampled 2026-12-17: `MVKPipelineCache::readData` → `MVKMetalCompiler::compile`, waiting).
- After the device, the engine creates its package shaders (about 657) and the RHI compiles each one DXSO → GLSL →
  SPIR-V on the render thread unless the SPIR-V cache or the shipped `VkShaders/` has it (ShaderCompiler.cpp). The
  desktop releases ship no `VkShaders/` (the build-time SPIR-V needs the game's data, which CI does not have), so a
  first start compiles them all serially: 23 s measured. Then the engine loads its game data (about 8 s), then the
  intro or main menu presents.
- The prewarm (VkPrewarm.cpp) reads the user's and the shipped manifest and builds pipelines on worker threads as
  their shaders appear. The releases ship no manifest: `(0 shipped)`.
- Render-thread compiles are measured per frame (VkProfile.cpp logs frames with compiles).
- The RHI has a front-end (Emit) and one worker thread that records and presents. The debug overlay already draws
  ImGui over the back buffer at Present (VkOverlay.cpp, DebugOverlay.cpp with its own ImGui context).
- The launcher's fonts are embedded in the Launcher library (Fonts.cpp, `launcher_fonts.inc`).

## Goals / Non-Goals

**Goals:**
- Something visible and moving in the game window within a second of Play, on every start.
- No start-up step that can block for minutes on old data.
- The first start's shader work counted on screen and spread over the cores.

**Non-Goals:**
- Shipping SPIR-V or anything else derived from the game's data.
- A progress count for the engine's own data load (it has no step count; it gets the moving element only).
- Removing every in-world compile; the notice covers what is left.

## Decisions

### 1. The boot screen is presented by the RHI worker
`VkBootScreen.cpp` owns a small ImGui context of its own (the launcher's fonts, rasterized once at the window's
pixel size) and a state: step, done, total, start time. While the game has not presented yet, the worker presents a
boot frame whenever it has been idle for 100 ms and the last boot frame is older than 200 ms: acquire, clear to the
launcher's background, draw the title, step line, bar and a moving ornament (an arc that turns with time), present.
The game's first `Present` ends boot mode for good. The main thread only sets the step (`rhi::BootStep(name, done,
total)`), a few atomics; it never waits for a boot frame.

Why the worker and not the main thread: the long steps (shader compiles, data load) run on the main thread, which is
exactly when frames are needed. Why not the launcher's window: it closes at Play, and keeping two windows in step on
the Deck and in fullscreen is fragile (the user asked for the screen in the game window).

The fonts: `Fonts.cpp` gets a function that adds the embedded TTFs to a given atlas, so the RHI uses the same data
without a second copy in the binary.

### 2. Steps come from the engine's own start-up messages
`SendInitFlowMessage` (the engine's "Initializing Renderer...", "Loading Files..." and so on) maps its messages to the
boot screen's steps: "Starting the renderer", "Preparing shaders", "Starting the game", "Loading game data", "Loading
the world"; "Begin Idle loop..." calls `rhi::BootDone`. The RHI starts in "Starting the renderer" on its own, and the
shader count comes from the RHI itself (decision 3).

### 3. Package shaders: counted, and finished before the game shows
The RHI already compiles package shaders on a worker pool (`StartShaderWorkers`: hardware threads − 1, at most 8;
`QueueShader` at creation, `WaitShader` at first use). Measured on a cold release-like start (no build-time SPIR-V,
empty cache), the engine reached its main menu with 169 of 653 shaders built; the rest finished in the world, in frames
of up to 400 ms. So the pool counts queued and built shaders (the boot screen shows them as "Preparing shaders: X of
Y" whatever the engine's step), and `rhi::BootDone`, which the engine calls when its idle loop starts, waits on the main
thread until every queued shader is built and the prewarm has run two passes after the last one. The boot screen shows
meanwhile; on that cold start it took 4.4 to 6 s. Development runs with warm caches wait a few milliseconds.

The boot screen ends at the first Present after `BootDone`: the engine presents a black frame right after the device
exists (133 ms in), so "the game's first Present" would end it before the long steps. Presents before `BootDone` are
submitted but not shown, except the frames the engine marks with `rhi::BootShowNextFrame`: the intro movies'
frames and the legal page (MoviePlayer). As in the original game, the intro plays while the data loads, with its
sound; the boot screen fills in only where no such frame came for 250 ms (before the first movie, between movies,
after the last one, and while the engine loads its main menu after `BootDone`). Found in the user's clean run of
2026-12-18: the intro's sound played behind a boot screen that hid its frames (development runs have no intro).

The wait for the prewarm after the shaders is capped at 3 s: in the same run the release read a development build's
2,652-entry manifest from the shared game folder and held the boot screen 9.9 s with a cold pipeline cache. A release
therefore also keeps its own manifest (`pipelines-<version>.manifest`).

Alternative rejected: shipping SPIR-V. It is derived from the game's shader packages and needs the game's data at
build time.

### 4. A seeded manifest for every desktop release
Seed from one short City Isle run on this Mac (Save 9 with an empty cache: 94 entries, 38 KB, hashes and state keys
only; a scene suite would give more but runs are kept short), commit it as `toolchain/pipelines.manifest`, and ship it as `VkShaders/pipelines.manifest` from `package_release.py`
(macOS, Linux) and `build_x64.py` (Windows, also when no build-time SPIR-V exists). The manifest's keys are GLSL
hashes from the DXSO translator and state keys, the same on every desktop platform; entries a platform never meets
cost a lookup. Open check during the build: compare a Linux or Windows run's manifest hashes with the seeded one
(CI log or a later user run); if they differ by platform, seed per platform instead.

### 5. Pipeline cache: empty first, the saved one in the background
`InitDrawResources` creates the cache empty. A thread reads the file, checks the header (as now), skips files over
256 MB, and calls `vkCreatePipelineCache` with the data into a second cache. When that returns, the thread merges
the start-up cache into the loaded one (the loaded one is private to the thread, so the merge needs no lock: only
the destination of `vkMergePipelineCaches` must be externally synchronized) and switches `m_hPipelineCache`, an
atomic handle every pipeline-creating thread reads, to it. A pipeline created between the merge and the switch only
misses the saved cache. The start-up cache stays alive until the device goes, since another thread may be inside a
create call with it. Saving waits until the load is done, so an early save never replaces the saved cache. The file
is `pipelines-<version>.bin` for a release (the tag build sets `VIBLIVION_VERSION`, which defines
`VIBLIVION_RELEASE_BUILD`; WinMain hands the version to the RHI with `rhi::SetCacheTag`) and `pipelines.bin`
otherwise; saving writes the same name. Old files are left alone (a development build may still want them).

Rejected: merging into the cache in use at a Present. `vkMergePipelineCaches` needs its destination externally
synchronized, which would mean a lock around the 16 pipeline-creation sites.

### 6. The in-world notice
VkProfile already sums render-thread compile time per frame. When a frame's sum passes 250 ms and the engine reports
the world on screen without a menu (`rhi::SetShaderNoticeAllowed`, from the main loop: the player in a cell, no menu
mode, no loading menu), the RHI draws "Preparing shaders…" with a small turning arc in the bottom-right corner in the
launcher's italic for two seconds, over the back buffer after the debug overlay, with the boot screen's fonts. The
threshold is an ini value `[Display] iShaderNoticeMs=250`, 0 turns it off (-1 keeps it shown, a test value).

## Risks / Trade-offs

- [MoltenVK's background cache load still costs CPU for minutes with a huge old cache] → the version-named file means a
  release never reads a development cache; the 256 MB limit bounds the rest.
- [Presenting from the worker while the main thread creates resources] → boot frames use only their own pipeline,
  vertex buffer and font texture, created at device init; they go through the same queue and frame fences as game
  frames, and stop for good at the first game Present.
- [Parallel compiles change the order shaders appear in] → the prewarm already waits per entry; the SPIR-V cache is
  keyed by content. A failed compile is reported on the shader as before, when it is first used.
- [A pending shader used early] → the draw waits for its job: correct, only slower, and logged.
- [The seeded manifest goes stale as shaders change] → entries whose shaders never appear are skipped; the seeding
  command is documented and part of the release checklist in docs/building.md.
