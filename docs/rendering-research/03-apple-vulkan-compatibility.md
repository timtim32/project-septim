# 3. Apple Silicon and Vulkan compatibility

## 3.1 The target

| Item | Value | Label |
|---|---|---|
| Machine | MacBook Pro 14-inch, Mac17,9, 3024×1964 panel | [verified] |
| SoC | Apple M5 Pro, 18-core CPU, 20-core GPU, 64 GB unified memory | [verified] (system_profiler) |
| OS | macOS 27.0 | [verified] |
| Vulkan driver | MoltenVK 1.4.2 (Homebrew), reports Vulkan 1.3; the game creates a 1.2 instance | [verified] |
| GPU family | Apple10 | [published] Metal Feature Set Tables, 2026-10-23 |
| Memory bandwidth | up to 307 GB/s, shared with the CPU | [published] Apple Newsroom 2026-03-03 |
| M5 GPU changes | 2× FP16 and "complex" ALU rate, 2× geometry throughput, 2nd-generation Dynamic Caching, lossless compression also for compute-written textures, 3rd-generation RT | [published] Apple tech talk 111431 |
| FP32 TFLOPS | not published by Apple | — |

Two consequences of the M5 changes matter directly:

- **Half precision pays more than before.** Use `float16_t` / `mediump` in post and lighting shaders where precision
  allows.
- **Compute post-processing no longer loses texture compression.** Before M5, shader-written textures were stored
  uncompressed. Moving full-screen passes from fragment to compute no longer costs extra bandwidth on this GPU.

## 3.2 Driver situation

- **MoltenVK is deprecated.**
  - The deprecation notice is in the README since 2026-10-13 **[verified via the GitHub README]**.
  - Khronos (blog, 2026-11-25): MoltenVK is maintained by the community on a best-effort basis and will not add new
    Vulkan versions or extensions **[published]**.
  - The last release is 1.4.2 (2026-07-24). `main` has unreleased work: draw-indirect-count, `VK_EXT_multi_draw`, depth
    clip enable, nested command buffers.
- **KosmicKrisp** (LunarG, in Mesa, built on Metal 4):
  - Vulkan 1.4 conformant (September 2026) and now Khronos's recommended path on Apple Silicon with macOS 26+.
  - Installed with `brew install mesa` or via the Vulkan SDK (1.4.363.1).
  - No independent game benchmarks exist. Khronos/LunarG claim performance roughly tripled since the 1.3 milestone
    **[published, vendor claim]**.
- **Near-term build risk:**
  - The Vulkan SDK release planned for mid-December 2026 removes the provisional `VK_KHR_portability_subset` header
    extension ("code using it will stop building") **[published]**.
  - `RHI/Vulkan/VkDevice.cpp:8` includes `vulkan/vulkan_beta.h` for it, and lines 433-434 log its features **[verified]**.
  - Guard this before updating headers. Also re-check the portability enumeration behaviour, which changes in the
    same release.

**Recommendation:**

- Keep MoltenVK as the default for now; it is what everything was tested on.
- Add KosmicKrisp as a second ICD in the benchmark suite (Phase 1). Done on 2026-12-11: Mesa 26.3.2 runs the port
  correctly but 3–15× slower than MoltenVK in B1 and B6, and its timestamps were invalid in B6 (appendix B,
  "Second driver") **[measured]**. MoltenVK stays the default.
- Avoid depending on anything only one of the two offers without a fallback. See the table in 3.3.

## 3.3 Capability matrix

Legend:

- **Native**: Metal and the hardware support it.
- **Exposed**: our Vulkan driver exposes it, checked on the device (appendix A) for MoltenVK and published for
  KosmicKrisp.
- **Workaround**: possible only with emulation or Metal interop.
- **Unavailable**: not reachable from this project in practice.

