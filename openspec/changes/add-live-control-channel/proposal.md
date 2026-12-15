# Proposal

## Why

Every in-game check today is a whole bench.py launch, about 2–3 minutes. It follows a timeline scripted beforehand
(`sHarnessConsole`, `sHarnessShots`) and is read afterwards from logs and one screenshot. The agent cannot ask the
running game anything, react to what it finds or try again without loading the save again. The point-light-shadows
work (2026-12-14) got stuck on exactly this: questions like "which pass draws this hair" or "is this wall a caster"
need a back-and-forth with the game, not a fixed script. This change adds the channel that every later debug tool
builds on: add-render-probes, add-caster-inspector, add-frozen-ab-compare and add-issue-report-bundle.

## What Changes

- **Command channel in the game.** A localhost-only (127.0.0.1) TCP server, one JSON line per request and reply.
  - Commands run on the main thread at the start of the next game frame, the same safe point as the F10 overlay's
    buttons.
  - Present in every build with the new CMake option `VIBLIVION_DEV_TOOLS` (default on). The option is off in
    `package_release.py` builds and on the Switch; there the code is not compiled in.
  - Development builds always listen: the agent may connect to the user's own running game too, with no toggle. Each
    running game writes its port to a file, so the CLI can find it.
- **`vibctl` CLI** (`toolchain/tools/vibctl/`). It answers in compact text by default, with `--json` for exact
  output. The first commands:
  - `state`: cell or worldspace, player position, camera position/heading/pitch/FOV, game hour, weather, interior
    flag, fps and frame time.
  - `get` / `set Section:Key [value]`: any F10 overlay row by name. Rows that do not apply at run time yet report that
    they need a restart (check-render-settings-live found that no F10 row does).
  - `console "<command>"`: runs a console command and returns its output.
  - `cam x y z heading pitch` and `mark NAME`: the free camera at a spot or a saved mark. These reuse the harness
    `FlyCam` line and `Viblivion-marks.txt`.
  - `wait in-world | frames N | seconds S | shaders-idle`: waits on a condition instead of fixed sleeps.
  - `shot [x0 y0 x1 y1] [--scale S]`: a cropped or scaled screenshot. It returns the file path. Shots come second to
    data and are taken on request.
  - `events [--since S] [--type T]`: structured events instead of reading RHI.log. Types: pipeline created, shader
    compiled, Vulkan validation message, setting changed, cell loaded, warning.
  - `reload-shaders`: recompiles the run-time GLSL and swaps the pipelines without a restart.
  - `focus REF [--angle front|side|top|45]`: frames a reference (form ID) in view while the user watches. The free
    camera fits the distance to the reference's bounds from the chosen angle and holds still. The reference stays in
    place in the world, under its real light, weather and shadows. The reply names the reference, its base object and
    model, and the camera used, so the view can be repeated with `cam`.
  - `quit`.
- **Watch along.** The user sees the agent's work live in the game window:
  - A status line on screen shows the agent's last command and its result. Examples: "focus: 0001A2F3 hair, 45 deg",
    "reload: 3 modules, 120 ms", "compile error: ADTS.p line 88". It is drawn after the capture point, so shots and
    probes do not contain it.
  - Shaders reload by themselves: while a development build runs, saving a `.glsl` file recompiles the affected modules and swaps their
    pipelines. The user sees each shader edit appear on the focused model without anyone calling `reload-shaders`.
    A source that fails to compile keeps the old pipeline and reports the error as an event and on the status line.
- **Shader sources as files.** All run-time GLSL moves out of C++ string literals (VkReplacement.cpp, VkSSAO.cpp,
  VkPost.cpp and the other passes) into `.glsl` files under `src/RHI/Vulkan/shaders/`. They are embedded into the
  binary at build time, so a release reads no files. A development build reads them from the source tree, which makes
  reload and file watching possible. The generated sources (DXSO translation, fixed function) stay generated.
