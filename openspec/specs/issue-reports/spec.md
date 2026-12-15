# issue-reports Specification

## Purpose
Turns a rendering problem seen while playing into a saved, reproducible case with one keypress.

## Requirements

### Requirement: Report hotkey and button
Shift+F10 and a Report issue button in the F10 overlay SHALL save a bundle in `Viblivion-reports/<time>-<cell>/` in
the user folder when a world is loaded, and the game SHALL show a short note naming the folder. In the main menu and
during a load they SHALL do nothing.

#### Scenario: Report in the world
- **WHEN** Shift+F10 is pressed in the Market District
- **THEN** a bundle folder appears and the note names it

#### Scenario: Report outside the world
- **WHEN** Shift+F10 is pressed in the main menu or during a loading screen
- **THEN** no bundle is written and the game keeps running

### Requirement: Bundle contents
A bundle SHALL hold a save of the current game, the camera mark with hour and weather, every render setting that
differs from its default, the crosshair `pick` result and the caster answers for its reference when those commands
exist, the last events and RHI.log lines, and one screenshot without the overlay. The save SHALL not stay in the
user's Saves folder.

#### Scenario: Saves list unchanged
- **WHEN** a report is made
- **THEN** the bundle holds the save and the Saves folder has the same files as before

### Requirement: Reproduction check
Each bundle SHALL hold `repro.chk`, a check file that starts from the bundle's save with its settings, puts the camera
at the mark with its hour and weather, holds the world and probes the crosshair.

#### Scenario: Reproduce a report
- **WHEN** `vibctl check <bundle>/repro.chk` is run
- **THEN** the run reaches the same cell, camera and hour, and `pick` at the crosshair names the same draw as the
  bundle's own pick

### Requirement: Runs from reports
`vibctl reports` SHALL list the bundles of the user folder and the run folders, newest first, and `vibctl start
--report NAME` SHALL start a run from one.

#### Scenario: Start from a report
- **WHEN** `vibctl start --report <name>` is run
- **THEN** `state` matches the bundle's cell, camera and hour
