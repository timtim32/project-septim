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

### Requirement: Lit permutation coverage
Every pixel shader permutation that lights world geometry with the sun, a point light or the flat ambient SHALL be
drawn by a replacement shader, or recorded in the design with the reason it is not. Permutations SHALL be registered
by their family and macro set, so a family's permutations that did not draw in a survey are covered too. This
includes Lighting30Shader (SM3Lighting.p), which draws hair, alpha-blended objects and morphing meshes when 3.0
shaders are on.

#### Scenario: Market District at noon
- **WHEN** the receiver audit runs while the player walks the Market District at noon with sun shadows on
- **THEN** it lists no lit pixel shader that drew with the sun cascades on without the cascade lookup, apart from those recorded with a reason (such as distant LOD beyond the last cascade)

#### Scenario: Interior with torches
- **WHEN** the receiver audit runs in Vilverin and in the Anvil castle at night with point-light shadows on
- **THEN** it lists no lit pixel shader that drew with a shadowed point light in a slot without the point-shadow lookup, apart from those recorded with a reason

### Requirement: Each light term takes its own shadow
A replacement shader SHALL apply the sun cascades only to its sun terms (diffuse and specular), the point-light
shadows only to each point light's own terms by that light's slot, and the sky ambient only to its flat ambient term.

#### Scenario: Highlight in a shadow
- **WHEN** a specular surface lies in a building's sun shadow, or a wall stands between a torch and a specular floor
- **THEN** the floor shows neither the sun's nor the torch's highlight there, while the ambient and the other lights still light it

### Requirement: Parallax, skin and hair, and vegetation classes
Parallax surfaces, FaceGen skin and hair, and vegetation (grass, distant LOD objects, SpeedTree leaves and fronds)
SHALL each have a replacement class of their own, with the exact reproduction, fallback, per-class switch and
prewarm guarantees of the other classes.

#### Scenario: Class switched off
- **WHEN** the parallax, skin and hair, or vegetation class is switched off in the overlay
- **THEN** the next frame draws that class with its original shaders while the other classes stay as set

#### Scenario: Exact with the features off
- **WHEN** comparison mode runs at City Isle and in the Market District with sun shadows, point-light shadows and the sky ambient off and every class on
- **THEN** every registered permutation that draws reports max diff 0.000000
