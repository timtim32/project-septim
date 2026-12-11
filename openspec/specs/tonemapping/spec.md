# tonemapping Specification

## Purpose
Maps the high-dynamic-range world image to the display with a selectable tone curve, keeping highlight detail.

## Requirements

### Requirement: Original operator preserved
Tonemap mode 0 SHALL produce the same image as the game before this change.

#### Scenario: Mode 0
- **WHEN** HDR is on and iTonemap is 0
- **THEN** the image matches a build without this change

### Requirement: Filmic curves
Modes 1 and 2 SHALL map scene luminance with the ACES and AgX curves respectively, after the game's eye adaptation and bloom, so highlights roll off instead of clipping.

#### Scenario: Sunset sky
- **WHEN** iTonemap is 1 or 2 and the camera faces the setting sun
- **THEN** clouds near the sun keep visible gradation where mode 0 shows flat white

#### Scenario: Dark interior
- **WHEN** iTonemap is 1 or 2 in a dim interior such as Vilverin
- **THEN** shadows and dark midtones match mode 0, so interiors do not get darker

### Requirement: Exposure and white point
Exposure bias (stops) and white point SHALL be adjustable live in the overlay and persist in the ini.

#### Scenario: Exposure
- **WHEN** exposure bias is raised by one stop
- **THEN** the image brightens without changing the adaptation speed

### Requirement: HDR only
With HDR off the tonemap settings SHALL have no effect.

#### Scenario: Bloom mode
- **WHEN** the Video menu has Bloom selected instead of HDR
- **THEN** changing iTonemap changes nothing
