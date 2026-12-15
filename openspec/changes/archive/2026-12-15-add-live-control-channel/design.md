# Design

## Context

See proposal.md for the motivation and specs/ for the behaviour. What exists and shapes the approach:

- **Harness** (`src/FpsUnlock.cpp`, keys in `FpsUnlock.h`). `HarnessTick` runs a state machine: wait for the menu,
  load the save, wait for the world, run the `sHarnessConsole` timeline. The timeline's commands go through an
  if/else chain: `FlyCam`, `Heading`, `Face`, `VideoMenu`, `RunScriptFile`, ..., and finally a temporary `Script`
  that compiles and runs anything else. Console output reaches `FpsUnlock::HarnessConsoleLine` from
  `Interface.cpp` (the console print path).
- **Overlay** (`src/RHI/DebugOverlay.*`, Dear ImGui). Rows bind to raw pointers into the settings
  (`&iSharpen.uValue.i`). Button clicks queue actions that `overlay::RunActions()` runs on the main thread at the start
  of the frame (`Main.cpp`, next to `CheatTeleportTick`).
- **Settings** can be found by name with `SettingCollectionList<T>::Get("iSSAOStrength:Display", p)`.
- **User folder**: the POSIX `SHGetFolderPathA` (`src/Port/Posix/FilesPosix.cpp`) honours `VIBLIVION_USER_DIR`. The
  ini, saves and My Games folder come from there. Logs (`RHI.log`, `Harness.log`, `VkProfile.csv`, ...) are written
  to the working folder. bench.py runs with the game folder as the working folder.
- **Screenshots**: `rhi::RequestScreenshot(path)`. `VkDevice` saves the back buffer at Present, before the swap.
- **Shaders**: hand-written GLSL is held in C++ strings. Raw `R"glsl(...)glsl"` constants live in `VkReplacement.cpp`
  (about 15, e.g. `kAdtsPS`, `kWaterPS`). Concatenated `"#version 450\n" ...` strings live in VkSSAO, VkPost, VkSSR,
  VkContactShadows, VkHeightFog, VkVolumetric, VkSunShafts, VkFrameData, VkOverlay and VkDraw. `DxsoTranslator.cpp`
  and `VkFixedFunction.cpp` generate GLSL. Everything is compiled at run time with `CompileModule`. Pipelines are
  prewarmed and later swapped for optimized versions (`MergePrewarmed`, `SwapInOptimizedPipelines`).
