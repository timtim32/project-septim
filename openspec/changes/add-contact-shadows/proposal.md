# Proposal

## Why

Oblivion's shadow maps are low resolution and miss small objects: grass, clutter, NPC feet and wall details cast no shadow. Short screen-space ray marches toward the sun add those contact shadows.

## What Changes

- A short ray march from each world pixel toward the sun in screen space against world depth, darkening pixels whose ray is blocked, in exteriors during the day.
- Strength, length and thickness in the overlay; off by default until tuned.

Verify in game: on a sunny afternoon in the grass outside Chorrol and next to market stalls: grass blades and clutter get small shadows on the side away from the sun; nothing changes at night, in interiors or with strength 0.

## Capabilities

### New Capabilities

- `contact-shadows`: short screen-space shadows from the sun that fill in what shadow maps miss.

### Modified Capabilities

(none)

## Impact

- src/RHI (contact shadow pass at the AO point), Main::DrawWorld (sun direction in view space).
- Shares the sun data of add-sun-shafts.
