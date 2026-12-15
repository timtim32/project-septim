# frame-freeze Specification

## Purpose
Holds the world still in a running development build (`vibctl freeze world`) while the game keeps drawing: game
time, the sun, weather, AI, physics, animation and the renderer's own per-frame inputs stand still, so a frame can be
measured again and again and compared with a setting changed.

## Requirements

### Requirement: Hold the world
`vibctl freeze world` SHALL hold the world still while the game keeps rendering: game time and the sun, weather
transitions, AI and the player, physics, animation, particles, wind, SpeedTree, and the shader time of water, sky
and grass. Freezing a held world SHALL succeed and change nothing. The reply SHALL give `world_frozen` and the frame
the hold took effect.

#### Scenario: Sun stands still
- **WHEN** the world is held and `vibctl state` is run twice 10 s apart
- **THEN** both replies give the same game hour

### Requirement: Held frames are identical
While the world is held, FaceGen animation, the water's time, the film-grain seed, the volumetric fog's jitter and HDR
eye adaptation SHALL also stand still, and shadow maps drawn on a cadence SHALL be redrawn every frame, so every drawn
frame is the same in every probe buffer except pixels that flicker on their own (contact shadows), which SHALL stay
below 0.1% of the screen.

#### Scenario: Frozen frame is identical
- **WHEN** at City Isle at 13:00 `vibctl freeze world` is run and then `temporal full final --frames 60` and
  `temporal full world --frames 60`
- **THEN** both report less than 0.1% of the pixels changed, none of them over water, and `depth` reports none

### Requirement: Camera free while held
While the world is held the camera SHALL stay where it is and still follow `cam`, `focus` and `mark`.

#### Scenario: Camera still moves
- **WHEN** the world is held and `vibctl cam` puts the camera at a new position
- **THEN** the next `probe` reads the frame from that position, and the world in it is still held

### Requirement: Release the world
`vibctl unfreeze world` SHALL release the hold so the world continues from where it stood, with no jump in game time,
shader time or FaceGen time. Releasing a world that is not held SHALL succeed and change nothing.

#### Scenario: Time continues
- **WHEN** the world was held for 60 s and `vibctl unfreeze world` is run
- **THEN** the game hour continues from the value it had while held, NPCs move again within 5 s, and no validation or
  warning event is logged

### Requirement: Hold is visible and ends at a load
While the world is held, `vibctl state` SHALL report `world_frozen: true` and the status line SHALL show it. A load
(a save load, or a cell change through a load screen) SHALL release the hold and log an event saying so. The hold
SHALL NOT be stored in a save.

#### Scenario: Load releases
- **WHEN** the world is held and `vibctl mark` moves the player to a mark in another worldspace
- **THEN** the events list the hold released at the load, and `vibctl state` reports `world_frozen: false`

### Requirement: Actor freezes are separate
The world hold and the actor freezes of world-control SHALL be independent: `freeze world` SHALL NOT change any
actor's processing, and releasing the world SHALL leave frozen actors frozen.

#### Scenario: Frozen actor stays frozen
- **WHEN** an NPC is frozen with `vibctl freeze <NPC>`, the world is held and then released
- **THEN** `vibctl ref <NPC>` still reports it frozen and it does not move
