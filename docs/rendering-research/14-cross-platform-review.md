# 14. Cross-platform review: is the graphics work Mac-only?

Review date: 2026-12-14, at `192794c` (main after modernize-video-menu). Research only: no code was changed.

**Question.** Every effect in this fork (GTAO, contact shadows, height fog, SSR, sun cascades, sky ambient, froxel
volumetrics, sun shafts, water styles, replacement shaders) was built and measured only on an Apple M5 Pro through
MoltenVK. Does any of it lean on Mac-specific choices that would break, look wrong or run badly on Windows (and Linux)
Vulkan drivers: NVIDIA, AMD and Intel, all immediate-mode renderers (IMR) rather than tile-based (TBDR)? And is the
"only s13–s15 are free under Metal's 16" constraint behind the planned point-light shadow atlas a sound lowest common
denominator, or is it steering the design toward the Mac?

**Method.** Read the OpenSpec designs (open and archived), sections 3, 6, 8 and 11 of this research, the device setup
and the effect code in `src/RHI/Vulkan`, the GLSL compiled at run time, `CMakeLists.txt`, the Windows build script and
the CI workflows. The labels are the ones from the [README](README.md): **[verified]** read in code or spec in this
repository (or queried with `gh` on the fork), **[published]** taken from the Vulkan spec, Microsoft or vendor docs,
or public driver databases, **[assumption]** believed but not checked. No Windows or Linux machine was available, so
nothing here is **[measured]** off the Mac.

## 14.1 Short answer

- **The API use is portable.** The fork's Vulkan code is careful. Every optional feature it uses is queried and has a
  fallback: push-descriptor count, fragment atomics, independent blend, storage-image formats, the R32G32_UINT
  receiver tag. No effect depends on an `#ifdef __APPLE__` path or an `if(APPLE)` CMake branch. The base port it
  builds on was validated on Windows with clean core and sync validation (2026-12-01). **[verified]**
- **The 16-sampler budget is a true lowest common denominator, not a Metal quirk.** 16 per stage is the minimum the
  Vulkan spec requires of every device, and it is also the D3D9 `ps_3_0` register file (s0–s15) that the engine's
  shaders and the push layout mirror. A shadow atlas is also what desktop engines use for many point lights. The
  constraint is not pushing the atlas design in a Mac-only direction. (14.3)
- **The Mac bias is in measurement and tuning, not in the API.** Several cost decisions rest on Apple's hidden
  surface removal (HSR), which runs a pixel's shader only for the visible fragment. Desktop GPUs have no HSR: an
  expensive receiver shader runs for every fragment that passes the depth test at the time it is drawn. Some of
  those decisions are right everywhere. Others were closed as "not needed" from M5 numbers that will not hold on
  desktop. (14.5)
- **Nothing has been built or run on Windows or Linux since the fork began.** One file already breaks the MSVC build
  (X1). Validation has not been re-run with the new effects on. MoltenVK forgives missing barriers and wrong layouts
  that desktop drivers do not. (14.4)

## 14.2 The constraints, one by one

