# Proposal

## Why

The launcher installs a mod by unpacking every file it holds. Many Oblivion mods expect a setup step instead: a
choice of options, files renamed, menu XML edited and ini lines set. In the release test on 2026-12-17 DarNified UI
showed garbled text in character setup: its install script (C#) chooses which of its files to install, renames font
files, edits menu XML and sets `[Fonts] SFontFile_1..5` in Oblivion.ini, and the launcher did none of that. Research
on the same day (formats, popular mods, how Mod Organizer 2, Vortex and Wrye Bash handle them) showed this is general:
big mods ship as BAIN packages with sub-packages and a `wizard.txt`, older ones as OMODs with an OBMM script. So the
launcher needs a general setup step, not a fix for one mod.

## What Changes

- Every mod is installed from an **install plan**: which files go where, ini settings, XML edits, and what could
  not be applied. Every setup form produces such a plan, and one installer carries it out.
- Three setup forms are read:
  - **BAIN packages**: numbered sub-packages the player ticks (ticked ones later in the list win), and `ini tweaks/`
    fragments offered as options;
  - **BAIN `wizard.txt`**: its script language (questions, sub-package and plugin selection, ini edits, conditions on
    installed plugins and files);
  - **OMOD scripts in OBMM's script language**: questions, file selection and renames, ini edits, XML edits,
    conditions.
- **C# OMOD scripts** are not run. For known mods Project Septim ships a **recipe**: the mod's setup rewritten in
  OBMM's script language, matched by the OMOD's name and content. DarNified UI gets the first recipe. An unknown C#
  script installs nothing automatically; the mod's page says why and recommends a BAIN or manual version.
- **Choices in the launcher**: when a mod with a setup is added, the launcher opens its options page (the questions
  the setup asks, in the launcher's style, usable with a gamepad). The choices are kept and can be changed later from
  the mod's row, which installs it again.
- **Ini settings are a per-profile layer**: while a mod is on in a profile, its ini settings apply over that
  profile's Oblivion.ini; turned off, they are gone. Oblivion.ini itself is never changed by a mod, also when the game
  writes its settings back.
- Mods that need OBSE plugins (`OBSE/Plugins/*.dll`) are flagged on their row: Project Septim cannot load them.

How to verify: with DarNified UI from Nexus in a test profile, the options page asks DarN's questions; after Play
the character setup menu shows DarN's fonts (the font settings read back as DarN's values, and a shot of the
character menu shows clean text), Oblivion.ini still holds the game's own font lines, and turning DarN off brings
the original fonts back. A BAIN test package with two sub-packages, a wizard and an ini tweak installs only the
chosen files and settings.

## Capabilities

### New Capabilities

- `mod-setup`: install plans, the three setup forms, recipes for C# OMODs, the options page and reinstalling with
  new choices, the OBSE-plugin flag.
- `mod-ini-layer`: ini settings of enabled mods applied over the profile's Oblivion.ini at run time, never written
  into it.

### Modified Capabilities

- `mod-overlay`: the Mods folder requirement: an archive is unpacked as the mod's source and installed from its
  plan; an OMOD with a script no longer installs every data file.

## Impact

- `src/Launcher`: `Unpack.cpp` (keep the OMOD script and BAIN layout), new `Plan.cpp` (plan and installer),
  `Bain.cpp` (sub-packages, ini tweaks, `wizard.txt` interpreter), `ObmmScript.cpp` (OBMM script interpreter),
  `Recipes/` (shipped recipes, DarN first), `Mods.cpp` (source and installed folders), `Ui.cpp` (options page, row
  actions, OBSE flag).
- `src/Launcher/ModOverlay.cpp` (reads the enabled mods' ini settings) and
  `src/TESShared/Settings/XINISetting.cpp` (reads them over Oblivion.ini; never writes them back).
- `toolchain/tools/package_release.py` and `build_x64.py` (ship the recipes), `toolchain/tools/checks/` (test packages
  and a check), docs (`docs/running.md` mods section, release notes).
- The interpreters are written from the formats' documentation (Wrye Bash Technical Readme for `wizard.txt`, the
  OBMM script reference), not from GPL source code.
