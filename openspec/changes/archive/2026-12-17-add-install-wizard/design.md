# Design

## Context

What exists (see proposal.md for why this change is needed):

- `src/Launcher/GameFolder.cpp`: `FindGameFolder` tries the working folder, the binary's folder, the remembered
  folder, then `KnownPlaces()`. That covers Steam's libraries from libraryfolders.vdf (always `common/Oblivion`), GOG
  and Bethesda defaults, the CrossOver and Whisky bottles on macOS, and Steam's three roots on Linux. It returns the
  first match and fills `State::kTried`.
- `src/Launcher/Ui.cpp`: `GameFolderScreen` shows a path field, "Use this folder" and the list of tried folders.
  Ui knows pages only as tabs.
- `src/Launcher/Launcher.cpp`: after the launcher, `ApplyProfile` sets `VIBLIVION_USER_DIR` for named profiles only
  (Default leaves it unset outside development runs), then the process changes to the game folder.
- `src/Port/Posix/FilesPosix.cpp`, `SHGetFolderPathA`: `VIBLIVION_USER_DIR`, else the legacy `viblivion` folder,
  else the Proton prefix found from the binary's folder, else the binary's folder. A release outside the game folder
  therefore puts Default's `My Games` and `Local` next to the binary (seen in the 2026-12-17 test).
- `src/Oblivion/Misc/Main.cpp`, `UpdateColorLut`: opens `Data/<sColorLUT>` relative to the working folder, which is
  the game folder. Glyphs already use `SDL_GetBasePath()` (`PlatformSDL.cpp`, `GlyphDir`).
- The launcher runs on SDL2 (CMakeLists: SDL2-2.30.12). SDL2 has no folder dialog (`SDL_ShowOpenFolderDialog` is
  SDL3 only).
- The test channel (`VIBLIVION_LAUNCHER_CONTROL`, `src/Launcher/Control.cpp`) reports rows and takes
  click/key/type/play/shot commands. The wizard's rows go through the same `Report` calls.

## Goals / Non-Goals

**Goals:**
- One code path for "where is the game", used by the first start, a missing folder and About.
- Detection that is testable on this Mac with a fake home (Steam, GOG, bottle, Remastered folders as plain
  directories and text files).
- A wizard a gamepad can finish without a keyboard or a system dialog.

**Non-Goals:**
- Installing or downloading the game, or moving saves between folders.
- Detecting Oblivion through the Epic store, the Xbox app or the disc installer's registry under other names.
- Moving the launcher to SDL3.

## Decisions

### 1. Installs as a list, not one folder
`FindGameFolder` keeps its order and its single answer (development runs and skip-at-start use it). A new
`FindInstalls()` walks the same places and returns `{source, path}` for every valid folder, the same folder (after
`lexically_normal`, case-folded on Windows and macOS) once. `State` gets `kInstalls`, `bSetupDone` and `kGone` (the
remembered folder that disappeared). The release's own folder is listed first when it holds the game, as
source "This folder".

### 2. Steam: the appmanifest names the folder
For each library from libraryfolders.vdf, read `steamapps/appmanifest_22330.acf` and `appmanifest_900883.acf`
and take their `"installdir"` value under `steamapps/common/`. Fall back to `common/Oblivion` when neither exists.
This is the same flat key-value text as libraryfolders.vdf, parsed by the same line scanner.

### 3. Windows registry
Read with `RegGetValueA`, both the 64-bit and the WOW6432Node views:
- `HKCU\Software\Valve\Steam` `SteamPath`, and `HKLM\SOFTWARE\WOW6432Node\Valve\Steam` `InstallPath`: added as Steam
  roots (their libraries follow from decision 2), before the fixed `Program Files` roots.
- `HKLM\SOFTWARE\WOW6432Node\Bethesda Softworks\Oblivion` `Installed Path`.
- GOG: every subkey of `HKLM\SOFTWARE\WOW6432Node\GOG.com\Games` whose `gameName` contains "Oblivion", its `path`.
  Scanning by name avoids hard-coding GOG's product id.

Linking `advapi32` is already done for the Windows build (windows.h users); the Windows check in
review-with-user covers a real install.

### 4. Wizard pages in Ui
`Ui` gets a `page` field: `Tabs`, `Installs`, `Folder`, `Browser`. `Frame` draws the page instead of the tabs when
it is not `Tabs`. Rows report ids for the test channel: `install:<n>` (label: source, value: path; a click continues
with it), `setup-other`, `setup-cancel` (when the wizard was opened from About), `setup-gone`, `setup-message`,
`folder-path` (the field), `folder-browse`, `folder-own-browser`, `folder-use`, `tried:<n>`, `browse-folder`,
`browse:<name>`, `browse-up`, `browse-root:<n>`, `browse-use`, `setup-back`, `about-game-folder`. Messages go to the
footer line. Gamepad: d-pad over rows, A to confirm, B back one page (nothing on the first page: closing the window
quits), X up one folder in the browser.

Startup in `Launcher.cpp`: the wizard is due when `!bSetupDone`, when nothing is found, or when the remembered folder
fails the check (`kGone` set). A development run (a check with `VIBLIVION_LAUNCHER=1`) gets its game folder from the
run, so there the wizard opens only when no game is found. Then the launcher shows even with skip on, and starts on `Installs` (or `Folder` when
`kInstalls` is empty). Finishing sets `bSetupDone=1`, saves `launcher.ini`, calls `LoadProfile` and switches to `Tabs`
with Play focused.

