## MODIFIED Requirements

### Requirement: Launcher before the game
For a player, the launcher SHALL open at every start, before any ini, profile, plugin or game data is read. When
the setup wizard is due (see game-folder), it SHALL come first and the tabs after it. Play SHALL be focused, so one
confirm continues. Play SHALL close the launcher window and start the game with the chosen game folder, profile,
expansions and mods, without a restart.

#### Scenario: Normal start
- **WHEN** a player starts the binary and setup was done before
- **THEN** the launcher shows with Play focused, and Enter (or the pad's A) starts the game with the current
  choices

#### Scenario: First start
- **WHEN** a player starts the binary for the first time
- **THEN** the setup wizard shows first, and the tabs with Play focused after it

### Requirement: Skipping the launcher
The launcher SHALL have a "Skip the launcher at start" option, stored in launcher.ini. With it set, the binary
SHALL go straight to the game, unless the setup wizard is due. Holding Shift (or the pad's Select) at start SHALL
show the launcher anyway.

#### Scenario: Skip set
- **WHEN** skip is on and the game folder is valid
- **THEN** the game starts without showing the launcher

#### Scenario: Skip set, game folder gone
- **WHEN** skip is on and the remembered game folder no longer holds the game
- **THEN** the launcher opens on the setup wizard

### Requirement: Tabs
The launcher SHALL have the tabs Play, Expansions, Mods, Profiles and About.
- Play SHALL summarize the active profile, what is on, the game folder and any update notice.
- Expansions SHALL list each official plugin in `Data/` as on/off.
- Mods SHALL list the mods with on/off and load order.
- About SHALL show the version, the folders, the font licences and the update settings, and SHALL have a
  "Game folder…" button that opens the setup wizard.

#### Scenario: Expansions
- **WHEN** the install has DLCShiveringIsles.esp and Knights.esp
- **THEN** both are listed, with their state from the active profile's Plugins.txt

#### Scenario: Change the game folder
- **WHEN** the player presses "Game folder…" on About and picks another valid install
- **THEN** the tabs show that install's expansions, and the next Play uses it
