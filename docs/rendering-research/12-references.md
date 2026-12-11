# 12. References

Accessed 2026-12-11 unless noted. "Agent-checked" means a research agent opened the page or repository during this
research. Entries marked *(search summary)* were seen only through search results.

## Apple, Metal, drivers

- Apple Newsroom, "Apple debuts M5 Pro and M5 Max…", 2026-03-03. https://www.apple.com/newsroom/2026/03/apple-debuts-m5-pro-and-m5-max-to-supercharge-the-most-demanding-pro-workflows/
- Apple tech talk 111431, "Boost your graphics performance with the M5 and A19 GPUs". https://developer.apple.com/videos/play/tech-talks/111431
- Apple, Metal Feature Set Tables (PDF, 2026-10-23). https://developer.apple.com/metal/Metal-Feature-Set-Tables.pdf
- Apple, "Tailor your apps for Apple GPUs and tile-based deferred rendering". https://developer.apple.com/documentation/metal/tailor-your-apps-for-apple-gpus-and-tile-based-deferred-rendering
- WWDC20 10602 "Harness Apple GPUs with Metal"; WWDC20 10632 "Optimize Metal Performance for Apple silicon Macs".
- WWDC25 211 "Go further with Metal 4 games" (MetalFX); WWDC26 356 (Cyberpunk on Mac); WWDC26 388 (metalperftrace, StateReporting).
- MoltenVK README (deprecation notice) and releases. https://github.com/KhronosGroup/MoltenVK — verified with `gh api` during this research.
- MoltenVK configuration parameters and runtime user guide. https://github.com/KhronosGroup/MoltenVK/tree/main/Docs
- MoltenVK issue #2581 (tracked-heap serialisation), #1975 (roadmap), #427 (ray tracing).
- Khronos blog, "From portability to conformance: a new chapter for layered Vulkan on Apple", 2026-11-25. https://khronos.org/blog/from-portability-to-conformance-a-new-chapter-for-layered-vulkan-on-apple
- Mesa KosmicKrisp documentation. https://docs.mesa3d.org/drivers/kosmickrisp.html
- Khronos news, "KosmicKrisp achieves Vulkan 1.4 conformance". https://www.khronos.org/news/permalink/kosmickrisp-achieves-vulkan-1.4-conformance-on-apple-silicon
- `VK_EXT_metal_objects` proposal. https://docs.vulkan.org/features/latest/features/proposals/VK_EXT_metal_objects.html
- Notebookcheck, "Apple M5 Pro / M5 Max GPU Analysis", 2026-03-10. https://www.notebookcheck.net/Apple-M5-Pro-M5-Max-GPU-Analysis-M5-Max-GPU-on-par-with-the-GeForce-RTX-5070-and-faster-than-Strix-Halo.1246060.0.html
- Lapzenlab, 14-inch M5 Pro review (low reliability). https://lapzenlab.com/review/apple-macbook-pro-m5-pro-15-core-2026-review

## Lighting, GI, AO

- Jimenez et al., "Practical Real-Time Strategies for Accurate Indirect Occlusion" (GTAO), 2016.
- Intel XeGTAO (MIT). https://github.com/GameTechDev/XeGTAO
- Therrien, Levesque, Gilet, "Screen Space Indirect Lighting with Visibility Bitmask", 2023. https://arxiv.org/abs/2301.11376
- Majercik et al., DDGI, JCGT 2019. https://jcgt.org/published/0008/02/01/ ; scaling paper, JCGT 2021. https://jcgt.org/published/0010/02/01/
- AMD FidelityFX Brixelizer and Brixelizer GI docs; GDC 2024 talk (PDF). https://gpuopen.com/fidelityfx-brixelizer/
- Flax Engine realtime GI docs. https://docs.flaxengine.com/manual/graphics/lighting/gi/realtime.html
- Epic, Lumen technical details; virtual shadow maps. https://dev.epicgames.com/documentation/en-us/unreal-engine/
- Godot SDFGI docs (4.6); HDDAGI PR #119869. https://github.com/godotengine/godot/pull/119869
- Sannikov, Radiance Cascades; Holographic RC (arXiv 2505.02041); Split RC (arXiv 2607.20384).
- Far Cry 3, "Deferred Radiance Transfer Volumes", GDC 2012. https://gdcvault.com/play/1015957/
- Olsson et al., clustered shading; Persson, "Practical Clustered Shading".
- Filament PBR documentation (Apache-2.0). https://google.github.io/filament/Filament.html
- Karis, "Real Shading in Unreal Engine 4", SIGGRAPH 2013.
- Kaplanyan et al., specular anti-aliasing, HPG 2016; Tokuyoshi & Kaplanyan, JCGT 2021.
- Heitz et al., LTC area lights, SIGGRAPH 2016.

