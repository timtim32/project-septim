# Design

## Context

See proposal.md. Main.cpp already builds AmbientOcclusionParams from NiD3DRenderer::GetD3DProj(). The sun is an
NiDirectionalLight owned by Sun; the weather colours are blended by Sky::UpdateColors; fog distances by
Sky::UpdateFog; the interior flag is g_bHDRPassSelect. All are available on the engine thread in DrawWorld.

## Goals / Non-Goals

**Goals:** one source of frame data for the backend; a cheap depth pyramid. **Non-Goals:** motion vectors (later,
with the thin G-buffer); moving existing effects to the new data (each later change does that for itself).

## Decisions

- **FrameParams is sent once per frame through Emit**, copied into a small per-frame structure the worker reads; it
  is not a UBO bound to engine draws (those keep the D3D9 constant model).
- **Values in world and view space as the engine has them**; the D3D left-handed convention and the Vulkan viewport
  flip are handled where the backend already handles them, documented in RHI.h next to the struct.
- **Pyramid in compute**: linear depth at half resolution (R16F) plus min and max mips using the sampler min/max
  reduction the device exposes; the full-resolution level is the depth buffer itself. Built only when an effect
  that needs it is on, so cost is zero otherwise.
- **Depth images in device-local memory with dedicated allocations**, since they are written and read by different
  passes (MoltenVK tracked-heap serialisation, research section 3.4).

## Risks / Trade-offs

- [Sun direction convention mistakes show up only in later effects] -> overlay debug view drawing the sun direction and a test against the Sun object's screen position.
- [Depth format on M5 is D32_SFLOAT_S8_UINT] -> read the depth aspect only; log the chosen format once.
