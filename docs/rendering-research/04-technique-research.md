# 4. Technique research

Each technique is evaluated with the same fields. Read the ms figures with care:

- Desktop figures are **[published]** with their GPU named.
- M5 Pro figures are **[estimate]** at native 3024×1834 unless stated otherwise.
- Nothing here was implemented or measured on our target except the current SSAO (appendix B).

Fields:

| Field | Meaning |
|---|---|
| **What** | The principle |
| **Gain** | The visual benefit for Oblivion specifically |
| **Cost** | GPU time and memory |
| **Artefacts** | Temporal stability and typical failures |
| **Needs here** | What this codebase must provide |
| **Apple fit** | TBDR and MoltenVK fit |
| **Effort** | Engineering effort |
| **Art risk** | Risk to Oblivion's look |
| **Verdict** | Implement, prototype, later or avoid |

Shared enablers come first, because most techniques depend on them.

---

## 4.0 Enablers (not visible on their own)

### E1. Engine-to-backend frame data

- **What:** extend the RHI parameter structs, or add one per-frame `FrameParams` block, carrying:
  - view and projection matrices and their inverses, plus the previous frame's;
  - sun direction and colour, and the weather ambient, fog and sky colours;
  - fog near/far, the interior flag, water height, game hour.
- **Needs here:** all of these are engine globals (section 2.1). Main.cpp already builds `AmbientOcclusionParams`
  from `GetD3DProj()`.
- **Effort:** low.
- **Verdict:** **implement first.** Almost everything below needs it.

### E2. Replacement shaders per material class

- **What:** a mechanism that, for a known original shader (package 013 index or name, e.g. the SLS lighting family,
  terrain, grass, SpeedTree, skin, hair, water, sky), uses a hand-written GLSL version instead of the translated DXSO.
  Anything not in the table falls back to the translated original.
  - Oblivion Reloaded uses the same idea, replacing `PAR2000.pso`, `SKIN2000.pso`, `GRASS2002.pso` by name **[published,
    repo tree]**.
  - Here it can be clean because we own both ends. The engine can tag draws with the shader enum, and the backend can
    select a module.
- **Gain:** the only way to change how surfaces are lit with full information available: tangent frame, normal map,
  specular mask, light list.
  - Enables a thin G-buffer, shadow sampling, linear lighting, wrap and transmission terms, normalised specular,
    detail normals and anti-tiling.
- **Cost:** neutral to positive. Single-pass lighting replaces additive passes.
- **Needs here:**
  - A lookup at `BuildShader` (`RHI/Vulkan/VkResources.cpp:2060-2079`) or one level up in BSShader.
  - Constant-layout knowledge per shader. The CTABs are in the packages; `scripts/ctab.py` already parses them.
  - Tests that compare against the original output.
- **Apple fit:** neutral. More samplers need bindless or combined textures, because the per-stage limit is 16.
- **Effort:** medium for the mechanism, medium per material class.
- **Art risk:** low if each replacement first reproduces the original exactly, then adds terms behind settings.
- **Mods:** mods ship meshes and textures, not shader packages (Oblivion Reloaded-style shader mods aside), so the
  fallback keeps them working **[assumption]**.
- **Verdict:** **prototype first, on one class: the SLS2xxx exterior lighting shaders.** This is the critical-path
  unknown (risk R1).

### E3. Thin G-buffer

- **What:** alongside the forward pass, write per-pixel:
  - a view-space normal (octahedral RG16 or RGB10A2);
  - a small material ID / flags byte (skin, foliage, water, metal-ish, emissive);
  - optionally a specular power and motion vectors.
- **Two ways to get it:**
  - (a) extra MRT outputs from the replacement shaders (E2);
  - (b) a depth-reconstructed normal (what our SSAO does today). This is fine for AO, poor for reflections and
    contact detail.
- **Cost:** about 8 bytes per pixel extra store traffic: roughly 44 MB per frame at 5.5 Mpx, about 2.6 GB/s at 60 fps,
  out of 307 GB/s **[estimate]**.
- **Apple fit:** stored attachments are the TBDR cost, so keep it small. On KosmicKrisp it could stay on tile for
  in-pass consumers; on MoltenVK it cannot (section 3.3).
- **Effort:** medium, after E2.
- **Verdict:** **implement after the E2 prototype succeeds.** Until then, use depth-reconstructed normals.

### E4. Depth pyramid (Hi-Z) and linear depth

- **What:** one compute pass builds linear depth plus a min/max mip chain, using the sampler min/max reduction the
  device exposes.
- **Gain:** GTAO, SSR, contact shadows, fog, DoF and clustered lighting all read it. It also replaces the current
  SSAO's direct D32 reads.
- **Cost:** about 0.1–0.2 ms **[estimate]**. About 22 MB for R32F at full resolution with mips; less with R16F at half
  resolution.
- **Verdict:** **implement** (Phase 1).

### E5. Compute post framework and render graph-lite

- **What:** let backend effects run as compute dispatches with shared scratch images, declared inputs and outputs,
  automatic barriers, transient memory and `DONT_CARE` stores.
