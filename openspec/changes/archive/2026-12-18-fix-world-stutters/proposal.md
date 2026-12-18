# Proposal

## Why

The user's second clean run of the release (2026-12-18, macOS) reached the main menu in 7.4 s, but the world stuttered
right after the autosave loaded: one frame of 4.2 s (30 pipelines built on the spot), then frames of 1.6 s and 0.56 s,
and the "Preparing shaders…" notice. On a real first start the driver's own shader cache (Metal under MoltenVK) is
empty too, so one pipeline takes about 100 ms instead of a few; even the 94 shipped pipelines took 8.5 s to prewarm.
Graphics pipeline libraries are off under MoltenVK, so every new pipeline is a full build on the RHI worker, and the
frame waits for it. The shipped list comes from City Isle only; the user's autosave was elsewhere.

The spec already promises that no world frame waits 250 ms or more for compiles after a cold start
(shader-preparation, "Cold first start"); this run broke that promise.

## What Changes

- **No waiting for a new pipeline in the world.** When a draw in the world needs a pipeline that doesn't exist yet,
  the pipeline is built on background threads and that draw is skipped until it is ready (brief pop-in of that
  object, usually a few frames) instead of holding the whole frame. Menus, loading screens and one-off renders keep
  building on the spot, so nothing in them is ever missing. With pipeline libraries on (most Windows and Linux
  drivers) the quick link stays on the spot as now; only full builds go to the background.
- **A bigger shipped pipeline list**, seeded once from several places: the City Isle tour, the Anvil Castle
  interior and a wilderness travel route (the user approved this one longer seeding run on 2026-12-18).
- **The prewarm gives way** to pipelines the world is waiting for.
- **A setting to turn it off:** `[Display] bAsyncPipelines` (default 1); 0 waits as now.

Visual goal and how to check it: stand in the world after a load with a cold cache. No frame waits 250 ms or more
for compiles (the RHI log's "render-thread compile" lines in world frames stay small), objects whose pipeline is
still building appear within about a second, and the notice no longer shows for pipelines. Compare one run with
`bAsyncPipelines=0` and one with `=1` from the same empty cache.

## Capabilities

### New Capabilities

(none)

### Modified Capabilities

- `shader-preparation`: world frames no longer wait for full pipeline builds; the shipped manifest is seeded from
  several places.

## Impact

- `src/RHI/Vulkan`: the draw-time pipeline lookup (VkDraw.cpp), pipeline building (VkPipelines.cpp), the prewarm
  (VkPrewarm.cpp: its hand-over and module pinning are reused), profiling (VkProfile.cpp: skipped draws, background
  builds), RHIConfig (`bAsyncPipelines`).
- `toolchain/pipelines.manifest`: reseeded, larger; shipped by `package_release.py` and `build_x64.py` as now.
- Docs: `docs/settings.md`, `src/RHI/README.md`, `docs/building.md` (reseeding).
- Upstream: Viblivion PR #113 (render thread, open) also edits VkDraw.cpp and VkDevice.h; the user chose to wait for
  upstream to merge it. This change stays inside the RHI's pipeline lookup so the merge later is textual only.
