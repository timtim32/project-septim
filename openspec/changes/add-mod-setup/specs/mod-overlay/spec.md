## MODIFIED Requirements

### Requirement: Mods folder
The launcher folder SHALL have a `Mods/` folder. A zip, an OMOD or a folder placed in it SHALL be a mod. An archive
SHALL be unpacked once, when the launcher opens, as the mod's source; the mod SHALL then be installed from its install
plan (mod-setup) into `Mods/<name>/`, which is what the overlay reads. The archive SHALL stay next to it. The source's
data root is the folder that holds `meshes/`, `textures/`, plugins and the like, also when the archive wraps them in a
`Data/` folder or in one top folder.

#### Scenario: Zip with a Data folder
- **WHEN** `MyMod.zip` with `MyMod/Data/textures/...` and `MyMod/Data/MyMod.esp` is put in `Mods/`
- **THEN** after unpacking and installing, `Mods/MyMod/textures/...` and `Mods/MyMod/MyMod.esp` exist, and the
  launcher's Mods tab lists MyMod

#### Scenario: OMOD
- **WHEN** an OMOD is put in `Mods/`
- **THEN** its data files are unpacked as its source; without a script they are all installed, with a script the
  files are installed that its setup (or recipe) chooses
