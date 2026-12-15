# sky-ambient Specification

## Purpose
Makes ambient light depend on which way a surface faces, using the colours of the current weather and time of day.

## Requirements

### Requirement: Direction-dependent ambient
With sky ambient on, surfaces drawn by the replacement shaders SHALL receive ambient light that depends on their facing: upward faces closer to the weather's sky colour, downward faces closer to the ground-bounce colour.

#### Scenario: Eaves at noon
- **WHEN** the camera looks at a house under a clear noon sky
- **THEN** the walls facing up are lit bluer than the undersides of the eaves

### Requirement: Weather palette
The ambient colours SHALL come from the current weather's sky, sun and fog colours and SHALL follow weather transitions and the time of day.

#### Scenario: Storm
- **WHEN** the weather changes from clear to a storm
- **THEN** the ambient light turns to the storm's grey tones over the transition

### Requirement: Floor and contrast
With contrast 0, ambient light SHALL never be darker than the weather's original flat ambient before ambient occlusion. A contrast setting SHALL let faces turned away from the sky go darker than the flat ambient, down to at most half of it at full contrast, and SHALL strengthen the variation by direction. Strength 0 SHALL render the original image at any contrast.

#### Scenario: Night at contrast 0
- **WHEN** it is midnight in clear weather and the contrast is 0
- **THEN** shadowed areas are at least as bright as in the original game

#### Scenario: Contrast on
- **WHEN** the contrast is above 0 under a clear noon sky
- **THEN** the undersides of rocks and eaves are darker than with the flat ambient, and upward faces brighter

### Requirement: Occlusion on ambient only
While the sun shadows are drawn, on surfaces drawn by the replacement shaders, ambient occlusion SHALL darken only the ambient light, not sunlight, point lights, specular or glow; other surfaces SHALL keep the original occlusion behaviour. Without the sun shadows (off, night, interiors) the occlusion SHALL darken all of the light as before, so objects in sunlight stay grounded.

#### Scenario: Sunlit corner
- **WHEN** the sun shines straight into a wall corner
- **THEN** with the sun shadows drawn the sunlit corner is not darkened by occlusion, while the shaded corner is

#### Scenario: Sun shadows off
- **WHEN** the sun shadows are off and the sky ambient is on
- **THEN** ambient occlusion darkens rock bases in sunlight as much as with the sky ambient at strength 0

### Requirement: Interiors
In interiors the ambient SHALL be based on the cell's lighting colour with at most a mild up/down variation.

#### Scenario: Dungeon
- **WHEN** the player is in Vilverin
- **THEN** the image is close to the original, without sky-coloured light