- **Gain:** removes per-effect boilerplate; enables aliasing and memoryless attachments.
- **Apple fit:** strong positive. It avoids render-pass breaks, and M5 compresses compute-written textures.
- **Effort:** medium.
- **Verdict:** **implement incrementally** (Phase 1–2). Do not build a large frame-graph library up front.

### E6. Better upscaling for the existing scene scale

- **What:** `iSceneScale` and `bAdaptiveResolution` already render the world below native resolution **[verified]**.
  Replace the plain stretch with an edge-adaptive spatial upscaler plus sharpening.
  - An FSR 1-style EASU and RCAS is portable, MIT-licensed compute.
  - CAS already exists in the port.
  - A temporal upscaler needs motion vectors (E3) and comes later.
- **Gain:** makes 67–80 % scene scale viable on battery or in heavy scenes.
- **Cost:** about 0.2–0.4 ms at output resolution **[estimate]**.
- **Verdict:** **implement** (Phase 1). Temporal upscaling is a Phase 4 prototype. MetalFX is Phase 5, experimental.

---

## 4.1 Lighting and global illumination

### L1. Ambient occlusion: GTAO at half resolution (replacing the current SSAO)

- **What:** ground-truth AO, horizon-based and cosine-weighted (Jimenez et al. 2016).
  - Intel's XeGTAO (MIT, archived 2024) is a production-quality reference: prefiltered depth MIPs, a 5×5 denoiser,
    optional bent normals.
- **Gain:** better contact occlusion than today's disk SSAO, and far cheaper (below).
- **Cost:**
  - **[published]** XeGTAO "High": about 0.56 ms at 1080p on an RTX 2060, about 1.4 ms at 4K on an RTX 3070.
  - **[estimate]** On our target: 0.6–1.5 ms at half resolution with the depth pyramid. Compare **5–8 ms [measured]**
    for the current full-resolution pass with a quarter-screen radius cap.
- **Artefacts:** noise without temporal accumulation. Halos at depth discontinuities. Double-darkening over diffuse
  textures with baked AO, so keep the default strength lower and apply it to ambient only (below).
- **Needs here:** E1, E4. Today AO multiplies the final lit colour, including specular and emissive. Applying it to
  ambient only requires E2 (or at least a separate ambient term).
- **Apple fit:** strong (compute, half resolution, mip reads).
- **Effort:** low–medium.
- **Art risk:** low at moderate strength.
- **Verdict:** **implement first.** It frees about 4–6 ms **[estimate]** at today's user settings.

### L2. Screen-space indirect light: visibility bitmask (SSILVB)

- **What:** replaces GTAO's two horizon angles with a bitmask of occluded sectors and a constant thickness (Therrien
  et al. 2023). Light passes behind thin objects. Gives AO plus one-bounce indirect diffuse from the previous frame's
  lit colour, at near-GTAO cost.
  - Skyrim Community Shaders' SSGI is built on XeGTAO plus this paper.
- **Gain:** colour bleeding from sunlit grass onto walls, torchlight bounce in dungeons. Subtle when tuned
  conservatively.
- **Cost:** 0.8–2.0 ms at half resolution plus temporal denoise **[estimate]**.
- **Artefacts:**
  - no off-screen light;
  - disocclusion trails;
  - banding;
  - "darker scenes" reported by Community Shaders users **[published, anecdotal]**.
- **Needs here:** E1, E4, a previous-frame HDR colour (exists), reprojection (needs motion vectors or the previous
  view-projection).
- **Effort:** medium.
- **Art risk:** medium. It changes the mood of dungeons, so it must be capped.
- **Verdict:** **prototype after L1**; ship it as High/Ultra only if it looks right.

### L3. Sky-driven directional ambient (SH9 or ambient cube)

- **What:** each frame, build an irradiance SH (9 coefficients) or a 6-direction ambient cube from the game's own
  sky colours (upper, lower, horizon), sun and fog colours. Then apply ambient as `SH(N) × AO` instead of the flat
  ambient colour.
- **Gain:** large for little cost. Up-facing surfaces get sky colour, down-facing get ground bounce, and time of day
  and weather transitions come for free. This keeps the art palette because the colours are the weather's own.
- **Cost:** < 0.1 ms to build. Per pixel it is ALU only **[estimate]**.
- **Artefacts:** sky light leaking into caves and under overhangs unless multiplied by AO and a sky-visibility term
  (L4). Interiors use the XCLL ambient as the base, with no sky term.
- **Needs here:** E1 and a normal per pixel: E2 for the correct path, or a full-screen pass using E3 normals.
- **Effort:** low (the data exists) plus E2.
- **Art risk:** low if the flat WTHR ambient stays the floor (and stays the default at "Low").
- **Verdict:** **implement** (Phase 2, with E2).

### L4. Sky visibility probes (Community Shaders "Skylighting")

- **What:** a top-down orthographic depth render around the camera (like the canopy mask, but real geometry). A
  3D grid of probes stores sky visibility as SH2, updated in compute.
- **Gain:** stops sky ambient leaking under bridges, into the Imperial City sewers' entrances, under dense canopies.
  It is what makes L3 robust.
- **Cost:**
  - a top-down depth render of the loaded grid (cached, updated on cell change or slowly);
  - about 0.1–0.3 ms per frame for probe updates and sampling **[estimate]**;
  - a few MB.
