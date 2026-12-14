# water-shading Specification

## Purpose
Controls how the water surface of lakes, rivers and the sea looks: selectable surface styles that break up the
repeating wave pattern, add a sun glint and soften shores, with the original look kept as one of the styles.

## Requirements

### Requirement: Selectable water style
The water surface SHALL be shaded in one of three styles, chosen by a setting that is live in the overlay and
persists: 0 the original look, 1 multi-scale, 2 hex tiling. A change of style SHALL apply from the next frame.

#### Scenario: Switching style live
- **WHEN** the water style is changed from 0 to 1 in the overlay while looking at Lake Rumare from City Isle
- **THEN** the next frame shows the water in style 1, and the setting keeps that value after the game restarts

#### Scenario: Style without the water class
- **WHEN** the water replacement class is switched off
- **THEN** the water is drawn with its original shaders whatever the style setting is

### Requirement: Original look as style 0
With style 0 the water SHALL look exactly as with the water replacement class off.

#### Scenario: Style 0 at noon
- **WHEN** Save 9 is rendered at City Isle at 13:00 with style 0 and comparison mode on
- **THEN** the comparison counters for every water permutation that draws report a largest difference within the tolerance of the replacement shaders

### Requirement: No visible repetition
In styles 1 and 2 the wave pattern SHALL show no repeating grid near, at middle distance or far from the camera, and
far water SHALL show a steady sheen without shimmer while the camera stands still.

#### Scenario: Looking over the lake
- **WHEN** the camera at City Isle at 13:00 looks out over Lake Rumare with style 1, then with style 2
- **THEN** no regular grid of identical wave patches can be seen near the camera, over the open lake or towards the far shore, where style 0 shows one

#### Scenario: Still camera
- **WHEN** the camera stands still and looks at water more than about 100 m away in style 1 or 2
- **THEN** the far water shows no flickering pixels or moire

### Requirement: Wind direction kept
In styles 1 and 2 the waves SHALL keep moving in the water type's wind direction, and their strength SHALL follow the
water type's wind velocity.

#### Scenario: Wave direction
- **WHEN** style 0 and style 1 are compared on the same water with the camera still
- **THEN** the waves move in the same overall direction in both

### Requirement: Sun glint
In styles 1 and 2 the water SHALL reflect the sun as a Fresnel-weighted glint whose spread grows with the water
type's wind velocity, and whose colour comes from the weather's sun colour.

#### Scenario: Low sun over the lake
- **WHEN** the camera at City Isle looks towards a low sun over Lake Rumare at 18:00 in style 1
- **THEN** a broken path of sun highlights lies on the water between the camera and the sun

#### Scenario: Night
- **WHEN** the sun is below the horizon
- **THEN** no sun glint is drawn

### Requirement: Soft shore and shore foam
In styles 1 and 2, where water lies over terrain, the water SHALL fade out towards zero depth at the shore, and a thin
foam line SHALL follow the terrain shoreline. Water without depth data SHALL keep its original edge.

#### Scenario: Sand shore
- **WHEN** the camera at City Isle looks down at a sand shore in style 1
- **THEN** the water fades out over the shallows instead of ending in a hard line, and a thin foam line runs along the shore

#### Scenario: No depth data
- **WHEN** water is drawn outside the cells covered by the water depth map, or in an interior
- **THEN** it has no foam line and its edge looks as in style 0

### Requirement: Foam look
In styles 1 and 2 the shore foam SHALL be drawn in one of five looks chosen by a setting that is live in the overlay:
off, soft line, edge, lace and lapping. In the edge, lace and lapping looks the foam SHALL hide what lies under it
where it lies, and where it thins out towards open water there SHALL be water under it, not the ground. Its edge SHALL
not show the depth map's texels. The lapping look is the default.

#### Scenario: Thinning foam over water
- **WHEN** the camera at City Isle looks down at the sand shore east of the island in style 2 with the lace look
- **THEN** the foam is solid along the waterline, opens into holes away from it, and the holes and its outer edge show water colour, not sand

#### Scenario: Lapping moves
- **WHEN** the lapping look is shown with the camera still
- **THEN** foam crests roll in towards the shore and the solid rim runs up and back

### Requirement: Foam around objects
In styles 1 and 2 with the screen-space reflections on, objects that cut the water surface (rocks, posts, piers) SHALL
get foam where they meet the water, in the chosen foam look. Without the
screen-space reflections, objects SHALL get no foam and the shore foam SHALL be unchanged.

#### Scenario: Rock in the lake
- **WHEN** the camera at City Isle looks at a rock standing in Lake Rumare in style 2 with the reflections on
- **THEN** a foam ring lies on the water around the rock where it enters the water

#### Scenario: Reflections off
- **WHEN** the screen-space reflections are switched off
- **THEN** the rock has no foam ring and the terrain shore foam looks as before

### Requirement: Cost only on water
The styles SHALL add work only to the water's own pixels; with style 0 or the water class off the frame SHALL cost
the same as before this change.

#### Scenario: Smoke run cost
- **WHEN** the City Isle smoke run switches the style between 0 and 1 halfway
- **THEN** the GPU time differs only within the water event, and with style 0 matches the run's off state within its drift
