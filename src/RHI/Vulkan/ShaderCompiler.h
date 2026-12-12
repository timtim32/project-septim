// GLSL -> SPIR-V at run time through shaderc's C API (shaderc_shared.dll / libshaderc_shared.so, loaded
// dynamically so the game does not link against it), with a content-addressed on-disk SPIR-V cache.
#pragma once

#include <stdint.h>
#include <string>
#include <vector>

namespace rhi
{
namespace vk
{

class ShaderCompiler
{
public:
    ShaderCompiler();
    ~ShaderCompiler();

    // Loads the shaderc library. cacheDir may be empty (no disk cache); it is created if missing.
    bool Init(const char* cacheDir, std::string& error);
    // Caps the on-disk cache: once it holds this many bytes, new shaders are compiled but not written.
    void SetCacheLimit(uint64_t uiBytes);
    void Shutdown();

    enum Stage
    {
        STAGE_VERTEX,
        STAGE_FRAGMENT,
        STAGE_COMPUTE,
    };
    // Compiles a shader of one stage. name is only used in diagnostics.
    // Targets Vulkan 1.1 SPIR-V 1.3 with optimisation on.
    bool Compile(const std::string& glsl, Stage eStage, const char* name, std::vector<uint32_t>& spirv,
                 std::string& log);
    // A vertex (isPixel = false) or fragment shader.
    bool Compile(const std::string& glsl, bool isPixel, const char* name, std::vector<uint32_t>& spirv,
                 std::string& log)
    {
        return Compile(glsl, isPixel ? STAGE_FRAGMENT : STAGE_VERTEX, name, spirv, log);
    }

private:
    struct Impl;
    Impl* m_pImpl;
};

}  // namespace vk
}  // namespace rhi
