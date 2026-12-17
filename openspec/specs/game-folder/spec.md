# game-folder Specification

## Purpose
Finding the Oblivion install the release runs on, and the per-machine launcher folder where the launcher keeps its
settings, mods and profiles.

## Requirements

### Requirement: Launcher folder
The launcher SHALL keep `launcher.ini`, `Mods/`, `Profiles/` and `Removed/` in one per-machine folder:
- macOS: `~/Library/Application Support/viblivion/`;
- Linux and the Steam Deck: `$XDG_DATA_HOME/viblivion/`;
- Windows: `%APPDATA%\viblivion\`.

`launcher.ini` SHALL hold the game folder, the active profile and the update-check settings. In a development run
with `VIBLIVION_LAUNCHER=1`, the launcher folder SHALL be inside the run's user folder.

#### Scenario: First start
- **WHEN** the game starts and there is no launcher folder
- **THEN** the folder is made with a `launcher.ini` naming the Default profile and the game folder in use

### Requirement: Finding the game folder
The game SHALL use, in this order:
1. the working folder when it holds `Data/`;
2. the binary's folder when it holds `Data/`;
3. the game folder in `launcher.ini` when it still holds `Data/Oblivion.esm`;
4. the first known install place that holds `Data/Oblivion.esm`.

A folder found in steps 3 or 4 SHALL be remembered in `launcher.ini`.

#### Scenario: Release next to the game
- **WHEN** the release is unpacked into the Oblivion folder
- **THEN** the game starts from there without asking, as before

#### Scenario: Release elsewhere, Steam install present
- **WHEN** the binary sits outside the game folder and a Steam library has Oblivion
- **THEN** the game uses that install and writes it to `launcher.ini`

### Requirement: Known install places
The known install places SHALL be:
- the Steam libraries listed in libraryfolders.vdf (GOTY 22330 and GOTY Deluxe 900883);
- GOG's default folders;
- on macOS, the Program Files of the CrossOver and Whisky bottles.

#### Scenario: GOG install
- **WHEN** the binary sits outside the game folder and GOG's default folder holds Oblivion
- **THEN** the game uses that install and writes it to `launcher.ini`

### Requirement: Asking for the game folder
When no step finds a game folder, the launcher SHALL show its game-folder screen and not allow Play. The screen
lists the folders it looked in, accepts a typed or pasted path, and checks for `Data/Oblivion.esm`. A gamepad can
choose from the list. In a development run without the launcher, the binary SHALL log the folders it tried and
exit with an error code.

#### Scenario: Path entered
- **WHEN** the player types a folder that holds `Data/Oblivion.esm` and confirms
- **THEN** the launcher remembers it in `launcher.ini` and Play is enabled

#### Scenario: Wrong path
- **WHEN** the typed folder has no `Data/Oblivion.esm`
- **THEN** the screen says so and Play stays disabled

#### Scenario: Development run without a game
- **WHEN** a vibctl run finds no game folder
- **THEN** the binary exits with an error, and the log lists the folders it tried
