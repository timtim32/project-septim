# Design

## Context

See proposal.md. Applied at the AO point: world depth is available, the first-person view is not drawn yet, and
the scene is still pre-HDR.

## Goals / Non-Goals

**Goals:** analytic exponential height fog. **Non-Goals:** volumetric fog with light scattering (sun shafts cover
the visual part of that).

## Decisions

- **Analytic integral of density along the view ray** (the standard exp height fog closed form), needing camera
  height, the ray direction from depth and the inverse view rotation, passed from DrawWorld.
- **Composite as lerp toward fog colour**, done before AO composite would darken fog, so order is fog after AO.
- **Sky pixels get fog only near the horizon** using a ray length cap, so the sky dome is not washed out.

## Risks / Trade-offs

- [Double fog with the game's distance fog] -> defaults tuned low; base height relative to the water level.
