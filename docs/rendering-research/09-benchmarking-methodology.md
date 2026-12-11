# 9. Benchmarking methodology

Every rendering change must report numbers from this method before it is accepted. Numbers from other machines,
papers or vendors may motivate a change, but never accept one.

## 9.1 Tools available today [verified]

| Tool | What it gives | Limits |
|---|---|---|
| `VK_RHI_PROFILE=1` (or `[Display] bVkProfile=1`) → `VkProfile.csv` | Per frame: CPU ms; GPU ms in total and per engine event (water, offscreen, scene, post, other); draws, pipeline binds and creations, shader compiles, fence waits, uploads, submits | Timestamps sit at engine events. On MoltenVK they resolve at the end of the Metal pass, and with profiling on, each event boundary ends the render pass. So numbers are slightly pessimistic, and per-draw timing is impossible. |
| Harness keys in `[General]`: `sHarnessLoadSave`, `fHarnessQuitAfter`, `sHarnessConsole` ("sec:cmd;..."), `fHarnessGameHour`, `sHarnessShots` + `iHarnessShotMethod=1` | Reproducible runs: load a save, set the hour, run console commands (`coc`, `SetNumericINISetting`), take screenshots, quit | `coc` right after a load can fail for some city cells (seen with `ICMarketDistrict`); use a delay |
| F10 overlay / `bShowStats` | Live draws, passes, transitions, GPU busy | Not logged |
| `FPSFrames.csv`, `FPSPhases.csv` | Engine-side frame and phase times | — |
| `toolchain/tools/suite.py` | City / travel / interior scenarios | Assumes the Windows run directory; needs adapting for macOS |

## 9.2 Tools to add

| Tool | Why |
|---|---|
| **Effect timestamps** | One timestamp pair per backend effect and per shadow cascade, written as new VkProfile.csv columns. Today SSAO hides inside "scene". |
| **Metal System Trace (Instruments)** | Shows the real Metal render passes, encoder overlap and stalls behind MoltenVK. The only way to see hidden render-pass splits. |
| **Xcode GPU frame capture** via `MVK_CONFIG_AUTO_GPU_CAPTURE_SCOPE=2`, `MVK_CONFIG_AUTO_GPU_CAPTURE_OUTPUT_FILE=…`, `MTL_CAPTURE_ENABLED=1` | Per-pass cost, the translated MSL, and the M5 counters (occupancy, compression, register pressure) |
| **`MTL_HUD_ENABLED=1`** | Quick sanity check of frame time and GPU time independent of our profiler |
| **`metalperftrace`** (macOS 27) | Always-on lookback recording; useful for catching stutter after the fact |
| **`powermetrics --samplers gpu_power,thermal`** (needs sudo, so the user runs it) | GPU frequency, power and thermal pressure during sustained runs |
| **A KosmicKrisp run** (`VK_DRIVER_FILES` pointing at the Mesa ICD) | Same scenes on the second driver |
| **An image-diff script** | Mean, percentiles and clipping per channel against a reference shot. Already used ad hoc for tonemapping and bloom (BMP via `sips`). Make it a script in the repository's tools. |

## 9.3 Benchmark scenes

All from fixed saves, with fixed game hour and weather (set by console), camera still unless stated. Each scene is
a harness ini fragment checked into the repository.

| ID | Scene | Why |
|---|---|---|
| B1 | City Isle exterior, 13:00, clear (today's Save 9) | Baseline; already measured |
| B2 | Imperial City Market District, 13:00 | Draw-heavy city, CPU-bound risk |
| B3 | Great Forest, 07:00 | Foliage, grass and alpha-test: worst case for TBDR and shadow casters |
| B4 | Jerall Mountains vista, 18:00 | Long view, LOD seam, terrain shadows, aerial perspective |
| B5 | Lake Rumare shore, rain | Water tiers, refraction, wet weather |
| B6 | Vilverin interior | Dungeon, AO and local lights; already measured |
| B7 | Torch-heavy interior (e.g. a castle hall) | Many point lights, interior shadows |
| B8 | Oblivion plane | Unusual sky and fog; art-direction check |
| B9 | Scripted travel: 60 s ride along the Red Ring Road | Streaming, CPU spikes and pipeline creation |

## 9.4 Procedure

1. **Machine state:**
   - Plugged in, High Power energy mode if offered.
   - Other GPU apps closed. The game window untouched during the run.
   - Note the macOS version, driver (MoltenVK or KosmicKrisp version) and commit.
2. **Warm-up:** one discarded run per scene to fill the pipeline and shader caches. Any frame with
   `pipelines_created > 0` or `shaders_compiled > 0` is reported separately, not averaged.
3. **Run:** 30 s per static scene after the load spike, plus 60 s for B9. Three runs per configuration, alternating
   A/B/A/B order to spread thermal drift.
4. **Sustained run:** once per preset, 15 minutes in B3, with `powermetrics` logging. Report the first-minute versus
   last-minute GPU ms.
5. **Report**, per scene and configuration:
   - GPU ms: mean, p50, p95, p99.
   - CPU ms: mean, p99.
   - fps, draws.
   - The per-effect columns.
   - The delta to the baseline, with run-to-run spread.
   - A screenshot pair and the image-diff numbers.
6. **Pass criteria:**
   - The preset's budget (section 8) is met at p95 in B1–B8.
   - No new pipeline creation after warm-up.
   - The CPU p99 does not regress by more than 10 %.
   - The visual diff is reviewed by a person. Numbers alone are not enough for look changes.

## 9.5 Labelling rule

Every number written into a spec, design or commit message carries one of the labels from the README:
measured (with the scene ID and commit), verified, published (with the source), estimate or assumption.

## 9.6 Known measurement caveats

- **Profiling changes what it measures.** Ending render passes at events adds store and load traffic, and the effect is
  largest on TBDR. Cross-check large decisions with Metal System Trace, unprofiled.
- **The window size is not the panel size.** Our runs used 3024×1834 (windowed). Fullscreen is 3024×1964.
- **Short runs** (about 20 s per scene in appendix B) cannot attribute CPU spikes. Use B9 and longer runs for that.
- **Thermal state** carries over between back-to-back runs. Alternate configurations, and record the chassis
  temperature or power state if possible.
