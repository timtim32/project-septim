# Proposal

## Why

Today a player has to unpack the release into the Oblivion folder. Running it from anywhere else half works: the
launcher finds a Steam or GOG install, but the colour-grading LUTs shipped in the release are looked up in the
game's `Data`, and on macOS and Linux the Default profile's saves move to the release folder (tested 2026-12-17).
When nothing is found, the only help is a text field for a path. Before the first release goes out, the release
should work from any folder, find the game by itself, and walk the player through choosing it when it cannot.

## What Changes

- The release SHALL work unpacked into any folder (Downloads, a games folder, the Steam Deck's home), and still from
  inside the Oblivion folder as today.
- Finding the game is extended: Steam's own record of the install folder (`appmanifest_22330.acf` and
  `appmanifest_900883.acf`) instead of assuming `common/Oblivion`, and on Windows the registry (Steam's install
  path, Bethesda's and GOG's install keys). All installs found are collected, not just the first.
- A setup wizard inside the launcher replaces the bare game-folder screen:
  - First start: a welcome page lists every install found (source and path). The player picks one and continues.
    It shows once, also when an install was found.
  - Nothing found, or "Choose another folder": a Browse button opens the system folder picker where one exists, and
    a built-in folder browser otherwise (Steam Deck Game Mode, a gamepad). A path can still be typed or pasted.
  - The chosen folder is checked, with clear messages: no `Data/Oblivion.esm`, Oblivion Remastered instead of the
    2006 game, or the `Data` folder itself (then its parent is taken).
  - When the remembered folder is gone, the wizard opens and says so.
- About gets a "Game folder…" button that opens the wizard again.
- Files shipped in the release (`Data/LUTs`, `Glyphs`) are found next to the binary when the game runs elsewhere.
- On macOS and Linux the Default profile keeps its saves and settings in the game folder (or the game's Proton
  prefix), not next to the binary.
- Release notes, README and docs say "unpack anywhere".
- The open OpenSpec files that no longer match are brought in line: the project context in `openspec/config.yaml`
  (Project Septim, the project-septim repository, SDL2) and review-with-user's launcher checks (launcher folder
  `%APPDATA%\Project Septim`, the wizard's checks on real hardware).

How to verify: in an isolated home with fake Steam, GOG and Remastered folders around a clone of the game, start the
release from a folder outside the game. The wizard lists the installs, rejects the Remastered and empty folders with
their messages, accepts a `Data` folder by taking its parent, and Play reaches the main menu with the LUT loaded and
the Default saves of the game folder listed.

## Capabilities

### New Capabilities

None.

### Modified Capabilities

- `game-folder`: the release runs from any folder; finding the game uses Steam's install records and the Windows
  registry and collects every install; the setup wizard replaces the game-folder screen; release files are found
  next to the binary.
- `profiles`: on macOS and Linux the Default profile's fallback is the game folder, not the binary's folder.
- `launcher`: About gets a "Game folder…" button; the first start opens the setup wizard before the tabs.

## Impact

- `src/Launcher/GameFolder.cpp` (install records, registry, all installs), `src/Launcher/Ui.cpp` (wizard pages,
  folder browser), a small per-platform folder picker (`src/Launcher/FolderPicker.cpp`: IFileOpenDialog on Windows,
  NSOpenPanel through the Objective-C runtime on macOS, zenity or kdialog on Linux), `src/Launcher/Model.cpp` and
  `Launcher.cpp` (launcher.ini `bSetupDone`, the game folder handed to the engine).
- `src/Port/Posix/FilesPosix.cpp` (the user-folder fallback uses the game folder), `src/Oblivion/Misc/Main.cpp` (LUT
  lookup falls back to the binary's `Data`).
- `toolchain/tools/vibctl` launcher commands where the wizard needs them, a new check
  `toolchain/tools/checks/add-install-wizard.chk`.
- `.github/release-notes.md`, `README.md`, `docs/running.md`, `openspec/config.yaml`,
  `openspec/changes/review-with-user/tasks.md`.
- No new dependency: the launcher stays on SDL2, so the folder picker is written per platform.
