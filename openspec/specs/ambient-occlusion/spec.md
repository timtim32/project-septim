# ambient-occlusion Specification

## Purpose
Darkens creases, corners and contact areas of the rendered world so objects sit on the ground, with settings the
player can tune or turn off.

## Requirements

### Requirement: Occlusion darkens the world scene
The renderer SHALL darken world pixels in proportion to how much nearby geometry occludes them, judged from the world
depth buffer, before the first-person view and the interface are drawn.

#### Scenario: Corner of a room
- **WHEN** the camera looks at the corner where an interior wall meets the floor with strength above 0
- **THEN** the pixels near the corner are darker than with strength 0, and the open wall and floor are unchanged

#### Scenario: First person and interface untouched
- **WHEN** ambient occlusion is on and the player's weapon and the HUD are on screen
- **THEN** the weapon, hands and HUD are drawn without occlusion darkening

### Requirement: Sky and distance are not darkened
Ambient occlusion SHALL leave the sky untouched and SHALL fade out between the fade start and the fade distance, so
distant terrain is not darkened.

#### Scenario: Looking at the horizon
- **WHEN** the camera looks at the sky and terrain beyond the fade distance
- **THEN** those pixels are identical to the image with ambient occlusion off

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

### Requirement: Unsupported configurations skip cleanly
When the world depth cannot be sampled (MSAA on) or the pass cannot be created, the renderer SHALL skip ambient
occlusion without errors and report the reason in the debug overlay.

#### Scenario: MSAA enabled
- **WHEN** iMultiSample is above 0
- **THEN** the game renders normally without occlusion and the overlay status names multisampling as the reason

### Requirement: Cost limit
At native 3024×1834 on the target Mac with quality high, the occlusion pass SHALL take at most 1.5 ms GPU on average in the City Isle and Vilverin benchmark scenes.

#### Scenario: Interior benchmark
- **WHEN** the Vilverin benchmark runs with strength 145 and quality high
- **THEN** the ambient-occlusion column of VkProfile.csv averages 1.5 ms or less
