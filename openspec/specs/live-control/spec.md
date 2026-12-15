# live-control Specification

## Purpose
Lets the agent (and scripts) talk to a running development build of the game: ask its state, change settings, run
console commands, place the camera and take shots while the game keeps running, in short runs the user can watch.

## Requirements

### Requirement: Set replies once the value is drawn
`vibctl set` SHALL reply only after a frame that uses the new value has been drawn, including any shader, pipeline or
resource the value causes to be built (bounded at 1 s), and the reply SHALL name that frame. A screenshot requested
right after the reply SHALL show the new value's effect.

#### Scenario: Set then shot
- **WHEN** `vibctl set Display:iSunShadowQuality 0` is followed directly by `vibctl shot`
- **THEN** the shot has no sun shadows, and the set reply's applied frame is not later than the shot's frame

### Requirement: Active state of a setting
`vibctl get` and `vibctl set` SHALL report whether the setting currently has an effect and, when it does not, which
dependency is missing (for example `active: false, needs: HDR`). The status line SHALL name the missing dependency
after a `set`.

#### Scenario: Bloom without HDR
- **WHEN** HDR is off and `vibctl set Display:iBloomIntensity 80` is run
- **THEN** the value is stored, the reply says it is inactive and needs HDR, and the status line says so

### Requirement: List of setting rows
`vibctl rows` SHALL list every overlay setting row of the running game with its section, label, `Section:Key` name,
kind, range or choice names, current value and active state.

#### Scenario: Rows after reaching the world
- **WHEN** `vibctl rows` is run in the world
- **THEN** it lists every slider, checkbox and choice row the overlay shows, each with a name `vibctl get` accepts

### Requirement: Console commands on a reference
`vibctl console --ref REF "COMMAND"` SHALL run the command with that reference as its calling reference, so
reference functions such as `moveto`, `setpos` and `getpos` act on it. REF takes the same forms as the world-control
commands. An unknown or unloaded REF SHALL fail without running the command.

#### Scenario: Move an NPC to the player
- **WHEN** `vibctl console --ref <NPC> "moveto player"` is run with the NPC in a loaded cell
- **THEN** the command succeeds, and `vibctl ref <NPC>` reports a position next to the player's

#### Scenario: Unknown reference
- **WHEN** `vibctl console --ref 12345678 "getpos x"` is run and no such reference exists
- **THEN** the command fails saying so, and nothing runs

### Requirement: Selected reference carries over
`vibctl console` without `--ref` SHALL run the command with the console's selected reference, as the game's own
console does, so a reference picked with `prid` in one call is used by the next. The harness's timed console
commands SHALL keep running with no calling reference.

#### Scenario: prid then getpos
- **WHEN** `vibctl console "prid <NPC>"` is followed by `vibctl console "getpos x"`
- **THEN** the second reply prints the NPC's x, the same value `vibctl console --ref <NPC> "getpos x"` prints

### Requirement: Marks in another worldspace
`vibctl mark NAME` and `vibctl start --mark NAME` SHALL reach a world mark in a worldspace the player is not in by
loading the mark's cell in that worldspace as `coc` does, then placing the player and camera as for a mark in the
current worldspace. The mark SHALL be reached within 30 s of the command, or the command SHALL fail with a timeout.

#### Scenario: Market District from City Isle
- **WHEN** `vibctl start --mark ICMarketDistrict-130024` is run with the newest save (Save 9) at City Isle
- **THEN** within 30 s `vibctl state` reports worldspace ICMarketDistrict, the player at the mark's position and
  heading (within 1 unit and 1 degree), and the mark's hour
