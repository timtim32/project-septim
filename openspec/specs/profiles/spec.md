# profiles Specification

## Purpose
Separate playthroughs on one machine: each profile has its own saves, Oblivion.ini, Plugins.txt and mod list. The
folder the game used before profiles existed stays in use as the Default profile.

## Requirements

### Requirement: What a profile holds
A profile SHALL be a user folder with its own saves, Oblivion.ini, Plugins.txt and list of enabled mods in order.
The mods themselves SHALL be shared in the launcher's `Mods/` folder.

#### Scenario: New profile
- **WHEN** the player adds a profile and presses Play with it
- **THEN** the Load menu shows no saves, the ini starts from the defaults with a new first-start preset, and the
  plugin list holds only Oblivion.esm and the official plugins that are on by default

### Requirement: Default profile
The Default profile SHALL be the user folder the game resolved before profiles existed. That is `VIBLIVION_USER_DIR`'s
fallback chain: the legacy folder, the game's Proton prefix, or the game folder. On macOS and Linux the Proton prefix
and the game folder SHALL be worked out from the game folder in use, not from the binary's folder, so that a release
unpacked elsewhere still uses the saves and settings beside the game. Existing saves, ini and Plugins.txt therefore
stay where they are and are used without being copied.

#### Scenario: Upgrade from an older build
- **WHEN** a player who has saves starts this build for the first time
- **THEN** the active profile is Default, and the same saves and settings are used as before

#### Scenario: Release outside the game folder
- **WHEN** on macOS or Linux the release runs from a folder outside the game folder, and the game folder holds
  `My Games/Oblivion/Saves`
- **THEN** Default lists those saves, and nothing is written to a `My Games` or `Local` folder beside the binary

### Requirement: Active profile at startup
The active profile SHALL be the one chosen in the launcher, or with the launcher skipped the one in the per-machine launcher settings, set before the user folder is resolved. A named
profile's folder SHALL live under the launcher folder's `Profiles/`. If the named profile is missing, the game
SHALL fall back to Default and log it. `VIBLIVION_USER_DIR` SHALL win over the active profile.

#### Scenario: Switching profiles
- **WHEN** the player chooses profile "Modded" in the launcher and presses Play
- **THEN** the game starts with Modded's saves, ini and plugin list

#### Scenario: Environment override
- **WHEN** `VIBLIVION_USER_DIR` is set
- **THEN** that folder is the user folder, and the launcher settings' profile is ignored for this run

### Requirement: Removing a profile
Removing a profile SHALL move its folder to the launcher folder's `Removed/` with a date stamp, not delete it. The
page SHALL say where the folder went.

#### Scenario: Remove
- **WHEN** profile "Test" is removed
- **THEN** `Profiles/Test` is moved to `Removed/Test-<date>`, and the Profile tab no longer lists it
