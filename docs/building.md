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

## Unit tests

tests/ holds unit tests of code that needs neither the game data nor a GPU: so far the co-op core (src/Coop/core,
which must not include engine headers; lint.py checks that). They use a small harness of their own (tests/Check.h:
`TEST_CASE`, `CHECK`, `REQUIRE`). The game's build includes them; in its build folder:

    ninja -C build/macos septim_tests && ctest --test-dir build/macos --output-on-failure
    build/macos/tests/septim_tests transport          # only the cases whose name contains "transport"

They also build on their own, without SDL, OpenAL or FFmpeg, as CI does on Windows, Linux and macOS
(.github/workflows/tests.yml):

    cmake -S tests -B build/tests && cmake --build build/tests --config Release && ctest --test-dir build/tests -C Release

Golden fixtures (tests/fixtures/*.bin, encoded messages decoded on every platform) are rewritten with
`septim_tests --write-fixtures`. A changed fixture means a changed wire format: raise the protocol version in the same
change.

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
