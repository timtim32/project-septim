# Building

Build steps for every platform, plus debugging and lint, are in viblivion's wiki,
[Building the project](https://github.com/new-coke/viblivion/wiki/Building-the-project). Code conventions are in the
[Developer Style Guide](https://github.com/new-coke/viblivion/wiki/Developer-Style-Guide).

The CMake option VIBLIVION_DEV_TOOLS (default ON) builds the development tools: the live control channel (vibctl) and
shader reload. Release packages are built with -DVIBLIVION_DEV_TOOLS=OFF; package_release.py refuses a Linux or macOS
build that has them, and the Switch and the Windows build (build_x64.py) never do.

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
