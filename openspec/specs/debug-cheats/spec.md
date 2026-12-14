# debug-cheats Specification

## Purpose
Buttons in the F10 overlay that move the player to named viewpoints, set the time of day and the weather, and flip the
console's player, camera and render toggles, so render features can be compared without typing console commands.

## Requirements

### Requirement: Teleport presets
The overlay's Cheats tab SHALL show one button per named viewpoint. A viewpoint is either a spot in the Tamriel
worldspace (position, heading, pitch), reached from anywhere, or a cell reached as with `coc`, optionally with a
heading. Viewpoints SHALL be listed in one table in the source, one entry per viewpoint.

#### Scenario: Pier viewpoint
- **WHEN** the player is on City Isle and clicks *Pier*
- **THEN** the player stands at 47450 82946 199 facing heading 71, looking out over Lake Rumare

#### Scenario: Height is kept
- **WHEN** the player clicks *Sunset glint*
- **THEN** the player floats at 47450 85500 300 above the water, not on the lake bed

#### Scenario: From an interior
- **WHEN** the player is inside a building and clicks *Pier*
- **THEN** the player is moved out to the pier on City Isle with the pier's heading

#### Scenario: Cell viewpoint
- **WHEN** the player clicks *Weye shore*
- **THEN** the player is moved to the Weye exterior, as `coc WeyeExterior` does, and faces heading 90

#### Scenario: Start presets
- **WHEN** the overlay's Cheats tab is open
- **THEN** its Teleport section shows *Pier*, *Sunset glint*, *Cell border*, *Market District*, *Great Forest*,
  *Jerall vista*, *Weye shore*, *Vilverin*, *Anvil castle hall* and *Oblivion plane*

### Requirement: Presets set collision explicitly
Each teleport preset SHALL say whether no-collision fly is on or off, and clicking it SHALL leave collision in that state
whatever it was before, so a fly preset followed by a walking preset puts the player back on their feet.

#### Scenario: Fly then walk
- **WHEN** the player clicks *Sunset glint* and then *Pier*
- **THEN** after *Sunset glint* collision is off, and after *Pier* collision is on

#### Scenario: Fly twice
- **WHEN** the player clicks *Sunset glint* twice
- **THEN** collision is still off after the second click

### Requirement: Time of day buttons
The overlay SHALL offer buttons that set the game hour to 0, 3, 6, 9, 13, 15, 18, 20 and 23, a button that sets the
time scale to 1 so the clock nearly stands still, and one that sets it back to the game's default of 30.

#### Scenario: Dusk and hold
- **WHEN** the player clicks 18:00 and then Time scale 1
- **THEN** the sky shows dusk, and after one real minute the game clock has moved about one game minute (not the
  default thirty)

### Requirement: Weather buttons
The overlay SHALL offer buttons that force the weathers Clear, Cloudy, Overcast, Fog, Rain, Storm and Snow, with the same
effect as the console's force-weather command.

#### Scenario: Rain then clear
- **WHEN** the player clicks Rain and then Clear
- **THEN** it rains right after the first click, without a slow blend, and the sky is clear right after the second

### Requirement: Console toggles
The overlay SHALL offer checkboxes for the console toggles God mode, Collision, Free camera, HUD, AI and Combat AI, and
for the render toggles Grass, Trees, Leaves, Sky, Water, Distant land, Wireframe and Occlusion. Each checkbox SHALL show
whether the feature is on, and a click SHALL flip it as typing the console command does.

#### Scenario: God mode state
- **WHEN** the player opens the Cheats tab with god mode off and clicks God mode
- **THEN** the God mode box is empty before the click and ticked after it, and `tgm` in the console clears it again

#### Scenario: Collision follows the teleports
- **WHEN** the player clicks *Sunset glint*
- **THEN** the Collision box is empty (no-collision fly), and after *Pier* it is ticked

#### Scenario: Hide the HUD for a comparison shot
- **WHEN** the player clicks HUD, closes the overlay, and later clicks HUD again
- **THEN** the game's HUD is hidden and the box empty after the first click, and both are back after the second

#### Scenario: Water off
- **WHEN** the player clicks Water at Lake Rumare
- **THEN** the lake's water is no longer drawn, and a second click brings it back

### Requirement: Only acts in the world
A button SHALL do nothing when no game world is loaded (main menu, loading screen), and SHALL NOT crash the game.

#### Scenario: Click at the main menu
- **WHEN** the player opens F10 at the main menu and clicks *Pier* or Rain
- **THEN** nothing happens and the game keeps running
