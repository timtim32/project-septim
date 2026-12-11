# Spec Delta

## Purpose

Adds short shadows from the sun for small details that the game's shadow maps miss.

## ADDED Requirements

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

### Requirement: Settings
Strength (0 = off), length and thickness SHALL be live and persist; it SHALL not run at night, indoors or at strength 0.

#### Scenario: Night
- **WHEN** it is midnight
- **THEN** no contact shadow pass is recorded
