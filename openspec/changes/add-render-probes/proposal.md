# Proposal

## Why

When the user reports what they see ("hair is partly lit in shadow", Market District), nothing tells the agent:
- which pass, shader pair, replacement row or original shader drew those pixels;
- which object they belong to;
- what the shadow and light terms were there.

The existing aids are totals per shader over a whole run (the receiver audit, comparison mode) or pictures to look at
(`iSunShadowDebug`). The agent works far more reliably with numbers than with judging images. So the renderer's
intermediate values should be readable as data, per pixel and per region, with on-screen views only as a complement.

## What Changes

- **Debug buffers**, written only while probes are on (no cost when off):
  - linear scene colour before tonemapping, and the final colour;
  - linear depth;
  - sun visibility and cascade index;
  - ambient occlusion;
  - sky ambient, contact shadow and point-light shadow terms;
  - fog factor;
  - a draw ID.

  The replacement shaders get a debug output path for their light terms. The draw ID is an R32 colour attachment, not
  a storage write, so Apple's hidden surface removal stays on (see reduce-lighting-cost).
- **Probe commands** in `vibctl`, all returning numbers:
  - `probe X Y`: every buffer's value at a pixel.
  - `region NAME|x0 y0 x1 y1 BUFFER`: mean, min, max, p5/p50/p95 and a histogram. Luminance clipping is reported as a
    percentage.
  - `line x0 y0 x1 y1 BUFFER`: the values along a line, to find edges, seams and halos.
  - `temporal REGION BUFFER --frames N`: per-pixel variance over N frames, to catch shimmer, flicker and cascade pops
    without a video.
- **Pixel inspector.** `pick X Y` (default: the crosshair) joins the draw ID with a per-frame draw table:
  - pass and render target, VS/PS hashes and blend state;
  - replacement row (name, family, class) or "original";
  - reference: form ID, base object, model path, geometry name;
  - the probed shadow and light terms.

  The F10 overlay shows the same readout for the crosshair.
- **Draw table and coverage.**
  - `draws` lists one frame's draws as data: pass, shader pair, replacement row, reference, blend state, counts.
  - `coverage [REGION]` gives the share of pixels per replacement family and class, and per original shader, so gaps
    like hair or leaves show up as a number.
  - `frame-dump FILE` writes the whole frame as text.
- **Full-screen buffer views.** Any debug buffer can be shown full screen from an F10 dropdown or `vibctl view BUFFER`:
  sun cascades, sun visibility, family tint (originals in red), each light term. These are for the user and for the
  cases where data is not enough. They read the same buffers as the probes.

Goal and check in game:
- Market District, the user's hair-in-shadow spot (a mark), newest save. `pick` on a hair pixel names the shader
  family and replacement row (or "original") and gives its sun visibility and sky ambient. That answers whether
  Lighting30 hair lacks the terms.
- City Isle at 13:00: `region` over a shadowed patch of ground gives a sun-visibility mean near 0; one in full sun
  gives near 1.
- `coverage` at the Market District lists the share of pixels drawn by original lit shaders, which should go down as
  replace-lighting-shader-families lands.
- With probes off, the GPU buckets match a run without this change.

## Capabilities

### New Capabilities
- `render-probes`: the debug buffers, the probe, region, line and temporal queries, the pixel inspector and draw
  table, coverage, the frame dump and the full-screen buffer views.

### Modified Capabilities
None. `iSunShadowDebug` stays. Its cascade view also becomes available as a buffer view.

## Impact

- `src/RHI/Vulkan`: a debug attachment set on the main pass while probes are on, readback of small regions, the draw
  table (written by the draw path, indexed by draw ID), and buffer views in the present path.
- Replacement shader sources (`VkReplacement.cpp`, the families): a debug output of the light terms behind a
  compile-time define, so the normal pipelines are unchanged.
- The reference data for each draw: the BSShader/NiGeometry path passes the form ID and model to the RHI draw table
  (debug only).
- `src/RHI/DebugOverlay.*`: the buffer-view dropdown and the crosshair readout.
- `vibctl`: the probe, pick, draws, coverage and view commands, and `expect` on their values in check files.
- Depends on add-live-control-channel. It is most useful after check-render-settings-live.
