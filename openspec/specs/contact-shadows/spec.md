# contact-shadows Specification

## Purpose

Adds short shadows from the sun for small details that the game's shadow maps miss.

## Requirements
### Requirement: Small objects shadow
In daylight exteriors with contact shadows on, pixels SHALL darken when the screen-space path toward the sun within the set length is blocked by nearer geometry.

#### Scenario: Clutter on a table
- **WHEN** the sun shines on a market stall
- **THEN** items on the stall cast short shadows away from the sun

### Requirement: Lit side untouched
Pixels facing the sun with a clear path SHALL be unchanged.

#### Scenario: Open ground
- **WHEN** the camera looks at flat sunlit ground
- **THEN** the ground is unchanged

### Requirement: Cost
At native 3024×1834 on the target Mac, the contact shadow pass SHALL take at most 0.6 ms GPU on average in the City Isle benchmark scene.

#### Scenario: Benchmark
- **WHEN** the City Isle benchmark runs at 16:00 with contact shadows on
- **THEN** the contact-shadow column of VkProfile.csv averages 0.6 ms or less

### Requirement: Settings
Strength (0 = off), length and thickness SHALL be live and persist; it SHALL not run at night, indoors or at strength 0.

#### Scenario: Night
- **WHEN** it is midnight
- **THEN** no contact shadow pass is recorded

### Requirement: Sunlight only on replaced surfaces
On surfaces drawn by the replacement shaders, contact shadows SHALL reduce only the sunlight, and SHALL not darken areas already in a sun-cascade shadow further.

#### Scenario: Shadow inside a shadow
- **WHEN** a pebble lies in the shadow of a wall
- **THEN** the area around the pebble is not darker than the wall's shadow
