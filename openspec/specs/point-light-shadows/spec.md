# point-light-shadows Specification

## Purpose
Adds shadows cast by nearby point lights (torches, braziers, candles, lanterns, campfires and the player's torch)
onto the surfaces lit by the replacement shaders, indoors and outdoors, while keeping the game's colours.

## Requirements

### Requirement: Point lights cast shadows
With point-light shadows on, the world's geometry and actors SHALL cast shadows from each shadowed point light onto
the surfaces lit by the replacement shaders (objects and terrain), in the direction away from that light, in
interiors and in exteriors.

#### Scenario: Pillar next to a wall torch
- **WHEN** the camera looks at a pillar between a wall torch and a wall in the first hall of Vilverin
- **THEN** the wall behind the pillar, seen from the torch, is darker than the wall beside it

#### Scenario: Lantern on the pier at night
- **WHEN** the camera looks at the pier of City Isle at 22:00 (Save 9)
- **THEN** posts, crates and NPCs near a lantern cast shadows on the pier away from the lantern

### Requirement: Only the shadowed light is darkened
A shadow from a point light SHALL remove only that light's own contribution; the ambient, the sun and the other
lights SHALL stay as they are, so a shadowed area is never darker than the light that is left.

#### Scenario: Two torches
- **WHEN** a pillar stands between two torches and only one of them is blocked from a spot on the wall
- **THEN** that spot still shows the ambient and the other torch's light

### Requirement: Shadow budget per preset
The number of shadowed point lights SHALL follow the quality setting: 0 off, 4 lights on Medium, 8 on High and 12 on
Ultra. Lights beyond the budget SHALL light as without this change.

#### Scenario: Many torches on High
- **WHEN** quality is High and ten torches light the view
- **THEN** at most four of them cast shadows and the others light without shadows

### Requirement: Light priority
The player's own torch SHALL always have a place in the budget while it is lit. The other places SHALL go to the
lights with the largest influence, brightness times radius over the distance to the camera. A light whose range is
not in view SHALL keep a part of its influence (half), so lights in view come first but turning the camera does not
swap the set.

#### Scenario: Player's torch
- **WHEN** the player holds a lit torch in a hall with more bright torches than the budget
- **THEN** the player's torch casts shadows

#### Scenario: Light behind the camera
- **WHEN** a bright light behind the camera and a weaker light in view compete for the last place
- **THEN** the light in view gets the place, unless the light behind has more than twice its influence or its range
  reaches into the view

### Requirement: Smooth budget changes
A light entering or leaving the budget SHALL fade its shadow in or out over about 0.6 s, and a light SHALL need a
clearly larger influence than the last light in the budget to take its place, so a light at the edge of the budget
does not flicker between shadowed and unshadowed.

#### Scenario: Walking between torches
- **WHEN** the player walks slowly along a corridor of torches
- **THEN** shadows appear and disappear as gradual fades, never as a pop or a flicker

### Requirement: Shadows outdoors fade in sunlight
In exteriors the point-light shadows SHALL stay on at all times, and each light's shadow SHALL fade out as the sun
outshines that light, so at noon the image shows no visible change and the change to night is smooth.

#### Scenario: Noon at City Isle
- **WHEN** the camera looks at City Isle at 12:00 in clear weather with point-light shadows on
- **THEN** the image shows no visible change from point-light shadows off

#### Scenario: Dusk
- **WHEN** the game hour passes from 18:00 to 21:00
- **THEN** the lanterns' shadows strengthen gradually

### Requirement: Actors cast one shadow per light
With point-light shadows on, actors SHALL cast into each shadowed light's shadows, and the original projected actor
shadows from point lights SHALL be off, so an actor casts one shadow per shadowed light.

#### Scenario: Player walking past a torch
- **WHEN** the player walks past a wall torch in Vilverin
- **THEN** the player's shadow turns with the direction from the torch and there is exactly one

### Requirement: Stable shadows near lights
Point-light shadows SHALL show no acne, no visible gaps between a caster and its shadow, and no crawling of shadow
edges while the light and the casters stand still, including the player's moving torch.

#### Scenario: Holding a torch in a cave
- **WHEN** the player walks through a dark cave holding a torch
- **THEN** the shadows move with the torch without crawling, and lit walls show no stripes

### Requirement: Filtered shadow edges
Shadow edges SHALL be filtered on every preset; on Ultra the edge SHALL widen with the distance between the caster
and the receiver.

#### Scenario: Ultra contact edge
- **WHEN** quality is Ultra and a crate stands on the floor next to a torch
- **THEN** its shadow is sharp where it touches the crate and softer further away

### Requirement: Point-light shadow settings and off state
Quality (0 = off), softness and an atlas debug view SHALL be live in the overlay and persist; quality SHALL also be a
row in the Video menu. Quality 0 SHALL render the original image, including the original actor shadows, and record
no shadow passes for point lights.

#### Scenario: Off
- **WHEN** quality is 0
- **THEN** the image matches a build without this change, including the original projected actor shadows

#### Scenario: Live switch
- **WHEN** quality changes from 0 to High in the overlay during play
- **THEN** point-light shadows appear without a restart

### Requirement: Works on every supported platform
The shadow data SHALL fit the sampler limits that every supported Vulkan device guarantees, and the feature SHALL
turn itself off with a log line when the device cannot filter the shadow depth format, rather than show wrong
shadows.

#### Scenario: Unsupported depth filtering
- **WHEN** the device does not support filtered comparison on the shadow depth format
- **THEN** point-light shadows stay off, the log says why, and the image is the original
