# Design

## Context

See proposal.md. Applied at the AO point: world depth is available, the first-person view is not drawn yet, and the
scene is still pre-HDR. The engine has already applied its own linear distance fog per vertex and in fog passes, with
the weather's fog colour and near/far distances (Sky::UpdateFog).

## Goals / Non-Goals

**Goals:** analytic exponential height fog that keeps the weather's colour and fog wall. **Non-Goals:** volumetric
fog with light scattering (a later froxel change; sun shafts cover the cheap version).

## Decisions

- **Analytic integral of density along the view ray** (the closed form for exponential height fog), using camera
  height, the ray from linear depth and the inverse view matrix from FrameParams.
- **Palette lock**: colour = weather fog colour. Extinction is chosen so that the height fog alone reaches a
  transmittance of about 0.02 at the weather's fog-far distance at the base height; above it, density falls off with
  height. The base height defaults to the cell's water height.
- **No double fog**: the pass adds only the extra fog beyond what the engine's linear fog already applied at that
  distance (the engine's fog factor is reproduced from fog near/far and subtracted), so at fog-far the result equals
  the original.
- **Composite as lerp toward the fog colour after AO**, so AO does not darken fog.
- **Sky pixels get fog only near the horizon**, using a ray length cap, so the sky dome is not washed out.

## Risks / Trade-offs

- [Reproducing the engine's fog factor slightly differently] -> compare with height fog at zero falloff, which must equal the original image.
- [Fog over water in rain looking too thick] -> weather scaling tuned on the rain benchmark scene.