| Feature | Metal / M5 hardware | MoltenVK 1.4.2 (our device) | KosmicKrisp | Classification for this project |
|---|---|---|---|---|
| Compute shaders, subgroups (size 32) | Native | Exposed [verified] | Exposed | **Exposed**: use freely |
| FP16 / int8 arithmetic | Native (2× rate on M5) | Exposed [verified] | Exposed | **Exposed** |
| Descriptor indexing / bindless (update-after-bind, 1M sampled images) | Argument buffers tier 2 | Exposed [verified] | Exposed | **Exposed**. Without update-after-bind the limit is 16 samplers / 256 images per stage. Enabling UAB moves Metal encoding to submit time (MoltenVK). |
| Buffer device address, timeline semaphores | Native | Exposed [verified] | Exposed | **Exposed** |
| Sampler min/max reduction (Hi-Z pyramids) | Native on Apple10 | Exposed [verified], native on macOS 26 | Exposed | **Exposed** |
| Dynamic rendering, sync2, extended dynamic state 1/2/3 | — | Exposed [verified] | Exposed | **Exposed** |
| Lazily allocated (memoryless) attachments | Native | Exposed: memory type 2 [verified] | Expected [assumption] | **Exposed, unused by us today** |
| `load_store_op_none` | Native | Exposed [verified] | Exposed | **Exposed, unused** |
| Multi-draw indirect | ICBs | Exposed, encoded as a CPU loop of Metal indirect draws [published] | Exposed, plus `VK_EXT_multi_draw` | **Exposed, but not GPU-driven on MoltenVK** |
| Draw-indirect-count | No direct equivalent | **Not exposed in 1.4.2** [verified] | Exposed | **Workaround**: fixed-size MDI with `instanceCount = 0` for culled draws |
| Tessellation | Native fixed-function tessellator | Exposed, but VS and TCS run as compute and **every tessellated draw splits the render pass** [published, source-level] | Software tessellator in compute, also splits | **Workaround / avoid in the main pass** |
| `dynamic_rendering_local_read` (tile reads) | Native framebuffer fetch | Exposed, but **emulated with a render-pass restart**, no tile memory benefit [published, source-level] | Real framebuffer fetch for colour inputs | **Exposed but no benefit on MoltenVK** |
| Fragment shader interlock (ROV) | Raster order groups | Exposed [verified] | **Not exposed** | **Workaround**: only with a fallback |
| Fragment shader barycentrics | Native | Exposed [verified] | Unverified | **Exposed on MoltenVK only (for now)** |
| Float atomics | Native | Exposed [verified] | — | **Exposed** |
| 64-bit buffer atomics | — | Not exposed [assumption; reported by the lighting research, not in our dump] | — | **Unavailable**: rules out compute rasterisation and visibility-buffer tricks |
| Depth bounds | Native on Apple10 | Exposed (`depthBounds = 1`) [verified]; native or emulated unknown | — | **Exposed**, cost unknown |
| Multiple queues / async compute | Multiple `MTLCommandQueue`s overlap at the driver's discretion | 4 families × 1 queue [verified]; tracked heaps can serialise passes (MoltenVK issue #2581) | **1 queue** | **Workaround**: gains are uncertain on TBDR; do not architect around it |
| Calibrated timestamps, present wait/id, memory budget, pipeline creation feedback | — | Exposed [verified] | Mostly | **Exposed** |
| GPU timestamps | Pass boundaries only | Exposed, but **resolved at the end of the current Metal pass** [published, source-level] | — | **Exposed with pass granularity**; per-draw timing is impossible |
| Pipeline statistics queries | — | Not exposed [verified] | Not exposed | **Unavailable** |
| Geometry shaders | No native stage | Not exposed [verified] | Emulated in compute | **Unavailable** (not needed) |
| Graphics pipeline library / shader objects | — | Not exposed [verified] | Not exposed | **Unavailable**: precompile and prewarm pipelines instead |
| Variable rate shading | Rasterisation rate maps (Metal only) | Not exposed [verified] | Not exposed | **Unavailable** |
| Mesh / task shaders | **Native** (hardware since M3) | Not exposed [verified] | Not exposed | **Unavailable through Vulkan** |
| Hardware ray tracing (acceleration structures, ray query) | **Native**, 3rd generation | Not exposed [verified] | Not exposed | **Workaround only**: Metal interop via `VK_EXT_metal_objects` (MoltenVK only), unproven |
| MetalFX upscaling / frame interpolation | Native | Not exposed; reachable through `VK_EXT_metal_objects` [published, untested] | No `metal_objects` | **Workaround only**, MoltenVK only, experimental |
| shaderFloat64 | No FP64 | Not exposed | Not exposed | **Unavailable** (not needed) |
| BC1–7 texture compression | Native | Exposed [verified] | Exposed | **Exposed**: BC5 for normals and BC7 for new data are available |
| ASTC (incl. HDR) | Native | Exposed [verified] | Exposed | **Exposed** (not needed for PC assets) |
| sRGB texture formats | Native | Exposed | Exposed | **Exposed, unused by us** (the game lights in gamma space) |

