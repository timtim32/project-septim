# Design

## Context

See proposal.md. Only the final lit colour exists, not separate sun lighting, so contact shadows must be an
approximation applied to the colour, like SSAO.

## Goals / Non-Goals

**Goals:** cheap short-range sun occlusion. **Non-Goals:** replacing the shadow maps; shadows from other lights.

## Decisions

- **Run at the AO point, multiply into the scene with a strength scaled by the sun's intensity**, so overcast
  weather weakens it. Uses the sun direction already computed for sun shafts.
- **16-step march with a depth thickness test and noise jitter**, blurred with the AO blur.
- **Spike first** to judge whether darkening the full colour (ambient included) reads well; if not, restrict to a
  luminance-weighted multiply. The decision is recorded in this design.

## Risks / Trade-offs

- [Double darkening where shadow maps already shadow] -> strength default low; skip pixels already dark.