- **Needs here:** an engine ortho render (exists for canopy masks), E1.
- **Effort:** medium.
- **Art risk:** low.
- **Verdict:** **prototype** (Phase 3). The Community Shaders code is GPL-3; use the idea only.

### L5. Per-cell precomputed transfer probes (Far Cry 3-style)

- **What:** bake per cell, offline, a sparse probe grid storing radiance-transfer coefficients. Relight it at runtime
  with the current sun and sky (GDC 2012).
- **Gain:** stable, art-directable bounce light that follows time of day, with no runtime ray tracing.
- **Cost:** runtime 0.1–0.3 ms **[estimate]**. An offline tool must load cells (NIF, LAND, statics) and ray-trace on the
  CPU or GPU.
- **Artefacts:** stale for moved or added objects (mods that add buildings need a re-bake); leaking at probe
  resolution.
- **Effort:** high (tooling, storage format, mod workflow).
- **Art risk:** medium.
- **Verdict:** **later** (Phase 5), only if L2 and L3/L4 are not enough.

### L6. Dynamic world-space GI (SDF/DDGI, Brixelizer GI, Lumen-style)

- **What:** trace rays against a global SDF or voxel scene, cache radiance in probes or bricks, temporal accumulation.
- **Implementations:**
  - AMD Brixelizer GI: MIT, Vulkan and DX12 in FidelityFX SDK 1.1.x, Windows-centric host code, HLSL SM6.6.
    **[published]** About 1.7 ms at 1080p (0.5× internal) on an RX 7600 XT; about 110–200 MB.
  - Flax software DDGI: source-available licence. **[published]** 200–300 MB.
  - UE5 Lumen: reference only.
  - Godot SDFGI: MIT. The HDDAGI PR is open.
- **Gain:** fully dynamic bounce light.
- **Cost:** 2–4 ms and 150–300 MB **[estimate]**. It needs a world-space geometry capture (the 5×5 grid streams, so
  SDFs must be rebuilt per cell) and a G-buffer with motion vectors.
- **Artefacts:** multi-frame lag, leaking through thin walls, foliage problems (AMD needed extra work for foliage).
- **Effort:** very high.
- **Art risk:** high. Oblivion Remastered is the cautionary example: heavy GI changed the look and the performance.
- **Verdict:** **avoid for now.** Revisit only after Phases 1–3 and only if a measured gap remains.

### L7. Radiance cascades (3D), voxel cone tracing, HW-RT GI

- **3D radiance cascades:** research-grade. Split Radiance Cascades (arXiv, July 2026) has no code or timings; open
  code is mostly 2D.
- **Voxel cone tracing:** leak-prone, costly at Oblivion's view distances. Godot rates its own version unsuitable for
  mobile-class GPUs.
- **HW-RT GI (RTXGI, NRC, SHaRC, RTXDI, FSR radiance caching):** needs DXR/Vulkan RT or vendor hardware. Unavailable
  (section 3).
- **Verdict:** **avoid.**

### L8. Clustered forward lighting

- **What:** bin lights into froxels in compute; shade all of a pixel's lights in one loop (Olsson 2012, Persson's
  "Practical Clustered Shading").
- **Gain:**
  - Removes the per-pass light limits.
  - Removes the additive per-light passes, which cuts vertex and blend work.
  - Allows more torches and spell lights, with correct overlap.
  - OpenMW 0.52 and Skyrim CS "Light Limit Fix" did this for the same family of games.
- **Cost:** binning 0.05–0.2 ms; shading proportional to lights per cluster **[estimate]**. Can be **cheaper** overall
  than multipass in light-heavy scenes.
- **Artefacts:**
  - Original lights were placed for a limited model. More lights reaching more surfaces can brighten scenes.
  - Mitigation: keep the original attenuation curve (d²/r² texture) and the per-object light selection as an option.
- **Needs here:** E1, E2. The replacement lighting shaders must loop over the cluster's lights. The engine must hand
  the light list to the backend.
- **Apple fit:** good. Apple's own Forward+ sample uses this structure.
- **Effort:** medium–high, because it touches the pass builder (`GetRenderPasses_2x`).
- **Art risk:** medium.
- **Verdict:** **prototype in Phase 3**, after E2 proves out. Interiors first.

### L9. Shading model: normalised Blinn-Phong, optional GGX

- **What:** keep the authored semantics (specular mask in normal alpha, glossiness exponent). Add energy
  normalisation `(n+8)/(8π)`, or map the exponent to GGX roughness `α ≈ sqrt(2/(n+2))`. Add specular anti-aliasing
  (Toksvig baked at load, plus Kaplanyan-style geometric AA).
- **Gain:** consistent highlights under HDR and new lights; less shimmering on high-frequency normal maps.
- **Cost:** ALU only, < 5 % of the lighting shader **[estimate]**. Toksvig is free at runtime.
- **Art risk:**
  - Medium. Oblivion's "wet plastic" sheen is part of its look, and a full PBR conversion changes it.
  - Oblivion Remastered needed all-new assets for PBR.
  - Community Shaders' True PBR also needs new textures and mesh patching.