## Shadows

- Bend Studio, "Inside Bend: screen space shadows" (Apache-2.0 code). https://www.bendstudio.com/blog/inside-bend-screen-space-shadows/
- MJP, "A Sampling of Shadow Techniques". https://therealmjp.github.io/posts/shadow-maps/
- Microsoft, "Common Techniques to Improve Shadow Depth Maps".
- Peters & Klein, Moment Shadow Mapping, I3D 2015.
- Fernando, PCSS, 2005.

## Atmosphere, materials, terrain, water

- Hillaire, "A Scalable and Production Ready Sky and Atmosphere Rendering Technique", EGSR 2020; code (MIT). https://github.com/sebh/UnrealEngineSkyAtmosphere
- Bruneton & Neyret, precomputed atmospheric scattering (BSD-3). https://github.com/ebruneton/precomputed_atmospheric_scattering
- Wronski, "Volumetric Fog", SIGGRAPH 2014 Advances; Hillaire, "Physically Based and Unified Volumetric Rendering in Frostbite", 2015.
- Schneider, Nubis (Advances 2015/2017/2022/2023).
- Mikkelsen, "Practical Real-Time Hex-Tiling", JCGT 2022; demo (MIT). https://github.com/mmikk/hextile-demo
- Deliot & Heitz, "Procedural Stochastic Textures by Tiling and Blending", 2019.
- Penner, pre-integrated skin, SIGGRAPH 2011 Advances.
- GPU Gems 3 ch. 16 (Crysis vegetation) and ch. 18 (relaxed cone stepping).
- Tatarchuk, parallax occlusion mapping, I3D 2006.
- Lagarde & Zanuttini, parallax-corrected cubemaps, 2012.
- McGuire & Mara, screen-space ray tracing, JCGT 2014.
- Crest Water 4 (MIT). https://github.com/wave-harmonic/crest

## Prior art in this game family

- Oblivion Reloaded / TESReloaded10 (GPL-3 + section 7 terms). https://github.com/llde/TESReloaded10
- Skyrim Community Shaders (GPL-3 with exceptions; MIT base shaders). https://github.com/community-shaders/skyrim-community-shaders
- OpenMW (GPL-3): changelog, shader, shadow and water settings. https://github.com/OpenMW/openmw ; https://openmw.readthedocs.io/
- xOBSE. https://github.com/llde/xOBSE
- Bethesda, "Oblivion Remastered extended look", 2025-04-22; PCGH and Digital Foundry coverage (via Wccftech) of its renderer and performance.
- Ubisoft CHORD (research-only licence). https://github.com/ubisoft/ubisoft-laforge-chord

## This repository

- `src/RHI/README.md`: backend design, published M4 Pro numbers.
- `src/RHI/Vulkan/VkSSAO.cpp`, `VkPost.cpp`, `VkProfile.cpp`, `VkDevice.cpp`, `VkResources.cpp`, `VkDraw.cpp`.
- `src/Oblivion/Misc/Main.cpp` (`DrawWorld`, `ApplyPostProcess`), `src/BSShader/` (accumulator, shaders, HDR), `src/TESShared/` (sky, sun, water, renderer settings), `src/FpsUnlock.cpp` (scene scale, adaptive resolution, harness).

## Raw research notes

The research notes behind this summary (two codebase reports, three web reports, the device dump and the profiler
CSVs) were produced in a session scratch directory and are not part of the repository. Their conclusions are
reproduced in sections 2–4 and the appendices.
