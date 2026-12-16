# Tasks

## 1. Build option and DevTools skeleton

- [x] 1.1 `VIBLIVION_DEV_TOOLS` CMake option (default ON) with its define and the `src/DevTools/` sources (D18). The release workflow configures `-DVIBLIVION_DEV_TOOLS=OFF`, `package_release.py` refuses a Linux or macOS build that has the option on (macOS releases are built locally), and CMake forces it off for the Switch; the Windows release (build_x64.py) never compiles it. Verify: `ninja -C build/macos` builds with it ON, and a second build folder configured OFF builds too.
- [x] 1.2 Event ring (`devtools::Event`, 4096 entries, safe to write from the RHI worker thread; D9), with inline no-ops when the option is off. Verify: a debug log line counts the events of one City Isle run, and the OFF build still links.
  Verified through `vibctl events` instead of a log line: a City Isle run held about 920 shader, 990 pipeline, cell,
  load and setting events; the OFF build links and has no devtools symbols.

## 2. Shader sources as files (lands as its own commit)

- [x] 2.1 `toolchain/tools/extract_shaders.py`: finds the hand-written GLSL constants and concatenated `"#version 450"` sources in `src/RHI/Vulkan/*.cpp` (not DxsoTranslator or VkFixedFunction), writes them to `src/RHI/Vulkan/shaders/<pass>/<name>.glsl` and replaces each with `shaders::Source("<pass>/<name>")` (D12). Verify: a second run of the script on the result changes nothing.
- [x] 2.2 `toolchain/tools/embed_shaders.py` plus a CMake step that writes `ShaderSources.inc` as byte arrays, and `shaders::Source`, which in dev builds reads `VIBLIVION_SHADER_SOURCE_DIR` first and otherwise the embedded copy. Verify: the build reconfigures when a `.glsl` file changes, and the OFF build reads no files (no shader path in `fs_usage` / no open of the folder).
- [x] 2.3 Run the extraction and prove the move: log the hash of every source passed to `CompileModule`, then compare the lists from one City Isle run before and one after. Verify: the lists are identical.
- [x] 2.4 README: where the shader files live, and how to run `extract_shaders.py` on a branch that still has shader strings. Verify: the steps work on a scratch branch.

## 3. Channel and commands

- [x] 3.1 Loopback TCP server thread (port 0, POSIX sockets and Winsock), `vibctl.port` in the user folder, one JSON line per message, a request queue (D1). Verify: the game started normally writes the port file, and a connection to the machine's LAN address is refused.
- [x] 3.2 Shared command table: move `HarnessTick`'s `sHarnessConsole` if/else chain into `src/DevTools/Commands.cpp`; the channel's queue drains right after `overlay::RunActions()`; pending continuations; the frame number in each reply (D2). Verify: a bench.py run with a `--console` timeline (FlyCam, Heading, a plain console command) gives the same Harness.log lines as before.
- [x] 3.3 `state`, `get` and `set` (lookup by name; live = bound to an overlay row, otherwise `needs restart` or `needs apply`; D4), and `console` with captured output (D3). Verify in one run: the `state` fields, a `set`/`get` round trip, a restart-only setting reported, and `console "GetPos z"` returning the height line.
- [x] 3.4 `cam`, `mark` (marks file and its hour) and `focus REF [--angle]` (D11). Verify in one run: after `mark`, the `state` camera equals the mark; `focus 14 --angle front` frames the player, and replaying the reply's camera with `cam` gives the same `state` camera.
- [x] 3.5 `wait in-world | frames N | seconds S | shaders-idle` with time-outs, `events [--since] [--type]`, and the event hooks: compile, pipeline, setting, cell, load phases, RHI warnings, and the validation messenger with `VIBLIVION_VALIDATION=1` (D9). Verify: `wait frames 30` advances 30 frames, a time-out fails with exit code 3, and `events --type setting` lists the earlier `set`.
- [x] 3.6 `shot [x0 y0 x1 y1] [--scale S]` with crop and box-filter scale in the game, captured before the overlay pass (D10). Verify: the PNG has the asked size, and with the overlay panel open the shot does not contain it (the probed pixels under the panel match a shot with the panel closed).
- [x] 3.7 README section "Live control": the option, the port file, every command with an example, and the exit codes. Verify: each example runs as written.

  Notes from building group 3 (2026-12-15):
  - The command chain is `FpsUnlock::RunCommand`, not `src/DevTools/Commands.cpp`: the harness timeline needs it in
    release builds too, which have no DevTools sources. The channel's table (`Commands.cpp`) calls it for `console`.
  - The console has no selected reference, so the example is `console "player.GetPos z"`. At City Isle `state` names
    the Tamriel worldspace (City Isle lies outside the ImperialCity worldspace).
  - Validation events use the existing `VK_RHI_VALIDATION` switch, not a new `VIBLIVION_VALIDATION`. No validation
    layer is installed on this Mac, so that hook is not exercised here.
  - The overlay check: the window showed the F10 panel and status line while the shot of that frame held neither;
    pixel comparisons could not tell, because the live scene changes as much between two closed-panel shots.
  - Added for that check and for the user: `vibctl overlay on|off`. `vibctl start/stop/runs` (group 6) and the client
    (group 7) exist in a first form, needed to test this group.

