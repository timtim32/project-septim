# 6. Recommended architecture

## 6.1 Principle

**Evolve, do not replace.** Keep the engine's forward multipass draw stream and its original shaders as the baseline
and the fallback. Add four layers on top:

1. **Frame data** flows from engine to backend each frame (E1).
2. **Replacement shaders** per material class can light surfaces properly, and write a thin G-buffer (E2, E3).
3. **Compute passes** between render passes do everything screen-space or volumetric (E4, E5).
4. **Engine-side extra views** render sun cascades, and later probes, using the engine's own culler.

A full deferred renderer, a visibility buffer and GPU-driven rendering were rejected in section 4.8. Each would
need months of work, would break the "original shaders keep working" fallback, and would bring little at Oblivion's
light counts. Several of them also need features this platform does not expose.

## 6.2 Components

### Engine side (`src/Oblivion`, `src/BSShader`, `src/TESShared`)

| Component | Role | Builds on |
|---|---|---|
| `FrameParams` producer | Fills one per-frame block: camera matrices (current and previous), sun direction and colour, weather sky / ambient / fog colours, fog distances, interior flag, water height, game hour | Main.cpp, the existing `AmbientOcclusionParams` setup |
| Sun cascade renderer | Per cascade: ortho light camera, engine culling, depth-only caster draws, caching and sun-step logic | ShadowSceneNode / ShadowSceneLight actor-shadow code |
| Material tagging | Each draw carries its BSShader class and shader index, so the backend can pick a replacement | BSShaderManager, `GetGeometryShaderType` |
| Light list export (later) | Hands visible point lights (position, radius from specular.r, colour) to the backend for clustering | ShadowSceneNode light lists |
| Extra-view hooks (later) | Interior box-probe captures, sky-visibility top-down depth | Canopy mask ortho render, `Sky::UpdateInterior` cube |

### RHI interface (`src/RHI/RHI.h`)

- **`SetFrameParams(const FrameParams&)`** replaces the growing set of per-effect parameter fragments.
- **Replacement shader registry:** maps an original shader identity to a GLSL module and a constant mapping.
  - Identity is the package index or the bytecode hash.
  - Selection is driven by settings (per class on/off) so any class can fall back instantly.
- **A small pass API for backend effects:** declared inputs and outputs, compute or fragment, transient or persistent
  images. The pattern of `ApplyAmbientOcclusion`, `ApplyTonemap` and `ApplyBloom`, generalised.

### Vulkan backend (`src/RHI/Vulkan`)

| Component | Role |
|---|---|
| Shader override at `BuildShader` | Look up the registry before translating DXSO. Validate the replacement's interface against the original CTAB at load. Log fallbacks. |
| G-buffer side outputs | When a replacement shader is active, bind extra colour attachments (normal + material byte, optional motion) in the same dynamic-rendering pass. Original shaders keep writing only colour; their G-buffer pixels are filled from depth-reconstructed normals in a fix-up compute pass. |
| Depth pyramid | One compute pass after the opaque world: linear depth plus min/max mips |
| Effect scheduler | Runs compute effects between passes with automatic barriers, transient images from the lazily-allocated memory type where they never leave a pass, and `DONT_CARE` stores |
| Shadow atlas / cascade array | A depth texture array; samplers set up once (comparison sampler); bindless for replacement shaders |
| Timing | Timestamp pairs around every effect and cascade, reported in VkProfile.csv as new categories |

## 6.3 Data flow per frame

1. The engine fills `FrameParams`.
2. Sun cascades render, if their cache is stale (depth only).
3. Water reflection renders at the preset's detail tier.
4. Opaque world draws, as today, into the HDR target:
   - original shaders where no replacement exists;
   - replacement shaders sampling cascades, SH ambient and AO from the previous frame, or from this frame's
     depth-only results where possible;
   - side outputs (normal, material) from replacement shaders.
5. Compute: depth pyramid → GTAO / SSILVB → contact shadows → (later) froxel fog injection and integration.
6. Alpha-tested, grass and blended draws continue in their engine order. Water samples a colour copy for refraction.
7. HDR chain: eye adaptation, bloom, tonemap (the port's existing stages).
8. Post: AA, grading and LUT, CAS, lens effects; the upscaler when scene scale < 100 %.
9. HUD and present.

**Where AO and fog apply.** AO should apply to ambient only, and fog should be evaluated inside the shaders. Until
replacement shaders cover a class, its draws keep today's behaviour: AO multiplies the final colour, and fog is the
engine's own.

**Timing of AO.** Ambient lighting needs AO before the opaque pass shades. Two options:

- Use the previous frame's AO, reprojected.
- Run a depth pre-pass for opaque geometry.

On TBDR, HSR makes a full opaque pre-pass usually unnecessary, but AO needs depth before shading. Recommended start:

- Today's arrangement (AO after the opaque pass, applied as a multiply) at Low and Medium.
- A reprojected previous-frame AO at High and above.

Measure whether a depth-only pre-pass of opaque geometry pays for itself (section 11, Q5).

## 6.4 Settings model

- Every new feature has an ini key in `[Display]` with an F10 overlay row, like the existing port effects.
- Quality presets (section 8) set groups of keys.
- Each replacement shader class has its own on/off switch. Off falls back to the original shader. This also
  guarantees mod compatibility at "Low".
- Every look-changing feature has a strength or blend parameter, so the default can stay close to vanilla.

## 6.5 Portability rules

- Use only features that MoltenVK 1.4.2 **and** KosmicKrisp both expose, or give the feature a fallback:
  - fragment interlock (KosmicKrisp lacks it);
  - barycentrics (unverified on KosmicKrisp);
  - multiple queues (KosmicKrisp has one).
- Never rely on in-pass barriers, tessellation, local-read remaps or triangle fans in the main pass (section 3.4).
- Guard the `VK_KHR_portability_subset` use for the December SDK change.

## 6.6 What stays the same

- The engine's culling, draw order, pass bucketing and alpha sorting.
- The original shader packages as the fallback for every class.
- The HDR chain, its per-weather parameters and the existing port post effects.
- Asset formats: no new required textures, no mesh patching.
