# Proposal

## Why

The rendering research (docs/rendering-research/, sections 9 and 13) found that judging effects by eye is not enough:
the full-resolution SSAO turned out to cost about 5 ms outdoors and 8 ms indoors, hidden inside the profiler's
"scene" category. Every later rendering change needs a fixed set of scenes, GPU time per effect and an image
comparison, so its cost and its look can be judged against a baseline.

## What Changes

- Benchmark scenes as harness ini fragments checked into the repository: City Isle exterior (Save 9), Imperial City
  Market District, Great Forest morning, Jerall Mountains vista at dusk, Lake Rumare in rain, Vilverin, a torch-lit
  castle hall, an Oblivion plane, and a 60 s scripted ride.
- A macOS runner script that applies a scene and a settings set to a copy of the ini, runs the game with the profiler
  on, collects VkProfile.csv and screenshots, restores the ini, and writes a summary (GPU/CPU mean, p50, p95, p99,
  per category and per effect; draws; pipeline creations).
- GPU timestamps around every backend effect (AO, post, tonemap, bloom, and later effects), reported as their own
  VkProfile.csv columns instead of being folded into the engine's event categories.
- An image-diff script: per-channel mean, percentiles and clipping between two screenshots.
- A `VK_KHR_portability_subset` guard so the build survives the December 2026 Vulkan SDK headers, and a documented
  way to run the same scenes on KosmicKrisp (`VK_DRIVER_FILES`).

Verify: run the suite twice on the same build; the per-scene GPU means agree within a few percent, the SSAO shows up
as its own column, and the user's ini is identical before and after.

## Capabilities

### New Capabilities

- `render-benchmarks`: repeatable benchmark scenes, per-effect GPU timing and image comparison for rendering changes.

### Modified Capabilities

(none)

## Impact

- src/RHI/Vulkan/VkProfile.cpp and each effect's W_ method (timestamp pairs), VkDevice.cpp (portability guard).
- toolchain/tools/ (runner, summary and image-diff scripts), a benchmark scene folder, README.md.
