# Spec Delta

## Purpose

Adds light scattered in the air, shadowed by the world and coloured by the current weather.

## ADDED Requirements

### Requirement: Shadowed light shafts
With volumetric lighting on in a daytime exterior, sunlight scattered in the air SHALL be blocked where the sun cascades are in shadow, so shafts of light appear between occluders regardless of whether the sun is on screen.

#### Scenario: Forest with the sun behind
- **WHEN** the camera looks into the Great Forest on a clear morning with the sun behind it
- **THEN** lit shafts of air run between the shadows of the trees

### Requirement: Weather palette and fog wall
The scattering colour SHALL follow the weather's fog and sun colours, and the image at or beyond the weather's fog-far distance SHALL match the image with volumetric lighting off.

#### Scenario: Sunset
- **WHEN** the sun is low and orange
- **THEN** the lit air is orange and the distant fog wall is unchanged

### Requirement: Stable over time
The effect SHALL not show visible banding or trails when the camera turns or moves.

#### Scenario: Quick turn
- **WHEN** the player turns the camera quickly in mist
- **THEN** no streaks of old light remain behind objects

### Requirement: No doubled effects
While volumetric lighting is on, the analytic height fog pass and the screen-space sun shafts SHALL not also run.

#### Scenario: All on
- **WHEN** height fog, sun shafts and volumetric lighting are all enabled
- **THEN** only the volumetric passes are recorded

### Requirement: Settings, cost and off state
Quality (0 = off), density, scattering strength, sun anisotropy, local light strength and a debug view SHALL be live and persist; quality 0 SHALL record no volume passes; at Ultra on the target Mac at native resolution the passes SHALL average at most 1.5 ms GPU in the Great Forest benchmark scene.

#### Scenario: Off
- **WHEN** quality is 0
- **THEN** the image matches a build without this change
