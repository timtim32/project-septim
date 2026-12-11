# Proposal

## Why

Oblivion's shadow maps miss small objects: grass, clutter, NPC feet and wall details cast no shadow. Even with the
planned sun cascades (add-sun-shadows), shadow-map resolution cannot reach those details, and grass is deliberately
left out of the cascades. Short screen-space ray marches toward the sun add those contact shadows. The research
(docs/rendering-research/04-technique-research.md, S2) recommends Bend Studio's screen-space shadow algorithm
(Apache-2.0, shipped in Days Gone): a compute wavefront that shares depth samples along lines toward the light, at an
estimated 0.3–0.6 ms at native resolution.

## What Changes

- A compute pass after the opaque world (at the AO point) that marches from each pixel toward the sun in the depth
  pyramid, using the Bend wavefront layout, writing a contact-shadow term at full resolution.
- Until surfaces are lit by the replacement shaders, the term darkens the lit colour with a strength scaled by the
  sun's share of the light (weaker in overcast weather). On surfaces drawn by the replacement shaders it shadows
  only the sun term, combined with the sun cascades.
- Strength, length and thickness in the overlay; off by default until tuned.

Verify in game: on a sunny afternoon in the grass outside Chorrol and next to market stalls: grass blades and clutter
get small shadows on the side away from the sun; nothing changes at night, in interiors or with strength 0; the
benchmark suite shows the pass at 0.6 ms or less at native.

## Capabilities

### New Capabilities

- `contact-shadows`: short screen-space shadows from the sun that fill in what shadow maps miss.

### Modified Capabilities

(none)

## Impact

- src/RHI (contact shadow compute pass, port of the Bend shader with its Apache-2.0 notice), Main.cpp settings.
- Depends on add-frame-params-and-depth-pyramid (sun direction, view matrices, depth pyramid); uses
  add-replacement-shaders and add-sun-shadows when present; measured with add-benchmark-suite.
