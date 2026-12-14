# height-fog Specification

## Purpose

Adds fog that depends on height as well as distance in exterior cells, coloured by the current weather.

## Requirements
### Requirement: Thicker low down
In exteriors with height fog on, fog density SHALL decrease exponentially with world height above the base height, so low ground is foggier than high ground at equal distance.

#### Scenario: Lake at dawn
- **WHEN** the camera looks across Lake Rumare at dawn
- **THEN** the water and shore are misty while hills at the same distance are clearer

### Requirement: Weather colour
Fog colour SHALL follow the weather's current fog colour and density SHALL scale with the time of day (strongest at dawn).

#### Scenario: Noon
- **WHEN** it is noon in clear weather
- **THEN** the fog is faint

### Requirement: Fog wall unchanged
Height fog SHALL not change scene geometry at or beyond the weather's fog-far distance, and SHALL not add fog where the game's own distance fog already applies it. Sky pixels (nothing drawn but the sky dome, clouds, sun, moons and stars) are not scene geometry and follow the requirement "Sky behind the fog layer".

#### Scenario: Distant hills
- **WHEN** the camera looks at terrain beyond the weather's fog-far distance with height fog on
- **THEN** those pixels equal the image with height fog off

### Requirement: Exteriors only
Height fog SHALL not run in interior cells.

#### Scenario: Interior
- **WHEN** the player enters a house
- **THEN** the pass does not run

### Requirement: Settings
Density (0 = off), falloff, base height and sky share SHALL be live and persist; density 0 SHALL cost no GPU work.

#### Scenario: Off
- **WHEN** density is 0
- **THEN** the image equals the image without the change

#### Scenario: Sky share 0
- **WHEN** the sky share is 0
- **THEN** sky pixels equal the image with height fog off, as before this change

### Requirement: Sky behind the fog layer
In exteriors with height fog on, each sky pixel SHALL be fogged toward the weather's fog colour by the layer's fog along its own view ray, with that ray's optical depth scaled by the sky share. At full share the sky next to a fogged silhouette SHALL get at least as much fog as the geometry at the silhouette, so the fog shows no edge along hill tops and trees.

#### Scenario: Layer above the hills
- **WHEN** the camera stands on City Isle at dawn in clear weather, with the falloff high enough that the hills on the ridge are fully fogged, and the sky share at 100%
- **THEN** the tree line on the ridge shows no hard edge between the fogged trees and the sky behind them

#### Scenario: Thin layer
- **WHEN** the falloff is low (the layer stays near the water) at City Isle at dawn
- **THEN** the sky above the ridge looks as it did before this change
