## ADDED Requirements

### Requirement: Water class
The water surface's pixel shaders that sample the wave normal map (the permutations with reflections, depth,
wading and fog) SHALL have a replacement class of their own, with the exact reproduction, fallback, per-class
switch and prewarm guarantees of the other classes.

#### Scenario: Lake at noon
- **WHEN** Save 9 is rendered at City Isle at 13:00 with the water class on, water style 0 and no new lighting features enabled
- **THEN** the comparison counters for every water permutation that draws report differences within the tolerance, and the lake looks as with the class off

#### Scenario: Water switched off
- **WHEN** the water class is switched off in the overlay
- **THEN** the next frame draws the water with its original shaders while the other classes stay as set

#### Scenario: Permutation that does not draw
- **WHEN** a water permutation (such as LOD, interior, lava or underwater water) has no normal map or does not draw in the smoke run
- **THEN** it keeps its translated original shader and the reason is recorded in the design
