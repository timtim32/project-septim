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

## Implementation notes

- **Registry and fallback** (`src/RHI/Vulkan/VkReplacement.cpp`): entries hold the FNV-1a hash of the original
  bytecode, the class, the permutation's defines and the interface the source expects (sampler mask, float constant
  count). The replacement GLSL is the original's translation with its `shader_main()` swapped for the class source,
  so the constant blocks, samplers, varyings, outputs, fog and alpha test are the original's by construction. A
  mismatch or a compile failure keeps the translation and logs the reason once. With no entry nothing is built and
  draws use the original module, the same path as a class switched off.
- **Switch**: each `ShaderModule` keeps its replacement (`repl`) and comparison module (`cmp`); `SelectReplacement`
  picks per draw from the class mask that `SetReplacementShaders` sends each frame before the world draws. Pipelines
  differ by module, so a switch takes effect at the next draw.
- **Comparison mode** (`iReplaceCompare 1`): the comparison module runs the original `shader_main()` and the
  replacement on the same inputs, before fog and alpha test, and counts in a storage buffer (fragment atomics,
  binding 48 of the draw set) the replaced pixels, the largest channel difference and the pixels over 1/4096, 1/1024,
  1/256 and 1/64. It shows the original. This compares the same pixel of the same frame in linear values, which
  screenshots cannot: between two screenshots of City Isle with nothing changed, 37% of the pixels differ by more
  than 4/255 (wind, grass, water) [measured].
- **Exactness needs the same expression shape**: addition order and multiply-add grouping follow each original
  (for example `(sun + point) + ambient`, fog as `w * (fog - lit) + lit`), so the driver contracts both alike.

## Go/no-go (task 1.2, 2026-12-12): GO

- **Tolerance**: through the comparison module, the largest channel difference ≤ 1/1024 and at most 0.5% of the
  replaced pixels over 1/4096; on screenshots (image-diff script, top 85% of the frame), replacement on vs off within
  the frame-to-frame noise of the same scene (on vs on).
- **Spike**: SLS2003 (sun, canopy shadow map and mask, vertex colours: 360 of 1284 draws in City Isle at 13:00,
  the most common SLS2xxx pixel shader [measured, one traced frame]), with SLS2000 and SLS2006 from the same source.
  City Isle 13:00: largest difference 0.000000 over about 2.7 million replaced pixels per frame, every logged frame
  [measured]. Negative control: the same run with the replacement offset by 1/512 reports 0.001953 on 100% of the
  pixels [measured], so the counters see real differences.
- **Screenshots** (City Isle 13:00): on vs on |diff| 6.8 6.9 6.2, p99 62.9; on vs off |diff| 7.0 7.0 6.2, p99 63.6
  [measured]: within the noise.
- **GPU time** (basic, battery, one run): 8.19 ms mean, 8.02 p50 with the replacement; 8.13 ms, 8.08 p50 without
  [measured]: equal within noise. The proper measurement belongs to measure-render-costs.

## Family (task 2.1, 2026-12-12)

- **Used in the benchmark scenes** (one traced frame each of City Isle 13:00 and 19:00, Market District, Great
  Forest, Jerall vista, Lake Rumare in rain, travel) [measured]: SLS2000, 2001, 2003, 2005, 2006, 2012 (sun, shadow
  map and one point light; dusk only) and 2018 (sun, shadow map, specular). SLS2003 is the most common everywhere
  (139-414 draws per frame). SLS2048/2049 and SLS2066-2068 are frequent too but are the land shaders (texture blends
  from vertex colours): terrain, a later class.
- **One source** (`kSlsExteriorPS`) with the defines SUN_SCALE, SHADOW_MAP, GLOW, POINT_LIGHT, SPECULAR and
  FADE_NOISE covers the seven; unlisted SLS2xxx permutations keep their translation.
- **Verification per permutation**: the comparison counters are kept per registry entry, so each permutation is
  checked on its own pixels; screenshots cannot separate permutations and drown in the scene's own motion. City Isle
  13:00 and 19:00, Market District, Great Forest and Lake Rumare in rain, every logged frame of every listed
  permutation that drew: largest difference 0.000000, no pixel over 1/4096 [measured]. Pixels per frame, for scale:
  SLS2003 2.0-14.5 million, SLS2000 2.5-9.5 million, SLS2012 0.6-4.9 million, SLS2018 0.2-1.5 million, SLS2005 2-2548
  [measured].

## Switch and comparison mode (task 2.2)

- `bReplaceSLS` (default 1) and `iReplaceCompare` (default 0) in `[Display]`, both in the overlay section
  "Replacement shaders" with the counters. Switched mid-game by the console in City Isle at 13:00: the log shows the
  class going off at the next frame, and the screenshots on vs off stay within the scene's noise (see above).
- One unexplained log line: in one comparison run the class mask read 0 for one frame and returned to 1; it did not
  happen again in 13 later runs. Not chased further.

## Prewarm (task 2.3)

- Replacement modules are registered by GLSL hash like the originals, so every pipeline a draw creates with one is
  recorded in the manifest and prewarmed at the next start once the original shader (and with it the replacement)
  is built. The travel benchmark run a second time saved 1 new manifest entry [measured].
- **Open**: the second travel run still creates pipelines inside the measurement window, with the replacement (1
  frame, 3 pipelines) and without it (2 frames, 4 pipelines) [measured]. The prewarm takes 75-100 s and leaves 59
  entries unresolved, so late pipelines are built on the spot. This predates the change; decided 2026-12-12 to
  treat it as a separate follow-up (prewarm completeness), and this task closes on the replacement pipelines being
  recorded and prewarmed like the originals.

## Final check (task 3.2, 2026-12-12, 3440×1378 window)

- Reduced on request to one scene: City Isle at 13:00, screenshot with the SLS class on, switched off by the console,
  screenshot again. The two images look the same (dock, stones, trees, ruins, shore); image diff |diff| 4.6 4.5 3.6,
  p99 42.8, mean RGB equal to 0.1 [measured], within the scene's own motion. A first attempt was discarded because
  the camera turned between the shots (heading 71 to 61, outside input).
- Not checked in this window: City Isle at dusk, the Market District and Vilverin (dusk and the Market District are
  covered by the comparison counters at native size, task 2.1).
