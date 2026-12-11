# Appendix B: baseline profile [measured]

## B.1 Benchmark suite baseline

Measured with the benchmark suite (`toolchain/tools/bench/`, change add-benchmark-suite) on 2026-12-11.

- **Build:** `feature/ssao` at `ee283f8` plus the uncommitted add-benchmark-suite changes (per-effect timestamps),
  macOS arm64 Release, MoltenVK 1.4.2, Apple M5 Pro, macOS 27.0, plugged in.
- **Resolution and settings:** as in B.2 below (3024×1834 windowed, scene scale 100, HDR, no MSAA, no vsync, no frame
  cap). The `off` configuration switches the port effects off (`toolchain/tools/bench/settings/off.ini`); `user` is
  the user's ini as it is (SSAO 145, SMAA, CAS 50, LUT grading, vignette 42, film grain 19, mip-chain bloom,
  `iTonemap=0`).
- **Procedure:** section 9.4. One discarded warm-up run per scene, then three runs per configuration alternating
  off/user. Each run measures the last `Measure` seconds (30 s) before the harness quits. Frames that created
  pipelines or compiled shaders, and load spikes over 200 ms, are left out of the statistics and listed below.
- **Columns:** milliseconds. GPU and CPU are means of the three run means. "spread" is the largest difference
  between the three run means of the GPU total. "scene" is the engine's scene event without the port's AO.
  AO, post, tonemap and bloom are the backend effects' own timestamp pairs. Tonemap is 0 because `iTonemap=0`.
- **Not measured:** B9 (travel). The run was stopped after B8 at the user's request.

| Scene | config | fps | GPU mean | GPU p95 | GPU p99 | spread | CPU mean | CPU p99 | draws | scene | AO | post | tonemap | bloom | water |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| B1 | off | 185 | 4.88 | 5.80 | 7.85 | 0.01 | 5.40 | 21.10 | 1290 | 2.90 | 0.00 | 0.00 | 0.00 | 0.00 | 0.91 |
| B1 | user | 80 | 11.84 | 14.23 | 15.26 | 0.94 | 12.43 | 37.25 | 1286 | 2.74 | 5.36 | 1.88 | 0.00 | 0.20 | 0.92 |
| B2 | off | 185 | 4.01 | 5.17 | 6.25 | 0.55 | 5.42 | 19.71 | 1161 | 1.79 | 0.00 | 0.00 | 0.00 | 0.00 | 1.06 |
| B2 | user | 69 | 13.89 | 15.98 | 17.10 | 0.32 | 14.47 | 51.88 | 1297 | 1.78 | 8.17 | 1.89 | 0.00 | 0.19 | 0.95 |
| B3 | off | 151 | 6.40 | 7.54 | 8.27 | 0.32 | 6.63 | 14.09 | 1315 | 4.76 | 0.00 | 0.00 | 0.00 | 0.00 | 0.64 |
| B3 | user | 60 | 15.94 | 18.43 | 19.96 | 0.31 | 16.45 | 46.66 | 1349 | 4.44 | 8.60 | 1.34 | 0.00 | 0.18 | 0.60 |
| B4 | off | 134 | 7.15 | 8.57 | 9.40 | 0.64 | 7.46 | 20.61 | 979 | 5.14 | 0.00 | 0.00 | 0.00 | 0.00 | 0.75 |
| B4 | user | 67 | 14.47 | 17.71 | 18.74 | 1.03 | 14.85 | 39.20 | 966 | 5.01 | 5.96 | 1.62 | 0.00 | 0.20 | 0.74 |
| B5 | off | 226 | 4.33 | 4.88 | 5.16 | 0.12 | 4.43 | 8.91 | 1066 | 2.46 | 0.00 | 0.00 | 0.00 | 0.00 | 0.95 |
| B5 | user | 89 | 11.12 | 13.16 | 14.32 | 0.10 | 11.22 | 20.83 | 1050 | 2.48 | 5.52 | 1.39 | 0.00 | 0.20 | 0.87 |
| B6 | off | 394 | 2.38 | 2.89 | 3.17 | 0.45 | 2.55 | 7.50 | 219 | 1.42 | 0.00 | 0.00 | 0.00 | 0.00 | 0.00 |
| B6 | user | 88 | 11.17 | 13.10 | 13.87 | 0.04 | 11.42 | 15.58 | 207 | 1.09 | 7.99 | 1.24 | 0.00 | 0.18 | 0.00 |
| B7 | off | 294 | 2.45 | 3.25 | 4.13 | 0.04 | 3.41 | 9.65 | 1486 | 1.51 | 0.00 | 0.00 | 0.00 | 0.00 | 0.01 |
| B7 | user | 79 | 12.24 | 14.70 | 15.66 | 0.56 | 12.69 | 40.41 | 1550 | 1.50 | 8.32 | 1.46 | 0.00 | 0.20 | 0.00 |
| B8 | off | 225 | 4.29 | 5.09 | 5.97 | 0.08 | 4.44 | 9.33 | 412 | 3.05 | 0.00 | 0.00 | 0.00 | 0.00 | 0.26 |
| B8 | user | 92 | 10.62 | 12.57 | 13.14 | 0.84 | 10.94 | 30.41 | 406 | 2.96 | 5.13 | 1.36 | 0.00 | 0.20 | 0.26 |

