// shaders::Source (ShaderSources.h).
#include "RHI/Vulkan/ShaderSources.h"

#include <map>
#include <mutex>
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
}  // namespace

namespace
{
std::mutex s_kLock;   // the shader workers compile in parallel
std::map<std::string, std::string> s_kText;       // every source used so far
std::map<std::string, std::string> s_kPrevious;   // the last reload's changed sources: their text before it

bool Load(const char* apName, std::string& arOut)
{
#if defined(VIBLIVION_DEV_TOOLS) && defined(VIBLIVION_SHADER_SOURCE_DIR)
    if (ReadFile(apName, arOut))
        return true;
#endif
    if (const EmbeddedShader* p = Find(apName))
    {
        arOut.assign((const char*)p->pData, p->uiSize);
        return true;
    }
    return false;
}
}  // namespace

std::string Source(const char* apName)
{
    {
        std::lock_guard<std::mutex> kLock(s_kLock);
        auto it = s_kText.find(apName);
        if (it != s_kText.end())
            return it->second;
    }
    std::string kText;
    if (!Load(apName, kText))
    {
        rhi::Log("RHI: no shader source '%s'", apName);
        return std::string();
    }
    std::lock_guard<std::mutex> kLock(s_kLock);
    return s_kText.emplace(apName, kText).first->second;   // another thread may have been first: its text
}

std::vector<std::string> Reload()
{
    std::vector<std::string> kChanged;
    std::lock_guard<std::mutex> kLock(s_kLock);
    s_kPrevious.clear();
    for (auto& e : s_kText)
    {
        std::string kText;
        if (Load(e.first.c_str(), kText) && kText != e.second)
        {
            s_kPrevious[e.first] = e.second;
            e.second.swap(kText);
            kChanged.push_back(e.first);
        }
    }
    return kChanged;
}

bool Previous(const std::string& akName, std::string& arText)
{
    std::lock_guard<std::mutex> kLock(s_kLock);
    auto it = s_kPrevious.find(akName);
    if (it == s_kPrevious.end())
        return false;
    arText = it->second;
    return true;
}

std::vector<std::pair<std::string, std::string>> Changed()
{
    std::lock_guard<std::mutex> kLock(s_kLock);
    return std::vector<std::pair<std::string, std::string>>(s_kPrevious.begin(), s_kPrevious.end());
}

void Revert(const std::string& akName)
{
    std::lock_guard<std::mutex> kLock(s_kLock);
    auto it = s_kPrevious.find(akName);
    if (it != s_kPrevious.end())
        s_kText[akName] = it->second;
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
}  // namespace shaders