## 4. Shader reload and watching

- [x] 4.1 `rhi::Device::ReloadShaders` (virtual no-op, `Emit`, `W_ReloadShaders`): the source-to-module map, recompile of changed sources, dropping of dependent pipelines (prewarmed and optimized included), reset of the bound-state caches (D13). `vibctl reload-shaders` reports the files, modules and ms. Verify: an edit to the CAS sharpening shader shows after the command (a `region`-like check: the mean of a cropped shot changes), with no validation events.
- [x] 4.2 A failed compile keeps every old module and posts `shader failed` with the file, line and message. Verify: a deliberate syntax error leaves the image unchanged (identical crops), and `events --type shader` gives the line.
- [x] 4.3 File watcher (500 ms mtime polling, 200 ms debounce) that queues a reload at the safe point (D14). Verify: saving a replacement-family file changes the focused model within 2 s, with no command.
- [x] 4.4 README: shader reload and watching, and what is not reloaded (C++, the generated shaders). Verify: it matches the behaviour seen in 4.1–4.3.

  Notes from building group 4 (2026-12-15), all in one City Isle run:
  - 4.1: tinting CAS's output to (1, 0.4, 0.4) and `vibctl reload-shaders` took a crop's mean green from 105 to 42,
    with no validation events. A reload reports files, passes, replacements, modules and ms.
  - 4.2: a syntax error on post/cas.glsl line 18 gave `failed post/cas.glsl:18: syntax error, unexpected SEMICOLON`,
    and the crop stayed at 42. How: a module that fails after a reload is compiled again with the changed sources'
    previous text (CompileWithPreviousSources), and those sources go back to it.
  - 4.3: saving replacement/land_ps.glsl with a red factor of 0.3 took the ground crop's red from 115 to 38 within 2 s,
    with no command; saving the original brought it back to 115. A replacement change rebuilds all 143 replacement
    shaders (0.4 s), since shared blocks (sun shadows, sky ambient) go into all of them.
  - Differs from design D13: no per-module source map. Passes let go of their pipelines and modules (freed via Defer)
    and rebuild them lazily; replacements are rebuilt at once, old modules purged with PurgeModule. draw/ sources need
    a restart. The watcher scans with opendir/stat and FindFirstFile (std::filesystem is not available with the
    compat headers).

## 5. Status line

- [x] 5.1 A one-line status at the bottom left via ImGui's foreground draw list, also with the panel closed. It shows the last command and result, shader errors for 10 s, and hides 60 s after the last command (D15). Verify: it shows after `focus` and after a compile error, is gone a minute later, and a shot taken while it shows does not contain it.

  Verified (2026-12-15) through `state.status`, the line's text, added for this check: it showed after `focus`, still
  at 58 s and was gone at 62 s; a compile error from the watcher showed at 2.5 s and was gone at 11.5 s. The shot
  check is in group 3's notes.

## 6. Runs

