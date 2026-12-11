# Design

## Context

See proposal.md for motivation. Constraints come from the RHI split (front-end Emit, worker W_ methods) and the
frame order in Main::DrawWorld (world, first-person pass that clears depth, image-space effects, UI, Present).

## Goals / Non-Goals

**Goals:** occlusion on the world only; zero cost when off; one reusable overlay for later effects.

**Non-Goals:** occlusion with MSAA (needs a depth resolve); GTAO/HBAO+ quality; overlay on the Windows build in this
change.

## Decisions

- **Normal from depth, golden-angle hemisphere samples, separable depth-aware blur, multiply composite.** Oblivion
  has no normal buffer outside the shadow pass. 16 samples rotated by interleaved gradient noise and a 9-tap bilateral
  blur hide the noise. Alternatives: HBAO (more samples per pixel), reading the shadow pass normals (not always drawn).
- **Run after the world NiDrawScene, before the first-person ClearBuffer.** Depth there is the world's only, so the
  weapon is never darkened. View-space positions come from the D3D projection (GetD3DProj), so no matrix crosses the
  RHI boundary other than six projection terms.
- **Overlay drawn at Present over the back buffer (before resolve and gamma).** The overlay sees the final image and
  needs no hook in the engine's UI. Dear ImGui renders through a small pipeline of its own; vertices go through the
  frame ring buffer and the font is an ordinary D3DFMT_A8 managed texture.
- **Overlay in the RHI library, input through PumpEvents.** The overlay takes SDL events first; InputSDL ignores the
  keyboard and mouse while it is open, so the game sees no input at all.

## Risks / Trade-offs

- [Gamma applies to the overlay] → acceptable for a debug panel.
- [Halo at depth edges from the blur] → depth-aware weights; radius slider.
- [Intro movies pump and present from another thread] → the overlay serialises its state with a mutex.
