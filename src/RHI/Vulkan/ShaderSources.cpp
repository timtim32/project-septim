// shaders::Source (ShaderSources.h).
#include "RHI/Vulkan/ShaderSources.h"

#include <stdio.h>
#include <string.h>

// kEmbeddedShaders[]: {name, bytes, size}, generated from src/RHI/Vulkan/shaders/ by embed_shaders.py.
#include "ShaderSourcesEmbedded.inc"

namespace rhi
{
void Log(const char* fmt, ...);
}

namespace shaders
{
namespace
{
const EmbeddedShader* Find(const char* apName)
{
    size_t lo = 0, hi = sizeof(kEmbeddedShaders) / sizeof(kEmbeddedShaders[0]);
    while (lo < hi)   // sorted by name
    {
        size_t mid = (lo + hi) / 2;
        int c = strcmp(kEmbeddedShaders[mid].pName, apName);
        if (c == 0)
            return &kEmbeddedShaders[mid];
        if (c < 0)
            lo = mid + 1;
        else
            hi = mid;
    }
    return nullptr;
}

#if defined(VIBLIVION_DEV_TOOLS) && defined(VIBLIVION_SHADER_SOURCE_DIR)
bool ReadFile(const char* apName, std::string& arOut)
{
    std::string kPath = std::string(VIBLIVION_SHADER_SOURCE_DIR) + "/" + apName + ".glsl";
    FILE* f = fopen(kPath.c_str(), "rb");
    if (!f)
        return false;
    std::string kText;
    char acBuf[16384];
    size_t n;
    while ((n = fread(acBuf, 1, sizeof(acBuf), f)) > 0)
        kText.append(acBuf, n);
    bool bOk = !ferror(f);
    fclose(f);
    if (bOk)
        arOut.swap(kText);
    return bOk;
}
#endif
}

std::string Source(const char* apName)
{
#if defined(VIBLIVION_DEV_TOOLS) && defined(VIBLIVION_SHADER_SOURCE_DIR)
    std::string kText;
    if (ReadFile(apName, kText))
        return kText;
#endif
    if (const EmbeddedShader* p = Find(apName))
        return std::string((const char*)p->pData, p->uiSize);
    rhi::Log("RHI: no shader source '%s'", apName);
    return std::string();
}

std::vector<std::string> Names()
{
    std::vector<std::string> kNames;
    for (const EmbeddedShader& e : kEmbeddedShaders)
        kNames.push_back(e.pName);
    return kNames;
}

const char* SourceDir()
{
#if defined(VIBLIVION_DEV_TOOLS) && defined(VIBLIVION_SHADER_SOURCE_DIR)
    return VIBLIVION_SHADER_SOURCE_DIR;
#else
    return "";
#endif
}
}
