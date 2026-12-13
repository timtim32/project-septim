# Design

## Context

See proposal.md. There is no G-buffer: no normals or material IDs. Water is the one surface whose normal is known
(up, plus waves), and it is drawn in its own pass, which makes it the realistic target.

The game already reflects the scene in exterior water: `TESWaterSystem::RenderWaterGroupStencil` renders the scene a
second time from a camera mirrored about the water plane into a reflection texture, and the water pixel shader
(`WATER000.pso` and siblings) samples it at the screen position of the wave-displaced surface point (the vertex
shader passes `WorldViewProjTranspose` scaled to `0.5 * NDC + 0.5`), then applies a Schlick Fresnel term
(`FresnelRI`), the `ReflectionColor` tint by `VarAmounts.y`, the shallow/deep water colour, specular and fog.
Interior water samples a fixed cube map (`interior_refl.dds`) instead, so there is no per-frame reflection to write
into indoors.

## Goals / Non-Goals

**Goals:** SSR on water. **Non-Goals:** SSR on other surfaces (no normal buffer); ray-traced reflections.

## Decisions

- **Write into the game's reflection texture, before the water draws** (replaces the first plan of a composite over
  the finished water colour). A composite over the water colour showed the SSR image and the game's planar
  reflection of the same objects at once (a double image at Anvil harbour: the SSR image flat and sharp, the game's
  image wave-distorted under it), because the water colour already contains the planar reflection. Writing the hits
  into the reflection texture instead makes them *replace* the game's reflection where a ray hits, and the water
  shader then applies its own waves, Fresnel term, tint and fog to them exactly as to the planar reflection. Where a
  ray misses, the texel keeps the game's reflection, so the fallback is exact. Chosen by the user.
- **Hook: the first reflective water draw of the world draw.** `WaterShader::UpdatePipeline` calls
  `SendScreenSpaceReflections` when the pass's stage 0 is the rendered exterior reflection texture (not interior,
  not under water, not lava or editor water). At that point the opaque scene is in the colour and depth targets and
  the water is not, so no water mask is needed and the water never blocks a ray. Main::DrawWorld sets up the request
  around the world draw (`g_kWaterSSR`: intensity, quality, debug view, camera z) and shows why nothing was sent in
  the overlay ("idle (no reflective water drawn)", "idle (camera at or below the reflection plane)").
- **Interior water: march at the same point, composite after the world draw** (added after review: the user chose
  a composite for interiors over leaving them to a later change). Indoors there is no rendered reflection to write
  into, so the first interior water surface draw (the surface and wading passes; not under water, lava, LOD or editor
  water) sends a march only (`kReflectMarch`) against the cell's water height (`TESObjectCELL::GetWaterHeight`), from
  the same opaque scene. After the world draw (after ambient occlusion and contact shadows, before the fog, so the
  reflection is fogged like the water), `kReflectComposite` blends the kept hits over the water pixels by
  `confidence x Schlick Fresnel (F0 = the water's FresnelAmount) x intensity`. There it does add to the cube-map
  reflection rather than replace it; the cube map is a dim generic image, so no second image of the same object
  shows (CrayfishCave: the rock walls darken the far water where the cube map kept it light grey).
  Interior water writes depth, a little above the cell's water height (debug view 1, red to yellow by z / plane z:
  the near water read 0.1 % in front of the plane), so the composite's mask is "depth on or behind the plane, within
  2 units of height" (ratio `1 - 2 / camera height above the water`); a first try with the march's strict test lost
  all near water.
- **Water pixels from the water plane plus depth** (task 1.1's second option; the stencil bit was spiked first and
  dropped with the composite): the plane is the one the planar reflection was rendered for
  (`g_fWaterReflectionHeight`, recorded in `RenderWaterGroupStencil`); a pixel is marched where its view ray meets
  that plane in front of the far plane and of the scene depth. Debug view 1 tints exactly those texels; the water
  shows them, nothing else does (the stone quay at Anvil and the IC waterfront stays unchanged).
- **Hi-Z march at half resolution** through an own RG16F min/max chain of the depth (level 0 by an own compute pass,
  the levels below by the depth pyramid's down pass; the shared depth pyramid is built after the world draw and would
  hold the previous frame). A cell is skipped (and the march climbs) only when the *farthest* point of the ray in it
  is in front of the cell's nearest depth; the first version tested the nearest point, which skipped every cell a
  ray passes behind and found almost no hits (the spike's debug view 3 showed rays reaching the screen edge in a
  few steps). Level-0 cells are checked against the full-precision depth of their 2x2 pixels, thickness 3 % of the
  depth; sky pixels are never hits. Quality = iterations: 32, 64, 128.
- **Flat normal for the march** (world up, the view matrix's third row): there is no normal buffer, and the waves
  come back when the water shader samples the texture with its own normal-map displacement.
- **Confidence**: an edge fade over the last tenth of the viewport height toward every screen edge (the same width
  left and right on wide screens) times a fade for rays that turn back toward the camera (`smoothstep(-0.15, 0.1,
  R.z)`). The write blends the hit by `min(1, confidence x intensity)` over the game's reflection; no Fresnel of its
  own (the water shader applies the game's).
- **Target**: the reflection texture is written through a full-screen triangle with alpha blending; texel (x, y)
  takes the half-resolution result at screen point (x, 1 - y), because the water samples it with `v = 0.5 * NDC.y +
  0.5` (rows run from the screen's bottom up). After the write the texture is back in the shader-read layout.
- **Off costs nothing**: with iSSR 0 the request is not set up and no pass is recorded (`gpu_fx_ssr` is 0 in every
  frame with iSSR 0, and in the sewer interior). The pass has its own GPU column via ProfEffectScope.

## Measured cost

All numbers **measured on battery, not representative** (Apple M5 Pro, MoltenVK, 3024x1834 window, 60 fps cap,
iSSRQuality 2):

- B1 City Isle with `--warmup` (water in view), iSSR 100 for the first half of the measurement and 0 for the second:
  `gpu_fx_ssr` 0.58 ms mean while on; whole-frame GPU 12.88 ms on vs 11.62 ms off in the same run (the frame
  difference is larger than the column; battery clocks skew whole-frame numbers at the cap). Battery 72 %,
  discharging.
- Anvil harbour tour (B9 scene, harness): `gpu_fx_ssr` 0.61 ms mean, median 0.63, p95 0.85, max 1.24 over 655
  frames. Battery 74 %, discharging.
- CrayfishCave (interior, march + composite, the pool filling most of the screen, debug views included): `gpu_fx_ssr`
  1.65 ms mean, median 1.80, p95 2.01 over 3843 frames. Battery 66 %, discharging. Higher than outdoors because the
  water covers more of the screen and the composite is a second full-resolution pass; not narrowed down further here
  (basic cost check only).

## Risks / Trade-offs

- [Interior composite adds to the cube map] -> indoors SSR is blended over the water colour (the fixed cube map is
  shared and must not be written), so it adds to the game's reflection instead of replacing it; acceptable because
  the cube map shows no scene objects. Only the camera's own cell water height is used.
- [Interior cost] -> about three times the outdoor pass in the one measured cave (see above); a later cost change can
  merge the composite into one pass or limit it to the water's screen rectangle.
- [Rays behind the first-person weapon run out of iterations] -> they miss and keep the game's reflection there.
- [Only the reflection plane] -> water at another height than the plane the game rendered its reflection for samples
  the same texture, so its hits are computed for the wrong plane; the game's own reflection has the same limit.
- [Cost of ray marching at 3440 wide] -> half resolution and the quality setting.