| Constraint used in the designs | Where | Mac-only, or the floor everywhere? | Label |
|---|---|---|---|
| 16 samplers per pixel stage. Sun cascades take s8–s12, the water depth chain s14, sky AO s15, leaving s13 in SLS receivers | `VkShaderInterface.h:54,71`; `VkReplacement.cpp:65,182-186,1045`; sun-shadows design.md:72-73,101 | **The floor everywhere.** The Vulkan spec's required minimum for `maxPerStageDescriptorSamplers` is 16. MoltenVK reports exactly 16 without update-after-bind (appendix A line 24); desktop drivers report far more. The engine's D3D9 shaders address s0–s15 in any case. Note: the sun-shadows design says s12–s15 are taken, but the code declares only s8–s12 for the sun (`ssh_r0` at binding 28). s13 is free in the SLS receivers, and s14 is used only by the water class. | verified (code, appendix A); published (Vulkan spec, required limits) |
| Push descriptors for set 0: 16 PS + 4 VS samplers + up to 4 blocks, 24 in all | `VkDraw.cpp:89-124`; device check `VkDevice.cpp:451` (needs ≥ 20) | **The floor everywhere.** `VK_KHR_push_descriptor` requires `maxPushDescriptors` ≥ 32, so every conformant device has 8 more. NVIDIA, AMD and Intel all expose the extension on Windows and Linux. Each optional block is added only if it fits (`VkDraw.cpp:98,112,119`). | verified (code); published (Vulkan spec) |
| Runtime-array `.length()` read as 0 under push descriptors (MoltenVK bug) | sun-shadows design.md:162 | **No longer relevant.** The record moved from the storage buffer into the R32G32_UINT receiver tag (reduce-lighting-cost task 2.4). No shader in the backend calls `.length()` now. The bounds-from-stride workaround would have been portable anyway. | verified (grep of all GLSL in `src/RHI/Vulkan`) |
| Storage-buffer atomics in fragment shaders (sky mark, sun record) | add-sky-ambient design.md:117; sun-shadows design.md:155 | **Removed from the production path.** The receiver tag colour attachment replaced them (`VkSkyAmbient.cpp:108`, `VkDraw.cpp:1015-1018`, `VkPipelines.cpp:117`). Atomics remain only in the replacement comparison debug mode, gated on `fragmentStoresAndAtomics` (`VkDevice.cpp:369-370`, `VkDraw.cpp:95-96`, `VkReplacement.cpp:1102-1114`). The colour attachment is the right choice on desktop too: a fragment shader that writes storage memory loses early depth testing on IMR GPUs, just as it loses HSR on Apple. | verified (code); published (Vulkan spec, early fragment tests: side effects are observable) |
| `VK_KHR_portability_subset` and portability enumeration | `VkDevice.cpp:10-17,430,459-487`; `VkInstance.cpp:215-222,308` | **Correctly guarded.** Enabled only when the device lists it. The header use is guarded for the December SDK. On desktop drivers the code path is simply not taken. | verified |
| "Full-screen passes that read neighbours belong in compute" (research 3.4 rule 4) | research 3.4; GTAO, depth pyramid, contact shadows, froxels in compute | **Fine everywhere.** Compute between passes is the normal desktop pattern. The compression argument (M5 keeps compression for compute-written textures) is Apple-specific. On AMD, storage images can lose colour compression (DCC) on older GCN parts; the effect is small at these resolutions. | verified (code); assumption (AMD DCC cost) |
| No async compute, no draw-indirect-count, no mesh shaders, no ray tracing | research 3.3, 3.5, 6.5 | **Limits ambition, not correctness.** Desktop GPUs have all of these. Leaving them out keeps one code path; nothing breaks. The only real lost chance for the point-light work is ray-traced shadows as an optional Windows-only tier later. | verified (research docs) |
| No depth pre-pass, "AO from the previous frame, reprojected" | research 6.3; add-sky-ambient design.md:108-121 | **Portable, but chosen for TBDR.** On TBDR, HSR makes a pre-pass mostly redundant. On desktop a depth pre-pass is the usual way to get early-Z for heavy shaders. See X6. | verified (docs); published (IMR early-Z needs depth before shading) |
| Lazily allocated (memoryless) attachments, `DONT_CARE` stores | research 3.4 | **Not used** by any effect (no `LAZILY_ALLOCATED`/`TRANSIENT_ATTACHMENT` in the backend). Harmless everywhere. | verified (grep) |

**Reading.** None of the constraints is a Mac-only limit that desktop would break on. Two of the MoltenVK workarounds
(`.length()`, fragment atomics) are gone from the production path. The design rule in research 6.5, "use only what
MoltenVK and KosmicKrisp both expose", is a floor that desktop drivers exceed for every feature used so far. The one
exception class is features that MoltenVK has and some desktop drivers lack (14.6, X12). Nothing uses those today.

## 14.3 The point-light shadow atlas and the sampler budget

**Is "one atlas, because only s13–s15 are free" a sound lowest common denominator?** Yes, with two corrections.

1. **The budget is the Vulkan floor, not Metal's.** It would bind on any device that reports the minimum, and
   it binds through the D3D9 shader register file whatever the device. On desktop the fix would be more bindings
   above s15. That needs a second code path, because MoltenVK stops at 16 without update-after-bind. An atlas
   avoids that, and it is what desktop engines do for many local lights (one depth texture, a per-light
   rectangle, a lights block). **[verified, published]**