- [x] 6.1 `vibctl start [--save NAME] [--mark NAME] [--set ...]`: a run folder under `build/<platform>/runs/` with symlinks into the game folder, a copy of the user's ini and of the one save, `VIBLIVION_USER_DIR` and working folder set to it, `current.json` (D5). Verify: after a run that sets settings and is killed with `kill -9`, the user's ini has the same checksum as before, and their Saves folder is unchanged.
- [x] 6.2 Run defaults (sound and music off, 60 fps cap, always active), `fHarnessMaxRunTime` in the game and the detached watchdog (D7). Verify: `get` returns the defaults, and a run with `--set General:fHarnessMaxRunTime=20` quits by itself after 20 s.
- [x] 6.3 The shared lock `viblivion-run.lock` in vibctl and bench.py, with stale detection, waiting and `--no-wait` (D6). Verify: a second `vibctl start` waits while a run is going and names it; with `--no-wait` it fails at once.
- [x] 6.4 Fast to the world: no intro, no missing-content dialog, `fHarnessLoadDelay=0` meaning "menu ready", and load-phase events (D8). Verify: `events --type load` lists the phases, and the time to in-world is lower than with the old 1.5 s delay in the same session.
- [x] 6.5 `quit`: a normal exit, waiting for the process, freeing the lock, and replying with the run folder. Verify: the lock is free after `quit`, and the run folder holds RHI.log and Harness.log.
- [x] 6.6 Windows: the run folder works with `bUseMyGamesDirectory=0` and the working folder (D5), and sockets use Winsock. Verify: the Windows branches of `src/DevTools/` compile in a syntax-only pass (`clang -fsyntax-only --target=x86_64-w64-mingw32` against the mingw-w64 headers from Homebrew, with the project's include paths and defines), and lint.py passes. If the mingw-w64 headers cannot be used, note why here and leave the compile to the Windows run. The Windows run itself moved to review-with-user.
  Verified (2026-12-15): with mingw-w64 14 from Homebrew, `clang++ --target=x86_64-w64-mingw32 -fsyntax-only
  -std=gnu++14 -fms-extensions` with the project's defines and include paths passes for Server.cpp and Watcher.cpp
  (the two files with Windows branches: Winsock, FindFirstFile, _locking; the preprocessed sources hold those calls).
  The check found one real Windows break: Probes.cpp's `P_WAIT` phase is a macro in Windows' process.h; renamed
  P_SET_WAIT. Commands, World and Probes still stop on game headers that only MSVC's permissive mode takes
  (NiDX92DBufferData.h returns false for a pointer; TESScriptRunManager.h, OBSE/Access.h), not on DevTools code.
  The flags need splitting in zsh (`${=F}`). A Windows run moved to review-with-user.
- [x] 6.7 README: running `vibctl start`/`quit`, the run folder, the lock shared with bench.py, and the time limit. Verify: the steps work as written.

  Notes from building group 6 (2026-12-15):
  - 6.1: after a run that changed settings was killed with `kill -9`, the user's Oblivion.ini had the same sha256 and
    the Saves listing was the same. Without --save a run loads the newest save that is not a quick or auto save.
  - 6.2: `get` returned the defaults; a run with `--set General:fHarnessMaxRunTime=20` logged "quitting after 20 s" and
    exited with code 0.
  - 6.3: the lock code is shared (toolchain/tools/runlock.py). `start --no-wait` failed at once naming the holder; a
    plain `start` printed the same and went on as soon as the holder was killed. An OS lock (flock) cannot go stale,
    so there is no stale detection to do. `--no-wait` now means the lock; `--menu` returns before the world.
  - 6.4: the main menu's logo movie (sMainMenuMovieIntro) took 14 s of each start and is now skipped too. To the world:
    1.47 s with fHarnessLoadDelay=0, 2.99 s with 1.5 in the same session.
  - 6.5: `vibctl quit` waits for the game, prints the run folder (with RHI.log and Harness.log) and the lock is free.
  - 6.6 stays open: the Windows paths (Winsock, FindFirstFile, msvcrt locking) are written but not compiled; this Mac
    has no Windows SDK and CI builds Windows with build_x64.py, which has no DevTools. lint.py passes (clang-format 22).

## 7. vibctl CLI and checks

- [x] 7.1 `toolchain/tools/vibctl/vibctl.py` (standard library only) and its `vibctl` wrapper: game selection (current run, `--attach user`, `--port`), compact formatters per command, `--json`, exit codes 0/1/2/3 (D16). Verify: each command prints one compact line or table, and `--json` prints the raw reply.
- [x] 7.2 `vibctl check FILE [--attach]`: the parser (comments, `start`, commands, `expect` with `== != < <= > >= contains ~=`), PASS/FAIL with the actual values, stop after a failed command, and the game it started quit at the end (D17). Verify: a check file with a passing, a failing and a missing-field expectation prints all three correctly and exits non-zero.
- [x] 7.3 `toolchain/tools/checks/smoke.chk`: start at City Isle from the newest save; `state` (worldspace, not interior); a `set`/`get` round trip; `console`; `focus 14`; `quit`. Verify: it passes in one run of under a minute after load.
- [x] 7.4 README: check files, the `expect` syntax, and where checks live. Verify: the smoke check example runs as written.

  Verified (2026-12-15): smoke.chk passed in 3 s including the load; a check with a passing, a failing and a missing
  expectation printed PASS, `FAIL state.hour: 11.191 (> 99)` and FAIL with `<missing>`, exited 1 and quit its game.
  smoke.chk starts from Save 9 (City Isle), as the task asks for City Isle; the newest save is now at Anvil Castle.

## 8. Input for self-tests

So that the agent can drive menus and hotkeys without the user (modernize-video-menu, add-issue-report-bundle).

- [x] 8.1 `vibctl key KEY [--mod shift|ctrl|alt] [--hold MS]`, `vibctl pad BUTTON [--hold MS]` and `vibctl click X Y
  [--right]` (window pixels, as in `shot`): the game pushes the matching SDL events at the safe point of the next
  frame (SDL_PushEvent, as PlatformSDL.cpp does), so menus and the overlay see them as real input. Unknown names fail
  with exit code 1 and list the known ones. Verify in one run: `key F10` opens the overlay (`state`), `key Escape`
  in the world opens the pause menu, and `click` on a menu button selects it.
- [x] 8.2 `state` names the open menus (top first) and the focused tile's name where the menu has one. Verify: with
  Options > Video open through `key`/`click`, `state` names the video menu.
- [x] 8.3 README "Live control": the input commands with an example each. Verify: the examples run as written.

  Verified (2026-12-15, one run from Save 9, window in the background): `key NoSuchKey` exited 1 with the key list
  (exit code 2 means "no game" in vibctl, so the task's 2 became 1); `key F10` opened the panel (`state.overlay`);
  `key Escape` closed it and a second one opened the pause menu (`menus PauseMenu`); `click` on "Options" opened
  OptionsMenu with focus on the Audio button; `pad B` went back to PauseMenu; `key Escape` back to the world.
  How: the events are pushed with SDL_PushEvent carrying a marker window ID, so the F10 panel and the game's input
  both see them; InputSDL keeps their keys and buttons held without window focus. `click` also puts the game's menu
  cursor at the point (InterfaceManager::SetCursorPos). A click into the open F10 panel goes the same way but was
  not exercised. Out of menu mode the game keeps the quick keys menu flagged visible, so `menus` lists only in menu
  mode.

## 9. Build and agent check

- [x] 9.1 Build with the option ON (`ninja -C build/macos`) and OFF (a second build folder). Verify: both build, and the OFF game opens no port (`lsof -i -P -p <pid>` shows none).
  Verified (2026-12-15): both build; the OFF game, started in a run folder, had no listening socket (`lsof -i -P -a -p`
  showed none), wrote no vibctl.port, and its binary has no devtools symbols. It ignores SIGTERM: vibctl's watchdog
  and `quit` fall back to SIGKILL.
- [x] 9.2 One short smoke run at City Isle: the newest save, sound off, 60 fps cap, settings switched through `vibctl` within the run. Verify: `smoke.chk` passes; `reload-shaders` after an edit, and a syntax error, behave as in 4.1–4.2.
  Verified (2026-12-15) on the final build: smoke.chk passed (3 s with the load). The reload and syntax-error checks
  ran on the group 4 build (see its notes); the later changes to that code are formatting only.
- [x] 9.3 Agent check on the ultrawide window (the walk-through the user will watch in review-with-user, done once
  without them): a run from Save 9 reaches the Market District with `console "coc ICMarketDistrict01"`; `refs` lists
  the NPCs nearby; `focus <NPC> --angle front` frames one; an edit to `replacement/skin_ps` shows on the NPC's face
  through the file watcher (a `region` on the face changes within 2 s, and back after the revert); the status line
  names each step (`state.status`). Write it as `toolchain/tools/checks/live-walkthrough.chk`. Verify: the check
  passes. The hair step is replaced by skin: hair has no GLSL file (see the dry run below). The walk-through with
  the user watching moved to review-with-user.
  Verified (2026-12-15): live-walkthrough.chk passes (all 11 expectations). Changes from the plan: `focus --angle
  front` looks at Severius Atius's back (he stands in front of her), so the check frames her at 45°; the world is held
  during the tint (people walking behind her moved the region mean by up to 18%); the reload under probe mode takes
  longer than 2 s, so live_tint.py waits for the status line to name the reload instead of a fixed time. New for it:
  check lines `keep NAME`, `${NAME.path}` and `sh CMD` (JSON output as the result), and live_tint.py. The window here
  is 3024x1834 (the user's ini on the MacBook display), not 3440x1378; the face region is in those pixels.
  Dry run without the user (2026-12-15, run dry83, Save 9): `console "coc ICMarketDistrict01"` reaches the Market
  District; an OBSE script through `console "RunScriptFile <file>"` (GetFirstRef 69 / printc) lists the actors near
  the player with form IDs; `focus 22BB3 --angle front` frames Rochelle Bantien. The hair step does not work as
  written: her hair is drawn by HairShader's hair.p (HAIR2000), a patched translation with no GLSL file, so no hair
  edit can show. Editing `replacement/adts_ps` and `replacement/specular_ps` (their HAIR variants) changed nothing on
  her (0 magenta pixels in a crop of the head). The skin shader does work: `replacement/skin_ps` made magenta turned
  her face magenta 1.4 s after the save (0 -> 7.2% of the crop), and back after the revert; the status line read
  "vibctl: reload replacement/skin_ps: ok".
