# 2. Current renderer assessment

This section describes what exists today. Unless marked otherwise, every statement was checked in this repository's
source **[verified]**. File references are relative to `src/`.

## 2.1 What kind of program this is

viblivion is a **source-level reimplementation** of Oblivion (game code, Gamebryo 2.0 and BSShader) with a **D3D9-shaped
render hardware interface** (`RHI/RHI.h`) whose only backend is Vulkan (`RHI/Vulkan/`).

This matters for every recommendation below. Projects such as Oblivion Reloaded, OBGE or ENB had to hook a closed
D3D9 binary and could only see draw calls. Here the engine itself can be changed:

- The engine already renders the scene from viewpoints the player does not see:
  - actor shadow frustum depth maps (`ShadowSceneLight`, `UpdateDynamicShadows`);
  - an orthographic canopy-shadow mask (`GridCell.cpp:373-480`);
  - a planar water reflection (`TESWater.cpp`, `RenderWaterGroupStencil`);
  - a dynamic window-reflection cube (`Sky::UpdateInterior`).
- Camera matrices, the sun, weather colours, fog distances, HDR parameters, light lists and the interior flag are all
  plain globals or members on the engine side.

The cost of a world-space technique is therefore engine work plus GPU time, not reverse engineering.

## 2.2 Frame structure today

`Main::DrawWorld` (`Oblivion/Misc/Main.cpp:3422-3682`):

1. **water** (event `water`): planar reflection (sky and LOD only by default), heightmap and displacement simulation.
2. **offscreen** (event `offscreen`): actor shadow depth maps, window-reflection cube.
3. **scene** (event `scene`): `NiDrawScene` into `TEX_MAIN_IMAGESPACE`, an RGBA16F target under HDR.
   1. `BSShaderAccumulator::FinishAccumulating` draws pass buckets in enum order: lit opaque passes, alpha-test
      batches, grass, sky, decals, fog passes, sorted alpha, water, late passes (`BSShader/BSShaderAccumulator.cpp:1894-2215`).
   2. `ApplyAmbientOcclusion` (port; `Main.cpp:3566`), on the world depth buffer.
   3. Refraction normals, first-person pass (with a depth clear).
4. **post** (event `post`): `RenderImageSpaceEffects`:
   1. Nighteye.
   2. HDR: luminance, eye adaptation, bright pass, bloom (port mip chain or original blur), final combine with the port's
      tonemap hook.
   3. Refraction and get-hit effects.
5. `ApplyPostProcess` (port): FXAA/SMAA, grading and LUT, CAS, lens effects.
6. HUD and menus, present (blit to the swapchain).

A diagram is in [section 7](07-pipeline-diagram.md).

## 2.3 Lighting model

- **Forward multipass Blinn-Phong.** Shader choice per geometry is `GetGeometryShaderType`
  (`BSShader/BSShaderPPLightingProperty.cpp:832-922`). Opaque normal-mapped geometry uses ShadowLightShader "2x":
  1. A first pass for ambient, sun, texture and up to two point lights.
  2. Additive passes for further lights, per-light specular, environment map, fog and per-actor shadow projection.
- **Lighting30** (single pass, up to 8 lights, ps_2_b) is used for alpha, morph, hair and FaceGen faces.
- **Point lights** use a d²/r² attenuation texture; the radius is stored in `NiLight` specular.r.
- **Specular:** strength is the normal-map alpha, exponent is the material glossiness.
- **Ambient is a single flat colour** per weather/time (exterior) or per cell (interior, XCLL). There is no directional
  ambient, no sky visibility and no bounce light.
- **The sun's elevation never goes below the horizon** (`Sun.cpp:292-321`, Z fixed at -100).
- **Shader packages:** the game selects shader level 5 (package 013, SM 2.x, HDR and FP filtering). Package 013 holds
  301 ps_2_x and 15 ps_1_3 pixel shaders. Package 019 adds 71 ps_3_0 shaders, but level 7 is never selected.
  The HDR final-combine shader (HDR004) is identical in both packages.

**Assessment:** the light model has hard per-pass light limits and a flat ambient. These, together with the missing
sun shadows, are the main reasons the game looks flat. The SM2 shader budget (instruction and sampler limits) is why
the original could not do more in one pass. That limit does not exist on our backend, but only if we supply our own
shaders.

