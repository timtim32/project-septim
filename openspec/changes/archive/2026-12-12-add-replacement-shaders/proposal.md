# Proposal

## Why

The game lights surfaces with precompiled SM 2.x shaders (package 013: 301 pixel shaders) that are translated to
GLSL as they are. Sun shadows, sky ambient, foliage translucency, terrain anti-tiling and LOD matching all need to
change how surfaces are lit, with the normal map, the specular mask and the light data at hand. Applying effects to
the final colour afterwards (as SSAO does) cannot tell sunlight from ambient. The research
(docs/rendering-research/04-technique-research.md, E2) makes this the critical path and its biggest unknown: can a
hand-written shader reproduce the original exactly?

## What Changes

- A registry in the Vulkan backend that maps an original shader (by bytecode hash or package index) to a hand-written
  GLSL module with the same inputs, used instead of the translated DXSO; any shader not in the registry is
  translated as today.
- Per-class switches in the ini and overlay; off means the original shader, so every class can fall back at once.
- First class: the SLS exterior lighting shaders (ShadowLightShader 2x first pass: ambient, sun, texture, up to two
  point lights), written to reproduce the original output.
- A comparison mode that renders a frame with and without the replacements for the image-diff script.
- New replacement pipelines are added to the prewarm manifest.

Verify in game: on Save 9 at noon and dusk and in Vilverin, screenshots with the SLS replacement on and off differ
by no more than a small tolerance (image-diff script), and the GPU time is equal or lower. This is a go/no-go: if
exact reproduction fails, add-sun-shadows and add-sky-ambient switch to their screen-space fallback (see their designs).

## Capabilities

### New Capabilities

- `replacement-shaders`: hand-written versions of original lighting shaders, switchable per class, with the original shaders as fallback.

### Modified Capabilities

(none)

## Impact

- src/RHI/Vulkan (BuildShader lookup, shader registry, VkPrewarm), new GLSL sources, scripts/ctab.py for constant
  layouts, BSShader (tagging draws with their shader class if the hash is not enough), Main.cpp settings.
- Prerequisite for add-sun-shadows and add-sky-ambient.
