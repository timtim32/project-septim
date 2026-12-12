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
Height fog SHALL not change the image at or beyond the weather's fog-far distance, and SHALL not add fog where the game's own distance fog already applies it.

#### Scenario: Distant hills
- **WHEN** the camera looks at terrain beyond the weather's fog-far distance with height fog on
- **THEN** those pixels equal the image with height fog off

### Requirement: Exteriors only
Height fog SHALL not run in interior cells.

#### Scenario: Interior
- **WHEN** the player enters a house
- **THEN** the pass does not run

### Requirement: Settings
Density (0 = off), falloff and base height SHALL be live and persist; density 0 SHALL cost no GPU work.

#### Scenario: Off
- **WHEN** density is 0
- **THEN** the image equals the image without the change