### 5. Checking a folder in one function
`CheckGameFolder(path) -> {ok, folder, message}`:
1. `Data/Oblivion.esm` exists: ok, `folder = path`.
2. `path` is named `Data` (any case) and holds `Oblivion.esm`: ok, `folder = parent`.
3. Remastered: `OblivionRemastered.exe`, `OblivionRemastered/` or `Content/Dev/ObvData` under `path`, or the folder
   is named "Oblivion Remastered": the Remastered message.
4. Otherwise the "missing" message.

`ValidGameFolder` stays as `CheckGameFolder(p).ok` for the existing callers.

### 6. Browse: the system picker where it exists, the own browser always
`FolderPicker.cpp` exposes `PickResult PickFolder(const std::string& start, std::string& out)` (picked, cancelled,
no picker), blocking, on the main
thread (the launcher draws nothing while a modal dialog is up, which is what players expect):
- Windows: `IFileOpenDialog` with `FOS_PICKFOLDERS` (COM initialised apartment-threaded for the call).
- macOS: `NSOpenPanel` with `canChooseDirectories`, called through the Objective-C runtime (`objc_msgSend`), as
  Ui.cpp already does for the activation policy; no `.mm` file or CMake change. AppKit is loaded by SDL2.
- Linux: `zenity --file-selection --directory`, else `kdialog --getexistingdirectory`, run with `popen`. Neither
  present, no `DISPLAY`/`WAYLAND_DISPLAY`, or `SteamDeck=1`/`SteamGamepadUI` in the environment (Game Mode): returns
  "no picker" at once. `VIBLIVION_NO_FOLDER_PICKER=1` does the same on every platform, for checks.

When `PickFolder` answers "no picker", Browse opens the own browser instead. The
own browser lists sub-folders of the current folder (hidden ones skipped), "Up", the roots (drive letters on Windows;
`/`, home, `/Volumes/*` on macOS; `/`, home, `/run/media/*` on Linux and the Deck's SD card), and "Use this folder",
which runs the check. It starts at the home folder, or the typed path when it exists.

Why not only the own browser: on a desktop the system picker is what players know, with favourites and search. Why
not only the system picker: Game Mode on the Deck has none, and a gamepad cannot drive zenity.

### 7. The engine learns the game folder from the launcher
`ApplyProfile` (Model.cpp) sets `VIBLIVION_GAME_FOLDER` to the game folder (all platforms; Windows ignores it), so the
launcher's own save counts and the game resolve the same folders. The name is not `VIBLIVION_GAME_DIR`, which is
CMake's cache setting for the shader precompile.
`SHGetFolderPathA` on posix uses it instead of the binary's folder for the Proton-prefix search and the last
fallback; without it (development runs without the launcher, old scripts) the binary's folder is used as today. The
legacy-folder and `VIBLIVION_USER_DIR` rules stay first, so development runs do not change.

Alternative rejected: setting `VIBLIVION_USER_DIR` for Default in the launcher. That would make Default look like an
override everywhere (`ApplyProfile`, the profile rules in profiles/spec "Environment override") and lose the Proton
prefix logic.

### 8. Release files: game folder first, then beside the binary
`UpdateColorLut` tries `Data/<name>` in the working folder, then the binary's folder (`GetModuleFileNameA`, which the
posix port provides too) + `Data/<name>`. The status line says which one loaded, and the load is logged once
("loaded from beside the binary"), which the check reads. Glyphs already come from the binary's folder. No other file is shipped beside the binary
(package_release.py stages only `Data/LUTs` and `Glyphs` besides the binary, libraries and licences).

### 9. Text that fits
Found while building: the launcher rasterized its fonts with the pixel density applied twice, so ImGui's own widgets
(the path and rename fields) drew their text at twice the size. `Fonts::Load` now gets the design scale only. Buttons
measure their labels (`ButtonW`), and `GoldButton` draws a label that would not fit smaller and logs it once; the check
counts those log lines (0 expected). Buttons under the path field are placed from the field's real bottom.

### 10. Docs and OpenSpec files
Release notes: one install line per platform, "Unpack anywhere and run Oblivion64; the launcher finds your Oblivion
or lets you pick it." The macOS `xattr` line names the unpacked folder. README and docs/running.md follow.
`openspec/config.yaml` context: Project Septim, origin timtim32/project-septim, SDL2. review-with-user: 5a.3 gets
the right launcher folder; a new 5b lists the wizard checks that need real hardware.

## Risks / Trade-offs

- [The registry keys differ between store versions] → every key is optional; the check in review-with-user runs on a
  real Windows install, and the folder page always works as the fallback.
- [zenity or kdialog not installed] → the own browser takes over; no error is shown.
- [`NSOpenPanel` from a non-bundled SDL2 app may open behind the window] → activate the app before `runModal`, and
  bring the SDL window forward afterwards. The agent check does not open it (a modal dialog on the user's screen; the
  test channel uses the own browser), so the pickers are a user check in review-with-user (5b.3).
- [A release folder that is read-only, such as a mounted disk image] → nothing is written beside the binary any more
  on macOS and Linux (logs go to the game folder as today), so it works; noted in the release notes for Windows,
  where it already worked.
- [`VIBLIVION_GAME_FOLDER` leaks into a restart from the main menu] → the launcher sets it again after its wizard, and
  the restart keeps the environment by design, so the value is the same folder.
- [Players with a legacy `viblivion` folder] → that folder still wins for Default, as the profiles spec says.