- **Verdict:**
  - **Prototype** normalised Blinn-Phong and specular AA inside E2, behind a blend setting.
  - **Avoid** a full PBR conversion of original assets.
  - Optionally support an ENB "complex material" style env-mask convention as an opt-in for mod authors (Phase 5).

### L10. Linear lighting

- **What:** decode textures as sRGB and light in linear space.
- **Gain:** correct falloff and blending. Required for physically based fog and sky to combine correctly.
- **Art risk:** **high.** The original was authored and balanced in gamma space, so falloffs, fog and HDR all shift.
  Community Shaders made it a separate toggle for this reason.
- **Verdict:** **later** (Phase 4), as a toggle. Keep original lights in gamma space; compute only new terms in linear
  and convert.

### L11. Emissive and area lights

- **Emissive:** glow maps (`_g`) light the world only via L2 or via proxy lights. Bloom already exists.
- **LTC area lights:** little gain; Oblivion lights are points.
- **Verdict:** **avoid** as separate work items.

---

## 4.2 Shadows

### S1. Sun cascaded shadow maps (engine-rendered)

- **What:**
  - 3–4 cascades with stable fitting (bounding sphere plus texel snapping).
  - The far cascades are cached: updated every N frames or on a sun step.
  - The sun direction is quantised, stepping every few seconds and cross-fading, as many open-world games do.
  - PCF in all cascades; PCSS-lite in cascade 0.
- **Gain:** **the single largest visual upgrade.** Buildings, terrain features, trees and NPCs cast sun shadows.
  Oblivion has none of these today.
- **Cost:**
  - **[estimate]** 2–4 ms GPU at 2048² per cascade (D16 or D32), dominated by re-drawing casters; less with caching.
  - Memory 4 × 8–16 MB.
  - CPU: the engine culls and draws casters per cascade. With caching only cascade 0–1 update every frame.
- **Artefacts:**
  - shimmering without snapping;
  - peter-panning and acne (bias tuning);
  - slow crawl as the sun moves (quantise);
  - alpha-tested foliage in the shadow pass is costly (discard defeats HSR) and noisy.
- **Needs here:**
  - Engine work in the ShadowSceneNode / ShadowSceneLight area: an ortho light camera per cascade, the engine's own
    culler, a depth-only path. The actor-shadow code already renders frustum depth maps of selected geometry.
  - Receivers sample the cascades in their lighting shaders. This means E2, or an extra screen-space shadow-mask pass
    that multiplies the sun term. The latter is impossible without separating sun lighting from the rest, so E2 is
    effectively required for good results.
- **Apple fit:** good. Depth-only passes are what TBDR does best; use a D16/D32 lazily-cleared store.
- **Effort:** high (bias tuning, foliage, LOD, transitions to distant terrain).
- **Art risk:** low–medium. Shadow darkness must follow the ambient (L3), or shadows turn black.
- **Prior art:**
  - Oblivion Reloaded and its forks have exterior sun shadows (ORC added a third cascade). Grass and canopy shadows
    are off by default for cost. Licence: GPL-3 with extra terms, ideas only.
  - OpenMW uses 1–8 LiSPSM splits (GPL-3).
- **Verdict:** **implement** (Phase 2). It is the core of the plan.

### S2. Screen-space contact shadows (Bend Studio)

- **What:** per pixel, a short ray march toward the sun in the depth buffer. Bend's version is a compute wavefront that
  shares depth samples across 64-pixel lines (shipped in Days Gone and other Sony titles; SIGGRAPH 2023).
- **Gain:** grass, clutter and creatures get contact shadows that shadow maps miss. Before S1 exists, it also gives a
  cheap partial sun shadow.
- **Cost:** 0.3–0.6 ms at native **[estimate]**. Needs depth plus the light direction only.
- **Licence:** `bend_sss_gpu.h` is **Apache-2.0** (© 2023 Sony Interactive Entertainment) **[published, checked by the
  research agent]**.
- **Artefacts:** only on-screen casters; a thickness assumption; halos at silhouettes.
- **Needs here:** E1 (sun direction, view matrix), E4.
  - Applying it to the sun term only needs E2.
  - As a pure multiply over the lit colour, it darkens ambient too. Acceptable at low strength, but a compromise.
- **Effort:** low.
- **Verdict:** **implement** (Phase 1, as the existing OpenSpec change `add-contact-shadows`, reworked to the Bend
  algorithm).

### S3. Terrain shadows from heightmaps

- **What:** a horizon-angle or heightmap ray-march shadow for terrain beyond the cascades. Community Shaders has
  "Terrain Shadows (Heightmaps)".
- **Gain:** distant mountains cast shadows into valleys at sunrise and sunset.
- **Cost:** a heightmap of the worldspace from LOD data (resident in the LOD quads), updated on sun step; sampling
  < 0.2 ms **[estimate]**.
- **Verdict:** **prototype** (Phase 3) after S1.

### S4. Local light shadows (interiors)

- **What:** a shadow atlas for the 2–4 most important point lights in interiors (cube or tetrahedral maps), cached for
  static lights.
