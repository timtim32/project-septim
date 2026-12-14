// Vulkan RHI backend: the frame data, the depth pyramid and the debug views over them.
//
// SetFrameParams copies the engine's per-frame camera, sun and weather block (RHI.h, FrameParams) for the backend's
// effects. BuildDepthPyramid runs where the ambient occlusion runs (Main::DrawWorld, after the world and before the
// first person pass clears the depth), only when an effect asks for it: one compute dispatch turns the depth buffer
// into linear view depth at half size (R16F) and the first min/max level (RG16F), then one dispatch per level halves
// the min/max chain down to 1x1. The images are device-local dedicated allocations kept in GENERAL layout; the pass
// ends with a barrier that makes them readable by later compute and fragment work. DrawDebugView draws, over the back
// buffer after the post stage, a pyramid level and/or the weather colour swatches and sun markers.
#include "RHI/Vulkan/VkDevice.h"

#include <algorithm>
#include <math.h>

namespace rhi
{
const char* volatile g_pDepthPyramidStatus = "not run yet";

namespace vk
{

// Push constants of both pyramid passes: a = P22, P32, 1 / far, 0; b = source width, height, target width, height.
static const char kPyrCommon[] =
    "#version 450\n"
    "layout(local_size_x = 8, local_size_y = 8) in;\n"
    "layout(push_constant) uniform PC { vec4 a; vec4 b; } pc;\n"
    "layout(set = 0, binding = 0) uniform sampler2D uDepth;\n"
    "layout(set = 0, binding = 1, r16f) uniform writeonly image2D uLinear;\n"
    "layout(set = 0, binding = 2, rg16f) uniform writeonly image2D uDst;\n"
    "layout(set = 0, binding = 3, rg16f) uniform readonly image2D uSrc;\n";

// Depth buffer -> linear depth (the texel at 2x, 2y) and min/max level 0 (over the 2x2 block).
static const char kPyrFirst[] =
    "float Lin(ivec2 p) {\n"
    "    float d = texelFetch(uDepth, min(p, ivec2(pc.b.xy) - 1), 0).r;\n"
    "    return clamp(pc.a.y / (d - pc.a.x) * pc.a.z, 0.0, 1.0);\n"
    "}\n"
    "void main() {\n"
    "    ivec2 o = ivec2(gl_GlobalInvocationID.xy);\n"
    "    if (any(greaterThanEqual(o, ivec2(pc.b.zw)))) return;\n"
    "    ivec2 s = o * 2;\n"
    "    float z0 = Lin(s), z1 = Lin(s + ivec2(1, 0)), z2 = Lin(s + ivec2(0, 1)), z3 = Lin(s + ivec2(1, 1));\n"
    "    imageStore(uLinear, o, vec4(z0));\n"
    "    imageStore(uDst, o, vec4(min(min(z0, z1), min(z2, z3)), max(max(z0, z1), max(z2, z3)), 0.0, 0.0));\n"
    "}\n";

// Min/max level n-1 -> level n (mip sizes round down: the last texel of a row or column also takes the odd source
// texel past its 2x2 block, so every source texel is covered).
static const char kPyrDown[] =
    "void main() {\n"
    "    ivec2 o = ivec2(gl_GlobalInvocationID.xy), dst = ivec2(pc.b.zw), src = ivec2(pc.b.xy);\n"
    "    if (any(greaterThanEqual(o, dst))) return;\n"
    "    ivec2 s = o * 2, hi = src - 1;\n"
    "    ivec2 e = ivec2(o.x == dst.x - 1 && (src.x & 1) != 0 ? 2 : 1, o.y == dst.y - 1 && (src.y & 1) != 0 ? 2 : 1);\n"
    "    vec2 r = vec2(1.0, 0.0);\n"
    "    for (int y = 0; y <= e.y; y++)\n"
    "        for (int x = 0; x <= e.x; x++) {\n"
    "            vec2 v = imageLoad(uSrc, min(s + ivec2(x, y), hi)).rg;\n"
    "            r = vec2(min(r.x, v.x), max(r.y, v.y));\n"
    "        }\n"
    "    imageStore(uDst, o, vec4(r, 0.0, 0.0));\n"
    "}\n";

// Debug view push constants (96 bytes; 256 with SKY):
//   vp   = back buffer width, height, pyramid mode (1 linear, 2 min, 3 max), level
//   pyr  = the world viewport in depth-buffer pixels (x, y, w, h) at the build
//   pyr2 = depth buffer width, height, near / far, flags (1 frame data, 2 sun marker, 4 disc marker)
//   mark = sun marker x, y, disc marker x, y (back buffer pixels)
//   col0, col1 = six RGBA8 swatch colours (sky upper, sky lower, horizon, ambient, fog, sun)
// With SKY (a 256-byte range; flag 8 draws the spheres):
//   sky  = the flat ambient (rgb) and the sky ambient's strength; col1.z (float bits) the exaggeration, 0 none;
//          col1.w (float bits) the contrast
//   sh   = the sky ambient's nine coefficients (SkyAmbientParams.afSH)
static const char kDbgPS[] =
    "#version 450\n"
    "#ifdef SKY\n"
    "layout(push_constant) uniform PC { vec4 vp; vec4 pyr; vec4 pyr2; vec4 mark; uvec4 col0; uvec4 col1;\n"
    "                                   vec4 sky; vec4 sh[9]; } pc;\n"
    "vec3 SkyF(vec3 n) {\n"
    "    return pc.sh[0].rgb * 0.282095 + pc.sh[1].rgb * (0.488603 * n.y) + pc.sh[2].rgb * (0.488603 * n.z)\n"
    "         + pc.sh[3].rgb * (0.488603 * n.x) + pc.sh[4].rgb * (1.092548 * n.x * n.y)\n"
    "         + pc.sh[5].rgb * (1.092548 * n.y * n.z) + pc.sh[6].rgb * (0.315392 * (3.0 * n.z * n.z - 1.0))\n"
    "         + pc.sh[7].rgb * (1.092548 * n.x * n.z) + pc.sh[8].rgb * (0.546274 * (n.x * n.x - n.y * n.y));\n"
    "}\n"
    "#else\n"
    "layout(push_constant) uniform PC { vec4 vp; vec4 pyr; vec4 pyr2; vec4 mark; uvec4 col0; uvec4 col1; } pc;\n"
    "#endif\n"
    "layout(set = 0, binding = 0) uniform sampler2D uLinear;\n"
    "layout(set = 0, binding = 1) uniform sampler2D uMinMax;\n"
    "layout(location = 0) out vec4 outColor;\n"
    "vec3 Unpack(uint c) { return vec3(float(c & 255u), float((c >> 8) & 255u), float((c >> 16) & 255u)) / 255.0; }\n"
    "float Ring(vec2 p, vec2 c, float r) { return 1.0 - smoothstep(1.0, 3.0, abs(length(p - c) - r)); }\n"
    "void main() {\n"
    "    vec2 p = gl_FragCoord.xy;\n"
    "    vec4 res = vec4(0.0);\n"
    "#ifdef PYRAMID\n"
    "    int mode = int(pc.vp.z), lvl = mode == 1 ? 0 : int(pc.vp.w);\n"
    "    vec2 dp = pc.pyr.xy + p / pc.vp.xy * pc.pyr.zw;\n"
    "    ivec2 sz = mode == 1 ? textureSize(uLinear, 0) : textureSize(uMinMax, lvl);\n"
    "    ivec2 t = clamp(ivec2(dp / pc.pyr2.xy * vec2(sz)), ivec2(0), sz - 1);\n"
    "    vec2 mm = texelFetch(uMinMax, t, lvl).rg;\n"
    "    float z = mode == 1 ? texelFetch(uLinear, t, 0).r : mode == 2 ? mm.x : mm.y;\n"
    // Log scale from the near plane (black) to the far plane (white).
    "    float n = max(pc.pyr2.z, 1e-6);\n"
    "    float v = clamp(log(max(z, n) / n) / log(1.0 / n), 0.0, 1.0);\n"
    "    res = vec4(v, v, v, 1.0);\n"
    "#endif\n"
    "    uint flags = uint(pc.pyr2.w);\n"
    "    if ((flags & 1u) != 0u) {\n"
    "        float s = max(24.0, floor(pc.vp.y / 28.0)), stride = s * 1.25;\n"
    "        vec2 q = p - vec2(pc.vp.x - 6.0 * stride - s * 0.5, s * 0.5);\n"
    "        int i = int(floor(q.x / stride));\n"
    "        if (q.y >= 0.0 && q.y < s && i >= 0 && i < 6 && q.x - float(i) * stride < s)\n"
    "            res = vec4(Unpack(i < 4 ? pc.col0[i] : pc.col1[i - 4]), 1.0);\n"
    "        if ((flags & 2u) != 0u) res = mix(res, vec4(1.0, 0.85, 0.1, 1.0), Ring(p, pc.mark.xy, s * 0.7));\n"
    "        if ((flags & 4u) != 0u) res = mix(res, vec4(0.1, 0.9, 1.0, 1.0), Ring(p, pc.mark.zw, s * 1.1));\n"
    "    }\n"
    "#ifdef SKY\n"
    // Two spheres under the swatches seen from the south (screen x = east, up = z): flat ambient, sky ambient.
    "    if ((flags & 8u) != 0u) {\n"
    "        float s = max(24.0, floor(pc.vp.y / 28.0)), r = s * 2.0;\n"
    "        vec3 flatAmb = pc.sky.rgb;\n"
    "        float lum = dot(flatAmb, vec3(0.2126, 0.7152, 0.0722)), expo = 0.5 / max(lum, 1e-3);\n"
    "        float exag = uintBitsToFloat(pc.col1.z);\n"
    "        for (int k = 0; k < 2; k++) {\n"
    "            vec2 c = vec2(pc.vp.x - s * 0.5 - r - (k == 0 ? 2.0 * r + s * 0.5 : 0.0), s * 2.0 + r);\n"
    "            vec2 d = (p - c) / r;\n"
    "            float q = dot(d, d);\n"
    "            if (q < 1.0) {\n"
    "                vec3 n = vec3(d.x, -sqrt(1.0 - q), -d.y);\n"
    "                vec3 a = flatAmb;\n"
    // Exaggerated (exag > 0): strength 1, no floor, the difference to the flat ambient times exag.
    "                float ct = uintBitsToFloat(pc.col1.w);\n"
    "                vec3 F = max(1.0 + (SkyF(n) - 1.0) * (1.0 + 2.0 * ct), 0.0);\n"
    "                if (k == 1) a = exag > 0.0 ? max(flatAmb + (lum * SkyF(n) - flatAmb) * exag, 0.0)\n"
    "                                           : max(flatAmb * (1.0 - 0.5 * ct), mix(flatAmb, lum * F, pc.sky.w));\n"
    "                res = vec4(a * expo, 1.0);\n"
    "            }\n"
    "        }\n"
    "    }\n"
    "#endif\n"
    "    if (res.a <= 0.0) discard;\n"
    "    outColor = res;\n"
    "}\n";

static uint32_t PackColor(const float* c)
{
    auto B = [](float f) { return (uint32_t)(std::min(std::max(f, 0.0f), 1.0f) * 255.0f + 0.5f); };
    return B(c[0]) | (B(c[1]) << 8) | (B(c[2]) << 16) | 0xFF000000u;
}

void VulkanDevice::W_SetFrameParams(const FrameParams& k)
{
    m_kFrameParams = k;
    m_bHaveFrameParams = true;
}

void VulkanDevice::DestroyPyramidImages()
{
    if (!m_kPyrLevelViews.empty())
    {
        std::vector<VkImageView> kViews;
        kViews.swap(m_kPyrLevelViews);
        VkDevice hDevice = m_hDevice;
        auto fn = [=]() {
            for (VkImageView h : kViews)
                vkDestroyImageView(hDevice, h, 0);
        };
        if (m_kPyrMinMax.lastUse <= m_aCompletedSerial.load())
            fn();
        else
            DeferAnyThread(fn);
    }
    DestroyImage(m_kPyrLinear);
    DestroyImage(m_kPyrMinMax);
}

void VulkanDevice::DestroyFrameDataPass()
{
    DestroyPyramidImages();
    for (auto& e : m_kDbgPipelines)
        vkDestroyPipeline(m_hDevice, e.second, 0);
    m_kDbgPipelines.clear();
    VkPipeline* aphPipes[2] = {&m_hPyrFirstPipe, &m_hPyrDownPipe};
    for (VkPipeline* p : aphPipes)
    {
        if (*p)
            vkDestroyPipeline(m_hDevice, *p, 0);
        *p = VK_NULL_HANDLE;
    }
    VkShaderModule* aphMods[3] = {&m_hDbgVS, &m_ahDbgPS[0], &m_ahDbgPS[1]};
    for (VkShaderModule* p : aphMods)
    {
        if (*p)
            vkDestroyShaderModule(m_hDevice, *p, 0);
        *p = VK_NULL_HANDLE;
    }
    VkPipelineLayout* aphLayouts[2] = {&m_hPyrPipeLayout, &m_hDbgPipeLayout};
    for (VkPipelineLayout* p : aphLayouts)
    {
        if (*p)
            vkDestroyPipelineLayout(m_hDevice, *p, 0);
        *p = VK_NULL_HANDLE;
    }
    VkDescriptorSetLayout* aphSets[2] = {&m_hPyrSetLayout, &m_hDbgSetLayout};
    for (VkDescriptorSetLayout* p : aphSets)
    {
        if (*p)
            vkDestroyDescriptorSetLayout(m_hDevice, *p, 0);
        *p = VK_NULL_HANDLE;
    }
    if (m_hDbgSampler)
        vkDestroySampler(m_hDevice, m_hDbgSampler, 0);
    m_hDbgSampler = VK_NULL_HANDLE;
    if (m_hSkyAOSampler)
        vkDestroySampler(m_hDevice, m_hSkyAOSampler, 0);
    m_hSkyAOSampler = VK_NULL_HANDLE;
    if (m_hWaterDepthSampler)
        vkDestroySampler(m_hDevice, m_hWaterDepthSampler, 0);
    m_hWaterDepthSampler = VK_NULL_HANDLE;
}

bool VulkanDevice::EnsurePyramidPass()
{
    if (m_hPyrFirstPipe && m_hPyrDownPipe)
        return true;
    const VkFormat aeFormats[2] = {VK_FORMAT_R16_SFLOAT, VK_FORMAT_R16G16_SFLOAT};
    for (VkFormat e : aeFormats)
    {
        VkFormatProperties kProps = {};
        vkGetPhysicalDeviceFormatProperties(m_hPhysical, e, &kProps);
        if (!(kProps.optimalTilingFeatures & VK_FORMAT_FEATURE_STORAGE_IMAGE_BIT) ||
            !(kProps.optimalTilingFeatures & VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT))
        {
            Log("Vulkan: depth pyramid unavailable: format %d is not a storage image here", (int)e);
            return false;
        }
    }
    if (!m_hPyrSetLayout)
    {
        VkDescriptorSetLayoutBinding akBind[4] = {
            {0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_COMPUTE_BIT, 0},
            {1, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1, VK_SHADER_STAGE_COMPUTE_BIT, 0},
            {2, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1, VK_SHADER_STAGE_COMPUTE_BIT, 0},
            {3, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1, VK_SHADER_STAGE_COMPUTE_BIT, 0},
        };
        VkDescriptorSetLayoutCreateInfo kSet = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
        kSet.flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR;
        kSet.bindingCount = 4;
        kSet.pBindings = akBind;
        if (vkCreateDescriptorSetLayout(m_hDevice, &kSet, 0, &m_hPyrSetLayout) != VK_SUCCESS)
            return false;
    }
    if (!m_hPyrPipeLayout)
    {
        VkPushConstantRange kRange = {VK_SHADER_STAGE_COMPUTE_BIT, 0, 8 * sizeof(float)};
        VkPipelineLayoutCreateInfo kLayout = {VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        kLayout.setLayoutCount = 1;
        kLayout.pSetLayouts = &m_hPyrSetLayout;
        kLayout.pushConstantRangeCount = 1;
        kLayout.pPushConstantRanges = &kRange;
        if (vkCreatePipelineLayout(m_hDevice, &kLayout, 0, &m_hPyrPipeLayout) != VK_SUCCESS)
            return false;
    }
    if (!m_hDbgSampler)
    {
        VkSamplerCreateInfo kSamp = {VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
        kSamp.magFilter = kSamp.minFilter = VK_FILTER_NEAREST;
        kSamp.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
        kSamp.maxLod = VK_LOD_CLAMP_NONE;
        kSamp.addressModeU = kSamp.addressModeV = kSamp.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        if (vkCreateSampler(m_hDevice, &kSamp, 0, &m_hDbgSampler) != VK_SUCCESS)
            return false;
    }
    if (!m_hSkyAOSampler)
    {
        VkSamplerCreateInfo kSamp = {VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
        kSamp.magFilter = kSamp.minFilter = VK_FILTER_LINEAR;
        kSamp.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
        kSamp.addressModeU = kSamp.addressModeV = kSamp.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        if (vkCreateSampler(m_hDevice, &kSamp, 0, &m_hSkyAOSampler) != VK_SUCCESS)
            return false;
    }
    struct
    {
        VkPipeline* p;
        const char* body;
        const char* name;
    } akCS[2] = {{&m_hPyrFirstPipe, kPyrFirst, "depth_pyramid_first_cs"},
                 {&m_hPyrDownPipe, kPyrDown, "depth_pyramid_down_cs"}};
    for (auto& c : akCS)
    {
        if (*c.p)
            continue;
        ShaderModule kMod;
        if (!CompileModule(std::string(kPyrCommon) + c.body, ShaderCompiler::STAGE_COMPUTE, c.name, kMod, false))
            return false;
        VkComputePipelineCreateInfo kInfo = {VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO};
        kInfo.stage = {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, 0, 0, VK_SHADER_STAGE_COMPUTE_BIT,
                       kMod.module, "main"};
        kInfo.layout = m_hPyrPipeLayout;
        VkResult r = vkCreateComputePipelines(m_hDevice, m_hPipelineCache, 1, &kInfo, 0, c.p);
        vkDestroyShaderModule(m_hDevice, kMod.module, 0);
        if (r != VK_SUCCESS)
        {
            *c.p = VK_NULL_HANDLE;
            return false;
        }
    }
    return true;
}

bool VulkanDevice::EnsurePyramidImages(uint32_t uiWidth, uint32_t uiHeight)
{
    if (m_kPyrLinear.image && m_kPyrLinear.width == uiWidth && m_kPyrLinear.height == uiHeight)
        return true;
    DestroyPyramidImages();
    uint32_t uiLevels = 1;   // a full mip chain: level i is max(1, size >> i)
    while ((std::max(uiWidth, uiHeight) >> uiLevels) > 0)
        uiLevels++;
    struct
    {
        GpuImage* p;
        VkFormat format;
        uint32_t levels;
        const char* name;
    } akImg[2] = {{&m_kPyrLinear, VK_FORMAT_R16_SFLOAT, 1, "DepthPyramidLinear"},
                  {&m_kPyrMinMax, VK_FORMAT_R16G16_SFLOAT, uiLevels, "DepthPyramidMinMax"}};
    for (auto& e : akImg)
    {
        GpuImage& r = *e.p;
        VkImageCreateInfo kInfo = {VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
        kInfo.imageType = VK_IMAGE_TYPE_2D;
        kInfo.format = e.format;
        kInfo.extent = {uiWidth, uiHeight, 1};
        kInfo.mipLevels = e.levels;
        kInfo.arrayLayers = 1;
        kInfo.samples = VK_SAMPLE_COUNT_1_BIT;
        kInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
        kInfo.usage = VK_IMAGE_USAGE_STORAGE_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
        VmaAllocationCreateInfo kAlloc = {};
        kAlloc.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
        // Written and read by different passes: its own allocation, not a block shared with streamed textures.
        kAlloc.flags = VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT;
        if (vmaCreateImage(m_hAllocator, &kInfo, &kAlloc, &r.image, &r.alloc, 0) != VK_SUCCESS)
        {
            r = GpuImage();
            DestroyPyramidImages();
            return false;
        }
        r.format = kInfo.format;
        r.aspect = VK_IMAGE_ASPECT_COLOR_BIT;
        r.width = uiWidth;
        r.height = uiHeight;
        r.levels = e.levels;
        r.usage = kInfo.usage;
        r.viewType = VK_IMAGE_VIEW_TYPE_2D;
        r.layout = VK_IMAGE_LAYOUT_UNDEFINED;
        r.sampledView = CreateView(r, VK_IMAGE_VIEW_TYPE_2D, 0, e.levels, 0, 1, false, 0);
        NameObject(VK_OBJECT_TYPE_IMAGE, (uint64_t)r.image, e.name);
    }
    for (uint32_t i = 0; i < uiLevels; i++)
        m_kPyrLevelViews.push_back(CreateView(m_kPyrMinMax, VK_IMAGE_VIEW_TYPE_2D, i, 1, 0, 1, false, 0));
    Log("Vulkan: depth pyramid %ux%u, %u min/max levels", uiWidth, uiHeight, uiLevels);
    return true;
}

void VulkanDevice::W_BuildDepthPyramid()
{
    ProfEffectScope kProf(this, "fx_depth");
    VkSurfaceObj* pDS = m_pDS;
    if (m_bPyrFailed || !m_bHaveFrameParams || !pDS || !pDS->m_pStorage->hasImage)
    {
        g_pDepthPyramidStatus = m_bPyrFailed ? "failed (see log)" : "skipped: no depth buffer or frame data";
        return;
    }
    GpuImage& kDepth = pDS->m_pStorage->img;
    const FrameParams& f = m_kFrameParams;
    const float fP22 = f.afProj[10], fP32 = f.afProj[14];
    if (kDepth.samples != 1 || !kDepth.sampledView || f.afProj[11] == 0.0f || f.fFar <= 0.0f)
    {
        static int s_iLogged;
        if (!s_iLogged++)
            Log("Vulkan: depth pyramid skipped: multisampled or unsampleable depth, or orthographic camera");
        g_pDepthPyramidStatus = "skipped: multisampled (MSAA) or unsampleable depth";
        return;
    }
    uint32_t w = pDS->Width(), h = pDS->Height();
    if (m_apRT[0])
    {
        w = std::min(w, m_apRT[0]->Width());
        h = std::min(h, m_apRT[0]->Height());
    }
    if (!w || !h)
        return;
    uint32_t hw = (w + 1) / 2, hh = (h + 1) / 2;

    EndRendering();
    VkCommandBuffer hCmd = MainCmd();
    if (!EnsurePyramidPass() || !EnsurePyramidImages(hw, hh))
    {
        m_bPyrFailed = true;
        Log("Vulkan: depth pyramid unavailable (pipeline or image creation failed)");
        g_pDepthPyramidStatus = "failed: pipeline or image creation (see log)";
        return;
    }
    static int s_iFormatLogged;
    if (!s_iFormatLogged++)
    {
        VkFormatProperties kProps = {};
        vkGetPhysicalDeviceFormatProperties(m_hPhysical, VK_FORMAT_R16G16_SFLOAT, &kProps);
        Log("Vulkan: depth pyramid reads depth format %d (depth aspect); sampler min/max reduction on RG16F: %s "
            "(the chain reduces with 2x2 loads either way)",
            (int)kDepth.format,
            (kProps.optimalTilingFeatures & VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_MINMAX_BIT) ? "yes" : "no");
    }

    // The depth buffer: depth writes visible to compute, in its sampled layout (an execution and memory dependency
    // even when it already is in it).
    VkImageMemoryBarrier2 kDepthBarrier = {VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2};
    kDepthBarrier.srcStageMask = VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT;
    kDepthBarrier.srcAccessMask = VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
    kDepthBarrier.dstStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT |
                                 VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT;
    kDepthBarrier.dstAccessMask = VK_ACCESS_2_SHADER_SAMPLED_READ_BIT | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT;
    kDepthBarrier.oldLayout = kDepth.layout;
    kDepthBarrier.newLayout = SampledLayout(kDepth);
    kDepthBarrier.srcQueueFamilyIndex = kDepthBarrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    kDepthBarrier.image = kDepth.image;
    kDepthBarrier.subresourceRange = {kDepth.aspect, 0, VK_REMAINING_MIP_LEVELS, 0, VK_REMAINING_ARRAY_LAYERS};
    // The pyramid: earlier reads done before it is written again (and the first use leaves UNDEFINED).
    VkImageMemoryBarrier2 akPyr[2];
    GpuImage* apPyr[2] = {&m_kPyrLinear, &m_kPyrMinMax};
    for (int i = 0; i < 2; i++)
    {
        VkImageMemoryBarrier2& b = akPyr[i];
        b = {VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2};
        b.srcStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
        b.dstStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
        b.dstAccessMask = VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT | VK_ACCESS_2_SHADER_STORAGE_READ_BIT;
        b.oldLayout = apPyr[i]->layout == VK_IMAGE_LAYOUT_GENERAL ? VK_IMAGE_LAYOUT_GENERAL : VK_IMAGE_LAYOUT_UNDEFINED;
        b.newLayout = VK_IMAGE_LAYOUT_GENERAL;
        b.srcQueueFamilyIndex = b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        b.image = apPyr[i]->image;
        b.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, VK_REMAINING_MIP_LEVELS, 0, 1};
        apPyr[i]->layout = VK_IMAGE_LAYOUT_GENERAL;
    }
    VkImageMemoryBarrier2 akAll[3] = {kDepthBarrier, akPyr[0], akPyr[1]};
    VkDependencyInfo kDep = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    kDep.imageMemoryBarrierCount = 3;
    kDep.pImageMemoryBarriers = akAll;
    vkCmdPipelineBarrier2(hCmd, &kDep);
    kDepth.layout = SampledLayout(kDepth);

    VkMemoryBarrier2 kStep = {VK_STRUCTURE_TYPE_MEMORY_BARRIER_2};
    kStep.srcStageMask = kStep.dstStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    kStep.srcAccessMask = VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT;
    kStep.dstAccessMask = VK_ACCESS_2_SHADER_STORAGE_READ_BIT | VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT;
    VkDependencyInfo kStepDep = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    kStepDep.memoryBarrierCount = 1;
    kStepDep.pMemoryBarriers = &kStep;

    float afPC[8] = {fP22, fP32, 1.0f / f.fFar, 0.0f, (float)w, (float)h, (float)hw, (float)hh};
    auto Dispatch = [&](VkPipeline hPipe, VkImageView hDst, VkImageView hSrc) {
        vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_COMPUTE, hPipe);
        VkDescriptorImageInfo akImg[4] = {{m_hDbgSampler, kDepth.sampledView, SampledLayout(kDepth)},
                                          {VK_NULL_HANDLE, m_kPyrLinear.sampledView, VK_IMAGE_LAYOUT_GENERAL},
                                          {VK_NULL_HANDLE, hDst, VK_IMAGE_LAYOUT_GENERAL},
                                          {VK_NULL_HANDLE, hSrc, VK_IMAGE_LAYOUT_GENERAL}};
        VkWriteDescriptorSet akWrites[4];
        uint32_t n = 0;
        for (uint32_t i = 0; i < 4; i++)
        {
            if (hSrc ? (i < 2) : (i == 3))
                continue;
            VkWriteDescriptorSet& wr = akWrites[n++];
            wr = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
            wr.dstBinding = i;
            wr.descriptorCount = 1;
            wr.descriptorType = i == 0 ? VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER : VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
            wr.pImageInfo = &akImg[i];
        }
        vkCmdPushDescriptorSetKHR(hCmd, VK_PIPELINE_BIND_POINT_COMPUTE, m_hPyrPipeLayout, 0, n, akWrites);
        vkCmdPushConstants(hCmd, m_hPyrPipeLayout, VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(afPC), afPC);
        vkCmdDispatch(hCmd, ((uint32_t)afPC[6] + 7) / 8, ((uint32_t)afPC[7] + 7) / 8, 1);
    };
    Dispatch(m_hPyrFirstPipe, m_kPyrLevelViews[0], VK_NULL_HANDLE);
    for (uint32_t i = 1; i < m_kPyrLevelViews.size(); i++)
    {
        vkCmdPipelineBarrier2(hCmd, &kStepDep);
        afPC[4] = afPC[6];
        afPC[5] = afPC[7];
        afPC[6] = (float)std::max(1u, hw >> i);
        afPC[7] = (float)std::max(1u, hh >> i);
        Dispatch(m_hPyrDownPipe, m_kPyrLevelViews[i], m_kPyrLevelViews[i - 1]);
    }
    // Readable by later compute and fragment work; and the depth reads finish before the depth is written again (the
    // engine's next transition back to attachment waits on fragment stages, which this chains to).
    VkMemoryBarrier2 kDone = {VK_STRUCTURE_TYPE_MEMORY_BARRIER_2};
    kDone.srcStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    kDone.srcAccessMask = VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT;
    kDone.dstStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT |
                         VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT;
    kDone.dstAccessMask = VK_ACCESS_2_SHADER_SAMPLED_READ_BIT | VK_ACCESS_2_SHADER_STORAGE_READ_BIT;
    VkDependencyInfo kDoneDep = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    kDoneDep.memoryBarrierCount = 1;
    kDoneDep.pMemoryBarriers = &kDone;
    vkCmdPipelineBarrier2(hCmd, &kDoneDep);

    kDepth.lastUse = kDepth.lastMainUse = m_uiSerial;
    m_kPyrLinear.lastUse = m_kPyrLinear.lastMainUse = m_uiSerial;
    m_kPyrMinMax.lastUse = m_kPyrMinMax.lastMainUse = m_uiSerial;
    m_uiPyrBuiltPresent = m_uiPresents;
    int32_t iVX = std::max<int32_t>(0, (int32_t)m_kViewport.X), iVY = std::max<int32_t>(0, (int32_t)m_kViewport.Y);
    m_afPyrViewport[0] = (float)iVX;
    m_afPyrViewport[1] = (float)iVY;
    m_afPyrViewport[2] = (float)std::max<int32_t>(1, std::min<int32_t>((int32_t)m_kViewport.Width, (int32_t)w - iVX));
    m_afPyrViewport[3] = (float)std::max<int32_t>(1, std::min<int32_t>((int32_t)m_kViewport.Height, (int32_t)h - iVY));
    m_auiPyrDepthSize[0] = w;
    m_auiPyrDepthSize[1] = h;
    m_fPyrNearOverFar = f.fNear / f.fFar;
    // The engine's next draw binds its own pipeline, descriptors, buffers and dynamic state again.
    m_hBoundPipeline = VK_NULL_HANDLE;
    m_bDynValid = m_bPushValid = m_bVBValid = false;
    m_hBoundUboBuffer = VK_NULL_HANDLE;
    m_hBoundIB = VK_NULL_HANDLE;
    m_bDynDirty = m_bKeyStateDirty = true;
    g_pDepthPyramidStatus = "running";
}

VkPipeline VulkanDevice::DebugViewPipeline(VkFormat eFormat, bool bPyramid)
{
    uint64_t uiKey = ((uint64_t)eFormat << 1) | (bPyramid ? 1 : 0);
    for (auto& e : m_kDbgPipelines)
        if (e.first == uiKey)
            return e.second;
    if (!m_hDbgSetLayout)
    {
        VkDescriptorSetLayoutBinding akBind[2] = {
            {0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0},
            {1, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0},
        };
        VkDescriptorSetLayoutCreateInfo kSet = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
        kSet.flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR;
        kSet.bindingCount = 2;
        kSet.pBindings = akBind;
        if (vkCreateDescriptorSetLayout(m_hDevice, &kSet, 0, &m_hDbgSetLayout) != VK_SUCCESS)
            return VK_NULL_HANDLE;
    }
    if (!m_hDbgPipeLayout)
    {
        m_bDbgSky = m_kProps.limits.maxPushConstantsSize >= 64 * sizeof(float);
        VkPushConstantRange kRange = {VK_SHADER_STAGE_FRAGMENT_BIT, 0, (m_bDbgSky ? 64u : 24u) * (uint32_t)sizeof(float)};
        VkPipelineLayoutCreateInfo kLayout = {VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        kLayout.setLayoutCount = 1;
        kLayout.pSetLayouts = &m_hDbgSetLayout;
        kLayout.pushConstantRangeCount = 1;
        kLayout.pPushConstantRanges = &kRange;
        if (vkCreatePipelineLayout(m_hDevice, &kLayout, 0, &m_hDbgPipeLayout) != VK_SUCCESS)
            return VK_NULL_HANDLE;
    }
    if (!m_hDbgVS)
    {
        static const char kVs[] =
            "#version 450\n"
            "void main() {\n"
            "    vec2 p = vec2((gl_VertexIndex & 1) != 0 ? 3.0 : -1.0, (gl_VertexIndex & 2) != 0 ? 3.0 : -1.0);\n"
            "    gl_Position = vec4(p, 0.0, 1.0);\n"
            "}\n";
        ShaderModule kMod;
        if (!CompileModule(kVs, false, "debug_view_vs", kMod, false))
            return VK_NULL_HANDLE;
        m_hDbgVS = kMod.module;
    }
    VkShaderModule& hPS = m_ahDbgPS[bPyramid ? 1 : 0];
    if (!hPS)
    {
        std::string kSrc = kDbgPS;
        if (bPyramid)
            kSrc.insert(kSrc.find('\n') + 1, "#define PYRAMID 1\n");
        if (m_bDbgSky)
            kSrc.insert(kSrc.find('\n') + 1, "#define SKY 1\n");
        ShaderModule kMod;
        if (!CompileModule(kSrc, true, bPyramid ? "debug_view_pyramid_ps" : "debug_view_ps", kMod, false))
            return VK_NULL_HANDLE;
        hPS = kMod.module;
    }
    VkPipelineShaderStageCreateInfo akStages[2] = {
        {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, 0, 0, VK_SHADER_STAGE_VERTEX_BIT, m_hDbgVS, "main"},
        {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, 0, 0, VK_SHADER_STAGE_FRAGMENT_BIT, hPS, "main"},
    };
    VkPipelineVertexInputStateCreateInfo kVi = {VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
    VkPipelineInputAssemblyStateCreateInfo kIa = {VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
    kIa.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    VkPipelineViewportStateCreateInfo kVp = {VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
    kVp.viewportCount = kVp.scissorCount = 1;
    VkPipelineRasterizationStateCreateInfo kRs = {VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
    kRs.polygonMode = VK_POLYGON_MODE_FILL;
    kRs.cullMode = VK_CULL_MODE_NONE;
    kRs.frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE;
    kRs.lineWidth = 1.0f;
    VkPipelineMultisampleStateCreateInfo kMs = {VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
    kMs.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo kDs = {VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
    VkPipelineColorBlendAttachmentState kAtt = {};
    kAtt.blendEnable = VK_TRUE;   // markers blend over the image; the pyramid view writes alpha 1
    kAtt.srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
    kAtt.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    kAtt.colorBlendOp = VK_BLEND_OP_ADD;
    kAtt.srcAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
    kAtt.dstAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
    kAtt.alphaBlendOp = VK_BLEND_OP_ADD;
    kAtt.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT;
    VkPipelineColorBlendStateCreateInfo kCb = {VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
    kCb.attachmentCount = 1;
    kCb.pAttachments = &kAtt;
    static const VkDynamicState akDyn[2] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};
    VkPipelineDynamicStateCreateInfo kDyn = {VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};
    kDyn.dynamicStateCount = 2;
    kDyn.pDynamicStates = akDyn;
    VkPipelineRenderingCreateInfo kRend = {VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO};
    kRend.colorAttachmentCount = 1;
    kRend.pColorAttachmentFormats = &eFormat;
    VkGraphicsPipelineCreateInfo kInfo = {VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
    kInfo.pNext = &kRend;
    kInfo.stageCount = 2;
    kInfo.pStages = akStages;
    kInfo.pVertexInputState = &kVi;
    kInfo.pInputAssemblyState = &kIa;
    kInfo.pViewportState = &kVp;
    kInfo.pRasterizationState = &kRs;
    kInfo.pMultisampleState = &kMs;
    kInfo.pDepthStencilState = &kDs;
    kInfo.pColorBlendState = &kCb;
    kInfo.pDynamicState = &kDyn;
    kInfo.layout = m_hDbgPipeLayout;
    VkPipeline hPipe = VK_NULL_HANDLE;
    if (vkCreateGraphicsPipelines(m_hDevice, m_hPipelineCache, 1, &kInfo, 0, &hPipe) != VK_SUCCESS)
        return VK_NULL_HANDLE;
    m_kDbgPipelines.push_back(std::make_pair(uiKey, hPipe));
    return hPipe;
}

void VulkanDevice::W_DrawDebugView(const DebugViewParams& k)
{
    if (m_bDbgFailed || !m_pBackBuffer || !m_pBackBuffer->m_pStorage->hasImage)
        return;
    GpuImage& kBack = m_pBackBuffer->m_pStorage->img;
    if (kBack.samples != 1)
    {
        g_pDepthPyramidStatus = "debug view skipped: multisampled back buffer (MSAA)";
        return;
    }
    bool bPyramid = k.iPyramid > 0 && m_uiPyrBuiltPresent == m_uiPresents && m_kPyrMinMax.image;
    bool bFrame = k.bFrameData && m_bHaveFrameParams;
    // The layout (and m_bDbgSky) exists once a debug view pipeline was made; before that, try.
    bool bSky = k.iSkyAmbient > 0 && m_bHaveSkyAmbient && m_bHaveFrameParams && (m_bDbgSky || !m_hDbgPipeLayout);
    if (k.iPyramid > 0 && !bPyramid && g_pDepthPyramidStatus[0] == 'r')
        g_pDepthPyramidStatus = "debug view: not built this frame";
    if (!bPyramid && !bFrame && !bSky)
        return;
    EndRendering();
    VkCommandBuffer hCmd = MainCmd();
    if (bPyramid && !m_hDbgSampler && !EnsurePyramidPass())
        bPyramid = false;
    VkPipeline hPipe = DebugViewPipeline(kBack.format, bPyramid);
    if (!hPipe)
    {
        m_bDbgFailed = true;
        Log("Vulkan: debug view unavailable (pipeline creation failed)");
        g_pDepthPyramidStatus = "debug view failed: pipeline creation (see log)";
        return;
    }
    uint32_t w = kBack.width, h = kBack.height;
    union
    {
        float f[64];
        uint32_t u[64];
    } pc = {};
    pc.f[0] = (float)w;
    pc.f[1] = (float)h;
    pc.f[2] = (float)(bPyramid ? std::min(k.iPyramid, 3) : 0);
    int iLevels = (int)m_kPyrLevelViews.size();
    pc.f[3] = (float)std::max(0, std::min(k.iPyramidLevel, iLevels - 1));
    memcpy(&pc.f[4], m_afPyrViewport, sizeof(m_afPyrViewport));
    pc.f[8] = (float)m_auiPyrDepthSize[0];
    pc.f[9] = (float)m_auiPyrDepthSize[1];
    pc.f[10] = m_fPyrNearOverFar;
    uint32_t uiFlags = 0;
    if (bFrame)
    {
        const FrameParams& f = m_kFrameParams;
        uiFlags |= 1;
        // A direction projects as the point at infinity: (d, 0) * view-projection.
        auto Project = [&](const float* d, float& x, float& y) {
            const float* m = f.afViewProj;
            float cx = d[0] * m[0] + d[1] * m[4] + d[2] * m[8];
            float cy = d[0] * m[1] + d[1] * m[5] + d[2] * m[9];
            float cw = d[0] * m[3] + d[1] * m[7] + d[2] * m[11];
            if (cw <= 1e-6f)
                return false;
            x = (cx / cw * 0.5f + 0.5f) * (float)w;
            y = (0.5f - cy / cw * 0.5f) * (float)h;
            return x > -1e4f && x < 1e5f && y > -1e4f && y < 1e5f;
        };
        if (Project(f.afSunDir, pc.f[12], pc.f[13]))
            uiFlags |= 2;
        if (Project(f.afSunDiscDir, pc.f[14], pc.f[15]))
            uiFlags |= 4;
        const float* apCol[6] = {f.afSkyUpper, f.afSkyLower, f.afHorizon, f.afAmbient, f.afFog, f.afSunColor};
        for (int i = 0; i < 6; i++)
            pc.u[16 + i] = PackColor(apCol[i]);
    }
    if (bSky && m_bDbgSky)
    {
        uiFlags |= 8;
        memcpy(&pc.f[24], m_kFrameParams.afAmbient, 3 * sizeof(float));
        pc.f[27] = m_kSkyAmbient.fStrength;
        pc.f[22] = k.iSkyAmbient == 2 ? 4.0f : 0.0f;   // exaggeration (col1.z)
        pc.f[23] = m_kSkyAmbient.fContrast;            // col1.w
        memcpy(&pc.f[28], m_kSkyAmbient.afSH, sizeof(m_kSkyAmbient.afSH));
    }
    pc.f[11] = (float)uiFlags;

    Transition(hCmd, kBack, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    VkRenderingAttachmentInfo kAtt = {VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
    kAtt.imageView = m_pBackBuffer->AttachmentView();
    kAtt.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    kAtt.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    kAtt.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    VkRenderingInfo kPass = {VK_STRUCTURE_TYPE_RENDERING_INFO};
    VkRect2D kArea = {{0, 0}, {w, h}};
    kPass.renderArea = kArea;
    kPass.layerCount = 1;
    kPass.colorAttachmentCount = 1;
    kPass.pColorAttachments = &kAtt;
    vkCmdBeginRendering(hCmd, &kPass);
    vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, hPipe);
    VkViewport vp = {0.0f, 0.0f, (float)w, (float)h, 0.0f, 1.0f};
    vkCmdSetViewport(hCmd, 0, 1, &vp);
    vkCmdSetScissor(hCmd, 0, 1, &kArea);
    if (bPyramid)
    {
        VkDescriptorImageInfo akImg[2] = {{m_hDbgSampler, m_kPyrLinear.sampledView, VK_IMAGE_LAYOUT_GENERAL},
                                          {m_hDbgSampler, m_kPyrMinMax.sampledView, VK_IMAGE_LAYOUT_GENERAL}};
        VkWriteDescriptorSet akWrites[2] = {{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET},
                                            {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET}};
        for (uint32_t i = 0; i < 2; i++)
        {
            akWrites[i].dstBinding = i;
            akWrites[i].descriptorCount = 1;
            akWrites[i].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            akWrites[i].pImageInfo = &akImg[i];
        }
        vkCmdPushDescriptorSetKHR(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, m_hDbgPipeLayout, 0, 2, akWrites);
        m_kPyrLinear.lastUse = m_kPyrLinear.lastMainUse = m_uiSerial;
        m_kPyrMinMax.lastUse = m_kPyrMinMax.lastMainUse = m_uiSerial;
    }
    vkCmdPushConstants(hCmd, m_hDbgPipeLayout, VK_SHADER_STAGE_FRAGMENT_BIT, 0,
                       (m_bDbgSky ? 64u : 24u) * (uint32_t)sizeof(float), &pc);
    vkCmdDraw(hCmd, 3, 1, 0, 0);
    vkCmdEndRendering(hCmd);
    kBack.lastUse = kBack.lastMainUse = m_uiSerial;
    m_hBoundPipeline = VK_NULL_HANDLE;
    m_bDynValid = m_bPushValid = m_bVBValid = false;
    m_hBoundUboBuffer = VK_NULL_HANDLE;
    m_hBoundIB = VK_NULL_HANDLE;
    m_bDynDirty = m_bKeyStateDirty = true;
}

}  // namespace vk
}  // namespace rhi
