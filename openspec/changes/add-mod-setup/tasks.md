# Tasks

## 1. Source, plan and installer

- [x] 1.1 Unpack archives into `Mods/.source/<name>/`, keeping the OMOD script and config as files and the BAIN
  layout as it is; move a dropped BAIN folder to `.source/` (design 1).
- [x] 1.2 `Plan.cpp`: the plan (design 2), the installer that writes `Mods/<name>/` (hard links, copies, XML-edited
  copies, the edit of a game file from the game's archives or Data as a copy), and `septim-mod.ini` with form,
  answers, ini ops, steps not applied and notes.
- [x] 1.3 The plain plan for mods without a setup, so every existing mod installs as before.
- [x] 1.4 `Run(source, answers) -> Plan | Question` and the replay loop (design 3); conditions read the active
  profile's plugins and the installed mods.

## 2. Setup forms

- [x] 2.1 BAIN detection, sub-packages and `ini tweaks` (design 4).
- [x] 2.2 `wizard.txt` interpreter (design 5) with unit tests from the Technical Readme's examples.
- [x] 2.3 OBMM script interpreter (design 6) with unit tests per command group.
- [x] 2.4 Recipes: lookup by OMOD title and data CRC, `src/Launcher/Recipes/`, shipped beside the binary by
  `package_release.py` and `build_x64.py` (design 7).
- [x] 2.5 The DarNified UI 1.3.2 recipe from its C# script, and a test that its plan for the default answers matches
  the script's own file list and ini values.
- [x] 2.6 An unknown C# (Python, VB) OMOD installs nothing and is flagged; OBSE-plugin mods are flagged.

## 3. Ini layer

- [x] 3.1 ModOverlay reads the enabled mods' ini ops, later mods winning, and answers `IniOverride(section, key)`;
  a start-up log line lists the overridden keys and their mods (design 8).
- [x] 3.2 `INISettingCollection::ReadSetting` uses the override for the main Oblivion.ini; `WriteSetting` keeps
  Oblivion.ini's value for an overridden key unless the player changed it.

## 4. Launcher pages

- [x] 4.1 Options page: one question at a time, choices with descriptions, Back / Next / Install, gamepad, the kept
  answers preset on "Options…" (design 9); the test channel reports its rows.
- [x] 4.2 Mods tab rows: "needs setup", "Options…", "setup cannot run here", "needs OBSE plugins", the steps not
  applied and notes on the mod's page; a mod waiting for setup cannot be turned on.

## 5. Docs

- [x] 5.1 `docs/running.md` (mods: setup forms, options, ini layer, recipes, what is not supported), release notes,
  `docs/building.md` (writing a recipe), the mod-overlay and launcher docs that mention "every file installed".
  (Done: running.md "Mod setups", building.md "Mod setup recipes and tests". The release notes are written with the
  release itself; there is no release notes file yet.)

## 6. Build and agent check

- [x] 6.1 Build, lint clean, unit tests for both interpreters and the recipe pass.
- [x] 6.2 Test packages from `make_test_mod.py`: a BAIN package (two sub-packages, a wizard with a SelectOne and an
  EditINI, an ini tweak), an OMOD with an OBMM script (a Select, a CopyDataFile, an EditINI, an EditXMLReplace on a
  game menu file), an OMOD with a C# script and no recipe, and a mod with an OBSE plugin.
- [x] 6.3 Agent check `toolchain/tools/checks/add-mod-setup.chk`, without the user, on an APFS clone with the release
  binary started from outside the game: each test package through its options page by the test channel, the installed
  files and `septim-mod.ini` checked as numbers; DarNified UI from `~/Projects/viblivion-mods` through its recipe with
  the default answers; then in game (Save 9, 60 fps, sound off): `GetStringIniSetting` returns DarN's font files,
  Oblivion.ini still holds the game's own, a brightness change written by the game keeps them, DarN turned off gives
  the game's fonts back; one shot of the character menu with DarN on.
  (2026-12-18: 29/29 PASS on the development build, from a run folder with a fresh launcher folder; the font values
  read with `vibctl get Fonts:sFontFile_2`. The release: add-mod-setup-release.chk, the packaged macOS release unzipped
  outside the game, a fake HOME, an APFS clone; 17/17 values pass. Release builds have no vibctl, so there the font
  value is read from the log ("mod overlay: ini sfontfile_2:fonts = ...DarN...") and the harness quits after 90 s.)
- [x] 6.4 review-with-user (added as 5e.1-5e.3): DarN's look in character setup and the inventory; a BAIN mod with a wizard the user uses
  (Better Cities or Unique Landscapes) through the options page.
- [x] 6.5 CI release build for Windows and Linux on the branch; the macOS release rebuilt.
  (2026-12-18: Windows passed in run 50321717735; Linux x86_64 and aarch64 passed in run 50353255656 after the
  <cstring> fix. The macOS release rebuilt and packaged for 6.3.)

## Workflow follow-up

- Archive this change after add-loading-feedback; the release waits for the user's test and the videos.
