## MODIFIED Requirements

### Requirement: World geometry casts sun shadows
In exteriors during the day with sun shadows on, terrain, buildings, statics, trees and actors SHALL cast shadows from the sun onto every surface the sun lights, in the direction away from the sun.

#### Scenario: City wall in the afternoon
- **WHEN** the camera looks at the Imperial City wall at 16:00 in clear weather
- **THEN** the wall casts a shadow on the ground on the side away from the sun

#### Scenario: Moving sun
- **WHEN** the game hour advances by two hours
- **THEN** the shadows have turned and lengthened with the sun

#### Scenario: Cobblestone street
- **WHEN** the player stands on the street in front of the Merchant's Inn in the Market District at noon
- **THEN** the buildings' shadows run across the cobblestones as they do across the sidewalks next to them

#### Scenario: Faces, parallax walls and leaves
- **WHEN** an NPC, a parallax wall and a tree stand in a building's shadow at noon
- **THEN** the NPC's face and hair, the wall and the tree's leaves are as dark as the shadowed ground next to them