2. **The free slots are s13, plus s14 outside water draws, not s13–s15.** s15 is the sky ambient's GTAO
   (`VkReplacement.cpp:65`), and s14 is the water depth chain (`VkReplacement.cpp:1045`). The atlas therefore gets
   one comparison slot in the SLS and land receivers. A raw (non-comparison) view for PCSS-style blocker search
   would need s14 there too, or a second binding. **[verified]**

**Escape hatches that work on both platforms**, if one slot is not enough later:

- **Separate sampled-image descriptors with one shared comparison sampler.** Only `SAMPLER` and
  `COMBINED_IMAGE_SAMPLER` descriptors count against the 16-sampler limit. MoltenVK allows 256 sampled images per
  stage (appendix A line 24), and desktop drivers allow far more. A 2D array of shadow pages, or a few textures, plus
  one sampler costs one sampler slot. **[verified (appendix A); published (Vulkan spec descriptor limits)]**
- **Descriptor indexing with update-after-bind.** It lifts MoltenVK to 500 000 samplers per stage (appendix A line
  23) at the cost of submit-time Metal encoding. Desktop drivers have it natively. **[verified (appendix A)]**
- **Push budget.** Set 0 uses 24 of the 32 descriptors every device guarantees. A lights block plus one or two more
  samplers fit. **[verified, published]**

**What the atlas design should take from this review** (details in 14.4–14.5):

- Make it **depth-only**. The sun cascades render an R32F colour target next to their depth buffer
  (`Main.cpp:4640,4653`), kept only for the debug view. On an IMR GPU every caster fragment then writes 4 bytes of
  colour to DRAM besides depth. Do not copy that pattern into the atlas, and consider dropping the colour from the
  cascades outside the debug view. **[verified (code); assumption (cost on desktop)]**
- Pick the atlas depth format explicitly: `D16_UNORM` (mandatory as a sampled depth attachment, half the bandwidth)
  or `D32_SFLOAT`, **without stencil**. Do not inherit the engine's D24S8 request (X4). Check
  `SAMPLED_IMAGE_FILTER_LINEAR` on the chosen format for hardware PCF (X10). **[published (Vulkan spec mandatory
  formats)]**
- Budget and presets must be measured on at least one IMR GPU. The atlas renders many small views per frame (up to 6
  faces × N lights), and on desktop the receivers' extra taps are multiplied by overdraw (X5). **[assumption]**

## 14.4 Findings: build, correctness and validation

Each finding gives the file and line, the risk on Windows (and Linux where it differs), and a fix or a check.

### X1. The water replacement shader breaks the MSVC build (high)

- **Where:** `src/RHI/Vulkan/VkReplacement.cpp:578`: `const char kWaterPS[] = R"glsl(...)glsl"` is one raw string
  literal of **21 476 bytes** (measured with a script over every literal in `src/RHI`; it is the only one over
  12 000). **[verified]**
