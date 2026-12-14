## MODIFIED Requirements

### Requirement: No double shadows
With sun shadows on in an exterior, an actor SHALL cast one sun shadow and trees SHALL not also stamp the canopy mask; interiors SHALL keep the original actor shadows while point-light shadows are off. With point-light shadows on, actors SHALL cast into the point-light shadows instead, and the original projected actor shadows SHALL be off indoors and outdoors.

#### Scenario: NPC in the market
- **WHEN** an NPC walks through the Market District at noon
- **THEN** it casts exactly one shadow

#### Scenario: Interior with point-light shadows off
- **WHEN** point-light shadows are off and the player walks past a torch in Vilverin
- **THEN** the player casts the original projected actor shadow

#### Scenario: Interior with point-light shadows on
- **WHEN** point-light shadows are on and the player walks past a torch in Vilverin
- **THEN** the player casts one shadow from that torch, from the point-light shadows, and no projected actor shadow
