# lens-effects Specification

## Purpose
Adds optional lens-style effects (vignette, film grain, chromatic aberration) to the rendered world.

## Requirements

### Requirement: Independent effects
Vignette, film grain and chromatic aberration SHALL each be adjustable from 0 (off) in the overlay and persist in the ini.

#### Scenario: Only grain
- **WHEN** film grain is 30 and the others are 0
- **THEN** the image shows moving grain and no vignette or fringes

### Requirement: Off costs nothing
With all three at 0 the pass SHALL not run.

#### Scenario: All off
- **WHEN** all lens settings are 0
- **THEN** no lens pass is recorded

### Requirement: Last in the stage
Lens effects SHALL run after sharpening so grain is not sharpened.

#### Scenario: Grain and sharpen
- **WHEN** film grain and sharpening are on
- **THEN** grain looks the same as with sharpening off
