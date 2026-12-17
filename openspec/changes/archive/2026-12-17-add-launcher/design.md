# Design

## Context

- **Every desktop build starts in `main` in src/Port/Posix/MainPosix.cpp.** Windows does too: `_WIN32` stays
  undefined there, and Win32Compat.h stands in for the API. The steps are:
  1. `main` changes to the binary's folder when the working folder has no `Data/`.
  2. `port::IndexDataFolder` runs.
  3. The engine starts: it opens the SDL window in src/Port/SDL/PlatformSDL.cpp, reads the ini (user folder from
     `SHGetFolderPathA` in FilesPosix.cpp, which honours `VIBLIVION_USER_DIR`), registers the archives
     (Archive.cpp, from Plugins.txt), and scans `Data\*.esm` and `Data\*.esp` (TESDataHandler.cpp ~916).
- **File lookup.** `FileFinder::LookForFile` tries the archives first, then the working folder, then the search
  paths (`Data\`). A search path in front of `Data` would still lose to a BSA.
- **Dear ImGui is in the tree without backends.** The F10 overlay draws it with its own RHI pass. SDL 2.30 has
  `SDL_RenderGeometry`, which is enough for an ImGui backend in about 100 lines.
- **Development runs.** vibctl, the harness and bench.py set `VIBLIVION_USER_DIR` and start in a run folder that
  has `Data`.
- **Decompression.** The engine has zlib. Nothing in the tree reads zip or LZMA.
- **The look.** The user chose direction A, "Illuminated Codex", from four mockups (the canvas "viblivion launcher
  mockups", artboard Main):
  - an oxblood radial background;
  - a gold double frame with corner arcs and rings;
  - Cinzel headings in #e8c77a, EB Garamond text in #efe2c4;
  - a side menu with a gold active item, and two columns of content;
  - a gold gradient PLAY button with a glow.

## Goals / Non-Goals

**Goals:**
- The launcher works with no game data and no configured game.
- One binary.
- Pad-first on 1280×800.
- Development runs unchanged.
- No new runtime library: the LZMA decoder is written in the tree, and the two fonts are embedded.

**Non-Goals:**
- The Switch.
- 7z and rar.
- OMOD and BAIN scripts.
- Downloading updates.
- Per-file conflict views.
- Automatic plugin sorting.

## Decisions

1. **When the launcher runs.**
   - `main` calls `launcher::Run(argc, argv)` right after step 1, before `IndexDataFolder`. It returns the setup to
     start (the game folder, and the profile's user folder), or quits.
   - It is off when `VIBLIVION_LAUNCHER=0` is set, or when `VIBLIVION_USER_DIR` is set without
     `VIBLIVION_PROFILE`. It is on when `VIBLIVION_LAUNCHER=1` is set.
   - When it is off, nothing changes from today: no launcher.ini, no update check.
   - Without UI (skip set, or launcher off) it still applies the active profile and finds the game folder. In a
     development run it only checks the game folder, as today.

2. **Its own window, then out of the way.**
   - The launcher creates an SDL window (resizable; 1280×800 or 80% of the display, whichever is smaller;
     fullscreen on the Deck) and an `SDL_Renderer`.
   - It runs its own ImGui context through src/Launcher/ImGuiSdlRenderer.cpp (textures through
     `SDL_CreateTexture`, draw lists through `SDL_RenderGeometry`, clip rects through `SDL_RenderSetClipRect`).
   - On Play it destroys the context, the renderer and the window and quits the SDL video and game-controller
     subsystems, so PlatformSDL starts from a clean SDL.
   - Alternative rejected: drawing with the game's Vulkan RHI. It needs the engine's device before any data exists,
     and it would tie the launcher to the renderer.

3. **The art is drawn in code** (src/Launcher/Art.cpp).
   - The background is a radial gradient texture made at start: 256×256 pixels, scaled.
   - The frame, the corner arcs and rings, the gold rules and the button gradient are ImDrawList paths, scaled with
     the window.
   - The palette and the layout follow artboard Main. Its constants sit in one header.
   - Nothing is read from the game folder.

4. **Fonts.**
   - Cinzel (wght 500 and 700) and EB Garamond (regular and italic) are TTF files under src/Launcher/fonts/ with
     OFL.txt.
   - toolchain/tools/embed_fonts.py turns them into a generated .inc file, as embed_smaa.py does. ImGui loads them
     from memory at the sizes the layout needs, times the DPI scale.
   - package_release.py copies OFL.txt into the archive.
   - Getting the font files is a download, which needs the user's go-ahead. Until then the launcher uses ImGui's
     built-in font, behind the same `Fonts` interface, so nothing else waits on it.

5. **One product name.**
   - src/Launcher/Product.h holds `kProductName`, used by the launcher title, the window title in PlatformSDL and
     package_release.py (read from the header).
   - The user picked "Project Septim". The launcher and the About page credit where it comes from: viblivion
     (github.com/new-coke/viblivion), a source port of Oblivion (`kOrigin`).

6. **The launcher folder and launcher.ini.**
   - The folder is per machine:
     - macOS: `~/Library/Application Support/viblivion/Launcher/`;
     - Linux and the Deck: `$XDG_DATA_HOME/viblivion/Launcher/`;
     - Windows: `%APPDATA%\viblivion\Launcher\`.
   - With `VIBLIVION_LAUNCHER=1` in a run, it is `<VIBLIVION_USER_DIR>/Launcher/`, or `VIBLIVION_LAUNCHER_DIR` when a
     check prepared one (`vibctl start --launcher --launcher-dir`). Default is then the run folder, whose `Local/`
     vibctl copies instead of linking, so a launcher check never writes the user's own Plugins.txt.
   - launcher.ini is read and written with plain C I/O (the engine's ini collection does not exist yet). It holds
     `[Launcher] sGameFolder, sProfile, bSkip=0, bUpdateCheck=1, iLastUpdateCheck, sLatestVersion`.

7. **Profiles change only the user folder.**
   - Default keeps today's resolution chain.
   - A named profile sets `VIBLIVION_USER_DIR=<launcher>/Profiles/<name>` and `VIBLIVION_PROFILE=<name>` before the
     engine starts. The marker keeps the main menu's restart from being taken for a development run.
   - Each profile has `Plugins.txt` and `Mods.txt` (enabled mod folders in order). The launcher writes both when a
     choice changes, and again at Play.
   - Removing a profile moves its folder to `Removed/<name>-<date>`.

8. **The overlay sits at the FileFinder level, ahead of the archives.**
   - After the ini is read, `ModOverlay::Init` reads Mods.txt from the user folder. It walks each enabled mod once
     and fills a map from the lower-cased data path to the absolute file. Later mods overwrite earlier ones.
   - `FileFinder::LookForFile` asks the map first, so a mod beats the BSAs.
   - With no mods the map is empty, and a lookup costs one branch.
   - The plugin scan and archive registration add each enabled mod's `*.esm`, `*.esp` and `*.bsa` after Data's. A
     name found twice loads once, from the winner.
   - The plugin order is the order the launcher writes into Plugins.txt: the official plugins first, then the
     mods' plugins in mod order.
   - Mods.txt also works in a development run, so a check can add a mod without the launcher.
   - Alternative rejected: mod folders as search paths. They come after the archives, and reordering the retail
     lookup would change vanilla behaviour.

9. **Unpacking.**
   - Zip: the central directory; deflate through zlib, stored entries copied.
   - OMOD: a zip with `data` (an LZMA stream with a 5-byte props header) and `data.crc` (per file a .NET
     7-bit-length name, a uint32 crc and an int64 length). It is decoded by a small LZMA decoder in
     src/Launcher/Unpack.cpp (written here; checked byte for byte against Python's lzma on the DarNified UI OMOD).
   - The data root is the shallowest folder holding a plugin or a known data folder.
   - Unpacking writes to `Mods/.<name>.part` and renames it when done. It runs in a worker thread when the
     launcher opens, and a progress line shows on the Mods tab.

10. **Game folder.**
    - The order is: working folder, then the binary's folder, then launcher.ini, then the known places.
    - Steam libraries are found through `libraryfolders.vdf` under the platform's Steam root (app ids 22330 and
      900883). The known places also include GOG's defaults and the CrossOver and Whisky bottles on macOS.
    - Without a hit, the launcher shows its game-folder screen and Play is disabled.
    - In a development run without the launcher, the binary logs the places it tried and exits with code 3.

11. **The Launcher button in the main menu.**
    - It is injected into main_menu.xml as the Game Feel button is into options_menu.xml: a copy of the Options
      button with id 9, the buttons below one place down, and the background one button taller.
    - On confirm, the game writes the ini as on quit, then re-execs itself:
      - posix: `execv` on `_NSGetExecutablePath` or `/proc/self/exe`, which keeps the pid for vibctl's watchdog;
      - Windows: CreateProcess and exit.
    - Before the exec it sets `VIBLIVION_LAUNCHER_SHOW=1`, which overrides skip. In a player's run it clears
      `VIBLIVION_USER_DIR` and `VIBLIVION_PROFILE`, so the launcher picks the profile again.

12. **Update check.**
    - A thread runs `curl -fsS -m 5 https://api.github.com/repos/timtim32/viblivion/releases/latest` (the repository
      is a compile-time constant) and parses `tag_name`.
    - The result is compared with the build's version, `git describe` at configure time, and kept in launcher.ini.
    - It never blocks the UI, and it is skipped when checked less than a day ago.

13. **vibctl and the launcher.**
    - In a development build, the DevTools listener starts in `launcher::Run` when the launcher shows, and only
      answers the commands that make sense before the game: `state`, `ui list/find/click`, `key`, `pad`, `quit`,
      `wait launcher`.
    - The launcher reports its rows (tab, label, value, rect) to that layer each frame, so `ui` works on it as on
      the menus.
    - When the game starts, the listener is handed over or restarted on the same port file.

## Risks / Trade-offs

- [The SDL re-init after the launcher window misbehaves on a platform] → The game's window opens after a full
  `SDL_QuitSubSystem`. If a platform needs it, the launcher instead re-execs the binary with the setup in the
  environment (the same path as decision 11).
- [Overlay map memory with big mods] → about 100 bytes per file, so 100k files is about 10 MB. It is logged.
- [OMOD with a script installs too much] → the Mods tab says so, and the player can delete files in the mod folder.
- [curl missing] → the check fails quietly and is logged.
- [Fonts not downloaded yet] → the launcher works with ImGui's font. Only its look waits on the go-ahead.

## Open Questions

- The product name: the user wants a new one but has not chosen it. It is one constant (decision 5).