- **Risk:** MSVC rejects any single string literal longer than 16 380 single-byte characters (error C2026, "string
  too big, trailing characters truncated"). Concatenated adjacent literals may reach about 64 KB. Clang and GCC have no
  such limit, so neither the Mac build nor the Linux lint job sees it. The Windows build (`toolchain/build_x64.py`,
  MSVC `cl`) fails in `VkReplacement.cpp`. It came in with improve-water-shading (`3a8051c`, 2026-12-14).
  **[published (Microsoft C2026 docs); verified (size)]**
- **Fix:** split it into two or more adjacent raw literals, each under 16 KB:
  `R"glsl(...part 1...)glsl" R"glsl(...part 2...)glsl"`. Add a check to `toolchain/tools/lint.py` that fails on any
  literal over 16 000 bytes, so the next long shader is caught on the Mac.
- **Status (2026-12-14): fixed** in `093fded`: two literals of 9 241 and 12 235 bytes that concatenate to the same
  text (the water shaders hit the existing SPIR-V cache in a City Isle smoke run), and `lint.py` reports literals over
  16 380 characters on changed lines.

### X2. Nothing has been compiled with MSVC or run on Windows or Linux since the fork (high)

- **Where:** `gh run list -R timtim32/viblivion --workflow release.yml` returns no runs. The only CI on the fork is
  `lint.yml`, which configures CMake with clang-18 on Ubuntu and runs clang-tidy and clang-format on the *changed
  lines* (`.github/workflows/lint.yml:40-51`). It does not build, link or run. **[verified]**
- **What is in place:** the Windows build globs every `.cpp` under `src/RHI` (`toolchain/build_x64.py:164-165`), so
  new effect files are picked up. The one new engine file, `SettingsPage.cpp`, is in `src/Oblivion.vcproj`. No
  C++17-only construct was found in the fork's engine changes, which build as C++14 under MSVC. The one compiler
  builtin (`__builtin_ctz`, `VkDraw.cpp:796`) predates the fork and is guarded by `_MSC_VER`. **[verified]**
- **Risk:** MSVC-only errors (X1 is one), link errors and run-time failures stay invisible until a Windows user
  tries a build.
- **Fix:** run `release.yml` by hand (workflow_dispatch, windows and linux ticked, artifacts only) after X1, and
  again after each rendering change. It builds both platforms with no release published. For a cheaper standing
  check, add an MSVC compile-only job for `src/RHI` on `windows-latest` to the PR workflow.

### X3. Validation has not been re-run with the fork's effects on (high)

- **Where:** `src/RHI/README.md:113-130` records 0 core errors and 0 sync hazards over several scenes. That is the
  base port as of 2026-12-01, before any of the fork's passes existed. None of the fork's designs or task lists
  mentions a validation run. The tooling is there: `VK_RHI_VALIDATION=core|sync|gpuav|bp` (`VkInstance.cpp:129-149`).
  **[verified]**
- **Risk:** MoltenVK maps Vulkan barriers and layouts onto Metal's own resource tracking. It largely ignores image
  layouts and tolerates missing or too-narrow barriers that NVIDIA and AMD drivers act on. The fork adds many passes
  that move images between GENERAL, shader-read and attachment layouts within a frame: GTAO, contact shadows,
  froxels, SSR, the receiver tag loaded across world passes, cascades sampled by compute and fragment. The barriers I
  read look right (for example `VkContactShadows.cpp:574-599`, `VkSSAO.cpp:546-575`, `VkVolumetric.cpp:608-660`),
  but they were never checked by a tool. Typical symptoms on desktop: flickering or stale AO and shadows, black
  frames after a resize, AMD-specific corruption from layout mismatches. **[assumption (MoltenVK leniency, from the
  MoltenVK design); verified (validation not recorded)]**
- **Fix (cheap, on the Mac today):** one City Isle run and one Vilverin run with every fork effect on at High and
  Ultra, under `VK_RHI_VALIDATION=core` and then `=sync`. The validation layer runs on MoltenVK and checks the Vulkan
  rules, not Metal's. Repeat on Windows once X2 gives a build. Record the result in `src/RHI/README.md`.

### X4. The sun cascades are D24S8 on NVIDIA and Intel and D32S8 on the Mac and AMD (medium)

- **Where:** the engine creates each cascade with its own depth buffer (`Main.cpp:4653`). Its D3D9 format maps to
  `VK_FORMAT_D24_UNORM_S8_UINT` (`VkFormats.cpp:54-56`). When the device lacks that format, the fallback order
  `VkDevice.cpp:595-606` picks `D32_SFLOAT_S8_UINT`. Apple Silicon and AMD lack D24S8, so the Mac (and the Steam Deck
  on RADV) run D32F; NVIDIA and Intel run 24-bit UNORM. **[verified (code); published (gpuinfo.org format support;
  Metal feature set tables)]**
- **Risk:**
  - The receiver bias is in world units (1 texel of depth, 1.5 texels of normal offset), so the shader side is
    format-neutral. **[verified, `VkReplacement.cpp:165-215` and sun-shadows design]**
  - The caster bias is not. A constant rasteriser depth bias scales with the format: 2⁻²⁴ per unit for UNORM, and
    for float formats it depends on the primitive's exponent. The base port converts it (`VkDraw.cpp:1152`,
    `DepthBiasScale`), but the acne and peter-panning tuning was only looked at on D32F. **[published (Vulkan spec,
    depth bias); verified (code)]**
  - Stencil is never used for shadow maps. On the D32S8 path it costs a separate stencil plane on all four vendors.
    **[assumption]**
