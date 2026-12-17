# Render benchmarks (macOS)

`toolchain/tools/bench/` measures rendering changes in fixed scenes (method in
docs/rendering-research/09-benchmarking-methodology.md). Each scene in `scenes/` loads a save (by name prefix, default
"Save 9"), sets the hour and weather and moves to a cell with the harness keys, then records `Measure` seconds after
`Start`. Settings sets in `settings/` are `off` (port effects off) and `user` (the ini as it is); `--set` adds overrides.

```
python3 -I toolchain/tools/bench/bench.py run --game-dir ~/games/oblivion --scenes B1,B6 --configs off,user --runs 3
python3 -I toolchain/tools/bench/bench.py compare build/macos/bench/<run> --a off --b user
python3 -I toolchain/tools/bench/imagediff.py a.png b.png --rows 0.85
```

- Results go to `build/macos/bench/<date>-<label>/`: per run the VkProfile.csv, harness log and a screenshot, and
  `summary.md` / `results.json` with GPU and CPU mean, p50, p95 and p99, the per-effect GPU columns, run-to-run
  spread and an image diff between configurations. Frames that create pipelines or compile shaders, and load spikes,
  are counted apart and left out of the statistics; `--warmup` adds one discarded run per scene.
- Configurations alternate per run (A B A B) to spread thermal drift. Leave the game window alone during a run.
- The ini is backed up to `Oblivion.ini.bench-backup` and written back after every run, also on a crash or Ctrl+C,
  and checked byte for byte at the end. If the runner itself is killed, `bench.py restore` puts it back.
- Second driver (KosmicKrisp, Mesa's Vulkan-on-Metal driver, macOS 26 or newer): `brew install mesa`, then
  `brew unlink mesa` so the loader does not pick it (or the CPU driver lavapipe) by default. Run the suite with
  `VK_DRIVER_FILES=$(brew --prefix mesa)/share/vulkan/icd.d/kosmickrisp_mesa_icd.aarch64.json` in front; the driver
  file is recorded in the summary and `RHI.log` names the GPU and driver version (Mesa 26.3.2 is 0x06803002).
- `--set Section:Key=Value` is applied after the scene, so it can also replace a scene's console commands or hour;
  `--shots 20,30` takes extra screenshots at those times (s after the harness starts), kept as `shot_<t>.png` beside
  the default `shot.png`. The depth pyramid has its own GPU column (`gpu_fx_depth`, "depth pyramid" in the summary), as have the contact
  shadows (`gpu_fx_cs`, "contact shadows"), the height fog (`gpu_fx_fog`, "height fog"), the volumetric lighting (`gpu_fx_vol`, "volumetric lighting"), the sun shafts (`gpu_fx_shafts`, "sun shafts"), the water reflections (`gpu_fx_ssr`, "reflections") and the depth of field (`gpu_fx_dof`, "depth of field").
- Scenes: B1 City Isle 13:00, B2 Market District, B3 Great Forest 07:00, B4 Jerall Mountains 18:00, B5 Lake Rumare in
  rain, B6 Vilverin, B7 Anvil Castle hall, B8 an Oblivion plane, B9 60 s of travel from Weye.

Measurement conditions: before every run the runner reads the power source, low power mode and thermal warning
(`pmset`), the CPU use of other processes (`ps`, in cores, the game left out) and the 1-minute load average
(`sysctl vm.loadavg`), stores them in `results.json` and lists every run that is not representative in `summary.md`:
on battery, in low power mode, with a thermal warning, or with other processes above 3 cores (the 18-core target Mac
reads 1-2 with the user's apps open). The load average is recorded but not judged: it still holds the previous game
run. Such runs still run and record; `--require-mains` stops the runner instead, after waiting up to `--idle-wait`
seconds (default 600) for the other processes to settle. `VIB_BENCH_CONDITIONS=battery|lowpower|hot|busy` fakes a reading, to test the marks. Old results without
conditions read as "conditions unknown".

Cost mode: `bench.py cost` measures every effect in `toolchain/tools/bench/limits.ini` against its GPU cost limit.
Per effect and scene it runs a warm-up run, then `--runs` (default 3) pairs of runs with the effect off and on,
alternated, everything else as the ini has it. The cost is the mean over the pairs of the effect's own column on minus
off (an effect drawn inside other passes, such as the sky ambient, uses `gpu_ms`: the total difference); the spread
is the max - min of the pair differences, and the total GPU difference sits next to it as a check that the column
holds the whole cost. The summary ends with a limits table: cost, spread, limit and pass or FAIL, no verdict for a run
that is not representative or on `--ultrawide` (3440x1378; the limits are for native 3024x1834). The exit code is 1
when an effect fails. Each limits.ini section names the column, shared columns, scenes, the On and Off settings,
the limit in ms and its source; a later effect adds a section.

```bash
python3 -I toolchain/tools/bench/bench.py cost --game-dir ~/games/oblivion --effects "Contact shadows" --require-mains --set Audio:bSoundEnabled=0
python3 -I toolchain/tools/bench/bench.py cost --game-dir ~/games/oblivion --ultrawide --set Audio:bSoundEnabled=0
```

To look at one spot: in game, F10 > Cheats > Teleport > Mark spot appends the spot to Viblivion-marks.txt in the game
folder (the free camera's when tfc is on, else the player's; with the cell or worldspace and the game hour). Rename a
mark in that file, list them with `bench.py marks`, and run one with `--mark NAME` instead of `--scenes`: the save
(`--save`, default quicksave) loads, the camera goes to the mark at its hour (`--hour` overrides), and `--console
"30:command;31:command"` adds timed console commands (seconds after the harness starts). The harness's own `FlyCam x y z
heading pitch` line puts the free camera anywhere.

```bash
python3 -I toolchain/tools/bench/bench.py run --game-dir ~/games/oblivion --mark Hair-shadow --configs known-good --shots 14
```
