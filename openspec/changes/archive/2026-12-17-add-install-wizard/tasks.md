# Tasks

## 1. Finding every install

- [x] 1.1 `CheckGameFolder(path) -> {ok, folder, message}` in GameFolder.cpp (design 5): Oblivion.esm in Data, a Data
  folder gives its parent, Oblivion Remastered, missing. `ValidGameFolder` calls it.
- [x] 1.2 Steam appmanifests (design 2): `installdir` from `appmanifest_22330.acf` and `appmanifest_900883.acf` per
  library, `common/Oblivion` as the fallback.
- [x] 1.3 Windows registry (design 3): Steam roots from `SteamPath`/`InstallPath`, Bethesda's `Installed Path`, GOG
  subkeys whose `gameName` holds "Oblivion"; both registry views; every key optional.
- [x] 1.4 `FindInstalls()` returning `{source, path}` for every valid place, the release's own folder first as "This
  folder", each folder once (design 1). `State` gets `kInstalls`, `bSetupDone`, `kGone`; `launcher.ini` reads and
  writes `bSetupDone`.

## 2. Setup wizard

- [x] 2.1 Ui pages `Tabs`, `Installs`, `Folder`, `Browser` (design 4); `Frame` draws the page; `GameFolderScreen` is
  replaced by the Folder page, which keeps the path field and the folders looked in.
- [x] 2.2 Installs page: one row per install (source, path), the first focused, Continue and "Choose another
  folder"; the gone-folder message when `kGone` is set.
- [x] 2.3 Folder page: path field, Browse, "Use this folder", "Folder browser"; every choice goes through
  `CheckGameFolder` and shows its message.
- [x] 2.4 Own folder browser: sub-folders, Up, roots per platform (drives, home, `/Volumes`, `/run/media`), "Use this
  folder"; gamepad (d-pad, A, B back) like the tabs.
- [x] 2.5 System picker `PickFolder` (design 6): `IFileOpenDialog` on Windows, `NSOpenPanel` through the Objective-C
  runtime on macOS (activate before, raise the SDL window after), zenity or kdialog on Linux, none in Steam Game Mode
  or with `VIBLIVION_NO_FOLDER_PICKER=1`; no picker falls through to the own browser. `FolderPicker.cpp` is picked up
  by CMake's and build_x64.py's launcher globs.
- [x] 2.6 Startup (design 4): wizard due on `!bSetupDone`, nothing found, or a gone folder, also with skip on;
  finishing writes the folder and `bSetupDone=1`, loads the profile and opens the tabs with Play focused; quitting
  without a folder quits the launcher.
- [x] 2.7 About: "Game folder…" button opens the wizard; after a new folder the tabs reload expansions and mods.
- [x] 2.8 Test channel: report the wizard's rows with the ids from design 4; `vibctl launcher` needs no new verbs
  beyond click/type/key (check, add one only if the check needs it).

## 3. Running from anywhere

- [x] 3.1 Launcher sets `VIBLIVION_GAME_FOLDER` to the game folder before the game starts (design 7).
- [x] 3.2 `SHGetFolderPathA` (FilesPosix.cpp) uses `VIBLIVION_GAME_FOLDER` instead of the binary's folder for the
  Proton-prefix search and the last fallback; unchanged without it.
- [x] 3.3 `UpdateColorLut`: the game's `Data/<name>` first, then `SDL_GetBasePath()/Data/<name>`; the status says
  which (design 8).

## 4. Docs and OpenSpec files

- [x] 4.1 `.github/release-notes.md`: "unpack anywhere" per platform, the macOS `xattr` line on the unpacked folder,
  what the wizard does when it cannot find the game.
- [x] 4.2 README.md and docs/running.md: install anywhere, the wizard, "Game folder…" on About, where Default's saves
  live on macOS and Linux.
- [x] 4.3 `openspec/config.yaml` context: Project Septim, origin timtim32/project-septim, upstream new-coke/viblivion,
  SDL2.
- [x] 4.4 review-with-user tasks: 5a.3 names `%APPDATA%\Project Septim`; a new 5b with the user checks of this change:
  a real Windows Steam install found through the registry, a second Steam library on another drive, the Windows and
  Linux system pickers, the Steam Deck in Game Mode finishing the wizard with the pad (own browser to the SD card).

## 5. Build and agent check

- [x] 5.1 Build (`ninja -C build/macos`), lint clean, and `launcher_setup.py` writes `bSetupDone=1` so
  add-launcher.chk still passes unchanged.
- [x] 5.2 Agent check `toolchain/tools/checks/add-install-wizard.chk`, without the user: a setup script builds an
  isolated home with a fake Steam root (libraryfolders.vdf with two libraries, an appmanifest naming "Oblivion GOTY"
  as a symlink to the game clone), a GOG default folder, an empty folder and a fake Remastered folder. Numbers from
  the launcher state: both installs listed with source and path; Continue reaches the tabs; the next start skips the
  wizard; the Remastered, empty and Data folders give their messages or parent; the own browser walks to the game and
  uses it; a removed game folder reopens the wizard naming it; About's button reopens it.
- [x] 5.3 In the same check, the release binary started from a folder outside the game: Play reaches the main menu
  with the LUT status naming the binary's `Data/LUTs`, Default listing the game folder's saves, and no `My Games` or
  `Local` beside the binary. One short run at 60 fps, sound off, as the Save 9 smoke run.
- [x] 5.4 Shots only for the look of the wizard pages (1280×800 and the ultrawide window) in
  build/macos/review/add-install-wizard/, looked at by the agent.
- [x] 5.5 Rebuild and repackage the macOS release zip and rerun the CI release build for Windows and Linux on the
  branch.

## Workflow follow-up

- Archive this change, then squash-merge the release work into main, tag `septim-v0.0.1` and attach the macOS zip.
