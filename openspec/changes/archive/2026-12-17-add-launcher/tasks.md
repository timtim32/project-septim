## 1. Launcher shell

- [x] 1.1 src/Launcher/Product.h (`kProductName`, `kReleaseRepo`, the build version from `git describe` at configure
      time) and src/Launcher/Launcher.h/.cpp with `launcher::Run(argc, argv)`. It is called from MainPosix.cpp's
      `main` after the working-folder step. It returns at once in development runs (decision 1), and logs
      `launcher: off (development run)` or `launcher: on`. Add the files to the vcproj or CMake source list.
- [x] 1.2 src/Launcher/ImGuiSdlRenderer.cpp: an ImGui backend on SDL_Renderer (font texture, draw lists through
      SDL_RenderGeometry, clip rects, input from SDL events including the game controller). Run it in its own window
      and ImGui context. Tear everything down on Play and quit the SDL video and controller subsystems.
      Prove that the game's window then opens normally on macOS (one vibctl run with `VIBLIVION_LAUNCHER=1`).
- [x] 1.3 launcher.ini in the launcher folder (decision 6), with plain C I/O.
- [x] 1.4 Game-folder search (decision 10): working folder, binary folder, launcher.ini, Steam libraries
      (libraryfolders.vdf), GOG defaults, CrossOver and Whisky bottles. The game-folder screen with the tried list
      and a path field. A development run without a game exits with code 3 and the list in the log.

## 2. Look (direction A, Illuminated Codex)

- [x] 2.1 src/Launcher/Art.cpp: the radial background texture, the gold double frame with corner arcs and rings, the
      rules, and the button gradient with its glow. All of it is scaled with the window. The palette and layout
      constants follow artboard Main of the mockup canvas.
- [x] 2.2 Layout: a title row (name, tagline, game folder, update notice), the side menu (Play, Expansions, Mods,
      Profiles, About), the content area, and a footer with the profile and PLAY. It must fit at 1280×800 and scale
      up to ultrawide.
- [x] 2.3 Fonts behind one interface: ImGui's built-in font now. Cinzel and EB Garamond embedded through
      toolchain/tools/embed_fonts.py once their files are in src/Launcher/fonts/ (needs the user's OK to download).
      OFL.txt goes into the release archive through package_release.py and is shown on About.
- [x] 2.4 Pad and keyboard navigation (decision in the spec): bumpers for tabs, d-pad for rows, A to toggle, X and Y
      to move in load order, B to go back. Play is focused at start, and Enter or A plays.

## 3. Content

- [x] 3.1 Expansions tab: the official plugins found in `<game>/Data`, read from and written to the profile's
      Plugins.txt at Play.
- [x] 3.2 Profiles (decision 7): Default and named profiles under `Profiles/`, with use, add (generated name),
      rename and remove (moved to `Removed/`). `VIBLIVION_USER_DIR` and `VIBLIVION_PROFILE` are set at Play.
- [x] 3.3 Skip at start, plus Shift or Select to show the launcher anyway; `VIBLIVION_LAUNCHER_SHOW=1` overrides
      skip.
- [x] 3.4 Update check (decision 12) on a thread, with the notice on Play and About. It is off in development runs.

## 4. Mods

- [x] 4.1 An LZMA decoder (written in src/Launcher/Unpack.cpp instead of downloading the LZMA SDK), and zip reading
      on the engine's zlib.
- [x] 4.2 Unpacking zip, OMOD and folders into `Mods/<name>/` through `.part` and a rename, with data-root
      detection. It runs in a worker thread when the launcher opens, with a progress line. If an OMOD has a
      script, its row says the script was not run.
- [x] 4.3 Mods tab: on/off, load order, the note on where to put mods, and remove (to `Removed/`). Mods.txt is
      written at Play.
- [x] 4.4 ModOverlay (decision 8): read Mods.txt after the ini, build the map, and look it up first in
      `FileFinder::LookForFile`. Log `mod overlay: N files from M mods`.
- [x] 4.5 Mod plugins and BSAs in the plugin scan (TESDataHandler) and in archive registration (Archive.cpp),
      after Data's. A name found twice loads once, from the winner.

## 5. Main menu and restart

- [x] 5.1 The Launcher button injected into main_menu.xml (decision 11), working for the retail and DarNified UI
      menus. It asks for confirmation, writes the ini, and re-execs (execv or CreateProcess) with
      `VIBLIVION_LAUNCHER_SHOW=1`.
- [x] 5.2 The window title in PlatformSDL comes from `kProductName`.

## 6. vibctl

- [x] 6.1 The launcher answers vibctl through files in the run folder (launcher-state.json with its rows,
      launcher-commands.txt with click, play, quit, size and shot): `vibctl start --launcher [--launcher-dir]` and
      `vibctl launcher state|wait|wait-unpacked|click|play|quit|size|shot|files`.
- [x] 6.2 vibctl follows the main menu's restart: same pid with execv, `vibctl launcher wait`, and a check finds the
      game again after a shell command.
- [x] 6.3 A generated test mod for checks (toolchain/tools/checks/make_test_mod.py): an .esp with one new form (or a
      known small plugin layout) plus one loose texture that also exists in a BSA. It is written as a folder, a zip
      and an OMOD.

## 7. Verify and document

- [x] 7.1 toolchain/tools/checks/add-launcher.chk:
      - `vibctl start --save "Save 9"` still goes straight into the world (no launcher lines in the log);
      - a run with `VIBLIVION_LAUNCHER=1`: the launcher shows, Knights is turned off, Play, and Knights.esp is not
        loaded;
      - the test mod as zip and as OMOD: its form is found by the console, and its texture is the mod's (overlay
        hit in the log);
      - a new profile shows no saves, and Default shows them again;
      - Launcher in the main menu restarts into the launcher.

      Evidence goes in build/macos/review/add-launcher/, with one shot of the launcher at 1280×800 and one on the
      ultrawide window.
- [x] 7.2 README: the launcher, mods, profiles, the game folder, skip, the update check, and the environment
      variables for development runs. The release README in package_release.py gets the same.
- [x] 7.3 User checks in openspec/changes/review-with-user/tasks.md: the look against the mockup, a real gamepad and
      the Steam Deck, a Windows run, and the product name.
- [x] 7.4 Full build and lint (toolchain/tools/lint.py), and smoke.chk.
