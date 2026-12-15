# sun-shadows Specification

## Purpose

Adds shadows cast by the sun from the world's geometry in exterior cells, while keeping the game's colours.

## Requirements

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

### Requirement: Only sunlight is shadowed
Shadowed areas SHALL keep the ambient and point-light contribution, so they show the weather's ambient colour rather than black.

#### Scenario: Shadow under a tree
- **WHEN** a torch-carrying NPC stands in a tree's shadow at dusk
- **THEN** the area is darker than the sunlit ground but still shows the ambient colour and the torchlight

### Requirement: Stable shadows
Shadow edges SHALL not shimmer or crawl when the camera moves or turns, and SHALL change only in small, cross-faded steps as the sun moves.

#### Scenario: Walking past a building
- **WHEN** the player walks along a building at noon
- **THEN** the building's shadow edge stays still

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

### Requirement: Settings and off state
Quality (0 = off), shadow distance, softness and a cascade debug view SHALL be live and persist; quality 0 SHALL render the original image and record no cascade passes.

#### Scenario: Off
- **WHEN** quality is 0
- **THEN** the image matches a build without this change, including actor and canopy shadows

### Requirement: Preset cost
At City Isle 13:00 in clear weather on the user's window, with the sky ambient at strength 0, sun shadows on High SHALL add at most 1.5 ms of GPU time per frame over quality 0, and Ultra at most 2.5 ms, without a visible change to the shadows compared with the build before this requirement.

#### Scenario: High on the pier
- **WHEN** the harness switches quality between 0 and High at City Isle 13:00 within one run
- **THEN** the GPU time per frame differs by at most 1.5 ms between the two windows

#### Scenario: Same shadows
- **WHEN** a shot on High is compared with the same shot from the build before this requirement
- **THEN** shadow edges at the rock bases and the pier posts are in the same places and equally soft
