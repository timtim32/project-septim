# mod-overlay Specification

## Purpose
Mods that the player adds without touching the game install: a Mods folder with one folder per mod, the archive
formats unpacked into it, and how enabled mods override the game's files and add plugins and archives, in load order.

## Requirements

### Requirement: Mods folder
The launcher folder SHALL have a `Mods/` folder. A zip, an OMOD or a folder placed in it SHALL be a mod. Archives
SHALL be unpacked once, when the launcher opens, into `Mods/<name>/`. The archive SHALL stay next to
it, and the mod's files SHALL be placed so that its data root is the mod folder's root. The data root is the folder
that holds `meshes/`, `textures/`, plugins and the like, also when the archive wraps them in a `Data/` folder or in
one top folder.

#### Scenario: Zip with a Data folder
- **WHEN** `MyMod.zip` with `MyMod/Data/textures/...` and `MyMod/Data/MyMod.esp` is put in `Mods/`
- **THEN** after unpacking, `Mods/MyMod/textures/...` and `Mods/MyMod/MyMod.esp` exist, and the launcher's Mods tab lists
  MyMod

#### Scenario: OMOD
- **WHEN** an OMOD is put in `Mods/`
- **THEN** its data files are unpacked into its mod folder. The Mods tab lists it, and if the OMOD has a script, the
  description panel says the script was not run and every data file was installed

### Requirement: Game install stays untouched
Adding, enabling, disabling, reordering or removing a mod SHALL NOT write, rename or delete anything in the game
folder.

#### Scenario: Remove a mod
- **WHEN** a mod is removed on the launcher's Mods tab and the game started
- **THEN** the game folder is byte-for-byte what it was before the mod was added

### Requirement: Mod files override the game's
With mods enabled, every file lookup through the engine's file finder SHALL try the enabled mods first, from the
last in the load order to the first. After them it SHALL try the game's archives and `Data/` as before. A loose file
in an enabled mod SHALL win over the same path in any BSA and in `Data/`. With no mod enabled, file lookups SHALL
behave exactly as before.

#### Scenario: Texture replacement
- **WHEN** an enabled mod has a texture at a path that `Oblivion - Textures - Compressed.bsa` also has
- **THEN** the game loads the mod's file, and the log line for overlay hits names the mod

#### Scenario: Two mods, same file
- **WHEN** two enabled mods both have the same file
- **THEN** the one later in the load order wins

### Requirement: Mod plugins and archives
An enabled mod's .esm and .esp files SHALL be found by the plugin scan and loaded in the order the profile's
Plugins.txt gives. The launcher SHALL write that order: the official plugins first, then each enabled mod's
plugins in mod order. A mod's BSAs SHALL be registered as a plugin BSA in `Data/` would be, after the game's own
archives. A plugin name found in two places SHALL load once, from the mod that wins by load order.

#### Scenario: Mod plugin loads
- **WHEN** an enabled mod contains `TestMod.esp` with a new form
- **THEN** after the start, the console finds the form and `GetModIndex`-style lookups name TestMod.esp

#### Scenario: Disabled mod
- **WHEN** that mod is turned off and the game started again
- **THEN** TestMod.esp is not loaded and its files are no longer found by file lookups

### Requirement: Saves made with mods
Loading a save that needs a plugin that is no longer enabled SHALL behave as in the original: the game's own
missing-content message, then the load.

#### Scenario: Plugin missing on load
- **WHEN** a save made with TestMod.esp is loaded after the mod was turned off
- **THEN** the game shows its own missing-content message and loads the save without TestMod's forms
