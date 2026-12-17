# game-folder Specification

## Purpose
Finding the Oblivion install the release runs on, and the per-machine launcher folder where the launcher keeps its
settings, mods and profiles.

## Requirements

### Requirement: Launcher folder
The launcher SHALL keep `launcher.ini`, `Mods/`, `Profiles/` and `Removed/` in one per-machine folder:
- macOS: `~/Library/Application Support/Project Septim/`;
- Linux and the Steam Deck: `$XDG_DATA_HOME/project-septim/`;
- Windows: `%APPDATA%\Project Septim\`.

The folder SHALL NOT be inside a `viblivion` folder, because on macOS and Linux the engine uses that folder as the
user folder as soon as it exists.

`launcher.ini` SHALL hold the game folder, the active profile and the update-check settings. In a development run
with `VIBLIVION_LAUNCHER=1`, the launcher folder SHALL be inside the run's user folder.

#### Scenario: First start
- **WHEN** the game starts and there is no launcher folder
- **THEN** the folder is made with a `launcher.ini` naming the Default profile and the game folder in use

### Requirement: Finding the game folder
The release SHALL run from any folder: inside the Oblivion folder as before, or anywhere else. The game SHALL use,
in this order:
1. the working folder when it holds `Data/`;
2. the binary's folder when it holds `Data/`;
3. the game folder in `launcher.ini` when it still holds `Data/Oblivion.esm`;
4. the first known install that holds `Data/Oblivion.esm`.

A folder found in steps 3 or 4 SHALL be remembered in `launcher.ini`. Besides the first match, the launcher SHALL
collect every known install that holds `Data/Oblivion.esm`, each with its source (Steam, GOG, Bethesda, a CrossOver
or Whisky bottle, the release's own folder), for the setup wizard. The same folder SHALL be listed once.

#### Scenario: Release next to the game
- **WHEN** the release is unpacked into the Oblivion folder
- **THEN** the game starts from there, and the setup wizard offers that folder as the found install

#### Scenario: Release elsewhere, Steam install present
- **WHEN** the binary sits outside the game folder and a Steam library has Oblivion
- **THEN** the game uses that install and writes it to `launcher.ini`

#### Scenario: Two installs
- **WHEN** both a Steam library and GOG's default folder hold Oblivion
- **THEN** the setup wizard lists both, each with its source and path

### Requirement: Known install places
The known install places SHALL be:
- each Steam library listed in libraryfolders.vdf, with the install folder that Steam records for GOTY (22330) and
  GOTY Deluxe (900883) in that library's `appmanifest_<id>.acf`, and `steamapps/common/Oblivion` when no record
  names one;
- on Windows, the install folders recorded in the registry: Steam's install path (whose libraries are then read as
  above), Bethesda's "Installed Path" for Oblivion and GOG's install key for Oblivion;
- GOG's and Bethesda's default folders;
- on macOS, the Program Files of the CrossOver and Whisky bottles;
- on Linux, Steam's native, `~/.local/share` and Flatpak roots.

#### Scenario: GOG install
- **WHEN** the binary sits outside the game folder and GOG's default folder holds Oblivion
- **THEN** the game uses that install and writes it to `launcher.ini`

#### Scenario: Steam library on another drive
- **WHEN** Oblivion is installed in a second Steam library whose appmanifest names the folder "Oblivion GOTY"
- **THEN** that folder is found

#### Scenario: Registry only
- **WHEN** on Windows Oblivion sits in a folder that no default place covers, and Bethesda's registry key names it
- **THEN** that folder is found

### Requirement: Setup wizard
The launcher SHALL open a setup wizard before the tabs at the first start (no `bSetupDone=1` in `launcher.ini`,
also when an install was found), when no game folder is found, when the remembered one is gone (naming it), and from
About's "Game folder…" button. Finishing it SHALL write the game folder and `bSetupDone=1` to `launcher.ini`. Play
SHALL never be reachable without a valid folder.

#### Scenario: First start with Steam
- **WHEN** a player starts the release for the first time and Steam has Oblivion
- **THEN** the wizard lists the Steam install focused, one confirm opens the tabs, and the next start skips the
  wizard

#### Scenario: Development run
- **WHEN** a check starts a development run with the launcher, and the run's folder holds the game
- **THEN** the launcher opens on its tabs, without the wizard

#### Scenario: Quit without a folder
- **WHEN** the player quits the wizard before a valid folder is chosen
- **THEN** the launcher quits, and the game does not start

#### Scenario: Game folder moved
- **WHEN** the remembered game folder was deleted or moved
- **THEN** the wizard opens, says the old folder is gone, and lists what it found

### Requirement: Found installs page
The wizard's first page SHALL list every install found, with its source and path, focus the first one, and continue
with it on one confirm. It SHALL offer "Choose another folder", which opens the folder page. When nothing was found,
the wizard SHALL open on the folder page.

#### Scenario: Nothing found
- **WHEN** no install is found
- **THEN** the wizard opens on the folder page with Browse, the path field and the folders it looked in

### Requirement: Choosing a folder
The folder page SHALL accept a typed or pasted path and SHALL have a Browse button. Browse SHALL open the system
folder picker where the platform has one, and the launcher's own folder browser otherwise. The own browser SHALL also
be reachable directly and SHALL work with a gamepad: folders, up, drives or roots, use this folder.

#### Scenario: Steam Deck Game Mode
- **WHEN** there is no system folder picker and the player uses a gamepad
- **THEN** Browse opens the launcher's own folder browser, and the gamepad can walk to the folder and use it

### Requirement: Checking a chosen folder
Every chosen folder SHALL be checked before it is used. A folder with `Data/Oblivion.esm` is accepted. A `Data`
folder holding `Oblivion.esm` gives its parent. Oblivion Remastered (`OblivionRemastered` in its layout) is refused
with "This is Oblivion Remastered. Project Septim needs the original 2006 Oblivion." Anything else is refused with
"No Oblivion here: Data/Oblivion.esm is missing."

#### Scenario: Data folder chosen
- **WHEN** the player picks `.../Oblivion/Data`
- **THEN** `.../Oblivion` is accepted

#### Scenario: Remastered chosen
- **WHEN** the player picks an Oblivion Remastered folder
- **THEN** the wizard says it needs the original 2006 Oblivion, and the folder is not used

### Requirement: Release files next to the binary
Files the release ships beside the binary (the colour-grading LUTs in `Data/LUTs`, the gamepad glyphs in `Glyphs`)
SHALL be found next to the binary when the game folder is elsewhere. A file of the same name in the game's own `Data`
SHALL win, so a player can replace a LUT there.

#### Scenario: LUT from the release folder
- **WHEN** the release runs outside the game folder and a shipped LUT is chosen
- **THEN** the LUT loads from the release's `Data/LUTs`

### Requirement: Development run without a game
In a development run without the launcher, a binary that finds no game folder SHALL log the folders it tried and
exit with an error code.

#### Scenario: Development run without a game
- **WHEN** a vibctl run finds no game folder
- **THEN** the binary exits with an error, and the log lists the folders it tried
