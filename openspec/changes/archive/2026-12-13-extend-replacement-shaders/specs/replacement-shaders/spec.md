## ADDED Requirements

### Requirement: Terrain class
The terrain's lighting shaders (the first pass, the alpha-blended texture layers, and their point-light, specular and
projected-shadow passes) SHALL have a replacement class of their own, with the exact reproduction, fallback,
per-class switch and prewarm guarantees of the other classes.

#### Scenario: Ground at noon
- **WHEN** Save 9 is rendered at City Isle at 13:00 with the terrain class on and no new lighting features enabled
- **THEN** the comparison counters for every terrain permutation that draws report differences within the tolerance, and the sand, grass, path and the blends between texture layers look as with the class off

#### Scenario: Terrain switched off
- **WHEN** the terrain class is switched off in the overlay
- **THEN** the next frame draws the terrain with its original shaders while the other classes stay as set

### Requirement: Exterior coverage
Every SLS2xxx pixel shader that drew in the recorded shader-usage survey or draws in the City Isle smoke run SHALL
be replaced or recorded with the reason it is not, and the comparison mode SHALL show per class how many pixels it shades per frame,
relative to the frame's size.

#### Scenario: Coverage at City Isle
- **WHEN** the City Isle smoke run runs with all classes on
- **THEN** the shader-usage trace lists no SLS2xxx pixel shader that is neither replaced nor recorded with a reason, and the overlay shows each class's shaded pixels relative to the frame's size
