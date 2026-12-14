# volumetric-lighting Specification

## Purpose

Adds light scattered in the air, shadowed by the world and coloured by the current weather.

## Requirements
### Requirement: Sky behind the volume
With volumetric lighting on in an exterior, each sky pixel SHALL be attenuated and lit by the volume's integrated transmittance and in-scattered light at the volume's far end, and beyond it by the height layer in the weather's fog colour up to the fog-far distance, with the optical depth scaled by the height fog's sky share. This replaces the fog-wall rule for sky pixels; geometry keeps it.

#### Scenario: Layer above the hills
- **WHEN** volumetric lighting is on at City Isle at dawn in clear weather, with the falloff high enough that the ridge is hazed, and the sky share at 100%
- **THEN** the tree line on the ridge shows no hard edge between the hazed trees and the sky behind them

#### Scenario: Rain
- **WHEN** volumetric lighting is on at City Isle in rain, with the falloff high enough that the layer reaches above the ridge, and the sky share at 100%
- **THEN** the ridge beyond the weather's fog wall shows no hard edge against the sky behind it

#### Scenario: Sky share 0
- **WHEN** the height fog's sky share is 0
- **THEN** sky pixels equal the image with volumetric lighting off

#### Scenario: Sun glow
- **WHEN** the camera faces the low sun at dawn with volumetric lighting on
- **THEN** the sky around the sun keeps its glow and does not turn darker or purple
