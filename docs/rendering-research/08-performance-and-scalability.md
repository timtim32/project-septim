# 8. Performance and scalability

## 8.1 Targets

| Mode | Target | Frame budget | GPU budget used for planning |
|---|---|---|---|
| **Primary** | 60 fps sustained, 14-inch chassis, plugged in | 16.7 ms | **13 ms** at native: a 15–20 % thermal margin plus about 1 ms for frame-pacing jitter **[estimate]** |
| **HQ mode (optional)** | 30 fps cap with frame pacing | 33.3 ms | **26 ms** |
| **Battery / quiet** | 60 fps at reduced scene scale, or a 45 fps cap | — | Set by the Low preset |

Internal resolution is configurable through the existing `iSceneScale` (50–100 %) and `bAdaptiveResolution`
**[verified]**. The HUD stays native. Pixel-bound costs scale roughly with the pixel count **[estimate]**:

| Scene scale | Pixels at 3024×1834 | Relative pixel work |
|---|---|---|
| 100 % | 5.55 Mpx | 1.00 |
| 85 % | 4.01 Mpx | 0.72 |
| 75 % | 3.12 Mpx | 0.56 |
| 67 % | 2.49 Mpx | 0.45 |
| 50 % | 1.39 Mpx | 0.25 |

Vertex-bound work does not scale with resolution: shadow cascades, the multipass world, grass.

## 8.2 Baseline [measured]

The full method and tables are in appendix B. Native 3024×1834, Save 9.

| | Exterior (City Isle, 13:00) | Interior (Vilverin) |
|---|---|---|
| Vanilla (port effects off), GPU mean / p95 | 4.99 / 5.93 ms | 2.13 / 2.53 ms |
| User's current port effects, GPU mean / p95 | 11.79 / 14.06 ms | 11.19 / 13.14 ms |
| Of which SSAO, approximately | +5.0 ms | +8.0 ms |
| Of which post (SMAA, CAS, LUT, grade, vignette, mip bloom) | +1.8 ms | +1.1 ms |

**Not yet measured, and needed before budgeting precisely:**

- heavier scenes: Imperial City Market District, the Great Forest, a Jerall Mountains vista, an Oblivion plane, rain;
- sustained (15-minute) behaviour.

The vanilla cost of the heaviest scene is unknown. Plan with **7 ms vanilla in the worst exterior** until it is
measured **[assumption]**.

## 8.3 Quality presets

Features listed by preset. "—" means off. Costs are at native resolution **[estimate]**.

| Feature | Low | Medium | High | Ultra | Experimental |
|---|---|---|---|---|---|
| Scene scale | 75 % + spatial upscaler | 85 % + upscaler | 100 % | 100 % (or adaptive) | 100 % |
| AO | GTAO half res, 2 directions | GTAO half res, 3 directions | GTAO half res, 4 directions | SSILVB half res + temporal | SSILVB full res |
| Contact shadows (sun) | — | on, short | on | on | on |
| Sun cascades | — | 2 × 1024², cached far | 3 × 2048², cached far | 4 × 2048², PCSS in c0 | 4 × 4096² |
| Terrain heightmap shadows | — | — | on | on | on |
| Ambient | WTHR flat (vanilla) | sky SH | sky SH + sky visibility | sky SH + sky visibility | + baked transfer probes (if built) |
| Height fog | on | on | on | on | on |
| Froxel volumetric fog | — | — | 128×72×48, sun only | 160×90×64, sun + local lights | 160×90×128 |
| Sun shafts (screen-space) | — | on | — (superseded by froxels) | — | — |
| Physical sky / aerial perspective (palette-locked) | — | — | on, low strength | on | on, free strength |
| Replacement shaders: SLS, terrain, foliage, LOD, skin | — (original shaders) | on | on | on | on |
| Terrain anti-tiling | — | 1 layer | top 2 layers | top 3 layers | all layers |
| Foliage transmission, spec AA | — | on | on | on | on |
| Interior point-light shadows | — | — | 2 lights, 512² | 4 lights, 1024² | 8 lights |
| Water reflection tier | sky + LOD (vanilla) | + terrain | + statics, 1024 | + actors, trees, 2048 | everything |
| Water refraction and absorption | — | on | on | on | on |
| Narrow SSR (water, glossy) | — | — | — | on, half res | on, full res |
| Post (AA, grade, CAS, lens, bloom) | as today | as today | as today | as today | as today |
| Linear lighting | — | — | — | — | toggle |
| Volumetric clouds | — | — | — | — | optional mode |
| MetalFX (MoltenVK only) | — | — | — | — | optional |

## 8.4 Budget per preset, worst exterior [estimate]

Assumes a 7 ms vanilla worst exterior at native, scaled to each preset's scene scale for the pixel-bound part. The
pixel-bound share of vanilla is **taken as 70 % [assumption]**.

| Item | Low | Medium | High | Ultra |
|---|---|---|---|---|
| Vanilla world, water, HDR | 4.9 | 5.6 | 7.0 | 7.0 |
| Sun cascades | — | 1.2 | 2.2 | 3.0 |
| AO / indirect | 0.4 | 0.6 | 0.9 | 1.8 |
| Contact shadows | — | 0.3 | 0.4 | 0.4 |
| Fog (height + froxel) | 0.2 | 0.2 | 0.7 | 1.2 |
| Replacement-shader extra ALU | — | 0.3 | 0.5 | 0.7 |
| Water tier extra | — | 0.3 | 0.6 | 1.2 |
| Interior light shadows (interiors only) | — | — | (1.0) | (2.0) |
| Narrow SSR | — | — | — | 1.0 |
| Post + upscale | 1.4 | 1.5 | 1.5 | 1.5 |
| **Total exterior** | **≈ 6.9** | **≈ 10.0** | **≈ 13.8** | **≈ 17.8** |

Reading:

- **High sits at the 13 ms budget.** It needs measurement, then tuning: cascade sizes, froxel resolution, or
  adaptive resolution as the safety net.
- **Ultra does not fit 60 fps at native.** With the upscaler it is about 15 ms at 85 % and about 13.5 ms at 75 %
  scene scale, because cascades and water do not scale with resolution. Its intended uses are 75 % scene scale
  at 60 fps, or the 30 fps HQ mode at native.
- **Low leaves room for battery use** and for older Apple Silicon. The original game's look is kept: no replacement
  shaders, vanilla ambient.

## 8.5 Scalability rules

1. **Every feature has an off state equal to vanilla.** The Low preset must look like the original plus GTAO, height
   fog and upscaling.
2. **Prefer resolution scaling of effects over turning them off.** AO, SSILVB, froxels and SSR all run at half
   resolution or lower first.
3. **Cache what does not change.** Far cascades, sky-visibility probes, terrain heightmap shadows, interior probes and
   sky lookup tables update on events (sun step, cell change, weather change), not per frame.
4. **Adaptive resolution is the safety net, not the plan.** Presets must meet their budget at their nominal scene
   scale in the benchmark scenes.
5. **CPU budget.**
   - The simulation already takes 5.5 ms mean, with p99 spikes to 15–34 ms **[measured]**.
   - New engine work (cascade culling, light export) must stay under about 1.5 ms per frame at High **[estimate]**.
   - It should move to worker threads where the engine allows it.