## 3.4 TBDR rules that apply to every new pass

From Apple's TBDR guidance and the MoltenVK source review in the research notes (web_apple, sections 1.2 and 2.4):

1. **Every attachment load and store goes to DRAM.** Clear or `DONT_CARE` on load; `DONT_CARE` or `NONE` on store for
   anything not read later. Use the lazily-allocated memory type for depth and MSAA attachments that never leave the
   pass.
2. **Do not break the main pass.** In MoltenVK the following each end the Metal render pass and start a new one, with
   a full store and load:
   - a barrier inside a pass that moves an image to `GENERAL`;
   - a by-region input-attachment dependency;
   - any local-read remap;
   - a tessellated draw;
   - a triangle fan (converted with a compute pass);
   - draw-indirect-count (on MoltenVK `main`).
3. **Draw order for hidden-surface removal:** opaque, then alpha-tested (discard), then blended. Do not interleave.
   Alpha-tested foliage defeats HSR. A depth-only pre-pass for alpha-tested foliage followed by an `EQUAL` depth test
   may help, but measure it first.
4. **Full-screen passes that read neighbours belong in compute**, between render passes. They no longer lose
   compression on M5.
5. **Upload textures with buffer-to-image copies**, not `VK_EXT_host_image_copy`. MoltenVK implements the latter with
   `replaceRegion`, which leaves textures uncompressed.
6. **Prefer dedicated allocations for resources passed between passes.** Sub-allocated tracked heaps can make Metal
   serialise work that Vulkan barriers say may overlap.

## 3.5 What this rules in and out

**Ruled in, with no workarounds:**

- compute-based screen-space lighting (AO, indirect light, contact shadows, SSR);
- froxel volumes and sky lookup tables;
- cascaded shadow maps rendered by the engine;
- clustered light lists built in compute;
- bindless textures for our own passes;
- half-precision shading.

**Ruled out through Vulkan:**

- hardware ray tracing;
- mesh-shader geometry pipelines;
- variable-rate shading;
- GPU-driven draw counts (on MoltenVK 1.4.2);
- tile-memory deferred shading (on MoltenVK);
- visibility-buffer techniques that need 64-bit atomics.

**Possible only through Metal interop (`VK_EXT_metal_objects`, MoltenVK only):**

- hardware ray-traced shadows, AO or GI;
- MetalFX temporal upscaling and frame interpolation.

No public project combining MoltenVK with these was found. Treat it as an experiment with a fixed time box (Phase 5).

## 3.6 Realistic GPU budget

| Data point | Value | Label |
|---|---|---|
| Vanilla Oblivion exterior at native 3024×1834 | 5.0 ms GPU | [measured] |
| Vanilla Oblivion interior at native | 2.1 ms GPU | [measured] |
| Cyberpunk 2077 Ultra, no upscaling, M5 Pro 20c, 16-inch MBP | 57.8 fps at 1080p, 33.4 fps at 1440p | [published] Notebookcheck |
| 3DMark Steel Nomad, M5 Pro 20c | 2323 (about RTX 5060 Laptop class) | [published] Notebookcheck |
| 14-inch M5 Pro 16c, Cyberpunk RT after several minutes | about −20 % from the start | [published, low reliability] Lapzenlab |
| Sustained 14-inch M5 Pro 20c GPU throughput | **unknown** | — |
| 60 fps frame budget after a 15–20 % thermal margin | about 13–14 ms GPU | [estimate] |

Desktop numbers in the technique sections are converted to this GPU only as rough ranges. A mid-range desktop GPU (RTX
2060–3060 class, ±2×) is the comparison used **[estimate]**. Every such figure is labelled and must be measured
(section 9).