- **Fix:** request a depth-only format for cascades (and the atlas): `D32_SFLOAT` or `D16_UNORM`, the same on every
  vendor, so one tuning holds. Until then, check the pier posts and the post-shadow contact point (sun-shadows
  design, "Seen, not fixed") on an NVIDIA GPU.

### X10. Format support checks that are missing (low)

- `VkSSR.cpp:255` creates the reflection pyramid as `R16G16_SFLOAT` with storage usage and no format check. The GTAO
  and depth-pyramid images check the same format (`VkSSAO.cpp:377-378`, `VkFrameData.cpp:232-233`). Desktop drivers
  support it, so the risk is low, but a failure would be a hard error rather than a logged fallback.
  **[verified (code); published (Vulkan spec: R16G16_SFLOAT storage is optional)]**
- The comparison sampler is `VK_FILTER_LINEAR` (`VkSunShadows.cpp:47`) on whatever depth format the cascades get.
  `SAMPLED_IMAGE_FILTER_LINEAR` is not required for depth formats. Every desktop vendor supports it for D24S8 and
  D32F, but nothing checks it. Without it the PCF would silently return nearest results. **[verified (code);
  published (Vulkan spec format feature requirements)]**
- `shaderStorageImageExtendedFormats` is not enabled while shaders declare `r8`, `r16f` and `rg16f` images
  (`VkContactShadows.cpp:194`, `VkFrameData.cpp:28-30`, `VkSSAO.cpp:60`, `VkSSR.cpp:210`). This is fine. The spec
  notes that the feature only guarantees format support, and that enabling it has no practical effect. The per-format
  checks the code does (`VkContactShadows.cpp:470`, R8 falling back to R16F) are the correct mechanism.
  **[published (Vulkan spec, feature note)]**
- **Fix:** add the two checks with a logged fallback (SSR off; PCF with nearest taps). Five lines each.

### X11. Debug overlay only in the SDL build on Windows (low)

- `src/RHI/DebugOverlay.cpp:2,568`: the F10 overlay compiles only with `VIBLIVION_SDL`. The default Windows build is
  SDL (`toolchain/build_x64.py:20`), so it works there. The `VIBLIVION_SDL=0` Win32 build has no overlay, which is the
  only UI for most fork settings (the Video menu covers some). **[verified]**
- **Fix:** none needed. State it in the README so Win32-build users know to use the ini.

## 14.5 Findings: tuning and budgets measured only on a TBDR GPU

### X5. Receiver shader cost assumes HSR; on desktop it is multiplied by overdraw (high, for the next changes)

- **Where:** reduce-lighting-cost design.md:12-19 explains the cost through Apple's HSR. Its optional tasks 3.1
  (filter only where N·L > 0), 3.2 (gather early-out in the PCF) and 3.3 (fewer PCSS taps on Ultra) are left undone
  as "not needed" (`openspec/changes/reduce-lighting-cost/tasks.md:16-18`), because after the writes moved to the
  colour attachment the M5 met the limits. **[verified]**
- **Risk:** on an IMR GPU, every receiver fragment that passes the depth test at draw time runs the whole shader:
  derivatives, the 9 compare taps (PCF), 16+16 taps on Ultra (PCSS), 1–4 GTAO fetches, the tag write. Overdraw in an
  Oblivion exterior (grass, trees, overlapping statics) is typically 2–4× for opaque geometry, unless the engine draws
  front to back. The M5 numbers (High +1.5 ms, Ultra +2.5 ms over quality 0) count each visible pixel about once.
  **[published (IMR early-Z behaviour); assumption (overdraw factor; engine opaque order not checked)]**
- **Fix:** before the point-light atlas adds more per-fragment taps to the same receivers, do tasks 3.1 and 3.2. They
  give the same image and are cheaper on every GPU, including the Mac where HSR misses (blended receivers, alpha
  test). The point-light shadow lookup should follow the same rule: skip it where the light's term is zero
  (outside the radius, N·L ≤ 0) before sampling the atlas.