## 2.4 Shadows

- **Actor shadows only:** up to 2 exterior and 4 interior casters by default (`TESShared/Renderer.cpp:2036-2041`).
  Each caster gets a frustum depth map, `iShadowMapResolution` (default 256; the user ini uses 1024), stored as R32F
  colour.
- **Receivers draw an extra full pass per caster** (`BSSM_2x_SIMPLESHADOW`). `iShadowFilter` 0–2 selects 1 or 4 taps.
  Statics and architecture do not receive them by default.
- **Canopy shadows:** a 64×64 L8 mask per exterior cell with a noisy disc per tree, projected as a shadow mask.
- **No sun shadow map, no terrain self-shadowing, no point-light shadows.** Cube shadow code exists but is disabled
  (`ShadowSceneLight.cpp:318/346`).

**Assessment:** the most visible gap. The engine already has the parts needed for sun cascades: a light-camera depth
render of selected geometry, receiver selection and a projection pass.

## 2.5 Materials and textures

- No BS shader properties in NIFs (Oblivion era). Texture conventions:
  - `_n`: normal map, specular in alpha;
  - `_g`: glow;
  - `_hh` / `_hl`: hair;
  - `_FN`: terrain LOD model-space normals.
- Parallax height sits in diffuse alpha for the PAR shader family **[assumption]**.
- No metal or roughness maps. Diffuse maps often have baked shading and AO.
- **No sRGB formats are used** (`RHI/Vulkan/VkInstance.cpp:493-499`). Lighting is in gamma space, as in the original.
- DXT1/3/5 map to BC1/2/3. No BC4/5/7.

## 2.6 Terrain, vegetation, LOD

- 4 quads per cell, 17×17 vertices each. Up to 8 texture layers per quad, one alpha-blended pass per layer.
- Terrain LOD quads (32×32 vertices) with `_FN` normal maps. Distant objects are batched and base-texture only.
- SpeedTree branches, fronds and leaf cards. Grass is vertex-lit and batched, faded 2000–3000 units.
- Only the 5×5 loaded cells have full geometry. There is no resident world heightfield, BVH or SDF.

## 2.7 Water, sky, fog, HDR

- **Water:**
  - The planar reflection holds only sky and LOD by default (`bUseWaterReflections*` flags all off).
  - "Refraction" is a top-down depth map used for shallow/deep colour. There is no screen-space refraction.
  - An FFT-style heightmap plus rain/wading displacement ripples.
- **Sky:** dome with weather colours, two 2D cloud layers, sun disc and glare (occlusion queries), moons, stars.
- **Fog:** linear near/far per vertex, with a separate fog pass in the multipass path. There is no height fog.
- **HDR:**
  - eye adaptation with per-weather parameters (14 floats) and interior twins;
  - bright pass and bloom;
  - the original final combine, or the port's filmic tonemap.

## 2.8 The Vulkan backend

- **Threading:** one CS worker records one main command buffer per frame. Normally one `vkQueueSubmit2` per frame.
- **Render passes:**
  - Dynamic rendering, opened lazily.
  - `storeOp` is always STORE, also for depth.
  - No memoryless attachments, although the device offers a lazily-allocated memory type.
- **MSAA:** resolved with `vkCmdResolveImage` outside the pass. SSAO is skipped when MSAA is on.
- **Shaders:**
  - DXSO is translated to GLSL, then compiled to SPIR-V with shaderc, with a cache.
  - There is **no shader replacement mechanism** (`VkResources.cpp:2060-2079`).
  - The engine has a loose-HLSL fallback (`BSShader.cpp:558/779`), but `D3DXCompileShader` is a stub that fails
    (`RHI/D3DXMath.h:278`). So that path is not usable as an override today.
- **Pipelines:**
  - Monolithic, because the device has no graphics pipeline library. A pipeline missed at draw time compiles
    synchronously on the CS worker.
  - Prewarm manifest at startup. Backend effect pipelines are not prewarmed.
- **Descriptors:** 16 PS plus 4 VS push-descriptor samplers. The device limit is exactly 16 per stage without
  update-after-bind, so engine-style shaders have no free sampler slots.
