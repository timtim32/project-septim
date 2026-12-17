## ADDED Requirements

### Requirement: Mod ini settings over the profile's ini
While a mod is enabled in a profile, the ini settings in its install plan SHALL apply when the game reads its
settings, over the values in that profile's Oblivion.ini. With several mods setting the same key, the one later in the
load order SHALL win. A disabled mod's settings SHALL not apply. Settings SHALL be read from the plan at start-up;
nothing is copied into Oblivion.ini.

#### Scenario: DarN fonts
- **WHEN** DarNified UI is enabled with its settings for `[Fonts] SFontFile_1..5`
- **THEN** the game reads DarN's font files, and Oblivion.ini still holds the game's own font lines

#### Scenario: Mod turned off
- **WHEN** DarN is turned off and the game started again
- **THEN** the game reads the font lines of Oblivion.ini

### Requirement: Oblivion.ini is never written with a mod's value
When the game writes its settings back (options menus, quitting), a key set by an enabled mod SHALL keep the value
Oblivion.ini had, unless the player changed that setting in game; then the player's value SHALL be written.

#### Scenario: Settings saved with DarN on
- **WHEN** the player changes the brightness in the options menu with DarN enabled
- **THEN** Oblivion.ini gets the new brightness and keeps the game's own font lines
