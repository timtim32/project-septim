// Hand-written GLSL sources, kept as files under src/RHI/Vulkan/shaders/ (moved out of the C++ code by
// toolchain/tools/extract_shaders.py). Every build embeds them (toolchain/tools/embed_shaders.py at build time), so a
// release reads no shader files. A development build (VIBLIVION_DEV_TOOLS) reads the file from the source tree it was
// built from first, so an edit is picked up by the next compile (and by a shader reload) without rebuilding.
#ifndef RHI_VULKAN_SHADERSOURCES_H
#define RHI_VULKAN_SHADERSOURCES_H

#include <stdint.h>
#include <string>
#include <vector>

namespace shaders
{
// The text of shaders/<apName>.glsl, e.g. Source("post/fxaa"). An unknown name logs an error and returns "".
std::string Source(const char* apName);

// Every embedded source's name, in name order.
std::vector<std::string> Names();

// Development builds: the folder the sources are read from ("" when the embedded copies are used).
const char* SourceDir();
}

#endif
