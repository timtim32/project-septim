# Proposal

## Why

The replacement shaders (add-replacement-shaders) cover only the seven SLS exterior object pixel shaders. Lighting
features that live in the replacements therefore stop at those surfaces. In the add-sun-shadows spike at City Isle,
the posts on the pier received sun shadows, but the sand, grass and the ground under rocks did not, because terrain
uses the land shaders (SLS2048/2049, SLS2066–2072 and the landlighting passes SLS2050–2057), which are not replaced
[measured, add-sun-shadows design.md]. The ground is most of every exterior frame. add-sun-shadows also turns off the
original actor shadows in exteriors (its task 3.1), which would leave NPCs on terrain with no shadow at all unless
the terrain receives the cascades. So the terrain has to be replaced first.

## What Changes

- A new replacement class for terrain: hand-written GLSL for the land family (`land.p` first pass and alpha layers,
  with the PROJ_SHADOW, SI, LANDLO and PTLIGHT permutations, and the `landlighting.p` additive passes for the point
  light, specular and projected shadow), registered by bytecode hash like the SLS class, with its own switch.
- The same guarantees as the SLS class. With no new lighting features on, the comparison counters report a largest
  difference within the tolerance in the archived add-replacement-shaders design (target 0.000000). A shader whose
  interface does not match keeps its translation and logs why. The pipelines are prewarmed.
- The remaining SLS2xxx object permutations that draw in the exterior scenes are counted (one survey over B1–B5;
  later checks are a short City Isle smoke run). Each one is
  replaced or listed with the reason it is left out. The seven-entry trace in the archived design covered one frame
  per scene, so a longer trace is needed.
- The terrain source exposes the sun term in one place, the same hook the SLS source has, so add-sun-shadows
  can shadow it. Wiring the cascades into the terrain is add-sun-shadows' work and happens after this change lands.
- Out of scope, as later classes: SpeedTree, grass, skin, hair, water, sky, and distant LOD terrain (`_FN`
  model-space normal shaders).

Verify in game:
- **Exactness:** at City Isle (Save 9, 13:00), with the terrain class on and comparison mode on, the overlay's
  counters for every land permutation that draws show a largest difference of 0.000000. A screenshot with the class
  on and one with it off look the same: sand, grass, the path, and the blend between texture layers.
- **Coverage:** in comparison mode the overlay shows the pixels each class shades per frame, relative to the frame's
  size, at City Isle, the Great Forest and Jerall.

## Capabilities

### New Capabilities

### Modified Capabilities
- `replacement-shaders`: adds a terrain class with the same exactness, fallback, switch and prewarm guarantees, and
  a coverage requirement for the exterior benchmark scenes (every SLS2xxx pixel shader that draws there is replaced
  or listed with a reason).

## Impact

- `src/RHI/Vulkan/VkReplacement.cpp`: registry entries and the terrain class source. The comparison counters gain
  shaded pixels per class, relative to the frame's size.
- `src/RHI/RHI.h`, `src/RHI/Vulkan/VkShaderInterface.h`: a new class id in the class mask.
- `src/Oblivion/Misc/Main.cpp`: an ini setting `bReplaceLand` plus its overlay row, next to `bReplaceSLS`.
- Benchmark tooling: a shader-usage trace over a whole scene run, not one frame, to count the permutations.
- add-sun-shadows: its task 3.1 (actor shadows off in exteriors) and its final check wait for this change. Its
  receivers then also cover the terrain.
- No engine (decomp) changes. No change when the class is switched off.
