# Design

## Context

See proposal.md. Builds on the post stage.

## Goals / Non-Goals

**Goals:** one cheap combined pass. **Non-Goals:** lens flares and dirt textures.

## Decisions

- **One pass for all three**: chromatic aberration offsets the red and blue fetches radially, vignette multiplies by
  a smooth radial falloff (aspect-corrected so ultrawide corners are not over-darkened), grain adds frame-seeded
  noise to luma.

## Risks / Trade-offs

- [Vignette on 21:9 darkens too much] -> falloff measured against the 16:9-equivalent radius.
