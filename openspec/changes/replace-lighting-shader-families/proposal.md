# Proposal

## Why

The sun cascades and the point-light shadows only reach surfaces drawn by a replacement shader, and the replacement
shaders cover a few hand-picked permutations. The receiver audit in the Market District (2026-12-14) found the most-
drawn lit shader there, parallax PAR2000 (140 330 draws), without sun shadows. The cobblestone street (SLS2015) is
lit right next to shadowed sidewalks, and NPC skin, tree leaves, the sun's specular pass and glow variants are missing
too. Indoors, the point specular (SLS2041), skin and parallax light through walls. Each gap found so far needed its own
hand-written source; covering the families instead of single permutations ends that.

## What Changes

- Own GLSL sources per original shader family, written from the originals' disassembly and taking the same macros
  (LIGHTS, SPECULAR, SI/GLOW, PROJ_SHADOW, HAIR, MODELSPACENORM, POINT, ...). Every permutation of a family is
  registered from its macro set instead of one source per permutation:
  - SLS: ADTS.p (every permutation, including SLS2015's specular single pass and the glow and hair variants), AD.p,
    Specular.p (the additive sun and point specular passes SLS2037–2042), EnvMap.p (eyes).
  - Lighting30Shader's SM3Lighting.p (SM3000–019 and the few-lights SM3LL000–019, package 013): with 3.0 shaders on
    the engine draws hair, alpha-blended objects and morphing meshes with it, all lights in one pass. These take the
    sun cascades on their sun terms (added 2026-12-14; their point lights stay unshadowed for now).
  - Parallax (PAR2000–2029), FaceGen skin (SKIN2000–2009), hair (HAIR2000–2002), grass and distant LOD (GRASS2002–2008,
    DISTLOD2001), SpeedTree leaves and fronds (STLEAF, STFROND; the per-vertex sun term needs a vertex-side split).
- Every lit permutation takes the sun cascades where it has a sun term, the point-light shadows where it has point
  terms (each light its own slot), and the sky ambient where it has the flat ambient term.
- New replacement classes with their own switch: parallax, skin and hair, vegetation (grass, distant LOD, SpeedTree).
- The receiver audit (the light log from add-point-light-shadows) becomes the coverage check: no lit shader drawing
  with the sun cascades or a shadowed point light on may be without the lookup.
- Exact reproduction is kept: with the new lighting features off, comparison mode reports max diff 0 for every
  registered permutation that draws.

Visual goal and check in game:
- Market District at noon, standing on the street in front of the Merchant's Inn: the buildings' shadows run across
  the cobblestones as they do across the sidewalks; NPC faces, hair, the parallax walls and the trees in the Elven
  Gardens District are shadowed where the ground next to them is.
- Anvil castle candle alcove and Vilverin at night: no torch light or highlight on a wall, a face or a parallax floor
  that the light cannot reach.
- With the features off, each new class switched on and off shows no change.

## Capabilities

### New Capabilities
None.

### Modified Capabilities
- `replacement-shaders`: family sources registered by macro set, the new classes (parallax, skin and hair,
  vegetation), and full coverage of lit permutations checked by the receiver audit.
- `sun-shadows`: sun shadows fall on every surface the sun lights (not only those the replacement shaders happened to
  cover), with the cobblestone street as a scenario.

## Impact

- `src/RHI/Vulkan/VkReplacement.cpp`: the family sources, a registry built from the families' macro tables (or a
  generated table of hashes and macros), the new classes and their switches; `kSlsExteriorPS`, `kSlsPointSpecPS`,
  `kSlsAmbDiffPS` and `kDiffusePtPS` fold into the ADTS, AD and DiffusePt family sources.
- `src/RHI/Vulkan/VkDraw.cpp`, `VkDevice.h`: per-class bindings (cascades, point atlas, sky occlusion) for the new
  classes; the receiver audit as the coverage report.
- `src/Oblivion/Misc/Main.cpp`, Video menu and overlay: the new class switches (ini settings).
- SpeedTree vertex shaders (leaf, frond): a replacement vertex shader that hands the sun term to the pixel shader
  separately.
- Depends on add-point-light-shadows (the point-light shadow receivers and the light log) being merged first.
- Pipeline prewarm manifest: new modules for every registered permutation.