- **Gain:** torches and braziers in dungeons cast shadows. Very atmospheric.
- **Cost:** 1–3 ms depending on the count **[estimate]**.
- **Needs here:** engine cube-map shadow code exists but is disabled (`ShadowSceneLight.cpp:318/346`), and E2.
- **Effort:** medium–high.
- **Verdict:** **later** (Phase 4).

### S5. Rejected shadow techniques

- **Virtual shadow maps:** designed around Nanite. UE's own documentation calls non-Nanite content "likely a poor fit".
  Needs GPU-driven page culling. **Avoid.**
- **Ray-traced shadows:** unavailable through Vulkan (section 3). Metal interop only. **Avoid** (Phase 5 experiment at
  most).
- **VSM / EVSM / moment shadow maps:** optional filtering for cached far cascades. **Later**, only if PCF shows
  problems.
- **SDF soft shadows:** need per-mesh or global SDFs. **Avoid.**

---

## 4.3 Materials and surfaces

### M1. Detail normal mapping

- **What:** blend a tiling detail normal (reoriented normal mapping) by distance, per material class (rock, plaster,
  wood, terrain).
- **Gain:** the 2006 normal maps gain micro-detail up close.
- **Cost:** one extra sample, about 0.1–0.3 ms **[estimate]**. A few MB of shared detail textures.
- **Needs here:** E2 and a small curated texture set (new data, but optional and shared).
- **Art risk:** low if mip-faded.
- **Verdict:** **later** (Phase 4).

### M2. Parallax occlusion mapping

- **What:** height-field ray march in tangent space, limited by distance and the material's parallax flag.
- **Gain:** fixes the swimming single-tap parallax of the PAR shaders.
- **Cost:** 8–32 taps at grazing angles, 0.5–2 ms when used widely **[estimate]**.
- **Artefacts:** writing depth from the shader disables HSR, so do not write depth.
- **Prior art:** Oblivion Reloaded POM (GPL); Community Shaders Extended Materials (GPL); OBGE POM packages.
- **Verdict:** **later** (Phase 4), within E2.

### M3. Skin: pre-integrated subsurface scattering

- **What:** a 2D lookup indexed by N·L and curvature (Penner 2011). Forward-friendly and almost free.
- **Gain:** softens Oblivion's notoriously harsh faces without changing textures.
- **Cost:** negligible.
- **Needs here:** E2 for SKIN and the FaceGen Lighting30 path.
- **Verdict:** **prototype** (Phase 3).

### M4. Foliage transmission and wrap lighting

- **What:** a back-lit transmission term (V·−L with a constant or luminance-derived thickness) and wrap diffuse, as in
  the Crysis vegetation shading.
- **Gain:** large for forests and grass at sunrise and sunset.
- **Cost:** a few ALU.
- **Needs here:** E2 for SpeedTree leaves, fronds and grass.
- **Verdict:** **implement with E2** (Phase 3).

### M5. Anisotropic hair specular

- **What:** Kajiya-Kay or Scheuermann dual-shifted specular.
- **Gain:** moderate.
- **Verdict:** **later.**

### M6. Specular anti-aliasing

See L9. **Implement with E2.**

### M7. Tessellation and displacement

- **What:** GPU subdivision displaced by a height map.
- **Problems:**
  - On MoltenVK, every tessellated draw splits the render pass and runs VS/TCS as compute (section 3).
  - Oblivion meshes have UV seams that crack.
  - POM gives most of the effect.
- **Verdict:** **avoid.**

---

## 4.4 Atmosphere and volumetrics

### A1. Exponential height fog (palette-locked)

- **What:**
  - Analytic exponential height fog plus distance fog.
  - Extinction is chosen so that transmittance at the weather's fog-far distance equals a small ε:
    `σ = ln(1/ε)/far`, with ε ≈ 0.02.
  - The fog colour stays the weather's own fog colour.
  - Optionally, sun-direction in-scatter (Mie) tinted by the sun colour.
- **Gain:**
  - Valleys and lakes gain depth.
  - The Imperial City and towers get atmospheric silhouettes.
  - The authored fog wall is preserved because fog-far stays the same.
- **Cost:** < 0.3 ms as a full-screen pass. Nearly free when folded into E2 shaders **[estimate]**.
- **Needs here:** E1, E4. Interaction with the engine's existing per-vertex fog: either replace it (needs E2) or apply
  height fog only as the difference above the original fog, to avoid double fogging.
- **Art risk:** low with the palette lock.
- **Verdict:** **implement** (Phase 1, the existing `add-height-fog` change, with the palette lock written into its
  spec).

### A2. Physically based sky and aerial perspective (Hillaire 2020)

- **What:**
  - Lookup tables: transmittance, multi-scattering, sky-view (about 192×108) and an aerial-perspective froxel volume
    (about 32³).
  - Reference code is MIT (`sebh/UnrealEngineSkyAtmosphere`).
  - **[published]** On a GTX 1060: sky-view LUT 0.036 ms; aerial-perspective LUT 0.03 ms (64×64×32).
- **Gain:** correct horizon gradients, sunsets, aerial perspective over the long Oblivion views.
- **Art risk:** **medium–high if used raw.** Oblivion's weathers are authored colour tables.
  - Use the physical model for **shape**: gradients and sun-relative scattering.
  - Use the weather colours for **palette**: remap chromaticity toward the WTHR sky upper/lower/horizon colours, with a
    per-weather strength.
  - Gate per worldspace; Oblivion gate realms must keep their red skies.
