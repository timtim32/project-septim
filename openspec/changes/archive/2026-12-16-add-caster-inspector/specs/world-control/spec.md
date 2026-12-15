# Spec Delta

## MODIFIED Requirements

### Requirement: Reference query
`vibctl ref REF|crosshair|pick X Y` SHALL report the reference's form ID, editor ID, base object and name, position,
heading, cell or worldspace, whether it is disabled, its model path, world bounds, whether it is a LOD/VWD object and
its parent root, and for an actor whether its processing is on and whether vibctl froze it. For a reference with a
skeleton it SHALL also report the head bone's world position. `crosshair` and `pick X Y` SHALL resolve the reference
whose draw wrote the pixel.

#### Scenario: Head bone moves with animation
- **WHEN** `vibctl ref <NPC>` is run twice 1 s apart on an NPC that stands in place playing an idle
- **THEN** both replies give the same position, and the head-bone positions differ

#### Scenario: Reference under a pixel
- **WHEN** `vibctl ref pick X Y` is run on a pixel of a building at City Isle
- **THEN** the reply names that building's reference with its model path, and `pick X Y` names the same reference

### Requirement: Nearby references
`vibctl refs [--radius R] [--all]` SHALL list the actors in loaded cells within R units of the camera (default 2000),
nearest first, each with form ID, editor ID, base object, name, distance and frozen state. With `--all` it SHALL list
every enabled reference in that radius, with its model path and LOD/VWD flag.

#### Scenario: Find an NPC's form ID
- **WHEN** `vibctl refs` is run at City Isle with an NPC in view
- **THEN** that NPC is listed with a form ID that `vibctl ref` accepts and with its distance from the camera

#### Scenario: Find a wall by its model
- **WHEN** `vibctl refs --all` is run in the Market District
- **THEN** the city wall pieces are listed with their model paths