- **Short interactive runs.** `vibctl start [--save newest|NAME] [--mark NAME] [--set Section:Key=Value ...]`
  starts the game and returns once it is in the world.
  - Each run has its own run folder: its own ini copy and logs, with the saves shared read-only. The user's ini is not
    touched, and there are no more backup/restore steps.
  - Sound is off and the frame cap is 60 fps. A lock allows only one game at a time, to keep GPU load down.
  - A hard limit of 10 minutes, after which the game quits.
- **Faster to the world.** Skip the intro, the menu delay and the missing-content dialog, and load the save directly.
  The run logs its load phases so slow steps can be seen.
- **Check files.** A `.chk` file holds `vibctl` lines plus `expect` lines on returned values (for example
  `expect state.interior == 0`). `vibctl check FILE` runs it in one game run and prints PASS or FAIL per expectation,
  with the actual value. Checks live in `toolchain/tools/checks/`; bugs we fix can leave a check behind.
- Checking is data-first: commands return values to compare and assert on. Images are for what data cannot show.

Goal and check in game:
- City Isle, newest save. `vibctl start` returns in the world, and `state` reports the Imperial City Isle worldspace
  and the save's position.
- `set Display:iSSAOStrength 0` followed by `get` returns 0, and `events --type setting` lists the change.
- `mark` to a mark from `Viblivion-marks.txt` puts the camera where F10 > Mark spot recorded it (the `state` camera
  matches the mark).
- `console "tfc"` returns the console's output.
- Market District, newest save: `focus` on an NPC's hair reference frames the hair from the given angle, and the status
  line names it. Saving an edit to the hair's replacement shader file changes the hair on screen within a second or
  two, with no command and no restart. `events --type shader` lists the compile. A deliberate syntax error keeps the
  old look and shows the error on the status line.
- `toolchain/tools/checks/smoke.chk` passes in one run of under a minute after load.
- With `VIBLIVION_DEV_TOOLS=OFF` the game builds and no port is opened.

## Capabilities

### New Capabilities
- `live-control`: the in-game command channel, the `vibctl` commands (including `focus`), structured events, and the
  short interactive run (run folder, lock, mute, frame cap, time limit, fast load). It also covers watching along: the
  status line.
- `shader-hot-reload`: GLSL sources kept as files, embedded in release builds and read from the source tree in
  development builds; reload on command and on file save, keeping the old pipeline when a compile fails.
- `game-checks`: check files of `vibctl` lines and expectations, run in one game run, with PASS/FAIL and the actual
  values.

### Modified Capabilities
None.

## Impact

- New: `src/DevTools/` (or similar): the command server, the command table and the event ring. It is compiled only
  with `VIBLIVION_DEV_TOOLS`.
- `src/FpsUnlock.cpp`: the harness hooks (load, console output capture, FlyCam, quit) become callable from the channel;
  the skip steps for fast load.
- `src/RHI`: event hooks (pipeline creation, shader compile, validation), shader reload (recompile modules and drop
  pipelines on the worker thread), a screenshot path that can crop, and the status line drawn after the capture point.
- Shader move: every hand-written GLSL string in `src/RHI/Vulkan/*.cpp` becomes a file under
  `src/RHI/Vulkan/shaders/`, with a CMake step that embeds them. This touches the same sources as the in-flight
  rendering changes (replace-lighting-shader-families, add-point-light-shadows, reduce-lighting-cost, ...). It should
  land as one mechanical commit at a moment when few of them are open, and those branches rebase onto it.
- File watch: a watcher on the shader folder during dev runs (FSEvents/kqueue on macOS, ReadDirectoryChangesW on
  Windows, or polling the modification times).
- `focus`: reference lookup by form ID, its world bounds, and placing the free camera from them (reusing `SetFlyCam`).
- `CMakeLists.txt`: the `VIBLIVION_DEV_TOOLS` option. `toolchain/tools/package_release.py` turns it off.
- New: `toolchain/tools/vibctl/` (the Python CLI, reusing bench.py's ini helpers) and `toolchain/tools/checks/`.
- Run folder: the game must accept a separate ini and log folder on macOS as `bUseMyGamesDirectory=0` does on Windows.
- README: a "Live control" section.
- Builds on the camera mark tools merged with #21 (F10 Mark spot, harness `FlyCam`, `bench.py --mark`).
