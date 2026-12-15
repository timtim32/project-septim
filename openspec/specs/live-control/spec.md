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
