# Spec Delta

## Purpose

Blurs the world image along the camera's motion between frames, as an optional effect.

## ADDED Requirements

### Requirement: Blur follows camera motion
With strength above 0 the renderer SHALL blur world pixels along their screen motion since the previous frame, scaled by strength and normalised to the frame time.

#### Scenario: Fast turn
- **WHEN** the camera turns quickly
- **THEN** the scene is blurred horizontally in proportion to the speed

#### Scenario: Standing still
- **WHEN** the camera does not move
- **THEN** the image is unchanged

### Requirement: First person and HUD sharp
First-person and interface pixels SHALL not be blurred.

#### Scenario: Weapon while turning
- **WHEN** the camera turns with a weapon drawn
- **THEN** the weapon stays sharp

### Requirement: No blur across cuts
After a teleport, load or camera cut the first frame SHALL not be blurred.

#### Scenario: Fast travel
- **WHEN** the player fast travels
- **THEN** the first frame at the destination is sharp

### Requirement: Off by default
Strength SHALL default to 0 (off, no GPU work) and be live in the overlay and persist.

#### Scenario: Default
- **WHEN** a new ini is used
- **THEN** no motion blur pass is recorded
