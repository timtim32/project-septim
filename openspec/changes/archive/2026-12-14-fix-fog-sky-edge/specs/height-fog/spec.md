# Spec Delta

## MODIFIED Requirements

### Requirement: Fog wall unchanged
Height fog SHALL not change scene geometry at or beyond the weather's fog-far distance, and SHALL not add fog where the game's own distance fog already applies it. Sky pixels (nothing drawn but the sky dome, clouds, sun, moons and stars) are not scene geometry and follow the requirement "Sky behind the fog layer".

#### Scenario: Distant hills
- **WHEN** the camera looks at terrain beyond the weather's fog-far distance with height fog on
- **THEN** those pixels equal the image with height fog off

### Requirement: Settings
Density (0 = off), falloff, base height and sky share SHALL be live and persist; density 0 SHALL cost no GPU work.

#### Scenario: Off
- **WHEN** density is 0
- **THEN** the image equals the image without the change

#### Scenario: Sky share 0
- **WHEN** the sky share is 0
- **THEN** sky pixels equal the image with height fog off, as before this change

## ADDED Requirements

### Requirement: Sky behind the fog layer
In exteriors with height fog on, each sky pixel SHALL be fogged toward the weather's fog colour by the layer's fog along its own view ray, with that ray's optical depth scaled by the sky share. At full share the sky next to a fogged silhouette SHALL get at least as much fog as the geometry at the silhouette, so the fog shows no edge along hill tops and trees.

#### Scenario: Layer above the hills
- **WHEN** the camera stands on City Isle at dawn in clear weather, with the falloff high enough that the hills on the ridge are fully fogged, and the sky share at 100%
- **THEN** the tree line on the ridge shows no hard edge between the fogged trees and the sky behind them

#### Scenario: Thin layer
- **WHEN** the falloff is low (the layer stays near the water) at City Isle at dawn
- **THEN** the sky above the ridge looks as it did before this change
