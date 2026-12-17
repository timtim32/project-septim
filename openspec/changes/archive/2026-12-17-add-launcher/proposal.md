# Proposal

## Why

The release is one binary that a player unpacks into the Oblivion folder. Quality, Original Oblivion and Game Feel
are already settings in the game. What a player cannot do yet:
- choose which DLC loads;
- add mods without copying files into `Data/`;
- keep separate playthroughs apart;
- start when the release does not sit next to the game's `Data/`;
- learn that a newer release is out.

The engine has the hooks (Plugins.txt, the FileFinder, the user folder). This change gives them a launcher. The
launcher cannot rely on Oblivion's data, which may not be configured yet, so it uses only art and fonts the project
makes or may ship itself.

## What Changes

- **A launcher screen at the very start of the binary**, before any ini, profile or game data is read. It opens at
  every start with Play focused, so one press continues. A "Skip the launcher at start" option goes straight to the
  game; the main menu gets a "Launcher" button that restarts the game into the launcher.
  - Tabs: Play, Expansions, Mods, Profiles, About.
  - Look: direction A "Illuminated Codex", chosen by the user from four mockups (canvas "viblivion launcher
    mockups"): oxblood leather with gold filigree, Cinzel headings and EB Garamond text. The art is drawn in code,
    and the two fonts are OFL-licensed and embedded in the binary with their licence.
  - It draws with SDL's 2D renderer and Dear ImGui (already in the tree), not with the game's renderer. It works
    with mouse, keyboard and gamepad (Steam Deck).
  - Choices take effect at Play without a restart, since nothing has been loaded yet.
- **Mods as an overlay; `Data/` stays untouched.**
  - A zip, folder or OMOD in the Mods folder is a mod, unpacked once into its own folder.
  - Enabled mods override `Data/` and the BSAs in load order, and add their plugins and BSAs.
  - OMOD scripts are not run.
- **Profiles.** Each profile has its own saves, Oblivion.ini, Plugins.txt and mod list. The folder used today is
  the Default profile.
- **Game folder.** If there is no `Data/` next to the binary, the launcher finds the install in the known places or
  asks for it on its own screen, and remembers it.
- **Update notice.** At most once a day, and unless turned off, a background check of the fork's latest GitHub
  release. A newer version shows a notice in the launcher. Nothing is downloaded.
- **Development runs stay as they are.**
  - A run with `VIBLIVION_USER_DIR` set (vibctl, harness, bench.py) never shows the launcher, never checks for
    updates and never switches profile. It goes straight into the game as today.
  - `VIBLIVION_LAUNCHER=1` turns the launcher on for a check.
- **Tooling.** vibctl drives the launcher in a check (it shows up in `state`; `ui` commands work on it) and
  follows the restart from the main menu.

Out of scope: the Switch, 7z and rar, OMOD and BAIN scripts, downloading updates, and a separate desktop app.

## Capabilities

### New Capabilities

- `launcher`: the start screen, its tabs, its look and assets, skip and the main-menu button, the update notice,
  and how development runs bypass it.
- `mod-overlay`: the Mods folder, the archive formats, and how enabled mods override `Data/` and add plugins and
  archives.
- `profiles`: per-profile saves, ini, plugin list and mod list; the Default profile.
- `game-folder`: finding the install, asking for it, and the per-machine launcher folder.

### Modified Capabilities

- `live-control`: vibctl sees and drives the launcher, and keeps its run across the main menu's restart.

## Impact

- **New:**
  - src/Launcher/:
    - the screen;
    - an ImGui backend on SDL_Renderer;
    - the procedural art;
    - embedded fonts (toolchain/tools/embed_fonts.py, as embed_smaa.py does);
    - zip, OMOD and LZMA unpacking;
    - profiles, launcher.ini and the update check.
  - src/ThirdParty/lzma (the LZMA SDK decoder, public domain).
  - Fonts: Cinzel and EB Garamond (OFL), with their licences in the release.
- **Engine:**
  - src/Port/Posix/MainPosix.cpp runs the launcher before `IndexDataFolder`. All desktop builds, Windows included,
    start there.
  - src/TESShared/FileIO/FileFinder.cpp: the overlay lookup.
  - src/TESShared/FileIO/Archive.cpp and src/TESShared/TESDataHandler.cpp: mod archives and plugins.
  - src/Oblivion/Interface/Menus/MainMenu.cpp: the Launcher button and the restart.
- **Files:** a per-machine launcher folder (`launcher.ini`, `Mods/`, `Profiles/`, `Removed/`).
- **Docs:** README and the release README (package_release.py), and the font licences in the archive.
- **How to check it:**
  - Start the release: the launcher shows, and Enter goes into the game.
  - Turn Knights off, then Play: Knights is not loaded.
  - Add the generated test mod: its form is found and its texture is used.
  - A new profile shows no saves; Default shows them again.
  - `vibctl start --save "Save 9"` still goes straight into the world.