Frames left out of the statistics: B3 created 2–17 pipelines per run (in every configuration; one load spike in
one run), B6 created 1–7, B4 3 in one run. B3 and B6 therefore still miss pipelines in the shipped cache.

### Observations

1. **The original renderer is cheap on this Mac.** With the port effects off, GPU time is 2.4–7.2 ms per frame in
   every scene (134–394 fps). The heaviest is B4 (Jerall vista, 7.2 ms, scene event 5.1 ms), then B3 (Great Forest,
   6.4 ms) **[measured]**.
2. **SSAO is the single largest cost: 5.1–8.6 ms GPU in every scene.** It is heaviest in B3 forest (8.6 ms),
   B7 castle hall (8.3 ms), B2 market (8.2 ms) and B6 Vilverin (8.0 ms). The B.2 estimate (+5.0 ms outdoors, +8.0 ms
   indoors from category deltas) is now confirmed by direct timing **[measured]**.
3. **The post stage costs 1.2–1.9 ms** (SMAA, CAS, grading, vignette, grain). The mip-chain bloom costs 0.2 ms
   **[measured]**.
4. **With the user's settings every scene runs at 60–92 fps (10.6–15.9 ms GPU).** Without SSAO's cost they would be at
   about 5.5–7.6 ms. This is the budget improve-ambient-occlusion recovers **[measured; the "without" figure is a
   subtraction, not a run]**.
5. **Run-to-run spread of the GPU mean is at most 1.0 ms** (most scenes under 0.6 ms). Differences below about 1 ms
   between two configurations therefore need more runs **[measured]**.
6. **CPU p99 reaches 15–52 ms with the user's settings and 8–21 ms with effects off.** These are single hitches
   inside a GPU-bound frame. They are not yet attributed; B9 and longer runs are meant for that.

### Second driver: KosmicKrisp

B1 and B6, one run each per configuration, on the same build on 2026-12-11. MoltenVK 1.4.2 (driver 0x000028A2,
API 1.2) against KosmicKrisp from Homebrew Mesa 26.3.2 (driver 0x06803002, API 1.4.363), selected with
`VK_DRIVER_FILES` (README, "Render benchmarks").

| Scene | config | MoltenVK fps | MoltenVK CPU ms | MoltenVK GPU ms | KosmicKrisp fps | KosmicKrisp CPU ms | KosmicKrisp GPU ms |
|---|---|---|---|---|---|---|---|
| B1 | off | 180 | 5.57 | 4.75 | 12.6 | 79.3 | 79.0 |
| B1 | user | 82 | 12.20 | 11.73 | 11.0 | 90.7 | 90.3 |
| B6 | off | 274 | 3.65 | 2.22 | 63.3 | 15.8 | invalid |
| B6 | user | 77 | 13.04 | 12.76 | 45.1 | 22.2 | invalid |

1. **KosmicKrisp runs the port correctly but far slower here: 6–15× in B1, 3–4× in B6** **[measured]**. All 379
   pipelines built, nothing failed, and the image looked normal.
