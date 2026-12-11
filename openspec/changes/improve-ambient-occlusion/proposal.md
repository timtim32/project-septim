# Proposal

## Why

The current SSAO is the most expensive part of the port's effects: about 5.0 ms GPU outdoors and 8.0 ms in Vilverin
at 3024×1834 (docs/rendering-research/appendix-b-baseline-profile.md). It runs four full-resolution fragment passes,
16 samples with a radius capped at a quarter of the screen height, and two 9-tap blurs. A horizon-based GTAO at half
resolution on the depth pyramid gives the same or better contact occlusion for an estimated 0.6–1.5 ms, which frees
the budget for sun shadows and sky ambient.

## What Changes

- Replace the occlusion pass with GTAO (Jimenez et al. 2016; Intel XeGTAO, MIT, as the reference): half resolution,
  2–4 slice directions by quality level, reading the depth pyramid, followed by a depth-aware spatial denoise and an
  upsample to full resolution.
- Keep the existing settings (strength, radius, fade distance, debug view) with the same meaning; add a quality
  setting (low/medium/high).
- Keep today's application point and multiply; applying AO to ambient light only comes with add-sky-ambient.

Verify in game: on Save 9 and in Vilverin, compare the debug view and the final image with the old SSAO at equal
strength: corners and contact areas darken similarly or better, without blotches; the benchmark suite shows the AO
column at 1.5 ms or less on High in both scenes.

## Capabilities

### New Capabilities

(none)

### Modified Capabilities

- `ambient-occlusion`: same visible behaviour and settings, computed with GTAO at half resolution, with a quality setting and a cost limit.

## Impact

- src/RHI/Vulkan/VkSSAO.cpp (rewritten as compute), Main.cpp settings and overlay rows, VideoMenu row unchanged.
- Depends on add-frame-params-and-depth-pyramid; measured with add-benchmark-suite.
