# Building

Build steps for every platform, plus debugging and lint, are in viblivion's wiki,
[Building the project](https://github.com/new-coke/viblivion/wiki/Building-the-project). Code conventions are in the
[Developer Style Guide](https://github.com/new-coke/viblivion/wiki/Developer-Style-Guide).

The CMake option VIBLIVION_DEV_TOOLS (default ON) builds the development tools: the live control channel (vibctl) and
shader reload. Release packages are built with -DVIBLIVION_DEV_TOOLS=OFF; package_release.py refuses a Linux or macOS
build that has them, and the Windows build (build_x64.py) never does.

Before a release, reseed the pipeline manifest the releases ship (toolchain/pipelines.manifest, pipeline descriptions
by shader hash, no game data) from three runs into one empty cache (`VK_RHI_SHADER_CACHE=<empty folder>` on each
`vibctl start`, sound off), then copy `<empty folder>/pipelines.manifest` over toolchain/pipelines.manifest:
1. the city tour: `--save "Save 9" --set "General:sHarnessTour=$(cat toolchain/tools/sweeps/tour_cells.txt)" --set
   General:fHarnessTourDwell=5 --set General:fHarnessGameHour=12` (every city, about 75 s; it quits by itself);
2. an interior: `--save "Save 10" --set General:fHarnessTurnRate=30`, 20 s, `vibctl quit`;
3. a travel route: `--save "Save 9" --set General:fHarnessMoveSpeed=1000 --set General:fHarnessGameHour=12`, 40 s,
   `vibctl quit`.
Seeded so on 2026-12-18: 221 entries (88 KB). Keep it under about 800: on a cold Metal cache the prewarm builds about
11 a second. A local release build (as for the macOS zip)
needs VIBLIVION_VERSION=septim-v<version> set when CMake configures, so the binary names its own pipeline cache file.

## Shader sources

The renderer's hand-written GLSL is in src/RHI/Vulkan/shaders/, one file per source, in folders by pass
(post/fxaa.glsl, replacement/adts_ps.glsl, ...); the code reads them with shaders::Source("post/fxaa"). Every build
embeds the files (toolchain/tools/embed_shaders.py, run by CMake), so a release reads none. A development build reads
them from the source tree it was built from first, so a shader edit needs no rebuild. The shaders the renderer
generates (the D3D9 translation, fixed function) stay in C++.

A branch that still holds shaders as C++ strings: rebase it, then run

    python3 -I toolchain/tools/extract_shaders.py

which moves every remaining shader constant into a file and replaces it with a lookup (--check lists them first). A
constant whose initialiser is more than string literals stays in C++. A moved constant returns a std::string, so a
table that kept it as const char* no longer compiles: hold a std::string there, or (as VkReplacement's entries do) the
source's name, read with shaders::Source when it is compiled, so a reload picks up an edit. With VIBLIVION_LOG_SHADER_HASHES=1 the RHI log
lists every compiled source's name, hash and size; two builds that compile the same text give the same list.

## Mod setup recipes and tests

The launcher runs BAIN wizards and OBMM scripts itself (src/Launcher/Bain.cpp, ObmmScript.cpp, Plan.cpp). A C# OMOD
script needs a recipe: a text file in src/Launcher/Recipes/, shipped as Recipes/ beside the binary (CMake for
development builds, package_release.py and build_x64.py for releases). Its first line names the OMOD it replaces:

    ; recipe: <OMOD title> | <data CRC32, 8 hex digits>

The title is the OMOD's config name and the CRC that of its data stream; the launcher writes both into
Mods/.source/<name>/.septim-source.ini when it unpacks an OMOD. The rest is OBMM script: the same pages, choices,
defaults, file lists and ini edits as the C# script, read from its source (the OMOD's "script" part, after the type
character). `If PluginActive` is true for a plugin on in the profile. The DarNified UI recipe is the example.

The interpreters' unit tests are a development target, without the game:

    ninja -C build/macos launcher-setup-tests
    build/macos/launcher-setup-tests "<DarNified UI 132 OMOD-10763.zip>" src/Launcher/Recipes

Without the zip the DarN tests are skipped. The agent check toolchain/tools/checks/add-mod-setup.chk runs every setup
form through the options page and DarN in game.
