# sun-shafts Specification

## Purpose
Draws light shafts radiating from the sun where it shines through gaps in occluding geometry.

## Requirements

### Requirement: Shafts through occluders
When the sun is on or near the screen and partly occluded, the renderer SHALL add light streaks radiating from the sun through the unoccluded sky pixels.

#### Scenario: Forest canopy
- **WHEN** the camera faces the morning sun through trees with shafts on
- **THEN** beams of sunlight radiate from the sun's position through gaps between the branches

### Requirement: Fade out
Shafts SHALL fade to zero as the sun leaves the screen, drops below the horizon, and SHALL be off in interiors and at night.

#### Scenario: Turning away
- **WHEN** the camera turns until the sun is behind it
- **THEN** the shafts fade smoothly to nothing

#### Scenario: Interior
- **WHEN** the player is in an interior cell
- **THEN** the shaft pass does not run

### Requirement: Sun colour
Shaft colour SHALL follow the sun's current colour from the weather system.

#### Scenario: Sunset
- **WHEN** the sun is low and orange
- **THEN** the shafts are orange

### Requirement: Settings
Intensity (0 = off), length and sample count SHALL be live in the overlay and persist; intensity 0 SHALL cost no GPU work.

#### Scenario: Off
- **WHEN** intensity is 0
- **THEN** no shaft pass is recorded
