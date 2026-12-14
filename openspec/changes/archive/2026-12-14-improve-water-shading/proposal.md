# Proposal

## Why

Lakes and rivers repeat one visible pattern. The waves are a single 256x256 FFT normal map, without mips, tiled at
one scale over every water surface. Near the camera it reads as a grid, and in the distance it turns into a shimmering
raster (`TESWater.cpp`, `WaterShaderHeightMap.cpp`). The surface also has no sun glint beyond the original's
specular, and shores end in a hard line where the water plane cuts the terrain. The replacement-shader classes (SLS,
land) now make it possible to put our own GLSL behind the original water shaders without touching the engine, so the
water can be improved in the shader alone.

## What Changes

- A new replacement class for water: hand-written GLSL for the `water.p` pixel-shader family (the WATER permutations
  with REFLECTIONS, DEPTH, WADING, INTERIORWATER, LOD and FOG; LAVA and UNDERWATER as found), registered by bytecode
  hash like the SLS and land classes, with its own switch (`bReplaceWater`), comparison counters and prewarm. With the
  new style off it reproduces the original exactly.
- A water style setting, `iWaterStyle` (overlay row and ini, `[Display]`), that selects the surface shading:
  - **0 (original)**: the exact reproduction.
  - **1 (multi-scale)**: the same FFT normal map sampled at two or three non-integer scales with a slight rotation
    each, a large-scale noise that varies wave strength across the surface (calm patches and rougher bands), and
    distance-based flattening with roughness from the screen-space derivative so far water shows a soft sheen instead
    of a raster.
  - **2 (hex tiling)**: stochastic hex tiling of the normal map (random offset per tile, no rotation, so the wind
    direction is kept), with the same distance handling as style 1.
- In styles 1 and 2: a GGX sun glint, with roughness from the water type's wind velocity, on top of the original's
  Schlick Fresnel.
- In styles 1 and 2: a soft shore edge and a shore foam line from the existing top-down water depth map
  (`TEX_TESWATER_DEPTH`, sampler s3). This map holds only the terrain of the inner cells, so foam follows the
  terrain shore and not rocks, piers or boats.
- In styles 1 and 2: a choice of shore foam looks (`iWaterFoamStyle`: off, soft line, edge, lace, lapping) with tuning
  values tuned in game for the lace and the lapping crests (fixed defaults; the tuning rows were removed once
  approved). The foam styles past the soft line are opaque where they lie and keep water
  under their thinning edge, so the ground does not show through the foam.
- In styles 1 and 2: foam around objects that cut the water surface (rocks, posts, piers), from the min/max depth
  chain the screen-space reflections already build at the first reflective water draw (`VkSSR.cpp`). It reuses that
  pass's render-pass break, so it adds none; without SSR (off, or interior water) objects get no foam.
- Mips for the FFT normal map only if distance shimmer remains with style 1 (decided in the design after the first
  check).
- Out of scope, as later work:
  - Screen-space refraction and absorption. They need a copy of the scene colour before the water draw, which means a
    render-pass break in the main pass.
  - Foam around objects when the screen-space reflections are off. It would need its own depth copy before the water
    draw.
  - Wave geometry (vertex displacement). The water mesh is coarse, and the research rejects a new wave system for
    lakes and rivers (W4).
  - The scroll offset that may advance once per water draw instead of once per frame (`WaterShader.cpp:392`). It is a
    separate bug fix once it is verified.

Verify in game:
- **Pattern:** at City Isle (Save 9, 13:00), from the save's position, look out over Lake Rumare. Compare
  `iWaterStyle` 0, 1 and 2, switched live in the overlay. Near (the first 10 m), middle (the open lake) and far
  (towards the far shore): with styles 1 and 2 no repeating grid is visible at any distance, and the far water does
  not shimmer.
- **Glint:** the same spot at 18:00 to 19:00 with the sun low over the lake: a broken, sparkling sun path on the water
  instead of one smooth highlight.
- **Shore:** look down at the nearest sand shore of the island. With styles 1 and 2 the water fades out over the last part of the
  shallows and a thin foam line follows the shore. With style 0 it looks as before.
- **Exactness:** with style 0 and comparison mode on, the overlay's counters for every water permutation that draws
  show a largest difference of 0.000000.

## Capabilities

### New Capabilities
- `water-shading`: the look of the water surface: the selectable surface styles (pattern breaking at all distances,
  Fresnel and sun glint, soft shores and shore foam) and the original look as style 0.

### Modified Capabilities
- `replacement-shaders`: adds a water class with the same exactness, fallback, switch and prewarm guarantees as the
  SLS and terrain classes.

## Impact

- `src/RHI/Vulkan/VkReplacement.cpp`: water registry entries, the water class source, and a small uniform block
  for the style parameters (style, wind, time) spliced in front of it, as the sun-shadow and sky-ambient blocks are.
- `src/RHI/RHI.h`, `src/RHI/Vulkan/VkShaderInterface.h`: a new class id in the class mask, and the water parameters
  the front end sends (a virtual on `rhi::Device`, a front-end Emit and a `W_` method).
- `src/Oblivion/Misc/Main.cpp`: `bReplaceWater` and `iWaterStyle` settings with overlay rows; the water parameters are
  filled from the current water type (wind velocity and direction) once per frame.
- Possibly `src/TESShared/TESWater.cpp` and the RHI: a mip chain for the FFT normal map, only if the check after
  style 1 shows distance shimmer.
- No change to the image with `bReplaceWater` off or `iWaterStyle` 0. Cost is a few texture taps on water pixels only.