- **No instancing, no indirect draws, no compute** in the engine draw path. Compute is used only by our own effects
  (none today; they are all full-screen fragment passes).
- **Known stalls** (`BSShaderAccumulator.cpp:1985-2044`, `VkResources.cpp:2321-2348`, `VkResources.cpp:1731-1743`):
  - Occlusion-query FLUSH polling submits early and waits mid-frame.
  - Non-discard locks of busy buffers wait for the whole queue.
- **Resolution:**
  - `iSceneScale` (50–100 %) renders the world at a lower resolution while the HUD stays native.
  - `bAdaptiveResolution` adjusts it dynamically against a target frame time (`FpsUnlock.cpp:545-650`).
  - How the scaled image is filtered up is not documented; bilinear through the image-space chain **[assumption]**.
- **Data the backend receives:** only what the parameter structs carry. AO gets six projection-matrix terms. View
  matrix, sun direction, previous-frame matrices, normals and motion vectors are not passed today.

## 2.9 Measured baseline

From [appendix B](appendix-b-baseline-profile.md), native 3024×1834, Save 9, HDR on, no MSAA **[measured]**:

| Scene | Settings | GPU ms (mean / p95) | Scene / Post / Water | Draws | fps |
|---|---|---|---|---|---|
| City Isle exterior, 13:00 | port effects off | 4.99 / 5.93 | 3.08 / 0.71 / 0.94 | ~1294 | 182 |
| City Isle exterior, 13:00 | user's port effects | 11.79 / 14.06 | 8.06 / 2.54 / 0.91 | ~1294 | 82 |
| Vilverin interior | port effects off | 2.13 / 2.53 | 1.23 / 0.65 / 0.00 | ~200 | 435 |
| Vilverin interior | user's port effects | 11.19 / 13.14 | 9.22 / 1.74 / 0.00 | ~196 | 86 |

Reading:

- The vanilla game is **cheap**: 5 ms GPU outdoors at 5.5 Mpx.
- The port's effects as configured cost **+6.8 ms outdoors and +9.1 ms indoors**. Almost all of the "scene" increase
  (+5.0 / +8.0 ms) is the SSAO pass, which runs inside the `scene` event.
  - The SSAO is full resolution, with 16 samples, 4 neighbour depth reads for the normal, and two 9-tap blurs
    (`RHI/Vulkan/VkSSAO.cpp:42-98`).
  - Its sample radius is capped at a quarter of the screen height (about 458 px at this resolution). In an interior
    nearly every pixel hits that cap, which scatters texture reads. This is the probable reason the interior cost is
    higher **[assumption, consistent with the measurement]**.
- Post (SMAA, sharpening, LUT, grading, vignette, mip bloom) costs about +1.1 to +1.8 ms.
- **CPU:**
  - The mean CPU frame is 5.5 ms outdoors. The p99 is 15.5 ms with effects off, and 34 ms with effects on.
  - The run was too short to attribute the spikes; cell streaming is likely **[assumption]**.
  - With effects on, the CPU waits on the GPU (`fence_ms` 8.3 ms mean indoors), so the frame is GPU-bound.

## 2.10 Strengths and limits

**Strengths**

- Full engine source, so new viewpoints, new parameters and new passes are engine changes, not hooks.
- The backend already has a pattern for inserting passes (`ApplyAmbientOcclusion`, `ApplyTonemap`, `ApplyBloom`)
  and a per-category GPU profiler.
- The vanilla workload leaves about 8–11 ms of GPU headroom at native resolution for 60 fps.
- Dynamic resolution already exists.

**Limits**

- There is no way to change how a material is lit without either editing DXSO bytecode or adding a replacement-shader
  mechanism.
- No normals or material data outside the forward pass. Screen-space effects reconstruct normals from depth and
  cannot tell skin from stone.
- Multipass lighting multiplies vertex and blend work per light.
- TBDR inefficiencies: always-STORE, no memoryless, fragment-only full-screen passes, render-pass breaks at
  events and effects.
- The full-resolution SSAO dominates the current GPU frame.
- The D3D9-era descriptor model has no headroom for extra textures in engine shaders.
