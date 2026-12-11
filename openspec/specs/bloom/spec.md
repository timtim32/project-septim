# bloom Specification

## Purpose
Controls the glow around bright parts of the HDR image, with a selectable smoother bloom.

## Requirements

### Requirement: Original preserved
Bloom mode 0 SHALL produce the game's original bloom.

#### Scenario: Mode 0
- **WHEN** iBloom is 0
- **THEN** the image matches a build without this change

### Requirement: Wide smooth glow
Mode 1 SHALL produce a glow that falls off smoothly over a radius set by the player, without blocky artefacts, around pixels above the threshold.

#### Scenario: Torch at night
- **WHEN** mode 1 is on and a torch is in view at night
- **THEN** the torch has a round soft halo

### Requirement: Settings
Intensity, threshold and radius SHALL be live in the overlay and persist.

#### Scenario: Threshold
- **WHEN** the threshold is raised
- **THEN** fewer pixels contribute and the daytime image is less hazy