- MSVC limits a single string literal to about 16 KB. The Windows build already needed a fix for that (#20).
- Renderer rule (openspec config): new RHI work is a virtual on `rhi::Device` with a no-op default, a front-end `Emit`
  and a `W_` method on the worker thread.

## Goals / Non-Goals

**Goals:**
- One command path shared by the ini timeline (`sHarnessConsole`) and the live channel, so every harness command is
  also a `vibctl` command.
- No cost and no listener in builds without `VIBLIVION_DEV_TOOLS`, and no change to the image in any build.
- A broken shader edit, a dropped connection or a killed `vibctl` never takes down or blocks the game.
- macOS first, with nothing that blocks the Windows build: plain sockets, portable file watching.

**Non-Goals:**
- An MCP server. `vibctl` is the interface; an MCP wrapper can call it later.
- Probes, buffer views, the pixel inspector, freezing and A/B. Those are later changes that add commands to this
  channel.
- Making every render setting apply live. check-render-settings-live found them already live and guards that; here `set` only reports which ones need
  a restart.
- Several games run by `vibctl` at once, and remote machines.
- Hot reload of C++ code or of the generated shaders (DXSO translation, fixed function).

## Decisions

### 1. Transport: loopback TCP, one JSON line per message
The game listens on `127.0.0.1` on a port the OS picks (port 0). It writes `{"pid","port","started"}` to `vibctl.port`
in its user folder. A request is `{"id","cmd","args"}`; the reply is `{"id","ok","frame","result"|"error"}`. A small
server thread accepts one client at a time and puts requests in a queue.

- Port 0 means two games (the user's and a run) never collide, and the port file says which is which.
- *Alternatives*:
  - Unix sockets: Windows support is uneven.
  - A watched command file: slow and racy.
  - MCP inside the game: protocol code in C++, and the tools disappear on every restart.

### 2. Execution: a shared command table, run at the frame's safe point
`HarnessTick`'s if/else chain becomes a table of named handlers (`src/DevTools/Commands.cpp`), used by the timeline
and by the channel. The main loop drains the channel queue right after `overlay::RunActions()`.

- A handler returns a result at once, or a *pending* continuation that is polled once per frame until it finishes.
  `wait`, `shot` (finished after Present wrote the file) and `quit` work this way. The queue only moves on when the
  current command has finished, so commands keep their order.
- The frame number in each reply is the game's present counter.

### 3. Console output capture
While a `console` command runs, the console print hook (the same call that feeds `HarnessConsoleLine`) also appends to
a capture buffer. The command compiles and runs synchronously (`Script::CompileAndRun`), so its output is complete
when it returns. Output printed in later frames by scripts it started is not captured. The reply says so.

### 4. Settings by name, and which apply live
`get` and `set` look the name up in the INI setting collection. `set` writes the value in place, as the overlay does,
so it lands in the run's ini on exit.

A setting counts as *live* when its value's address is bound to an overlay row: the overlay keeps a lookup from bound
pointers to rows. Everything else is reported as `needs restart`. A short list in DevTools marks settings that go
through the Video menu's Apply as `needs apply`. check-render-settings-live later found every overlay row already live and adds a sweep.

- *Alternative*: a hand-kept list of live settings. Rejected; it drifts from the overlay.

### 5. Run folder: a private working folder with links to the game
`vibctl start` creates `build/<platform>/runs/<time>-<label>/` in the worktree it was run from:
- symlinks to the game folder's entries (`Data`, `Oblivion_default.ini`, the other files the game reads from its
  folder), as `harness.py` does with junctions on Windows;
- `My Games/Oblivion/Oblivion.ini`: a copy of the user's ini, plus the run keys;
- `My Games/Oblivion/Saves/`: a copy of the one save being loaded, not a link to the user's saves.

The game starts with that folder as its working folder and as `VIBLIVION_USER_DIR`. So the logs, the ini, autosaves
and the port file all stay in the run folder, and the user's ini and saves are never opened for writing. There is no
backup/restore step, so a crash or a kill leaves nothing to repair. On Windows the same layout works with
`bUseMyGamesDirectory=0` in the run folder's ini (personal path `.\`).

- *Alternative*: keep the game folder as working folder and move logs afterwards. Rejected: the user's own game writes
  the same `RHI.log` while a run is going.

### 6. One lock for vibctl and bench.py
An exclusive file lock on `<game folder>/viblivion-run.lock` (flock / LockFileEx). The file holds the pid, the run
folder and the start time; a lock whose pid is gone is stale. bench.py takes the same lock, so its runs and `vibctl`
runs queue behind each other. The user's own game takes no lock: the user always wins.

### 7. Run defaults and time limit
`start` writes into the run ini:
- `Audio:bSoundEnabled=0`, `Audio:bMusicEnabled=0`, `Display:iMaxFPS=60`, `General:bHarnessAlwaysActive=1`;
- `General:fHarnessMaxRunTime=600`, a new harness key: the game quits 600 s after start;
- the fast-load keys (decision 8);
- then the user's `--set` values.

`vibctl` also keeps a watchdog that kills the process 30 s after the limit, in case the game hangs. The watchdog is a
detached helper process, so it survives the `vibctl` invocation that started the run.

### 8. Fast to the world
- The run sets `SIntroSequence=` and `bDisplayMissingContentDialogue=0`.
- `fHarnessLoadDelay` gets a 0 meaning "as soon as the main menu takes input and the startup loader tasks are idle",
  and runs use 0.
- Each phase is recorded as a `load` event: process start, main menu up, load started, in world, shaders idle. Slow
  phases then show up in data and can be worked on later.

### 9. Events
`devtools::Event(type, fmt, ...)` writes into a fixed ring of 4096 entries (time, frame, type, text and key=value
fields). The ring has a lock-free writer index, so the RHI worker thread can post without waiting. Hooks:
- `CompileModule` (compiled / failed, with file and line from the compiler log);
- pipeline creation;
- `set` and overlay edits (setting changed, old → new);
- cell attach (cell loaded);
- the load phases;
- `RHI: ...` warnings.

Vulkan validation messages come in through a debug-utils messenger. It is installed only when the validation layer is
requested (`VIBLIVION_VALIDATION=1`), because MoltenVK runs have no layer by default.

### 10. Shots without the overlay
The shot is taken at the existing Present hook, before the overlay and status line are drawn. Task 3.6 checks where
`VkOverlay` draws relative to `TakeScreenshotRequest`, and moves the capture ahead of it if needed. The crop and scale
are done in the game before the PNG is written: a box filter for scaling down, so `vibctl` needs no image library.

### 11. Focus
1. `TESForm::GetFormByNumericID` gives the reference; it must be a `TESObjectREFR` with 3D in a loaded cell.
2. Its root node's `GetWorldBound()` gives a centre and radius.
3. The camera distance is `radius / sin(fov/2) * 1.15`.
4. The angles are relative to the reference's own heading:
   - `front`: looking at its front;
   - `side`: from its right;
   - `top`: pitch −89°;
   - `45` (the default): front-right at 30° above.
5. `SetFlyCam` places the camera, so the free camera holds still and the reply's camera can be replayed with `cam`.

Form ID `14` is the player, which gives every smoke run something to focus on.

### 12. Shader sources as files
- **Layout.** Every hand-written GLSL source moves to `src/RHI/Vulkan/shaders/`, one file per constant, in folders by
  pass, e.g. `replacement/adts.ps.glsl`, `post/cas.ps.glsl`, `ssao/gtao.cs.glsl`. Code that pieces sources together
  (prefixes, macro blocks, patches) keeps doing that in C++; only the text moves.
- **Lookup.** `shaders::Source("replacement/adts.ps")` returns the text.
- **Embedding.** A CMake step runs `toolchain/tools/embed_shaders.py`. It writes `ShaderSources.inc` with each file as
  a `const unsigned char[]` byte array, so no string literal gets near the MSVC limit. Another option was CMake's
  `file(READ)` into raw strings, but that hits the same limit.
- **Development builds.** With `VIBLIVION_DEV_TOOLS`, `shaders::Source` reads the file from
  `VIBLIVION_SHADER_SOURCE_DIR` first: the absolute path of the source tree, baked in by CMake. It falls back to the
  embedded copy when the file is gone.
- **The move.** `toolchain/tools/extract_shaders.py` makes the move. It finds the constants, writes the files and
  replaces each constant with a lookup. In-flight branches can run it again after they rebase, which converts their
  own changed strings instead of hand-merging them.
- **Proof of the move.** No image comparison. In a run before and after, each source's hash is logged as it goes to
  `CompileModule`. The two lists must be identical. That is exact, and needs no camera or timing match.

### 13. Reload
`rhi::Device::ReloadShaders(files)` follows the renderer rule: a virtual with a no-op default, an `Emit` in the front
end, and `W_ReloadShaders` on the worker thread.

1. The device keeps a map from source name to the modules compiled from it. Every module records the source names
   it used, and its macro set for the replacement families.
2. `W_ReloadShaders` recompiles every module of a changed source. If any fails, all of them keep their old modules,
   and a `shader failed` event is posted with the compiler's file, line and message.
3. On success it replaces the modules and drops every pipeline built from them. Those pipelines include prewarmed and
   optimized ones, and they are freed through the lastUse serials.
4. It resets the bound-state caches (`m_hBoundPipeline`, `m_bDynValid`, ...).
5. Pipelines are rebuilt on their next draw.

The reply and event give the files, the module count and the milliseconds.

### 14. File watching by polling
A DevTools thread checks the modification times of the files under the shader folder every 500 ms. A change queues a
reload at the next safe point. Saves within 200 ms are batched, because editors write twice.

- Polling a few dozen files costs nothing, and it is identical on macOS, Linux and Windows.
- *Alternative*: FSEvents, kqueue or ReadDirectoryChangesW: three code paths for no gain at this size.

### 15. Status line
The overlay module draws one line of text with ImGui's foreground draw list at the bottom left, also when the panel
is closed. DevTools sets the text: the last command with a short result. Shader errors show for 10 s even when no
agent is connected, because the file watcher found them. The line hides 60 s after the last command. It is drawn
after the shot capture point (decision 10).

### 16. The `vibctl` CLI
- Python 3 with the standard library only: `toolchain/tools/vibctl/vibctl.py`, plus a `vibctl` shell wrapper that
  runs it with `python3 -I`. It reuses bench.py's ini helpers by import.
- **Which game.** The current run is recorded in `build/<platform>/runs/current.json`. `--attach user` uses the port
  file in the user's normal user folder; `--port N` names one directly. Without these, the target is the current run;
  with no current run, the only listening game.
- **Output.** Each command has a compact formatter: one line, or a small table. `--json` prints the raw reply.
- **Exit codes.** 0 ok, 1 command failed, 2 no game, 3 timeout.

### 17. Check files
The CLI parses check files:
- `#` comments;
- an optional `start ...` line;
- command lines;
- `expect <path> <op> <value>`, with the path into the last reply's `result`, e.g. `state.cell` or `get.value`.

The operators are `== != < <= > >= contains` and `~= value ± tol`. The runner prints `PASS` or `FAIL path: actual (op
expected)` and keeps going after a failed `expect`. It stops after a failed command. Checks live in
`toolchain/tools/checks/`.

### 18. Build option
`option(VIBLIVION_DEV_TOOLS "Live control channel and shader reload" ON)` adds the `VIBLIVION_DEV_TOOLS` define and
the `src/DevTools/` sources. Every hook outside that folder is wrapped in `#ifdef VIBLIVION_DEV_TOOLS` or calls an
inline no-op. `package_release.py` configures with `-DVIBLIVION_DEV_TOOLS=OFF`, and the Switch toolchain file forces
it off.

## Risks / Trade-offs

- **[The shader move conflicts with in-flight branches]** (replace-lighting-shader-families, add-point-light-shadows,
  reduce-lighting-cost, ...)
  → It lands as its own mechanical commit, first in this change, at a quiet moment. `extract_shaders.py` can be re-run
  on a rebased branch to convert that branch's strings.
- **[Any local process can drive a development game]**
  → Loopback only, and development builds only. Releases have no listener. This is acceptable for a developer
  machine.
- **[Reload leaves a stale pipeline bound or in flight]**
  → Pipelines are freed through the lastUse serials, bound-state caches are reset, and the prewarm and optimized
  pipelines are dropped too. The check edits a post shader and a replacement shader in one run with no validation
  events.
- **[A replacement family has many permutations, so a reload takes long]**
  → Only permutations that already exist are recompiled. The time is reported, and a slow family shows up as data.
- **[Autosaves or a stray `save` write the user's saves]**
  → The run has its own Saves folder with a copy of the loaded save.
- **[The status line or overlay ends up in shots or later probes]**
  → The capture happens before the overlay pass. The check takes a shot with the status line visible and probes a
  pixel in the line's area against a shot without it.
- **[The 60 fps cap and a warm Mac skew any timing read through `state`]**
  → `state` frame times are labelled as capped; cost measurements stay with bench.py and measure-render-costs.
- **[Console output printed in later frames is missed]**
  → Documented in the reply. The `events` warnings and a second `console` call cover the rest.

## Migration Plan

1. The shader move goes first, as one commit, proven by the identical source-hash lists.
2. Channel, commands, run folder and CLI follow. `sHarnessConsole` and bench.py keep working unchanged on the shared
   command table; bench.py only gains the shared lock.
3. Rollback: configure with `-DVIBLIVION_DEV_TOOLS=OFF`. The embedded shaders keep the game identical.

## Open Questions

- The exact focus angle conventions (whether "front" for a door or a wall is its mesh's +Y) can be tuned once seen on a
  few references, without changing the spec.
- Whether 4096 events is enough for a long load: the reply can say when entries were dropped, and the ring can grow.
