# 11. Risks and open questions

## 11.1 Risks

| ID | Risk | Likelihood | Impact | Mitigation |
|---|---|---|---|---|
| R1 | **Replacement shaders cannot reproduce the original SM2 output exactly**, or need too much per-shader constant knowledge. Package 013 has 301 pixel shaders across many permutations (lights, fog, shadows, parallax, env, specular) | Medium | High: S1 (properly), L3, M4, T1, T3 and W2 all depend on it | Prototype on one class first (Phase 1), using the CTABs already parsed by `scripts/ctab.py`. Fallback plan: a screen-space sun shadow mask from the cascades, multiplied into the lit colour. Worse, because ambient gets shadowed too, but independent of E2. |
| R2 | **MoltenVK hidden render-pass splits** make new passes more expensive than their shader cost | Medium | Medium | Metal System Trace per phase. Follow the rules in §3.4. Keep compute between passes, not inside them. |
| R3 | **MoltenVK deprecation**: unfixed bugs, no new extensions | High (certain) | Medium | Test KosmicKrisp from Phase 1. Use only features both drivers expose, or gate them. |
| R4 | **The December 2026 Vulkan SDK removes `VK_KHR_portability_subset`**, and `VkDevice.cpp` includes `vulkan_beta.h` for it | High | Low–medium (build breaks on header update) | Guard it in Phase 1 before updating headers or the Homebrew packages. |
| R5 | **Thermal throttling in the 14-inch chassis** makes sustained performance lower than short benchmarks | Medium | Medium | 15–20 % margin in all budgets. 15-minute sustained runs. Adaptive resolution as the safety net. |
| R6 | **Art-direction drift**: AO double-darkening on baked diffuse, darker scenes from SSGI, physical sky replacing authored colours, shadows too dark without directional ambient | Medium | High (the brief's main constraint) | Every look feature has a strength setting and a vanilla-equal off state. Palette lock for sky and fog. Weather colours stay authoritative. A visual review at every phase exit, with scenes B1–B8 at dawn, noon, dusk and night. |
| R7 | **Mod compatibility**: mods with custom meshes that rely on shader-specific behaviour, or mods that change shader packages | Low–medium | Medium | Per-class fallback switches; original shaders for any unregistered shader. Test with a few popular mesh and texture mods. |
| R8 | **Licence**: no licence file was found in the repository root. GPL-3 sources (Community Shaders, OpenMW, Oblivion Reloaded with extra terms) cannot be copied unless the project's licence allows it | — | Medium | Treat GPL projects as ideas only. Reuse MIT, BSD and Apache code with attribution. Decide the project's own licence. |
| R9 | **Engine-side CPU cost** of cascade culling and drawing, on top of the 5.5 ms simulation with 15–34 ms p99 spikes | Medium | Medium | Cascade caching. Measure engine time per cascade. Move culling to workers where possible. |
| R10 | **Alpha-tested foliage** in shadow cascades and pre-passes is costly on TBDR (discard defeats HSR) | High | Medium | Lower-detail casters for trees, no grass in cascades (contact shadows instead), cached far cascades. |
| R11 | **Pipeline creation stutter**: new replacement shaders and effect pipelines are not prewarmed; no graphics pipeline library on this device | Medium | Medium | Add replacement and effect pipelines to the prewarm manifest. Persist the pipeline cache. Count `pipelines_created` in benchmarks. |
| R12 | **Metal-interop experiments** (MetalFX, ray tracing) are MoltenVK-only and unproven; no public example exists | High | Low (they are optional) | Time-box. Never put them on the critical path. |

## 11.2 Open questions (to answer by measurement or prototype)

| ID | Question | How to answer | Phase |
|---|---|---|---|
| Q1 | What does vanilla cost in the heavy scenes (B2–B5, B8, B9)? | Benchmark runs | 1 |
| Q2 | How much of today's SSAO cost is the quarter-screen radius cap scattering texture reads, versus resolution? | Per-effect timestamps at several radii | 1 |
| Q3 | Are debug-utils labels active in normal (non-profiled) runs, and do they split passes? | Metal System Trace with and without the extension | 1 |
| Q4 | Does KosmicKrisp run the game correctly, and how fast relative to MoltenVK? | B1 and B6 on both drivers | 1 |
| Q5 | Does a depth-only pre-pass of opaque geometry pay for itself (AO before shading, foliage HSR)? | A/B with Metal System Trace | 2 |
| Q6 | How exactly is the scaled scene upscaled today (filter, pass)? | Read the HDR final combine path with `iSceneScale` < 100 | 1 |
| Q7 | Is depth D32_SFLOAT_S8_UINT on M5 (no D24S8)? What does that cost the pyramid? | Log the chosen format | 1 |
| Q8 | How often do occlusion-query FLUSH spins submit early in real scenes? | Count `submits` > 1 in VkProfile.csv for B1–B9 | 1 |
| Q9 | Can the replacement-shader approach handle the landscape multipass (one pass per layer)? | Prototype in Phase 3 | 3 |
| Q10 | Is `depthBounds` on MoltenVK native (Apple10) or emulated? | Microbenchmark or MoltenVK source | 4 (only for light volumes) |
| Q11 | Do separate Vulkan queues overlap on MoltenVK for our workload? | Metal System Trace | Only if async compute is reconsidered |
| Q12 | Does `VK_EXT_metal_objects` with MetalFX work with our image formats and usage flags, and can pacing be handled? | Phase 5 proof of concept | 5 |

## 11.3 Assumptions used in this research

The ones carried into budgets, collected here so they are easy to challenge:

- Vanilla worst exterior ≈ 7 ms at native; 70 % of the vanilla frame is pixel-bound (section 8.4).
- Desktop-to-M5 Pro conversion: an RTX 2060–3060 class ±2× for compute effects.
- Mods do not depend on shader-package replacement (R7).
- Parallax height is in diffuse alpha for the PAR family.
- The 5–8 ms SSAO cost is the whole "scene" delta between the two runs. It is the only port effect inside that event,
  but the runs were not interleaved, so thermal state differed slightly.
