## ADDED Requirements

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