2. **Both CPU and GPU are slow on it.** In B1 (1300 draws) the backend's draw recording takes 20.9 ms per frame
   against 1.2 ms on MoltenVK, about 16 µs per draw. The frame then waits 51 ms on the GPU (`throttle_ms`)
   **[measured]**. The cause inside the driver is not investigated **[unknown]**.
3. **Its timestamps are not usable in B6**: the GPU columns hold values around 7.6×10^14 ms, so KosmicKrisp numbers
   must be read from fps and CPU time until this is understood **[measured]**.
4. **Installing Homebrew mesa makes the Vulkan loader pick KosmicKrisp by default** (the port takes the first
   suitable device): a default run of B6 landed on KosmicKrisp at 21 ms GPU. `brew unlink mesa` restores MoltenVK
   as the default while keeping KosmicKrisp available through `VK_DRIVER_FILES` **[measured]**.
5. **Consequence for the plan:** MoltenVK stays the driver the presets and budgets are measured on. KosmicKrisp is
   re-measured with each Mesa release (research risk R2) and the port should prefer MoltenVK explicitly when both are
   installed **[recommendation]**.

## B.2 First profile (before the suite)

### Method

- **Build:** `feature/ssao` at `2dcf328`, macOS arm64 Release build in `build/macos/`, MoltenVK 1.4.2.
- **Machine:** MacBook Pro 14-inch M5 Pro (20-core GPU), 64 GB, macOS 27.0, plugged in. Energy mode not recorded.
- **Resolution:** 3024×1834 windowed, `iSceneScale=100`, HDR on, `iMultiSample=0`, `iPresentInterval=0` (no vsync),
  `iFPSClamp=0`.
