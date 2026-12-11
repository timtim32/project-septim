# 13. Prioritised recommendations

## 13.1 Implement (in this order)

1. **Benchmark scenes, per-effect GPU timestamps and an image-diff script.**
   - Why: without them nothing below can be judged.
   - Cost: none at runtime.
2. **Guard `VK_KHR_portability_subset`; first KosmicKrisp run.**
   - Why: a known build break is coming, and a deprecated driver is our only tested path.
3. **`FrameParams` and the depth pyramid.**
   - Why: shared inputs for every screen-space and volumetric effect.
4. **GTAO at half resolution in place of today's SSAO.**
   - Saves about 4–6 ms at the user's current settings **[estimate, from 5–8 ms measured]**.
5. **Contact shadows (Bend algorithm).** 0.3–0.6 ms **[estimate]**; grounds everything.
6. **Palette-locked exponential height fog.** < 0.3 ms **[estimate]**.
7. **Spatial upscaler for the existing scene scale; water reflection tiers as preset settings.**
8. **Replacement-shader prototype on SLS exterior lighting.**
   - Go/no-go for the rest of the plan.
9. **Sun cascaded shadow maps (engine-rendered, cached) and sky-driven SH ambient.**
   - Why: the largest visual upgrade.
   - Cost: about 2–4 ms **[estimate]**.

## 13.2 Prototype (decide after measuring)

- SSILVB indirect light (Ultra).
- Sky-visibility probes.
- Heightmap terrain shadows.
- Froxel volumetric fog with shadowed sun.
- Palette-locked physical sky and aerial perspective.
- Terrain anti-tiling with height blending.
- Water refraction and absorption.
- Pre-integrated skin.
- Clustered lighting (interiors first).
- MetalFX through `VK_EXT_metal_objects` (time-boxed, experimental).

## 13.3 Avoid

| Avoid | Reason |
|---|---|
| Hardware ray tracing, mesh shaders, VRS through Vulkan | Not exposed by MoltenVK or KosmicKrisp (section 3) |
| Virtual shadow maps, visibility buffer, GPU-driven rewrite | Need features this platform lacks; poor fit for an engine that issues its own draws |
| Full deferred rewrite | Bandwidth cost on TBDR, no tile-memory benefit on MoltenVK, breaks the original-shader fallback |
| Full PBR conversion of original assets; ML-generated material packs as a requirement | Breaks art identity and mod compatibility; CHORD's licence is research-only |
| Dynamic SDF / voxel / radiance-cascade GI | High cost, high art risk, research-grade or Windows-centric code |
| Tessellation in the main pass | Each tessellated draw splits the render pass on MoltenVK; UV-seam cracks |
| Volumetric clouds replacing the 2D cloud layers | The 2D layers are the art direction; optional mode at most |
| Copying GPL code (Community Shaders, OpenMW, Oblivion Reloaded) | Licence not settled (R8); OR has additional terms |
| Async compute as an architectural assumption | Unproven on MoltenVK, impossible on KosmicKrisp |

## 13.4 Most visual improvement per GPU millisecond

All costs are **[estimate]** at native resolution; gains are judgement (section 5).

| Rank | Feature | ms | Why it is efficient |
|---|---|---|---|
| 1 | GTAO replacing current SSAO | −4 to −6 net | Same image or better, while paying for everything else |
| 2 | Sky-driven SH ambient × AO | < 0.1 | Removes the flat-ambient look; uses the weather's own colours |
| 3 | LOD brightness matching | ~0 | Removes the 5×5-grid seam in every exterior view |
| 4 | Foliage transmission and wrap | ~0 | Forests at dawn and dusk; Oblivion is mostly forest |
| 5 | Height fog | < 0.3 | Depth and scale on every vista |
| 6 | Contact shadows | 0.3–0.6 | Grounds grass, clutter and NPCs |
| 7 | Sky-visibility probes | 0.1–0.3 | Keeps the new ambient from leaking; makes 2 work |
| 8 | Terrain anti-tiling | 0.3–1.0 | Fixes the most obvious texture repetition |
| 9 | Water refraction and absorption | 0.3–0.6 | Lakes and rivers stop looking like painted planes |
| 10 | Sun cascaded shadows | 2–4 | Largest absolute gain, but the most milliseconds |

Items 2, 3, 4 and 8 depend on the replacement-shader enabler (E2). That is why its prototype is ranked so early
despite having no visible effect on its own.

## 13.5 What this means for the open OpenSpec changes

Status (2026-12-11, after review): these changes were created or rewritten in `openspec/changes/` as listed. At the
user's request the lighting work (sun shadows, sky ambient) became changes straight away, gated on the
replacement-shader go/no-go inside `add-replacement-shaders`.

| Change | Proposal |
|---|---|
| `add-contact-shadows` | **Keep and move to the front.** Rewrite the design around the Bend wavefront algorithm (Apache-2.0) in compute, with the depth pyramid and `FrameParams` sun direction. Requirement: applies to the sun only once replacement shaders exist; until then it is a darkening multiply with a strength setting. |
| `add-height-fog` | **Keep, move up, and tighten.** Add the palette lock: fog colour from the weather, extinction derived from the weather's fog-far, no change at fog-far. State how it combines with the engine's per-vertex fog (only the height term on top), so fog is not applied twice. |
| `add-sun-shafts` | **Keep as the cheap Low/Medium option**, screen-space radial blur from the sun's screen position. Note in the design that froxel volumetric fog (A3) supersedes it at High and above, once sun cascades exist. |
| `add-screen-space-reflections` | **Defer to Phase 4 and narrow the scope** to water and flagged glossy surfaces. It needs real normals and gloss (thin G-buffer) and a probe fallback; without them it shows the artefacts seen in Oblivion Remastered. |
| `add-depth-of-field` | **Keep as optional post** (off by default, menu and dialogue use). Low priority: it is conventional post-processing, which the brief deprioritises. |
| `add-motion-blur` | **Defer.** Needs motion vectors (Phase 4). Low priority for the same reason. |
| **New:** `improve-ambient-occlusion` | GTAO at half resolution with a depth pyramid, replacing the current SSAO. Phase 1. |
| **New:** `add-frame-params-and-depth-pyramid` | Enablers E1 and E4. Phase 1. |
| **New:** `add-benchmark-suite` | Section 9 tooling. Phase 1. |
| **New:** `add-replacement-shaders` | Enabler E2 on SLS exterior lighting, exact reproduction first. Its spike is the go/no-go for the lighting changes. |
| **New:** `add-volumetric-lighting` | A3, froxel volume with cascade-shadowed sun; replaces the height fog pass and sun shafts while on. Created after review. |
| **New:** `add-sun-shadows`, `add-sky-ambient` | S1 and L3. Created now; each design records a screen-space fallback in case the E2 spike fails. |

The roadmap order in `openspec/config.yaml` would then become:

1. `add-benchmark-suite`
2. `add-frame-params-and-depth-pyramid`
3. `improve-ambient-occlusion`
4. `add-contact-shadows`
5. `add-height-fog`
6. `add-replacement-shaders`
7. `add-sun-shadows`
8. `add-sky-ambient`
9. `add-volumetric-lighting`
10. `add-sun-shafts`
11. later: `add-screen-space-reflections`, `add-depth-of-field`, `add-motion-blur`
