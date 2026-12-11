# 5. Decision matrix

## How to read it

### Scores

All scores are judgements from section 4, not measurements.

| Column | Scale | Meaning |
|---|---|---|
| **Gain** | 1–5 | Visual improvement for Oblivion specifically. 5 means the change is visible in most frames |
| **GPU ms** | — | Estimated cost at native 3024×1834 on the M5 Pro **[estimate]**. Negative means it saves time versus today |
| **Gain/ms** | — | Gain divided by the middle of the cost range. "∞" when the cost is negligible or negative |
| **Art** | 1–5 | Safety for the original look. 5 means no risk |
| **Mods** | 1–5 | Compatibility with original assets and mods. 5 means it works with any content |
| **Apple** | 1–5 | Fit for TBDR and MoltenVK. 5 means a natural fit |
| **Effort** | S / M / L / XL | Engineering effort: about 1 week, 2–4 weeks, 1–2 months, more than 2 months |
| **Needs** | — | Enablers from section 4.0 |

### Score formula

- Gain counts double, and each risk column counts once.
- Score = Gain×2 + Art + Mods + Apple. The maximum is 25.
- Effort and cost are left out of the score so they stay visible in the table.

## Matrix

| ID | Technique | Gain | GPU ms | Gain/ms | Art | Mods | Apple | Effort | Needs | Score | Verdict |
|---|---|---|---|---|---|---|---|---|---|---|---|
| L1 | GTAO, half res, replaces current SSAO | 3 | 0.6–1.5 (saves 4–6) | ∞ | 4 | 5 | 5 | S–M | E1, E4 | **20** | **Implement** |
| S2 | Contact shadows (Bend) | 3 | 0.3–0.6 | 6.7 | 4 | 5 | 5 | S | E1, E4 | **20** | **Implement** |
| A1 | Height fog, palette-locked | 3 | < 0.3 | ≥ 10 | 4 | 5 | 5 | S | E1, E4 | **20** | **Implement** |
| E6 | Spatial upscaler for scene scale | 2 (enables headroom) | 0.2–0.4 | 6.7 | 5 | 5 | 5 | S | — | 19 | **Implement** |
| W1 | Water reflection detail tiers | 3 | 0.5–2 | 2.4 | 5 | 5 | 4 | S | — | **20** | **Implement** (as presets) |
| S1 | Sun cascaded shadow maps | 5 | 2–4 | 1.7 | 4 | 5 | 4 | L | E1, E2 | **23** | **Implement** |
| L3 | Sky-driven SH ambient × AO | 4 | < 0.1 | ∞ | 4 | 5 | 5 | S (after E2) | E1, E2 | **22** | **Implement** |
| T3 | LOD brightness match and dither | 3 | ~0 | ∞ | 5 | 5 | 5 | S–M | E2 | **21** | **Implement** |
| M4 | Foliage transmission and wrap | 3 | ~0 | ∞ | 4 | 5 | 5 | S | E2 | **20** | **Implement** |
| L9 | Normalised spec and specular AA | 2 | ~0 | ∞ | 4 | 5 | 5 | S | E2 | 18 | **Implement** (behind a blend) |
| L2 | SSILVB indirect light | 3 | 0.8–2.0 | 2.1 | 3 | 5 | 5 | M | E1, E4 | 19 | **Prototype** |
| L4 | Sky visibility probes | 3 | 0.1–0.3 | 15 | 4 | 5 | 5 | M | E1 | **20** | **Prototype** |
| T1/T2 | Terrain anti-tiling, height blending, triplanar | 4 | 0.3–1.0 | 6.2 | 4 | 5 | 5 | M | E2 | **22** | **Prototype** |
| A2 | Hillaire sky and aerial perspective, palette-locked | 3 | < 0.3 | ≥ 10 | 2 | 5 | 5 | M | E1 | 18 | **Prototype** |
| A3 | Froxel volumetric fog | 4 | 0.5–1.5 | 4.0 | 3 | 5 | 5 | M–L | E1, S1, E4 | **21** | **Prototype** |
| W2 | Water refraction and absorption | 4 | 0.3–0.6 | 8.9 | 4 | 5 | 4 | M | E1, E2 | **21** | **Prototype** |
| M3 | Pre-integrated skin | 2 | ~0 | ∞ | 4 | 5 | 5 | S | E2 | 18 | **Prototype** |
| S3 | Heightmap terrain shadows | 3 | < 0.2 | ≥ 15 | 4 | 5 | 5 | M | E1, S1 | **20** | **Prototype** |
| L8 | Clustered forward lighting | 3 | 0.1–0.5 (can save) | ≥ 10 | 3 | 4 | 5 | L | E1, E2 | 18 | **Prototype** (interiors first) |
| E2 | Replacement shaders (enabler) | — | neutral | — | 5 (if exact first) | 4 | 5 | M | — | — | **Prototype now** (critical path) |
| E3 | Thin G-buffer (enabler) | — | +0.3 bandwidth | — | 5 | 5 | 3 | M | E2 | — | **After E2** |
| R1 | Sky and box probes, narrow SSR | 2 | 1–2 | 1.3 | 4 | 5 | 4 | M | E2, E3 | 17 | **Later** |
| S4 | Interior point-light shadows | 4 | 1–3 | 2.0 | 4 | 5 | 4 | L | E2 | **21** | **Later** |
| M1 | Detail normals | 2 | 0.1–0.3 | 10 | 4 | 4 | 5 | S | E2 + textures | 17 | **Later** |
| M2 | Parallax occlusion mapping | 2 | 0.5–2 | 1.6 | 4 | 4 | 4 | M | E2 | 16 | **Later** |
| L10 | Linear lighting (toggle) | 2 | ~0 | ∞ | 2 | 4 | 5 | M | E2 | 15 | **Later** |
| T4 | GPU-driven grass | 3 | ±0 | — | 4 | 4 | 3 | XL | E1 | 17 | **Later** |
| T6 | Octahedral impostors | 2 | ±0 | — | 4 | 4 | 5 | L | tool | 17 | **Later** |
| L5 | Baked transfer probes per cell | 3 | 0.1–0.3 | 15 | 3 | 3 | 5 | XL | tool | 17 | **Later**, only if needed |
| — | Temporal upscaling / TAA | 2 | 0.5–1.0 | 2.7 | 3 | 5 | 5 | M | E3 (motion vectors) | 17 | **Later** |
| — | MetalFX via `VK_EXT_metal_objects` | 2 | ? | ? | 4 | 5 | 2 | M | motion vectors | 15 | **Experimental**, time-boxed |
| L6 | SDF / Brixelizer / DDGI dynamic GI | 4 | 2–4 | 1.3 | 2 | 4 | 3 | XL | E3, geometry capture | 17 | **Avoid** |
| A4 | Volumetric clouds replacing 2D layers | 3 | 1–3 | 1.5 | 1 | 4 | 4 | L | — | 15 | **Avoid** (Experimental preset only) |
| L9b | Full PBR conversion of assets | 3 | ~0 | — | 1 | 1 | 5 | XL | new assets | 13 | **Avoid** |
| M7 | Tessellation and displacement | 2 | 1–3 + render-pass splits | <1 | 3 | 2 | 1 | L | — | 10 | **Avoid** |
| S5 | Virtual shadow maps | 4 | ? | ? | 4 | 5 | 1 | XL | GPU-driven | 18 | **Avoid** (infeasible) |
| L7 | HW-RT GI or shadows, 3D radiance cascades, voxel cone tracing | 4 | ? | ? | 2 | 4 | 1 | XL | not available | 15 | **Avoid** |
| — | Deferred / visibility-buffer rewrite | 1 | ? | — | 3 | 2 | 2 | XL | — | 9 | **Avoid** |

## Reading the matrix

- **The top of the plan** (score 21 or more): S1, L3, T1/T2, T3, A3, W2 and S4. Most of them depend on **E2**, which is not a visible
  feature itself. So E2 is the critical path, and its prototype is the most important early decision.
- **Without E2:** L1, S2, A1, E6 and W1 deliver value straight away. They are the Phase 1 set.
- **Avoid list:** every item is either unavailable on this platform (HW RT, VSM, mesh-shader pipelines), poor value on
  TBDR (tessellation, deferred), or a threat to the art direction (asset PBR conversion, volumetric clouds, heavy GI).