- **Game settings common to both runs** (the user's ini):
  - `uGridsToLoad=5`;
  - actor shadows: 10 casters, `iShadowMapResolution=1024`, `iShadowFilter=2`;
  - canopy shadows on.
- **Profiler:** `VK_RHI_PROFILE=1`, which writes `VkProfile.csv`, one row per presented frame.
- **Script:** harness keys.
  1. Load "Save 9 - City Isle" and set the game hour to 13.
  2. Stay in the exterior for about 24 s.
  3. `coc Vilverin`.
  4. Stay in the interior until the run quits at 42 s.
  
  The camera is static where the save left it.
- **Two configurations, run back to back:**
  - **off:** the user's ini with the port effects switched off: `iSSAOStrength=0`, `iPostAA=0`, `iSharpen=0`,
    `bColorGrading=0`, `iVignette=0`, `iFilmGrain=0`, `iBloom=0` (original HDR blur), `iTonemap=0`.
  - **user:** the user's current settings:
    - SSAO strength 145, radius 91;
    - SMAA (`iPostAA=2`), `iSharpen=50`;
    - Cyrodiil LUT at 100 %, gain 101;
    - vignette 42;
    - mip-chain bloom (radius 40, threshold 21, intensity 100);
    - `iTonemap=0`.
- **Segmentation:** the frame timeline comes from the cumulative `cpu_ms`. The two load spikes (> 200 ms) mark the
  save load and the `coc`.
  - Exterior window: 3 s after the first spike, until 0.5 s before the second.
  - Interior window: 3 s after the second spike, until 1 s before the end.
- **Caveat:** with profiling on, every engine event ends the render pass, so the numbers are slightly pessimistic
  (section 9.6). One run per configuration; no run-to-run spread is available yet.

### Results

#### Exterior: City Isle, 13:00

| Metric | off: mean | off: p95 | off: p99 | user: mean | user: p95 | user: p99 |
|---|---|---|---|---|---|---|
| Frames in window / fps | 3818 / 182 | | | 1725 / 82 | | |
| CPU frame ms | 5.48 | 9.26 | 15.48 | 12.21 | 16.72 | 33.90 |
| GPU total ms | 4.99 | 5.93 | 6.54 | 11.79 | 14.06 | 15.37 |
| GPU water | 0.94 | 1.21 | 1.24 | 0.91 | 1.15 | 1.26 |
| GPU offscreen | 0.003 | 0.004 | 0.004 | 0.003 | 0.004 | 0.004 |
| GPU scene (incl. port SSAO) | 3.08 | 3.75 | 4.06 | 8.06 | 9.58 | 10.78 |
| GPU post | 0.71 | 0.90 | 0.98 | 2.54 | 3.03 | 3.40 |
| GPU other | 0.25 | 0.30 | 0.33 | 0.27 | 0.37 | 0.47 |
| Draws | 1294 | 1302 | 1304 | 1294 | 1298 | 1298 |
| Pipeline binds | 209 | 214 | 216 | 213 | 217 | 219 |
| Pipelines created / shaders compiled | 0 / 0 | | | 0 / 0 | | |
| Submits per frame | 1 | | | 1 | | |
| Fence wait ms | 0.001 | 0.003 | 0.005 | 0.001 | 0.003 | 0.004 |
| Draw CPU ms (backend) | 0.87 | 1.57 | 2.67 | 0.98 | 1.60 | 4.03 |
| Throttle ms | 1.90 | 5.51 | 12.41 | 8.88 | 13.54 | 28.88 |

#### Interior: Vilverin

| Metric | off: mean | off: p95 | off: p99 | user: mean | user: p95 | user: p99 |
|---|---|---|---|---|---|---|
| Frames in window / fps | 5963 / 435 | | | 1170 / 86 | | |
| CPU frame ms | 2.30 | 3.45 | 6.72 | 11.61 | 13.71 | 46.60 |
| GPU total ms | 2.13 | 2.53 | 2.91 | 11.19 | 13.14 | 15.08 |
| GPU water | 0.004 | 0.005 | 0.014 | 0.003 | 0.003 | 0.004 |
| GPU scene (incl. port SSAO) | 1.23 | 1.40 | 1.64 | 9.22 | 10.79 | 12.35 |
| GPU post | 0.65 | 0.87 | 0.99 | 1.74 | 2.12 | 2.30 |
| GPU other | 0.24 | 0.27 | 0.31 | 0.23 | 0.26 | 0.34 |
| Draws | 200 | 200 | 200 | 196 | 196 | 199 |
| Pipeline binds | 27 | 27 | 28 | 26 | 26 | 28 |
| Pipelines created / shaders compiled | 0 / 0 | | | 0 / 0 | | |
| Submits per frame | 1 | | | 1 | | |
| Fence wait ms | 0.10 | 0.86 | 1.22 | 8.33 | 11.06 | 12.34 |
| Draw CPU ms (backend) | 0.22 | 0.42 | 0.94 | 0.34 | 0.35 | 1.15 |

### Observations

1. **The vanilla GPU frame is small.** 5.0 ms outdoors and 2.1 ms indoors at 5.5 Mpx. The engine's scene pass is
   3.1 ms for about 1300 draws.
2. **The current SSAO dominates the port's cost.**
   - The scene category grows by +5.0 ms outdoors and +8.0 ms indoors when the port effects are on.
   - SSAO is the only port effect inside the `scene` event (`Main.cpp:3462-3624`), so this delta is attributed to it
     **[measured delta; attribution verified in code]**.
   - The larger interior cost fits the sample radius being capped at a quarter of the screen height when geometry is
     close **[assumption]**.
3. **The post category grows by +1.8 ms outdoors and +1.1 ms indoors** for SMAA, CAS, LUT/grade, vignette and the
   mip-chain bloom, compared with the original HDR blur.
4. **Frames are GPU-bound with effects on.** Indoors, the CPU waits 8.3 ms per frame on the fence.
5. **No pipeline creation or shader compilation** happened in the measured windows, so caches were warm.
6. **One submit per frame.** The occlusion-query early-submit path did not trigger in these two scenes.
7. **CPU p99 spikes** reach 15–47 ms. They are not attributed: the windows are too short, and there was a `coc`
   transition nearby. The B9 travel benchmark is meant for this.

### Raw data

The raw CSVs (`VkProfile_off.csv`: 12,527 rows; `VkProfile_user.csv`: 4,076 rows) and the analysis script were kept
in the session scratch directory and are not committed. Section B.1 supersedes this procedure.
