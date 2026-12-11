# 10. Roadmap

Five phases. Each phase ends with a measured benchmark report (section 9) and a review before the next phase is
specified. Durations assume one developer working with Claude, and are rough **[estimate]**.

## Phase 1: Measure, free the budget, cheap wins (about 3–5 weeks)

**Goal:** a reliable measurement baseline and about 4–6 ms of GPU time freed, plus first visible gains that need no
engine-side shader work.

| Item | Ref | Notes |
|---|---|---|
| Benchmark scenes B1–B9 as harness files, per-effect GPU timestamps, image-diff script, macOS-adapted suite runner | §9 | Prerequisite for everything |
| Guard `VK_KHR_portability_subset` for the December SDK; first KosmicKrisp run of B1 and B6 | §3.2 | Build risk; second-driver baseline |
| `FrameParams`: camera (current and previous), sun, weather colours, fog, interior | E1 | Small engine change |
| Depth pyramid and linear depth (compute) | E4 | Shared input |
| GTAO at half resolution replacing the current SSAO, same settings surface | L1 | Biggest budget win |
| Contact shadows (Bend algorithm) | S2 | Rework of the open change `add-contact-shadows` |
| Palette-locked exponential height fog | A1 | Rework of the open change `add-height-fog` |
| Spatial upscaler for `iSceneScale` | E6 | Makes the Low and Medium presets viable |
| Water reflection detail tiers via presets | W1 | Mostly existing flags |
| Prototype: replacement-shader mechanism on SLS2xxx exterior lighting, exact reproduction first | E2 | **Go/no-go decision for Phase 2** |

**Exit criteria:**

- B1/B6 at the user's settings are at least 4 ms faster.
- The E2 prototype reproduces the original SLS output within a small image-diff tolerance, at equal or lower GPU
  cost. Otherwise Phase 2 falls back to screen-space shadow masks (see risk R1).

## Phase 2: Sun shadows and directional ambient (about 6–10 weeks)

**Goal:** the largest visual upgrade, done properly.

| Item | Ref |
|---|---|
| Replacement shaders for SLS lighting, terrain and LOD (with per-class fallback switches) | E2 |
| Engine sun cascades: stable fit, cached far cascades, sun-step quantisation, PCF | S1 |
| Sky-driven SH ambient × AO; WTHR ambient as the floor; interiors keep XCLL | L3 |
| Thin G-buffer side outputs (normal, material byte) from replacement shaders | E3 |
| Effect scheduler / render-graph-lite: transient images, `DONT_CARE` stores, memoryless attachments where possible | E5 |
| Quality presets Low / Medium / High wired to ini keys and the F10 overlay | §8 |

**Exit criteria:** High meets 13 ms at p95 in B1–B5, and the visual review accepts the shadow and ambient look.

## Phase 3: Environment and materials (about 8–12 weeks)

| Item | Ref |
|---|---|
| Replacement shaders for SpeedTree, grass, skin; foliage transmission and wrap; pre-integrated skin; specular AA | E2, M3, M4, L9 |
| LOD brightness matching and dithered transitions | T3 |
| Terrain anti-tiling, height blending, slope-gated biplanar | T1, T2 |
| Sky-visibility probes | L4 |
| Heightmap terrain shadows | S3 |
| Froxel volumetric fog with cascade-shadowed sun | A3 |
| Palette-locked physical sky and aerial perspective (prototype, low default) | A2 |
| Water refraction, absorption, foam and glint | W2, W3 |
| SSILVB prototype for Ultra | L2 |
| Clustered lighting prototype, interiors first | L8 |

**Exit criteria:** Ultra meets 13 ms at 75 % scene scale (or 26 ms at native for HQ mode). A review of the B8
Oblivion plane and the dusk and night scenes confirms the art direction holds.

## Phase 4: Lights, reflections, detail (about 8–12 weeks)

| Item | Ref |
|---|---|
| Clustered forward lighting in production (if the Phase 3 prototype holds) | L8 |
| Interior point-light shadows (atlas, cached) | S4 |
| Sky probe plus per-interior box probes; narrow SSR for water and glossy materials | R1 |
| Motion vectors; temporal AA or temporal upscaling option | E3, TAA |
| Detail normals and POM in replacement shaders | M1, M2 |
| Linear lighting toggle | L10 |
| Wind field for SpeedTree and grass | T5 |

## Phase 5: Experimental and long-term (open-ended)

| Item | Ref | Gate |
|---|---|---|
| MetalFX temporal upscaling via `VK_EXT_metal_objects` (MoltenVK only) | §3 | Time-boxed proof of concept, 1–2 weeks |
| Metal-interop hardware ray-traced sun shadows or AO | §3 | Only after the MetalFX experiment proves the interop path |
| Baked per-cell transfer probes (offline tool) | L5 | Only if Phases 2–3 leave a visible GI gap |
| GPU-driven grass re-implementing GRAS placement | T4 | Only if grass is measured as a bottleneck |
| Octahedral impostors for distant trees | T6 | — |
| Optional volumetric cloud weather mode | A4 | Experimental preset only |
| KosmicKrisp as the default driver | §3.2 | When it matches or beats MoltenVK in B1–B9 |

## Dependencies at a glance

```mermaid
flowchart LR
    BENCH[Benchmarks + timestamps] --> ALL[every phase]
    E1[FrameParams] --> L1[GTAO] & S2[Contact shadows] & A1[Height fog] & S1[Sun CSM] & L3[SH ambient] & A3[Froxel fog]
    E4[Depth pyramid] --> L1 & S2 & A1 & A3 & L2[SSILVB]
    E2[Replacement shaders] --> S1 & L3 & E3[Thin G-buffer] & M4[Foliage] & T1[Terrain] & T3[LOD match] & W2[Water] & L8[Clustered]
    E3 --> R1[Probes + SSR] & TAA[Temporal AA/upscale]
    S1 --> A3 & S3[Terrain shadows]
    TAA --> MFX[MetalFX experiment]
```
