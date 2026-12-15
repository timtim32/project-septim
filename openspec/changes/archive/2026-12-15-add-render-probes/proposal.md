# Proposal

## Why

When the user reports what they see ("hair is partly lit in shadow", Market District), nothing tells the agent:
- which pass, shader pair, replacement row or original shader drew those pixels;
- which object they belong to;
- what the shadow and light terms were there.

The existing aids are totals per shader over a whole run (the receiver audit, comparison mode) or pictures to look at
(`iSunShadowDebug`, the depth-pyramid and sky-ambient debug views). The agent works far more reliably with numbers
than with judging images. So the renderer's intermediate values should be readable as data, per pixel and per region,
with one on-screen view as a complement.

What the renderer already has (checked in the code, 2026-12-15):
- The world target holds display-encoded colour (FP16 with HDR on), not linear light: the game shades in display
  space. The depth buffer, the GTAO image (half size), the contact shadow term (full size) exist as images.
- The **receiver tag**, an R32G32_UINT colour attachment on the passes of the world target (reduce-lighting-cost):
  `r` the sky-occlusion mark, `g` the sun record (view depth, sun visibility, sun share). Only receivers write it;
  every other pipeline has write mask 0 for it. A colour attachment keeps Apple's hidden surface removal on, where a
  storage write turned it off (about 4 ms measured there).
- Every lit replacement row, the hand-written GLSL sources and the patched DXSO translations (hair HAIR2000, AD,
  DiffusePt, grass), takes its shadow terms through the same helpers: the sun visibility, the point-light visibility
  per slot and the sky ambient.
- Engine fog and height fog are functions of distance and the frame's fog parameters; the cascade a pixel uses
  follows from its view depth.
- vibctl's `expect` already tests any path of a reply, so check files need no change to test probe values.

## What Changes

- **Probe mode**, off at start, turned on by the first probe command or the buffer view, and kept on until
  `vibctl probe off` or the end of the run. While on:
  - the receiver tag widens to four channels and is on every world-target pass each frame;
  - every pipeline that writes colour there also writes its **draw ID**;
  - the light-term helpers record their terms, and the receivers (GLSL and patched translations) write them packed into
    the fourth channel: sky-ambient ratio, point-light visibility per slot, the cascade used;
  - the draw path keeps a **draw table** for the frame.

  Turning it on builds a pipeline variant per world pipeline; the command waits for that (bounded) and says so. With
  probe mode off nothing changes: same pipelines, same passes, same GPU buckets.
- **Buffers** probes read: `world` (the world target after the AO, contact-shadow and fog composites, before the
  first-person pass), `final` (the image before the UI), `depth` and `distance`, `ao`, `contact`, `sunVis` and
  `cascade` (the pixel's own draw), `sunRecord` and `sunShare` (the last sun receiver), `sky`, `point`, `fog` and
  `heightFog` (computed from depth), `draw`.
- **Queries** in `vibctl`, all returning numbers:
  - `probe [X Y]`: every buffer's value at a pixel (default: the crosshair).
  - `region NAME|X0 Y0 X1 Y1 BUFFER`: mean, min, max, p5/p50/p95, a histogram, and luminance clipping as a
    percentage. Names: `full`, `center`, `crosshair`.
  - `line X0 Y0 X1 Y1 BUFFER`: the values along a line, for edges, seams and halos.
  - `temporal REGION BUFFER --frames N`: per-pixel variance over N frames, for shimmer, flicker and cascade pops.
- **Pixel inspector.** `pick [X Y]` joins the draw ID with the draw table: pass and render target, VS/PS hashes, blend
  state, replacement row (name, family, class) or "original" with the shader's name, the reference (form ID, base
  object, model path, geometry name) and the probed terms. Shaders without term output say so.
- **Draw table and coverage.** `draws` lists one frame's draws as data. `coverage [REGION]` gives the share of pixels
  per replacement family and class and per original shader, so gaps like hair or leaves show up as a number.
- **One buffer view.** Any buffer full screen from an F10 dropdown (Debug tab, Probes section) or `vibctl view BUFFER`,
  plus the `pick` readout for the crosshair as a line in that section. For the user, and for what data cannot show.

Dropped from the first draft: `frame-dump` (`draws --json` gives the same data), a separate view per buffer, and a
"linear scene colour" buffer (the game has none; `world` is what it shades).

Goal and check in game:
- Market District, the user's hair-in-shadow spot, newest save. The user marks it in game (F10 Cheats > Teleport >
  Mark spot, `hair-shadow`) during the final check. `pick` on a hair pixel names the shader and replacement row (or
  "original") and gives its sun visibility and sky ambient. That answers whether hair lacks the terms.
- City Isle at 13:00 (Save 9): `region` over a shadowed patch of ground gives a `sunVis` mean near 0; one in full sun
  gives near 1.
- `coverage` at the Market District gives the share of pixels drawn by original lit shaders, which should go down as
  replace-lighting-shader-families lands.
- In one run: the GPU buckets before the first probe and after `probe off` match.

## Capabilities

### New Capabilities
- `render-probes`: probe mode, the buffers, the probe, region, line and temporal queries, the pixel inspector, the draw
  table, coverage and the buffer view.

### Modified Capabilities
None. `iSunShadowDebug` and the existing debug views stay. The F10 Probes section is an ordinary overlay section.

## Impact

- `src/RHI/Vulkan`: the widened receiver tag in probe mode (VkSkyAmbient.cpp, VkDraw.cpp, VkPipelines.cpp), the draw
  ID per draw, the term output in the replacement wrapper and the light-term helpers (VkReplacement.cpp,
  `shaders/replacement/*.glsl`), the draw ID output in translated and fixed-function modules, readback of small
  regions, the draw table, and the buffer view in the debug-view path (VkFrameData.cpp `DrawDebugView`).
- The draw source per draw: the BSShader render-pass path tells the RHI which geometry a draw belongs to; the reference
  is resolved only for a frame a query asks about (probe mode only).
- `src/DevTools/Commands.cpp` and `vibctl`: `probe`, `region`, `line`, `temporal`, `pick`, `draws`, `coverage`, `view`.
- `Main.cpp`: the F10 Probes section.
- Depends on add-live-control-channel. Used by add-frozen-ab-compare (per-buffer differences), add-caster-inspector
  (`pick`) and add-issue-report-bundle (`pick` at the crosshair).
