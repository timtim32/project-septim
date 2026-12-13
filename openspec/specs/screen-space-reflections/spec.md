# screen-space-reflections Specification

## Purpose
Adds detailed reflections of on-screen geometry to water surfaces, blended with the game's own reflections.

## Requirements

### Requirement: Water reflects on-screen geometry
With SSR on, water pixels SHALL show reflections of on-screen world geometry found along the reflected view ray, at full screen detail.

#### Scenario: Docks
- **WHEN** the camera looks across the water at the Imperial City docks
- **THEN** the docks and ships appear in the water sharply

### Requirement: Graceful misses
Where the reflected ray leaves the screen or hits nothing, the game's own reflection SHALL show, with a smooth fade at screen edges.

#### Scenario: Edge of screen
- **WHEN** the reflected object is partly off screen
- **THEN** its reflection fades out without a hard cut

### Requirement: Water only
SSR SHALL affect only water pixels.

#### Scenario: Wet stone
- **WHEN** the camera looks at a stone floor
- **THEN** the floor is unchanged

### Requirement: Settings
Intensity (0 = off) and quality SHALL be live and persist; 0 SHALL cost no GPU work.

#### Scenario: Off
- **WHEN** intensity is 0
- **THEN** no SSR pass is recorded
