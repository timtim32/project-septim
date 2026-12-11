# Appendix B: baseline profile [measured]

## Method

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

## Results

### Exterior: City Isle, 13:00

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

### Interior: Vilverin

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

## Observations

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

## Raw data

The raw CSVs (`VkProfile_off.csv`: 12,527 rows; `VkProfile_user.csv`: 4,076 rows) and the analysis script were kept
in the session scratch directory and are not committed. Re-run the procedure above to regenerate them once the
benchmark suite (section 9) exists.
