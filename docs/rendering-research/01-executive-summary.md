# 1. Executive summary

## The short answer

1. **The GPU is not the problem; how we spend it is.** The unmodified game renders an exterior frame in about
   **5.0 ms GPU** and an interior in **2.1 ms** at native 3024×1834 on the M5 Pro **[measured]**. A 60 fps target with a
   15–20 % thermal margin leaves roughly 13–14 ms **[estimate]**, so there are about 8–11 ms of GPU time to spend on
   better rendering.
2. **Today most of that headroom goes to one post effect.** With the current port effects enabled (SSAO, SMAA,
   sharpening, LUT grading, vignette, mip-chain bloom), the frame rises to **11.8 ms exterior / 11.2 ms interior**
   **[measured]**. About **5 ms (exterior) and 8 ms (interior)** of that is the full-resolution 16-sample SSAO pass
   **[measured, as the difference in the "scene" category; see appendix B]**. Rebuilding ambient occlusion at half
   resolution with a depth pyramid (GTAO-class) is the single cheapest way to free budget for real lighting work.
3. **Our biggest structural advantage is that we own the game's source code.** viblivion is not a D3D9 wrapper. The
   engine already renders the scene from other viewpoints (actor shadow frustum depth maps, an orthographic canopy
   mask, planar water reflections) **[verified]**. World-space techniques that were near-impossible for Oblivion
   Reloaded or ENB, sun cascaded shadow maps above all, are ordinary engine work here.
4. **The biggest visual gap in Oblivion is lighting, not post-processing.** The game has no sun shadows on terrain,
   buildings or trees, a flat ambient colour, no height fog, and linear distance fog **[verified]**. Those are the
   features that make it look dated. The recommended order is: sun shadows, sky-driven directional ambient with
   better AO, physically-shaped fog and aerial perspective that keep the weather's own colours, then terrain and foliage
   shading.
5. **Hardware ray tracing and mesh shaders exist on the M5 Pro but are not reachable through Vulkan.** Neither
   MoltenVK 1.4.2 nor KosmicKrisp exposes them **[verified on device / published]**. The only route is Metal interop
   through `VK_EXT_metal_objects`, which is unproven and MoltenVK-only. Nothing in the core plan depends on it.
6. **MoltenVK is deprecated (Khronos, Oct–Nov 2026); KosmicKrisp is the recommended driver now** **[published, verified
   in the MoltenVK README]**. The renderer should stay portable across both, avoid features only one driver has (or
   gate them), and test on KosmicKrisp early. A Vulkan SDK update planned for mid-December 2026 removes the
   `VK_KHR_portability_subset` header; `src/RHI/Vulkan/VkDevice.cpp:8` includes it **[verified]**, so this is a near-term
   build risk.
7. **Stay forward; do not rewrite the renderer.** A full deferred renderer, a visibility buffer or a GPU-driven
   rewrite would cost months and break the "original shaders and mods keep working" property, for little gain at
   Oblivion's light counts. The recommended architecture adds three things to the existing forward multipass
   renderer:
   - a small set of **replacement shaders** for the main material classes, falling back to the original shaders;
   - a **thin G-buffer** (normals plus a few material bits) written alongside the forward pass;
   - **compute passes** between render passes.

## What to implement, prototype and avoid

| Decision | Items |
|---|---|
| **Implement first** | Half-resolution GTAO with a depth pyramid in place of the current SSAO. A better upscale filter for the existing scene scale (`iSceneScale` 50–100 % and `bAdaptiveResolution` already exist **[verified]**). Engine-side sun cascaded shadow maps (stable, cached far cascades). Screen-space contact shadows. Sky-driven SH ambient. Exponential height fog that keeps the weather's fog colours and distances. A GPU timing harness with fixed benchmark scenes. |
| **Prototype before committing** | Replacement shaders plus a thin G-buffer for the SLS lighting class. Visibility-bitmask indirect light (SSILVB). Analytic sky and aerial perspective palette-locked to the weather colours. Stochastic / hex-tiled terrain sampling. Froxel volumetric fog. KosmicKrisp as a second driver. MetalFX via `VK_EXT_metal_objects` (time-boxed). |
| **Avoid** | Full PBR conversion of original assets. Hardware RT plans through Vulkan. Virtual shadow maps. Visibility buffer or GPU-driven rendering. Voxel cone tracing. 3D radiance cascades. Tessellation in the main pass on MoltenVK. Volumetric clouds replacing the authored 2D cloud layers (only as an optional mode). NVIDIA/AMD vendor SDKs that need DXR or RDNA. |

## Most visual improvement per GPU millisecond (all [estimate] until measured)

| Rank | Feature | Expected cost at native res | Why it ranks here |
|---|---|---|---|
| 1 | GTAO at half resolution (replacing the current SSAO) | **Saves** about 3–6 ms versus today; costs 0.6–1.5 ms itself | Same or better image, and it pays for everything below |
| 2 | Contact shadows (screen-space, one light) | 0.3–0.6 ms | Grounds grass, clutter and NPCs; works where no shadow map reaches |
| 3 | Sky-driven SH ambient × AO | 0.1–0.3 ms | Replaces the flat ambient; time of day and weather come for free from the game's own colours |
| 4 | Exponential height fog | < 0.3 ms | Valleys, lakes and the Imperial City silhouette gain depth; uses the weather's fog colours |
| 5 | Sun cascaded shadow maps | 2–4 ms | The largest single visual upgrade, but also the largest cost |
| 6 | Terrain anti-tiling and height-based layer blending | 0.3–1.0 ms | Oblivion's most visible texture weakness |
| 7 | Foliage transmission and wrap lighting | < 0.2 ms | Large payoff at sunrise and sunset; needs replacement shaders |

## Biggest risks

- The thin G-buffer and replacement shaders are the enabler for most later work, but how cleanly the translated SM2
  shaders can be replaced per material class is not yet known. This needs a prototype before any large commitment
  (section 11, R1).
- MoltenVK hides render-pass splits (barriers, tessellation, local read). They cost bandwidth that our profiler does not
  show at draw level. Metal System Trace is needed to see them (section 9).
- Thermal behaviour of the 14-inch chassis under sustained load is unmeasured. No published 14-inch M5 Pro (20-core)
  sustained GPU number was found.
