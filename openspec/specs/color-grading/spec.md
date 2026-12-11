# color-grading Specification

## Purpose
Lets the player adjust the color and tone of the rendered world, by sliders or by a lookup table, without affecting the interface.

## Requirements

### Requirement: Neutral defaults
With every grading control at its default and no LUT, the grading pass SHALL leave the image unchanged and do no GPU work.

#### Scenario: Defaults
- **WHEN** a new ini is used
- **THEN** the image is identical to a build without color grading

### Requirement: Slider controls
Contrast, saturation, vibrance, temperature, tint, lift, gamma and gain SHALL each change the world image live from the overlay and persist in the ini.

#### Scenario: Vibrance
- **WHEN** vibrance is raised
- **THEN** low-saturation colours gain saturation more than already saturated ones

### Requirement: LUT looks
A PNG LUT strip named by sColorLUT SHALL be applied with trilinear lookup and blended by the LUT amount; a missing or malformed file SHALL be logged and ignored.

#### Scenario: Identity LUT
- **WHEN** the identity LUT is loaded at amount 100
- **THEN** the image is unchanged within one code value

#### Scenario: Bad file
- **WHEN** sColorLUT names a file that does not exist
- **THEN** the game runs without the LUT and the overlay shows why

### Requirement: Interface excluded
Grading SHALL not change the interface.

#### Scenario: Strong grade
- **WHEN** saturation is 0 (grey scale)
- **THEN** the HUD and menus keep their colours