### X6. The "no depth pre-pass" choice is TBDR-motivated; desktop wants the option (medium)

- **Where:** research 6.3 ("On TBDR, HSR makes a full opaque pre-pass usually unnecessary"), open question Q5 (to be
  measured with Metal System Trace only). The sky ambient uses the previous frame's GTAO instead of same-frame AO
  (add-sky-ambient design.md:108-121). **[verified]**
- **Risk:** without a pre-pass, desktop GPUs get early-Z only where the engine's order happens to be front to back.
  A depth-only opaque pre-pass would cap X5's overdraw at about 1× for the heavy receivers, and would allow
  same-frame AO in the ambient term (no reprojection ghosting). On the Mac it may not pay. **[assumption]**
- **Fix:** keep the current path as the default. Answer Q5 on both architectures, and allow a per-platform default
  (a preset key such as `bDepthPrepass`) rather than one answer for all.

### X7. Quality presets and GPU budgets are calibrated at 3024×1834 on an M5 Pro (medium)

- **Where:** research 8.1-8.4: the 13 ms budget, the preset table and the per-feature costs are M5 Pro at native
  3024×1834 (5.55 Mpx). Desktop figures were converted to the M5 as "RTX 2060–3060 class ±2×" (research 3.6,
  11.3). Every change's "basic cost check" is one City Isle run on the Mac (the cost sections of the designs). **[verified]**
- **Risk:**
  - Desktop players usually run 1920×1080 (2.07 Mpx) or 2560×1440 (3.69 Mpx), so pixel-bound effects cost less
    per frame than on the Mac panel.
  - Vertex-bound work does not scale with resolution and is relatively cheap on desktop: cascades, an atlas with
    many views, grass. Where the Mac paid for TBDR-specific costs (pass restarts, alpha-tested casters defeating
    HSR, research R2 and R10), desktop pays less.
  - The other way round: integrated GPUs (Intel Iris Xe, Arc iGPUs, AMD 680M/780M) and the Steam Deck (RDNA2,
    about 1.6 TFLOPS, Linux/RADV) are several times weaker than an M5 Pro. The presets have no data point for them.
    **[published (vendor specs); estimate (relative cost)]**
  - The research itself flags thermal throttling as a Mac (14-inch chassis) risk (R5). Desktop has the opposite
    profile: sustained clocks, less memory bandwidth per FLOP on mid-range cards. **[published (research 11.1)]**
- **Fix:** in measure-render-costs, record cost per Mpx alongside the frame time, so it converts to other
  resolutions. When a Windows machine is available, run the benchmark suite once on one IMR GPU (any NVIDIA or AMD)
  at 1440p, plus one weak GPU if possible, and recheck which preset each lands in. `toolchain/tools/bench/bench.py`
  needs small changes first (X9).

### X8. Memory: the unified 64 GB Mac never shows VRAM pressure (low–medium)

- **Where:** the fork adds several full-resolution targets: the receiver tag (R32G32_UINT, 44 MB at 3024×1834,
  `VkSkyAmbient.cpp:108`), GTAO and the depth pyramid, SSR images and pyramid, froxel volumes, four cascades of up to
  2048² depth (D32S8, about 5–8 bytes per texel) plus an R32F colour target each (`Main.cpp:4640`). Several use
  dedicated allocations (`VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT`, 7 sites). **[verified]**
- **Risk:** on a 4–8 GB discrete GPU with texture mods, oversubscription makes WDDM page memory over PCIe, which shows
  up as hitches, not errors. Dedicated allocations count against `maxMemoryAllocationCount` (4096 on Windows
  drivers). The fork's few dozen are far from it, but a per-light atlas page done the same way would add more.
  **[published (gpuinfo.org limits); assumption (fork totals)]**
- **Fix:** log the sum of effect allocations at startup. The cascade colour targets (64 MB at Ultra) are the cheapest
  to remove (14.3). Make the atlas one allocation.

## 14.6 Findings: tooling, docs and future features

### X9. Benchmark tooling assumes macOS (low)