- **Cost:** < 0.3 ms total **[estimate]**.
- **Verdict:** **prototype** (Phase 3). Ship only with the palette lock. Default strength low.

### A3. Froxel volumetric fog and lighting

- **What:** a 160×90×64 RGBA16F volume with compute-injected sun light (sampling the cascades) and local lights,
  front-to-back integration, temporal reprojection (Wronski 2014; Hillaire 2015).
- **Gain:** god rays through forests and windows, lit mist at dawn, torchlit dungeon haze.
- **Cost:**
  - **[published, secondary]** about 1.1 ms on Xbox One (AC4).
  - **[estimate]** 0.5–1.5 ms on our target.
  - Memory about 7.4 MB per volume, ×2 for history.
- **Artefacts:** ghosting, light leaking with coarse shadow maps, banding without jitter.
- **Needs here:** E1, S1 (volumetric shadows are the point), and E4.
- **Apple fit:** good (compute only).
- **Verdict:** **prototype in Phase 3**, after S1. It supersedes the screen-space `add-sun-shafts` effect on High/Ultra;
  sun shafts stay as the cheap Low/Medium option.

### A4. Volumetric clouds

- **What:** ray-marched clouds with noise volumes and temporal upsampling (Guerrilla Nubis, about 2 ms on PS4
  **[published]**).
- **Art risk:** **the highest in this survey.** Oblivion's painterly 2D cloud layers are the art direction.
- **Verdict:** **avoid as a replacement.** Optional "enhanced weather" mode at most (Experimental preset). Better:
  light the existing 2D layers with A2's sun transmittance, and add cloud shadows on the ground from the layer
  textures (cheap).

---

## 4.5 Reflections

### R1. Hierarchy: sky probe → interior box probes → screen-space

- **What:**
  - A global sky cubemap, updated with time of day (cheap; it falls out of A2 or of the weather colours).
  - Per-interior box-projected cubemaps (Lagarde 2012), captured once per cell load with the engine's camera.
  - Hi-Z SSR on top for glossy and near-mirror surfaces.
- **Gain:** metals and polished floors stop reflecting a static `interior_refl.dds` or nothing.
- **Cost:** SSR 1–2 ms at half resolution with a denoiser **[estimate]**; probes 0.1–0.3 ms sampled.
- **Artefacts:**
  - SSR: edge fade, disocclusion holes, missing off-screen content.
  - Oblivion Remastered's SSR showed cut-out outlines **[published]**.
- **Needs here:** E2/E3 for per-pixel roughness and normals. Without them SSR can only use depth normals and has no
  idea which surfaces are glossy.
- **Gain caveat:** most Oblivion materials are rough. Glossy SSR adds little outside water, metal and polished stone.
- **Verdict:**
  - Sky probe: **implement** with L3.
  - Box probes: **later** (Phase 4).
  - SSR: **later and narrow**. The existing `add-screen-space-reflections` change should be repurposed for water and
    flagged glossy materials only, after E3 exists.

### R2. Rejected

- Planar reflections for anything other than water: **avoid.**
- FidelityFX SSSR: MIT and portable in principle, but its inputs (roughness, motion vectors, Hi-Z, denoiser) all depend
  on E3. **Later**, if R1's simple SSR is not enough.

---

## 4.6 Terrain and vegetation

### T1. Terrain anti-tiling (hex-tiling or stochastic sampling)

- **What:** break the visible repetition of the few terrain layer textures.
  - Hex-tiling (Mikkelsen 2022; demo code MIT) or Deliot-Heitz stochastic tiling.
  - Apply to the top 2–3 weighted layers only.
- **Gain:** large. Terrain repetition is one of Oblivion's most visible weaknesses.
- **Cost:** about 3× texture taps per affected layer, 0.3–1.0 ms **[estimate]**. No new assets.
- **Artefacts:** contrast loss on structured textures (bricks, tiles) unless hex-tiling's contrast weighting is used;
  normal maps must be rotated correctly.
- **Needs here:** E2 for the landscape shaders. The engine's per-layer multipass may need to become a single pass, or
  each layer pass gets the same treatment.
- **Verdict:** **prototype** (Phase 3).

### T2. Height-based layer blending and slope-gated triplanar

- **What:** resolve layer transitions using per-layer height (derived from diffuse luminance when no height exists),
  and use biplanar mapping on steep slopes only.
- **Gain:** sharper, more natural layer transitions; no stretched textures on cliffs.
- **Cost:** small **[estimate]**.
- **Verdict:** **prototype with T1.**

### T3. LOD brightness matching and dithered transitions

- **What:**
  - Match distant LOD object and terrain brightness to full-detail lighting (Community Shaders "LOD Blending").
  - Dither cross-fade between LOD levels.
- **Gain:** removes the visible seam where the 5×5 grid ends. A real Oblivion problem.
- **Cost:** negligible.
- **Needs here:** the distant LOD shaders are vertex-lit by the sun; replacement shaders (E2) for DISTLOD and terrain LOD.
- **Verdict:** **implement with E2** (Phase 3). High value per millisecond.

