# replacement-shaders Specification

## Purpose

Lets the renderer light surfaces with its own shaders for known shader classes while keeping the original shaders for everything else.

## Requirements

### Requirement: Exact reproduction
With a replacement class on and no new lighting features enabled, the rendered image SHALL match the image with the class off within the recorded tolerance.

#### Scenario: Noon exterior
- **WHEN** Save 9 is rendered at 13:00 with the SLS replacement on and then off
- **THEN** the image-diff script reports differences within the tolerance in design.md

### Requirement: Fallback
Shaders without a registered replacement, and replacements whose interface does not match the original, SHALL be rendered with the translated original shader, and the reason SHALL be logged once.

#### Scenario: Unknown shader
- **WHEN** a mod's mesh uses a shader permutation not in the registry
- **THEN** it renders as before the change

### Requirement: Per-class switch
Each replacement class SHALL have a setting that is live in the overlay and persists; off SHALL use the original shaders for that class.

#### Scenario: Switching off
- **WHEN** the SLS class is switched off in the overlay
- **THEN** the next frame uses the original SLS shaders

### Requirement: No stutter
Replacement pipelines SHALL be prewarmed like the original ones, so the benchmark suite reports no pipeline creation after warm-up.

#### Scenario: Travel benchmark
- **WHEN** the travel benchmark runs a second time with replacements on
- **THEN** no frame creates a pipeline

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
