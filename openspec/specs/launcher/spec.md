# launcher Specification

## Purpose
The launcher: a screen at the very start of the binary where the player chooses the expansions, mods, profile and
game folder, and sees whether a newer release is out, before any game data loads. It uses only art and fonts the
project makes or may ship.

## Requirements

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

### Requirement: Launcher button in the main menu
The main menu SHALL have a "Launcher" button. A retail-shaped main menu, or a mod's menu of the same shape, SHALL get
it. Other menus load without it. The button SHALL ask for confirmation, then restart the binary into the launcher
with the same arguments and environment. Skip is ignored for that restart.

#### Scenario: Back to the launcher
- **WHEN** the player clicks Launcher in the main menu and confirms
- **THEN** the game restarts and the launcher shows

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

### Requirement: Profile actions
The Profiles tab SHALL choose, add, rename and remove profiles. Default SHALL NOT be removable.

#### Scenario: Default profile
- **WHEN** Default is selected on Profiles
- **THEN** Remove is disabled and says why

### Requirement: Product name in one place
The product name SHALL come from one constant, used by the launcher's title, the window title and the release
archive names, so that a rename is one change. The name is "Project Septim", and the launcher's About page SHALL say
that it is based on viblivion (github.com/new-coke/viblivion), a source port of Oblivion.

#### Scenario: Rename
- **WHEN** the constant is changed and the binary rebuilt
- **THEN** the launcher, the window title and the release archives show the new name

### Requirement: Own art and fonts
The launcher SHALL NOT read any of the game's files for its look. Its art SHALL be drawn in code, following
direction A "Illuminated Codex" of the mockups: oxblood background, gold double frame with corner flourishes, gold
headings, a gold Play button. Its fonts SHALL be Cinzel (headings) and EB Garamond (text), embedded in the binary.
Their OFL licence SHALL be shipped in the release archive and shown on About.

#### Scenario: No game data
- **WHEN** the launcher runs with no game folder found
- **THEN** it draws its full look and asks for the folder

### Requirement: Usable on a Steam Deck
The launcher SHALL fit 1280×800 and larger windows, and scale with the window. It SHALL be fully usable with a
gamepad: tabs with the bumpers, rows with the d-pad, toggle with A, move in load order with X and Y, back with B. A
new profile SHALL get a generated name that the player can keep.

#### Scenario: Pad only
- **WHEN** the player uses only a gamepad on a 1280×800 screen
- **THEN** they can turn a mod on, move it up, add a profile and press Play

### Requirement: Update notice
Unless turned off, and at most once a day, the launcher SHALL check the fork's latest GitHub release in the
background. When that release is newer than the running version, it SHALL show "A new release is out" with the
version and link. The check SHALL never delay Play, download anything, or show an error. A failure is only logged.

#### Scenario: Offline
- **WHEN** there is no network
- **THEN** the launcher works as usual, shows no notice, and logs the failure

### Requirement: Development runs are not affected
When `VIBLIVION_USER_DIR` is set, the binary SHALL skip the launcher, the update check and the profile choice. It
SHALL use that folder as before, unless `VIBLIVION_LAUNCHER=1` is set. `VIBLIVION_LAUNCHER=0` SHALL skip the
launcher in any run. With `VIBLIVION_LAUNCHER=1`, the launcher folder SHALL live in the run's user folder.

#### Scenario: vibctl start with a save
- **WHEN** `vibctl start --save "Save 9"` starts the game
- **THEN** the save loads with no launcher, no update check and the run's own user folder, whatever the machine's
  launcher.ini says

#### Scenario: Testing the launcher
- **WHEN** a check starts a run with `VIBLIVION_LAUNCHER=1`
- **THEN** the launcher shows, and vibctl can read and click it
