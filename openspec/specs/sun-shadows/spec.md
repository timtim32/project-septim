# sun-shadows Specification

## Purpose

Adds shadows cast by the sun from the world's geometry in exterior cells, while keeping the game's colours.

## Requirements
### Requirement: World geometry casts sun shadows
In exteriors during the day with sun shadows on, terrain, buildings, statics, trees and actors SHALL cast shadows from the sun onto the surfaces lit by the replacement shaders, in the direction away from the sun.

#### Scenario: City wall in the afternoon
- **WHEN** the camera looks at the Imperial City wall at 16:00 in clear weather
- **THEN** the wall casts a shadow on the ground on the side away from the sun

#### Scenario: Moving sun
- **WHEN** the game hour advances by two hours
- **THEN** the shadows have turned and lengthened with the sun

### Requirement: Only sunlight is shadowed
Shadowed areas SHALL keep the ambient and point-light contribution, so they show the weather's ambient colour rather than black.

#### Scenario: Shadow under a tree
- **WHEN** a torch-carrying NPC stands in a tree's shadow at dusk
- **THEN** the area is darker than the sunlit ground but still shows the ambient colour and the torchlight

### Requirement: Stable shadows
Shadow edges SHALL not shimmer or crawl when the camera moves or turns, and SHALL change only in small, cross-faded steps as the sun moves.

#### Scenario: Walking past a building
- **WHEN** the player walks along a building at noon
- **THEN** the building's shadow edge stays still

### Requirement: No double shadows
With sun shadows on in an exterior, an actor SHALL cast one sun shadow and trees SHALL not also stamp the canopy mask; interiors SHALL keep the original actor shadows.

#### Scenario: NPC in the market
- **WHEN** an NPC walks through the Market District at noon
- **THEN** it casts exactly one shadow

### Requirement: Settings and off state
Quality (0 = off), shadow distance, softness and a cascade debug view SHALL be live and persist; quality 0 SHALL render the original image and record no cascade passes.

#### Scenario: Off
- **WHEN** quality is 0
- **THEN** the image matches a build without this change, including actor and canopy shadows
