# Design

## Context

See proposal.md. The current pass reconstructs view positions from six projection terms and normals from depth
gradients; it skips with MSAA. The depth pyramid and FrameParams now provide linear depth mips and the camera data.

## Goals / Non-Goals

**Goals:** GTAO at half resolution with denoise and bilateral upsample; same settings and look; under 1.5 ms on High
at native. **Non-Goals:** bent normals and indirect light (a later SSILVB change); applying AO to ambient only
(add-sky-ambient); MSAA support.

## Decisions

- **Compute, half resolution, R8 output**, slices per pixel by quality (low 2, medium 3, high 4), samples per slice
  scaled with the projected radius and clamped, so close-up interiors do not scatter reads across the screen (the
  likely cause of today's 8 ms in Vilverin).
- **Normals from depth** as today (XeGTAO's generator), until the thin G-buffer exists.
- **Denoise**: one depth-aware 5×5 pass at half resolution, then a joint-bilateral upsample in the composite.
- **Composite stays a multiply at the AO point**, inside the engine viewport, so the first-person view and HUD are
  untouched, as the spec requires.
- **Port, not copy**: XeGTAO is MIT; the GLSL port keeps its attribution in the file header.
- **Spike first**: compare the old and new debug views on fixed shots; the strength mapping is adjusted so the
  user's current strength 145 looks about the same.

## Risks / Trade-offs

- [Half resolution halos at thin geometry such as grass] -> bilateral upsample, depth threshold tuned on the Great Forest scene.
- [Look changes for users with tuned settings] -> strength mapping matched in the spike; debug view comparison recorded.