- `toolchain/tools/bench/bench.py:213-221` records `platform.mac_ver()` and reads the chip with
  `sysctl -n machdep.cpu.brand_string`. Defaults point at `build/macos/Oblivion` (`:434`) and `build/macos/bench`
  (`:447`). The report header prints "macOS" (`:358`). The run loop itself (`subprocess.Popen`, ini beside the exe) is
  portable. **[verified]**
- **Fix:** branch the metadata on `sys.platform` (Windows: `platform.processor()` and the GPU name from `RHI.log`) and
  make the default exe per platform. Needed before X7's desktop run.

### X12. Planned features that MoltenVK has but some desktop drivers lack (low, watch list)

- Research 3.3 lists as "Exposed": fragment shader interlock (MoltenVK yes; KosmicKrisp no; AMD Windows drivers
  historically no), `depthBounds` (considered for light volumes, Q10; not exposed on some Intel parts), fragment
  shader barycentrics, float atomics. None is used today. **[verified (research doc); assumption (desktop gaps; check
  gpuinfo.org before use)]**
- **Fix:** extend the rule in research 6.5 from "both Apple drivers" to "both Apple drivers and the three desktop
  vendors, or a fallback". Add a desktop column (NVIDIA / AMD / Intel, Windows and Linux) to the capability matrix
  in 3.3.

### X13. Specs still describe the removed storage buffers (low, docs only)

- `openspec/changes/add-sky-ambient/design.md:117` still describes the mark as "binding 52, atomicMin". Binding 52
  is now the water block (`VkShaderInterface.h:59`). The archived sun-shadows design (`:155-163`) describes the binding
  50 record and the `.length()` workaround as current. **[verified]**
- **Fix:** add a one-line "superseded by reduce-lighting-cost (receiver tag)" note when those changes are archived, so
  nobody reintroduces fragment atomics from the old text.

### Linux notes

- Linux shares the desktop findings (X3–X8, X12). Release builds link glslang statically (`CMakeLists.txt:219`); dev
  builds load `libshaderc_shared.so` (`ShaderCompiler.cpp:97`). The NVK case is already handled (depth copies,
  `VkDevice.cpp:448`). RADV (the Steam Deck) behaves like AMD on Windows for X4 (D32S8) and like the weak-GPU case in
  X7. **[verified (code); assumption (Deck behaviour)]**
- Switch is out of scope here. The effects gate on capabilities, not cost, so its presets must keep them off.
  **[assumption]**

## 14.7 What to fix before the next rendering changes

In order. The first four are cheap and remove the risk of building the point-light atlas on an untested base.

1. **X1: split `kWaterPS` into literals under 16 KB**, and add the literal-length check to `lint.py`. Minutes. The
   Windows build is broken until this lands.
2. **X3: core and sync validation runs on the Mac with every fork effect on** (City Isle and Vilverin, High and
   Ultra). An hour. Fix what it reports before adding more passes.
3. **X2: run `release.yml` by hand for Windows and Linux** (artifacts only) after step 1, and keep doing it per
   rendering change, or add an MSVC compile job for `src/RHI`.
4. **Point-light atlas design rules (14.3):** depth-only with no colour target; an explicit `D16_UNORM` or
   `D32_SFLOAT` format without stencil; one comparison slot (s13) plus a lights block, which fits in the push set
   (25–26 of 32); a format check for linear compare filtering; the lookup skipped where the light's term is zero.
   Write these into the change's design.md.
5. **X5: do reduce-lighting-cost tasks 3.1 and 3.2** (filter only where lit; gather early-out) before the atlas adds
   taps to the same receivers. Same image, cheaper on every GPU.
6. **X4: move the sun cascades to the same depth-only format** as the atlas, so caster bias is tuned once for every
   vendor. Drop their R32F colour target outside the debug view (X8).
7. **X10: the two missing format checks** (SSR pyramid, linear compare).
8. **X7 and X9: one desktop benchmark pass** (bench.py made platform-neutral first) when a Windows machine is
   available. Then decide the depth pre-pass question per platform (X6).
9. **X12 and X13: documentation**: a desktop column in research 3.3, the wider portability rule in 6.5, and the
   superseded notes in the old designs.

Not recommended: lifting the 16-sampler limit on desktop only, or an RT shadow path now. Both would add a second code
path for no visible gain at the planned light counts. The atlas is the right design on every platform.
