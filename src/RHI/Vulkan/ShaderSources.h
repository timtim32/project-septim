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

// Shader reload (vibctl reload-shaders, the file watcher). Source() caches each text at first use; Reload re-reads
// every cached file and returns the names whose text changed, keeping each one's previous text.
std::vector<std::string> Reload();
// The previous text of a changed source (false: it did not change in the last reload).
bool Previous(const std::string& akName, std::string& arText);
// Every source changed by the last reload, with its previous text.
std::vector<std::pair<std::string, std::string>> Changed();
// Puts a changed source back to its previous text (its new text did not compile).
void Revert(const std::string& akName);
}  // namespace shaders

#endif
