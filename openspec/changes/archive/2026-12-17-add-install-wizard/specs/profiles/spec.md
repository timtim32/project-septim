## MODIFIED Requirements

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
