# Design

## Context

See proposal.md. There is no G-buffer: no normals or material IDs. Water is the one surface whose normal is known
(up, plus waves), and it is drawn in its own pass, which makes it the realistic target.

## Goals / Non-Goals

**Goals:** SSR on water. **Non-Goals:** SSR on other surfaces (no normal buffer); ray-traced reflections.

## Decisions

- **Water mask from the water pass**: the water draw writes a stencil bit (or a mask attachment) that the SSR pass
  reads. The exact hook is chosen in the first task (spike), since it depends on how the water shaders bind targets.
- **Hi-Z free linear ray march in view space** with binary refinement, at half resolution, against the world depth
  copy; Fresnel blend over the existing water colour.

## Risks / Trade-offs

- [Water pass hook is intrusive] -> spike first; fall back to a mask from depth plus the water height of the cell.
- [Cost of ray marching at 3440 wide] -> half resolution and quality slider.