### T4. GPU-driven grass

- **What:** reproduce GRAS placement (density, slope, water distance, colour range) in compute with a deterministic
  per-cell hash. Draw with multi-draw indirect.
- **Gain:** higher density and distance at lower CPU cost; foundation for wind and interaction.
- **Cost:**
  - Placement compute is cheap.
  - Rasterising alpha-tested grass dominates and defeats HSR.
  - On MoltenVK, MDI is a CPU loop and draw-indirect-count is missing.
- **Effort:** high; it replaces an engine system.
- **Verdict:** **later** (Phase 4–5). Profile the current grass first.

### T5. Wind

- **What:** a shared world wind field driving SpeedTree and grass, scaled by weather wind speed.
- **Verdict:** **later** (Phase 4).

### T6. Octahedral impostors for distant trees and objects

- **What:** auto-baked from the original NIF and SpeedTree assets.
- **Gain:** replaces flat tree LOD billboards.
- **Cost:** the bake tool and memory (about 4 MB per atlas page).
- **Verdict:** **later** (Phase 5).

---

## 4.7 Water

### W1. Better use of what exists

- **What:**
  - Enable more reflection categories in the existing planar reflection with distance culling, using OpenMW's
    detail tiers as the model: sky; terrain; statics; items; actors; ground cover.
  - Raise its resolution per preset.
  - Add roughness blur by wind.
- **Gain:** large, at known cost. The flags already exist (`bUseWaterReflections*`, all off by default
  **[verified]**).
- **Cost:** a second scene render at reduced detail. Measure per tier.
- **Verdict:** **implement as preset tiers** (Phase 1). It is settings plus small engine work.

### W2. Screen-space refraction and absorption

- **What:**
  - Sample a copy of the scene colour behind the water with a normal offset.
  - Mask objects above the water by depth.
  - Beer-Lambert absorption by water depth, calibrated from the WATR shallow and deep colours.
- **Gain:** large. Today the "refraction" is a top-down depth map only.
- **Cost:** 0.3–0.6 ms plus a scene-colour copy at the water draw **[estimate]**.
- **Needs here:** E1, a colour copy before water draws (the engine's draw order puts water late in the sorted alpha
  list), and E2 for the WATER shaders.
- **Verdict:** **prototype** (Phase 3).

### W3. Shore foam, sun glint, caustics

- **What:** depth-difference foam, a GGX glint lobe with roughness from wind, projected animated caustics.
- **Cost:** cheap.
- **Verdict:** **with W2.**

### W4. Waves

- **What:** keep the FFT heightmap the game already has. Add a few low-amplitude Gerstner waves only where needed.
- **Verdict:** No new wave system. Open-ocean FFT systems are overkill for lakes and rivers. Crest 4 (MIT) is a
  reference if this changes.

---

## 4.8 Architecture options

| Option | What it would mean here | Fit | Verdict |
|---|---|---|---|
| **Forward multipass (today) + replacement shaders + thin G-buffer + compute passes** | Keep the engine's draw stream; replace shaders per material class; add side outputs and compute effects | Matches the engine, TBDR and mods | **Recommended** |
| Forward+ / clustered forward | Replacement lighting shaders loop over a compute-built light list | Good on TBDR (Apple sample) | **Recommended** as a later step of the above (L8) |
| Classic deferred | Rewrite every material shader as a G-buffer writer; separate paths for alpha, water, special shaders | Full G-buffer store and load costs bandwidth on TBDR; tile-memory deferred gives no benefit on MoltenVK | **Avoid** |
| Visibility buffer / GPU-driven | Own the geometry and material tables; ideally 64-bit atomics, draw-indirect-count, mesh shaders | None of these are available; the engine issues its own draws | **Avoid** |
| Render graph | Declare passes and resources; automatic barriers, transient memory, aliasing | Good; needed once there are more than about 10 custom passes | **Implement lightly** (E5) |
| Async compute | Run AO or volumetrics concurrently with shadow rendering | Uncertain on MoltenVK (tracked heaps), unavailable on KosmicKrisp (one queue) | **Avoid as a design dependency** |
| Native Metal backend | Second backend next to Vulkan | The only clean route to mesh shaders, HW RT and MetalFX | **Avoid** for this project's scope; reconsider only if the Metal-interop experiment shows a must-have |

---

## 4.9 Existing implementations and prior Oblivion projects

### Libraries and reference code

