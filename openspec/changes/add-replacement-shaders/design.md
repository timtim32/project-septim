# Design

## Context

See proposal.md. BuildShader (VkResources.cpp) translates DXSO to GLSL with default options and caches by hash; there
is no override hook. The CTAB of each original shader names its constants and registers (parsed by scripts/ctab.py),
so a replacement can read the same constant registers and samplers. The per-stage sampler limit on the device is 16
and the engine shaders already use their own slots.

## Goals / Non-Goals

**Goals:** a registry and fallback mechanism; an exact replacement for the SLS exterior first-pass family; equal or
better GPU cost. **Non-Goals:** new lighting terms (they come in add-sun-shadows and add-sky-ambient); other classes
(terrain, SpeedTree, grass, skin, water come in later changes); a thin G-buffer.

## Decisions

- **Override at BuildShader**, keyed by the hash of the original bytecode; the registry lists hash, class, and the
  GLSL file. A replacement must declare the same interface (VkShaderInterface.h: varyings, UBO layout, sampler
  bindings), checked when the module loads; on mismatch the original is used and the reason is logged.
- **Constant access through the same D3D9 constant registers** the original uses, so the engine side does not change
  for exact reproduction. New inputs (sun shadows, SH ambient) arrive later through FrameParams and extra bindings.
- **Extra textures for later changes** use a separate descriptor set with bindless sampled images (update-after-bind),
  leaving the engine's 16 push-descriptor samplers untouched.
- **One family first**: enumerate the SLS2xxx permutations that appear in the benchmark scenes (light count, fog,
  specular, projected shadow) and replace those; unlisted permutations fall back.
- **Go/no-go criterion** recorded here after the spike: maximum per-channel difference and mean difference on the
  benchmark screenshots, plus GPU time.

## Risks / Trade-offs

- [Too many permutations to cover by hand] -> generate the GLSL per permutation from one source with defines, as the originals were built.
- [Subtle precision differences between DXSO translation and hand GLSL] -> tolerance in the image diff; compare in linear HDR values, not only screenshots.
- [Mods with custom shader packages] -> registry keyed by hash, so changed shaders fall back automatically.
