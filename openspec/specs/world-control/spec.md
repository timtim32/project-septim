# world-control Specification

## Purpose
Lets the agent set up a scene in a running development build and keep it still: move references and the player,
freeze single actors in place, and read reference positions as numbers, so render checks see the same scene every time.

## Requirements

### Requirement: References by form ID, player or crosshair
World-control commands SHALL take a reference as a form ID in hex, `player`, or `crosshair` (the reference the HUD
names under the crosshair). An unknown form ID, a form that is not a reference, a reference outside the loaded cells,
or `crosshair` with nothing under it SHALL fail with that reason and change nothing.

#### Scenario: Crosshair reference
- **WHEN** the player looks at an NPC the HUD names and `vibctl ref crosshair` is run
- **THEN** the reply names that NPC's form ID and base object

#### Scenario: Not a reference
- **WHEN** `vibctl freeze` is given the form ID of a base object
- **THEN** the command fails saying the form is not a reference, and nothing is frozen

### Requirement: Move a reference to coordinates
`vibctl move REF x y z [heading]` SHALL put the reference at that position in the player's current worldspace or
interior, with that heading when given. When the position is in another loaded cell, the reference SHALL belong to
that cell afterwards. The reply SHALL give the reference's new position and heading.

#### Scenario: NPC to coordinates
- **WHEN** `vibctl move <NPC> 100 200 300 90` is run with the NPC in a loaded cell
- **THEN** `vibctl ref <NPC>` reports x 100, y 200, z 300 and heading 90 (within 1 unit and 1 degree) until the NPC
  moves on its own

#### Scenario: Player to coordinates
- **WHEN** `vibctl move player x y z heading` is run
- **THEN** `vibctl state` reports the player at that position and heading

### Requirement: Move a reference to the player, a mark or the crosshair
`vibctl move REF --to player|mark NAME|crosshair` SHALL put the reference at the player's position and heading, at
the mark's position and heading, or on the first surface the camera's centre ray hits, facing the camera. A mark in
another worldspace or interior, or a ray that hits nothing within 10000 units, SHALL fail and move nothing.

#### Scenario: Back to the mark
- **WHEN** an NPC walked away from the spot of mark `ICMarketDistrict-130024` and `vibctl move <NPC> --to mark
  ICMarketDistrict-130024` is run in that worldspace
- **THEN** `vibctl ref <NPC>` reports the mark's position and heading

#### Scenario: Under the crosshair
- **WHEN** the free camera looks at the ground and `vibctl move <NPC> --to crosshair` is run
- **THEN** the reply gives the hit point, and `vibctl ref <NPC>` reports that position (within 1 unit) with a
  heading facing the camera

### Requirement: Freeze an actor
`vibctl freeze REF` SHALL stop the actor's AI, movement and animation, so it holds its current position and pose
while the game keeps running. It SHALL fail for a reference that is not an actor and for the player. Freezing a frozen
actor SHALL succeed and change nothing.

#### Scenario: NPC holds still
- **WHEN** `vibctl freeze <NPC>` is run on a walking NPC and `vibctl ref <NPC>` is run twice 2 s apart
- **THEN** both replies give the same position and head-bone position (within 0.5 units)

#### Scenario: Not an actor
- **WHEN** `vibctl freeze` is given a door or a chair reference
- **THEN** the command fails saying the reference is not an actor

### Requirement: Unfreeze actors
`vibctl unfreeze REF` SHALL restore the actor's processing to what it was before vibctl froze it. `vibctl unfreeze
all` SHALL do so for every actor vibctl froze, and SHALL leave the world hold (`freeze world`) as it is. The reply
SHALL list the actors released.

#### Scenario: NPC walks again
- **WHEN** a frozen NPC that was walking is released with `vibctl unfreeze <NPC>`
- **THEN** within 5 s `vibctl ref <NPC>` reports a different position

#### Scenario: Unfreeze all
- **WHEN** two NPCs are frozen and `vibctl unfreeze all` is run
- **THEN** the reply lists both, and `vibctl ref` reports neither as frozen

#### Scenario: Unfreeze all leaves the world held
- **WHEN** the world is held with `vibctl freeze world` and `vibctl unfreeze all` is run
- **THEN** `vibctl state` still reports `world_frozen: true`

### Requirement: Frozen actors never reach a save
While actors are frozen by vibctl, a save SHALL store them with their processing as it was before the freeze, and
they SHALL stay frozen in the running game after the save. `vibctl quit` and the run's time limit SHALL release them before the
game quits.

#### Scenario: Save while frozen
- **WHEN** an NPC is frozen, the game is saved, and that save is loaded in a new run
- **THEN** the NPC moves and is not reported as frozen, while in the first run it stayed frozen after the save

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
