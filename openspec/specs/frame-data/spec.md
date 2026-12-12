# frame-data Specification

## Purpose
Gives rendering effects one consistent source for the camera, sun, weather and depth data of the current frame.

## Requirements
### Requirement: Frame data each frame
Before world effects run, the renderer SHALL have the current and previous camera matrices, the sun direction and colour, the weather's sky, ambient and fog colours, the fog distances, the game hour, the interior flag and the water height of the current frame.

#### Scenario: Sun over the day
- **WHEN** the game hour advances from 6 to 18 in an exterior
- **THEN** the sun direction in the frame data follows the visible sun

#### Scenario: Interior
- **WHEN** the player enters an interior cell
- **THEN** the interior flag is set and the colours are the cell's lighting colours

### Requirement: Depth pyramid on demand
When an enabled effect requests it, the renderer SHALL build linear depth and minimum and maximum depth levels of the world depth before the first-person view is drawn, and SHALL do no pyramid work when no effect requests it.

#### Scenario: No consumers
- **WHEN** every effect that uses the pyramid is off
- **THEN** no pyramid pass is recorded

#### Scenario: Debug view
- **WHEN** the pyramid debug view is on
- **THEN** the selected level shows near geometry dark and distant geometry bright, without the first-person weapon
