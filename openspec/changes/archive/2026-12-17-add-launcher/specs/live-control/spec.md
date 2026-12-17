# Spec Delta

## ADDED Requirements

### Requirement: Launcher in a run
In a run with `VIBLIVION_LAUNCHER=1`, vibctl SHALL be able to read the launcher's state (the open tab, the focused
row, the rows and their values) and to click, key and pad into it. `vibctl wait launcher` SHALL wait until it shows.

#### Scenario: Driving the launcher
- **WHEN** a check starts a run with `VIBLIVION_LAUNCHER=1`, turns Knights off and presses Play
- **THEN** `vibctl state` names the launcher, then the main menu, and Knights.esp is not loaded

### Requirement: Runs survive a restart into the launcher
When the main menu's Launcher button restarts the game, the run SHALL go on with the same run folder, lock and time
limit, and vibctl SHALL connect to the restarted process.

#### Scenario: Restart in a run
- **WHEN** a check clicks Launcher in the main menu and confirms
- **THEN** `vibctl wait launcher` returns once the launcher shows in the restarted process