| Project | Licence | Maintenance | Vulkan / macOS | Use here | Integration complexity |
|---|---|---|---|---|---|
| Intel XeGTAO | MIT | Archived 2024 (stable) | HLSL/DX12; port to GLSL compute | Algorithm and denoiser for L1/L2 | Low–medium |
| SSILVB paper code notes | Paper; code notes on the author's blog | Static | Port | L2 | Medium |
| Bend Studio screen-space shadows | Apache-2.0 | Static release 2023 | Portable HLSL header | S2 | Low |
| Hillaire sky (`sebh/UnrealEngineSkyAtmosphere`) | MIT | Last push 2022 | D3D11; port | A2 | Low–medium |
| Bruneton atmospheric scattering | BSD-3 | Pushed 2025-10 | OpenGL; port | A2 alternative | Medium |
| Hex-tiling demo (Mikkelsen) | MIT | 2022 | D3D11; port | T1 | Low |
| AMD FidelityFX SDK 1.1.x (CACAO, SSSR, Brixelizer GI, SPD, FSR 1) | MIT | Legacy (SDK 2.x dropped these effects) | Vulkan, Windows host code | SPD (depth pyramid), FSR 1 (E6), SSSR reference | Medium (host code rewrite) |
| AMD FSR SDK 2.4 (Radiance Caching, Ray Regeneration) | MIT samples | Active | DX12 / RDNA4 only | None | Not usable |
| NVIDIA RTXGI / RTXDI / NRC / SHaRC | NVIDIA RTX SDK licence | Active | Needs HW RT | None | Not usable |
| Google Filament | Apache-2.0 | Active | Vulkan, Metal, macOS | PBR reference, IBL prefilter (`cmgen`), shadow filtering reference | Reference only |
| Wicked Engine | MIT | Active | Vulkan, DX12, Metal | DDGI, surfel GI, tiled forward reference | Reference only |
| Godot 4 | MIT | Active | Vulkan, native Metal | Clustered forward, SDFGI, SSIL reference | Reference only |
| The Forge | Apache-2.0 | Active | Vulkan, Metal | Visibility buffer, SDF shadows reference | Reference only |
| Khronos Vulkan-Samples | Apache-2.0 | Active | Runs on MoltenVK | Async compute, subpass, local-read, timestamp samples | Reference only |
| Crest Water 4 | MIT | Active (pushed 2026-12-10) | Unity built-in renderer | Water shading reference | Reference only |
| separable-sss (Jimenez) | BSD-style | Static | D3D; port | Skin alternative to M3 | Low |

### Prior Oblivion and related-engine projects

| Project | Licence | Maintenance | Vulkan / macOS | What to take | Integration |
|---|---|---|---|---|---|
| **Oblivion Reloaded / TESReloaded10** | GPL-3 or later **plus** section-7 terms ("UNOFFICIAL" marking; binaries "CANNOT be sold") | Active (last push 2026-11-10) | D3D9 hook, Windows | The shader-name to material map (e.g. PAR2000, SKIN2000, GRASS2002, HDR004); its feature list as the community's wish list; known failure modes (interior 4-light shadow cap, costly grass and canopy shadows, underwater detection bugs) | Ideas only. Not code, unless this project becomes GPL-3 and the extra terms are reviewed. |
| Oblivion Reloaded forks (ORC, OR E3) | Same as OR | Community | Windows | ORC: third cascade, water-reflection culling, faster grass placement. OR E3: up to 12 shadowed point lights | Ideas only |
| OBGE v2/v3 | Unclear | Dead; points users to OR | D3D9 | Shows the ceiling of depth-only post-processing | None |
| ENBSeries (Oblivion) | Closed source | Sporadic | D3D9 | The "complex material" env-mask convention (R reflection, G gloss, B metal, A height) that mod authors know | Convention only |
| Oblivion Display Tweaks, xOBSE | ODT unclear; xOBSE has no licence file | Active | Windows | Frame pacing lessons (simulation assumes about 60 fps) | None |
| **Oblivion Remastered** (UE 5.3, 2025) | Commercial | — | — | Proof that "old simulation plus new renderer" works; a warning that a full asset remake plus Lumen changes the look and brought "dire performance problems" (Digital Foundry) and stutter; SSR artefacts | Lessons only |
| Skyblivion | Fan remake in Skyrim's engine | Q1 2027 target | — | Asset-remake route; not applicable | None |
| **OpenMW** | GPL-3 | Active (0.52 RC, 2026-12) | OpenGL/OSG; runs on macOS | Clustered forward as an opt-in; water reflection detail tiers 0–5 and 512–2048 RTT; LiSPSM shadow splits; alpha-to-coverage for foliage; filename-based normal/spec/parallax detection; known Apple Silicon bugs (#8464, #8465) | Ideas only |
| **Skyrim Community Shaders** | GPL-3 with Modding and Linking exceptions; base shaders by Ilya Perapechka are MIT; SebH SH code MIT | Very active (v2.0.6, 2026-12-11) | D3D11, Windows | The most transferable prior art: XeGTAO-based SSGI, Light Limit Fix (clustered), Skylighting probes from a top-down depth render, heightmap terrain shadows, LOD blending, stochastic terrain, Physical Sky gated per worldspace, linear lighting as a separate toggle | Ideas from the GPL parts; the MIT base shaders and MIT third-party code are reusable with attribution after checking file headers |
| New Vegas Reloaded, Fallout 4 Community Shaders | GPL-3 (NVR inherits OR terms) | Mixed | Windows | Nothing beyond the above | None |
| NVIDIA RTX Remix | Proprietary runtime | Active | Windows/NVIDIA; fixed-function D3D8/9 | Not applicable: Oblivion uses programmable shaders | None |
| Ubisoft CHORD (material inference) | Research-only, copyleft ML licence | 2025 | — | Not usable for a shipped pipeline | None |

**Licence note:** the project's own licence decides which GPL code could be reused. Until that is settled, treat every
GPL project as **ideas only** (risk R8).
