# Spec Delta

## Purpose

Keeps ambient occlusion's look and settings while making it cheap enough to leave room for other lighting work.

## ADDED Requirements

### Requirement: Cost limit
At native 3024×1834 on the target Mac with quality high, the occlusion pass SHALL take at most 1.5 ms GPU on average in the City Isle and Vilverin benchmark scenes.

#### Scenario: Interior benchmark
- **WHEN** the Vilverin benchmark runs with strength 145 and quality high
- **THEN** the ambient-occlusion column of VkProfile.csv averages 1.5 ms or less

## MODIFIED Requirements

### Requirement: Settings in the ini, the Video menu and the overlay
Strength (percent, 0 turns the pass off), radius (world units), fade distance (world units), quality (low, medium,
high) and a debug view SHALL be `[Display]` ini settings, applied from the next frame when changed in the Video menu
or the debug overlay, and kept on exit.

#### Scenario: Turning it off
- **WHEN** strength is set to 0 in the Video menu
- **THEN** the next frame has no occlusion and the pass does no GPU work

#### Scenario: Debug view
- **WHEN** the debug view is enabled
- **THEN** the world area of the screen shows the occlusion term in grey scale instead of the scene

#### Scenario: Quality
- **WHEN** quality is lowered from high to low
- **THEN** the occlusion still darkens corners and the pass costs less GPU time
