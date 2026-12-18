// Vulkan RHI backend: draws. D3D9 state -> pipeline key, dynamic state, constant/render-state/FF uniform blocks,
// push descriptors, vertex/index binding.
#include "RHI/Vulkan/VkDevice.h"

#include <stdio.h>
#include <stdlib.h>
#include <algorithm>
#include "RHI/Vulkan/ShaderSources.h"

namespace rhi
{
namespace vk
{

extern const VkFormat kDeclFormats[18];
const VkFormat kDeclFormats[18] = {
    VK_FORMAT_R32_SFLOAT,                // FLOAT1
    VK_FORMAT_R32G32_SFLOAT,             // FLOAT2
    VK_FORMAT_R32G32B32_SFLOAT,          // FLOAT3
    VK_FORMAT_R32G32B32A32_SFLOAT,       // FLOAT4
    VK_FORMAT_B8G8R8A8_UNORM,            // D3DCOLOR
    VK_FORMAT_R8G8B8A8_USCALED,          // UBYTE4
    VK_FORMAT_R16G16_SSCALED,            // SHORT2
    VK_FORMAT_R16G16B16A16_SSCALED,      // SHORT4
    VK_FORMAT_R8G8B8A8_UNORM,            // UBYTE4N
    VK_FORMAT_R16G16_SNORM,              // SHORT2N
    VK_FORMAT_R16G16B16A16_SNORM,        // SHORT4N
    VK_FORMAT_R16G16_UNORM,              // USHORT2N
    VK_FORMAT_R16G16B16A16_UNORM,        // USHORT4N
    VK_FORMAT_A2B10G10R10_USCALED_PACK32,  // UDEC3
    VK_FORMAT_A2B10G10R10_SNORM_PACK32,  // DEC3N
    VK_FORMAT_R16G16_SFLOAT,             // FLOAT16_2
    VK_FORMAT_R16G16B16A16_SFLOAT,       // FLOAT16_4
    VK_FORMAT_R32G32B32A32_SFLOAT,       // (null stream)
};
enum { kNullDeclType = 17 };

static float AsFloat(DWORD d)
{
    float f;
    memcpy(&f, &d, 4);
    return f;
}

static void ColorToFloat(DWORD c, float* p)
{
    p[0] = ((c >> 16) & 0xFF) / 255.0f;
    p[1] = ((c >> 8) & 0xFF) / 255.0f;
    p[2] = (c & 0xFF) / 255.0f;
    p[3] = ((c >> 24) & 0xFF) / 255.0f;
}

// ---- setup --------------------------------------------------------------------------------------------------------

static bool CreateDummy(VulkanDevice* d, TexStorage& s, D3DRESOURCETYPE eType)
{
    uint32_t uiFaces = eType == D3DRTYPE_CUBETEXTURE ? 6 : 1;
    if (FAILED(d->CreateTexStorage(s, eType, 1, 1, 1, 1, uiFaces, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED)))
        return false;
    d->DropDeviceRef(s);
    uint32_t uiPixel = 0xFF000000;  // (0, 0, 0, 1): what D3D9 returns for an unbound sampler
    for (uint32_t f = 0; f < uiFaces; f++)
        d->UploadSub(s, f, (const uint8_t*)&uiPixel, 4);
    return true;
}

bool VulkanDevice::InitDrawResources(std::string& error)
{
    {
        VkQueryPoolCreateInfo kPool = {VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO};
        kPool.queryType = VK_QUERY_TYPE_OCCLUSION;
        kPool.queryCount = 4096;
        if (vkCreateQueryPool(m_hDevice, &kPool, 0, &m_hOcclusionPool) != VK_SUCCESS)
        {
            error = "occlusion query pool";
            return false;
        }
        for (uint32_t i = kPool.queryCount; i-- > 0;)
            m_kFreeQuerySlots.push_back(i);
    }
    // The receiver tag (VkDevice.h m_kRecvTag): an R32G32_UINT attachment the composites sample, with independent
    // blend (its write mask differs from the colour's).
    {
        VkFormatProperties kProps = {};
        vkGetPhysicalDeviceFormatProperties(m_hPhysical, VK_FORMAT_R32G32_UINT, &kProps);
        m_bRecvTagReady = m_bIndependentBlend && (kProps.optimalTilingFeatures & VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT) &&
                          (kProps.optimalTilingFeatures & VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT);
        if (!m_bRecvTagReady)
            Log("Vulkan: receiver tag unavailable: no sky occlusion on the ambient, no sun record");
    }
    std::vector<VkDescriptorSetLayoutBinding> kBindings;
    for (uint32_t i = 0; i < kNumPSSamplers; i++)
        kBindings.push_back({kBindingPSSampler0 + i, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0});
    for (uint32_t i = 0; i < kNumVSSamplers; i++)
        kBindings.push_back({kBindingVSSampler0 + i, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_VERTEX_BIT, 0});
    if (m_bFragmentAtomics)  // only the replacement comparison modules use it
        kBindings.push_back({kBindingCompare, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0});
    // Sun shadow receivers: the SunShadow block (their cascades reuse sampler slots s8..s15).
    if (kBindings.size() + 1 <= m_uiMaxPushDescriptors && InitSunShadows())
    {
        kBindings.push_back({kBindingSunShadow, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0});
        // The receivers' per pixel record, which the contact shadows read (the receiver tag's g).
        m_bSunRecord = m_bRecvTagReady;
        if (!m_bSunRecord)
            Log("Vulkan: sun shadow record unavailable: contact shadows stay unaware of the cascades");
    }
    else
    {
        DestroySunShadows();
        Log("Vulkan: sun shadow receivers unavailable (%u push descriptors)", m_uiMaxPushDescriptors);
    }
    // Sky ambient receivers: the SkyAmbient block; the receiver tag for occlusion on their ambient term.
    m_bSkyAmbientReady = kBindings.size() + 1 <= m_uiMaxPushDescriptors;
    if (m_bSkyAmbientReady)
        kBindings.push_back({kBindingSkyAmbient, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0});
    else
        Log("Vulkan: sky ambient unavailable (%u push descriptors)", m_uiMaxPushDescriptors);
    m_bSkyMarkReady = m_bSkyAmbientReady && m_bRecvTagReady;
    // The replacement water shaders' style block; without it they draw style 0 only.
    m_bWaterReady = kBindings.size() + 1 <= m_uiMaxPushDescriptors;
    if (m_bWaterReady)
        kBindings.push_back({kBindingWater, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0});
    else
        Log("Vulkan: water styles unavailable (%u push descriptors)", m_uiMaxPushDescriptors);
    if (!m_bSkyMarkReady && m_bSkyAmbientReady)
        Log("Vulkan: occlusion on the sky ambient unavailable: the whole image keeps the occlusion multiply");
    // Point-light shadow receivers: the PointShadow block (the atlas reuses sampler slots s13 and s14) and the rows of
    // the light slots as a fragment push constant.
    if (kBindings.size() + 1 <= m_uiMaxPushDescriptors && InitPointShadows())
    {
        kBindings.push_back({kBindingPointShadow, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0});
        m_bPointShadowsReady = true;
        m_iPshFormatPublic = m_ePshFormat == VK_FORMAT_D16_UNORM ? 16 : 32;
    }
    else
    {
        DestroyPointShadows();
        Log("Vulkan: point-light shadow receivers unavailable (%u push descriptors)", m_uiMaxPushDescriptors);
    }
    VkDescriptorSetLayoutCreateInfo kSet = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
    kSet.flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR;
    kSet.bindingCount = (uint32_t)kBindings.size();
    kSet.pBindings = kBindings.data();
    if (vkCreateDescriptorSetLayout(m_hDevice, &kSet, 0, &m_hSetLayout) != VK_SUCCESS)
    {
        error = "descriptor set layout";
        return false;
    }
    VkDescriptorSetLayoutBinding akUbo[4];
    for (uint32_t i = 0; i < 4; i++)
        akUbo[i] = {i, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, 1, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0};
    VkDescriptorSetLayoutCreateInfo kUboSet = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
    kUboSet.bindingCount = 4;
    kUboSet.pBindings = akUbo;
    if (vkCreateDescriptorSetLayout(m_hDevice, &kUboSet, 0, &m_hUboSetLayout) != VK_SUCCESS)
    {
        error = "uniform descriptor set layout";
        return false;
    }
    VkDescriptorPoolSize kPoolSize = {VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, 4 * 256};
    VkDescriptorPoolCreateInfo kPool = {VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};
    kPool.flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT;
    kPool.maxSets = 256;
    kPool.poolSizeCount = 1;
    kPool.pPoolSizes = &kPoolSize;
    if (vkCreateDescriptorPool(m_hDevice, &kPool, 0, &m_hUboPool) != VK_SUCCESS)
    {
        error = "descriptor pool";
        return false;
    }
    VkDescriptorSetLayout ahLayouts[2] = {m_hSetLayout, m_hUboSetLayout};
    VkPipelineLayoutCreateInfo kLayout = {VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
    kLayout.setLayoutCount = 2;
    kLayout.pSetLayouts = ahLayouts;
    // The point-light shadow rows (0-15) and, in probe mode, the draw ID (16; VkProbes.cpp).
    VkPushConstantRange kPushRange = {VK_SHADER_STAGE_FRAGMENT_BIT, 0, 32};
    kLayout.pushConstantRangeCount = 1;
    kLayout.pPushConstantRanges = &kPushRange;
    if (vkCreatePipelineLayout(m_hDevice, &kLayout, 0, &m_hPipelineLayout) != VK_SUCCESS)
    {
        error = "pipeline layout";
        return false;
    }
    // Pipeline cache, persisted next to the SPIR-V cache. The device starts with an empty cache: a driver may
    // compile everything in a saved cache inside vkCreatePipelineCache (MoltenVK compiles every Metal library), which
    // held a release start on a black screen for minutes with a large development cache. The saved cache is loaded on
    // a thread of its own (LoadPipelineCacheMain) and replaces the empty one when the driver is done. A release keeps
    // its own file (pipelines-<version>.bin), so it never reads another build's cache.
    const char* pCacheDir = getenv("VK_RHI_SHADER_CACHE");
    m_kPipelineCachePath = std::string(pCacheDir && *pCacheDir ? pCacheDir : "VkShaderCache") +
                           (g_kCacheTag.empty() ? std::string("/pipelines.bin") : "/pipelines-" + g_kCacheTag + ".bin");
    VkPipelineCacheCreateInfo kCache = {VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO};
    VkPipelineCache hCache = VK_NULL_HANDLE;
    vkCreatePipelineCache(m_hDevice, &kCache, 0, &hCache);
    m_hPipelineCache = hCache;
    m_bPipelineCacheLoaded = false;
    m_kPipelineCacheLoader = std::thread([this] { LoadPipelineCacheMain(); });

    if (!CreateBuffer(64, VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, true, m_kNullVertexBuffer))
    {
        error = "null vertex buffer";
        return false;
    }
    float afNull[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    memcpy(m_kNullVertexBuffer.mapped, afNull, 16);

    if (!CreateDummy(this, m_kDummy2D, D3DRTYPE_TEXTURE) || !CreateDummy(this, m_kDummyCube, D3DRTYPE_CUBETEXTURE) ||
        !CreateDummy(this, m_kDummy3D, D3DRTYPE_VOLUMETEXTURE))
    {
        error = "dummy textures";
        return false;
    }

    const char* pCache = getenv("VK_RHI_SHADER_CACHE");
    std::string kCompilerError;
    if (!m_kCompiler.Init(pCache && *pCache ? pCache : "VkShaderCache", kCompilerError))
    {
        error = "shader compiler: " + kCompilerError;
        return false;
    }
    m_kLimits = GetConfiguredLimits();
    m_kCompiler.SetCacheLimit((uint64_t)m_kLimits.shaderCacheMB << 20);
    return true;
}

void VulkanDevice::LoadPipelineCacheMain()
{
    LARGE_INTEGER kFreq, kStart, kNow;
    QueryPerformanceFrequency(&kFreq);
    QueryPerformanceCounter(&kStart);
    const size_t uiMaxBytes = (size_t)256 * 1024 * 1024;
    std::vector<char> kData;
    const char* pResult = "no saved cache";
    if (FILE* f = fopen(m_kPipelineCachePath.c_str(), "rb"))
    {
        fseek(f, 0, SEEK_END);
        long n = ftell(f);
        fseek(f, 0, SEEK_SET);
        if (n > 0 && (size_t)n > uiMaxBytes)
            pResult = "skipped: larger than 256 MB";
        else if (n > 0)
        {
            kData.resize((size_t)n);
            if (fread(kData.data(), 1, (size_t)n, f) != (size_t)n)
                kData.clear();
        }
        fclose(f);
    }
    // Header check (VkPipelineCacheHeaderVersionOne): another GPU or driver means a cold cache, not a driver's guess.
    if (!kData.empty())
    {
        uint32_t auiHeader[4] = {};
        bool bOk = kData.size() >= 32;
        if (bOk)
            memcpy(auiHeader, kData.data(), 16);
        bOk = bOk && auiHeader[1] == VK_PIPELINE_CACHE_HEADER_VERSION_ONE && auiHeader[2] == m_kProps.vendorID &&
              auiHeader[3] == m_kProps.deviceID && !memcmp(kData.data() + 16, m_kProps.pipelineCacheUUID, VK_UUID_SIZE);
        if (!bOk)
        {
            pResult = "skipped: for another device or driver";
            kData.clear();
        }
    }
    if (!kData.empty())
    {
        VkPipelineCacheCreateInfo kCache = {VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO};
        kCache.initialDataSize = kData.size();
        kCache.pInitialData = kData.data();
        VkPipelineCache hLoaded = VK_NULL_HANDLE;
        if (vkCreatePipelineCache(m_hDevice, &kCache, 0, &hLoaded) == VK_SUCCESS)
        {
            // Pipelines created meanwhile went into the empty cache: merge it into the loaded one (private to this
            // thread, so no other thread touches the destination), then switch. A pipeline created between the
            // merge and the switch is missing from the saved cache only; the first cache stays alive (other threads
            // may be inside a create call with it) until the device goes.
            VkPipelineCache hFirst = m_hPipelineCache;
            vkMergePipelineCaches(m_hDevice, hLoaded, 1, &hFirst);
            m_hPipelineCache = hLoaded;
            m_hFirstPipelineCache = hFirst;
            pResult = "loaded";
        }
        else
            pResult = "skipped: the driver refused it";
    }
    QueryPerformanceCounter(&kNow);
    Log("Vulkan: pipeline cache %s: %s (%zu KB) in %.0f ms, in the background", m_kPipelineCachePath.c_str(), pResult,
        kData.size() / 1024, (kNow.QuadPart - kStart.QuadPart) * 1000.0 / kFreq.QuadPart);
    m_bPipelineCacheLoaded = true;
}

void VulkanDevice::SavePipelineCache()
{
    size_t n = 0;
    // Until the saved cache is loaded, saving would replace it with the few pipelines of this run.
    if (!m_bPipelineCacheLoaded || !m_hPipelineCache ||
        vkGetPipelineCacheData(m_hDevice, m_hPipelineCache, &n, 0) != VK_SUCCESS || !n ||
        (m_kLimits.pipelineCacheMB && n > ((size_t)m_kLimits.pipelineCacheMB << 20)))
        return;
    std::vector<char> kData(n);
    if (vkGetPipelineCacheData(m_hDevice, m_hPipelineCache, &n, kData.data()) != VK_SUCCESS)
        return;
    std::string kTmp = m_kPipelineCachePath + ".tmp";
    if (FILE* f = fopen(kTmp.c_str(), "wb"))
    {
        bool bOk = fwrite(kData.data(), 1, n, f) == n;
        fclose(f);
        if (bOk)
            MoveFileExA(kTmp.c_str(), m_kPipelineCachePath.c_str(), MOVEFILE_REPLACE_EXISTING);
    }
}

VkDescriptorSet VulkanDevice::UboSetFor(VkBuffer hBuffer)
{
    auto it = m_kUboSets.find(hBuffer);
    if (it != m_kUboSets.end())
        return it->second;
    VkDescriptorSetAllocateInfo kAlloc = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};
    kAlloc.descriptorPool = m_hUboPool;
    kAlloc.descriptorSetCount = 1;
    kAlloc.pSetLayouts = &m_hUboSetLayout;
    VkDescriptorSet hSet = VK_NULL_HANDLE;
    VK_CHECK(vkAllocateDescriptorSets(m_hDevice, &kAlloc, &hSet));
    VkDescriptorBufferInfo akInfo[4] = {
        {hBuffer, 0, kConstHeaderBytes + 16 * 256},
        {hBuffer, 0, kConstHeaderBytes + 16 * 224},
        {hBuffer, 0, sizeof(RenderStateBlock)},
        {hBuffer, 0, sizeof(FFStateBlock)},
    };
    VkWriteDescriptorSet akWrites[4];
    for (uint32_t i = 0; i < 4; i++)
    {
        akWrites[i] = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
        akWrites[i].dstSet = hSet;
        akWrites[i].dstBinding = i;
        akWrites[i].descriptorCount = 1;
        akWrites[i].descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC;
        akWrites[i].pBufferInfo = &akInfo[i];
    }
    vkUpdateDescriptorSets(m_hDevice, 4, akWrites, 0, 0);
    m_kUboSets[hBuffer] = hSet;
    return hSet;
}

void VulkanDevice::ReleaseUboSet(VkBuffer hBuffer)
{
    auto it = m_kUboSets.find(hBuffer);
    if (it == m_kUboSets.end())
        return;
    vkFreeDescriptorSets(m_hDevice, m_hUboPool, 1, &it->second);
    m_kUboSets.erase(it);
    if (m_hBoundUboBuffer == hBuffer)
        m_hBoundUboBuffer = VK_NULL_HANDLE;
}

void VulkanDevice::DestroyGammaPass()
{
    if (m_hGammaPipeline)
        vkDestroyPipeline(m_hDevice, m_hGammaPipeline, 0);
    m_hGammaPipeline = VK_NULL_HANDLE;
    m_eGammaPipeFormat = VK_FORMAT_UNDEFINED;
    if (m_hGammaPipeLayout)
        vkDestroyPipelineLayout(m_hDevice, m_hGammaPipeLayout, 0);
    m_hGammaPipeLayout = VK_NULL_HANDLE;
    if (m_hGammaSetLayout)
        vkDestroyDescriptorSetLayout(m_hDevice, m_hGammaSetLayout, 0);
    m_hGammaSetLayout = VK_NULL_HANDLE;
    if (m_hGammaVS)
        vkDestroyShaderModule(m_hDevice, m_hGammaVS, 0);
    m_hGammaVS = VK_NULL_HANDLE;
    if (m_hGammaPS)
        vkDestroyShaderModule(m_hDevice, m_hGammaPS, 0);
    m_hGammaPS = VK_NULL_HANDLE;
    if (m_hGammaSamplerLinear)
        vkDestroySampler(m_hDevice, m_hGammaSamplerLinear, 0);
    m_hGammaSamplerLinear = VK_NULL_HANDLE;
    if (m_hGammaSamplerNearest)
        vkDestroySampler(m_hDevice, m_hGammaSamplerNearest, 0);
    m_hGammaSamplerNearest = VK_NULL_HANDLE;
}

bool VulkanDevice::EnsureGammaPass()
{
    if (m_hGammaPipeline && m_eGammaPipeFormat == m_eSwapFormat)
        return true;
    VkFormatProperties kSwapProps = {};
    vkGetPhysicalDeviceFormatProperties(m_hPhysical, m_eSwapFormat, &kSwapProps);
    if (!(kSwapProps.optimalTilingFeatures & VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT))
        return false;
    if (m_hGammaPipeline)
    {
        vkDestroyPipeline(m_hDevice, m_hGammaPipeline, 0);
        m_hGammaPipeline = VK_NULL_HANDLE;
    }
    if (!m_hGammaSetLayout)
    {
        VkDescriptorSetLayoutBinding akBind[2] = {
            {0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0},
            {1, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0},
        };
        VkDescriptorSetLayoutCreateInfo kSet = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
        kSet.flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR;
        kSet.bindingCount = 2;
        kSet.pBindings = akBind;
        if (vkCreateDescriptorSetLayout(m_hDevice, &kSet, 0, &m_hGammaSetLayout) != VK_SUCCESS)
            return false;
    }
    if (!m_hGammaPipeLayout)
    {
        VkPipelineLayoutCreateInfo kLayout = {VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        kLayout.setLayoutCount = 1;
        kLayout.pSetLayouts = &m_hGammaSetLayout;
        if (vkCreatePipelineLayout(m_hDevice, &kLayout, 0, &m_hGammaPipeLayout) != VK_SUCCESS)
            return false;
    }
    if (!m_hGammaSamplerLinear)
    {
        VkSamplerCreateInfo kSamp = {VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
        kSamp.magFilter = kSamp.minFilter = VK_FILTER_LINEAR;
        kSamp.addressModeU = kSamp.addressModeV = kSamp.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        if (vkCreateSampler(m_hDevice, &kSamp, 0, &m_hGammaSamplerLinear) != VK_SUCCESS)
            return false;
    }
    if (!m_hGammaSamplerNearest)
    {
        VkSamplerCreateInfo kSamp = {VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
        kSamp.magFilter = kSamp.minFilter = VK_FILTER_NEAREST;
        kSamp.addressModeU = kSamp.addressModeV = kSamp.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        if (vkCreateSampler(m_hDevice, &kSamp, 0, &m_hGammaSamplerNearest) != VK_SUCCESS)
            return false;
    }
    if (!m_hGammaVS)
    {
        const std::string kVsGlsl = shaders::Source("draw/vs_glsl");
        ShaderModule kMod;
        if (!CompileModule(kVsGlsl, false, "gamma_vs", kMod, false))
            return false;
        m_hGammaVS = kMod.module;
    }
    if (!m_hGammaPS)
    {
        const std::string kPsGlsl = shaders::Source("draw/ps_glsl");
        ShaderModule kMod;
        if (!CompileModule(kPsGlsl, true, "gamma_ps", kMod, false))
            return false;
        m_hGammaPS = kMod.module;
    }
    VkPipelineShaderStageCreateInfo akStages[2] = {
        {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, 0, 0, VK_SHADER_STAGE_VERTEX_BIT, m_hGammaVS, "main"},
        {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, 0, 0, VK_SHADER_STAGE_FRAGMENT_BIT, m_hGammaPS, "main"},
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
    kAtt.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
    VkPipelineColorBlendStateCreateInfo kCb = {VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
    kCb.attachmentCount = 1;
    kCb.pAttachments = &kAtt;
    static const VkDynamicState akDyn[2] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};
    VkPipelineDynamicStateCreateInfo kDyn = {VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};
    kDyn.dynamicStateCount = 2;
    kDyn.pDynamicStates = akDyn;
    VkPipelineRenderingCreateInfo kRend = {VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO};
    kRend.colorAttachmentCount = 1;
    kRend.pColorAttachmentFormats = &m_eSwapFormat;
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
    kInfo.layout = m_hGammaPipeLayout;
    if (vkCreateGraphicsPipelines(m_hDevice, m_hPipelineCache, 1, &kInfo, 0, &m_hGammaPipeline) != VK_SUCCESS)
        return false;
    m_eGammaPipeFormat = m_eSwapFormat;
    return true;
}

void VulkanDevice::DestroyDrawResources()
{
    LogShaderUsage();
    LogReceiverAudit();
    StopPrewarm();
    SaveManifest();
    StopPipelineWorker();
    DestroyGammaPass();
    DestroyAOPass();
    DestroyContactShadowPass();
    DestroyHeightFogPass();
    DestroyVolumetricPass();
    DestroySunShaftPass();
    DestroyReflectionPass();
    DestroyReplacements();
    DestroySunShadows();
    DestroyPointShadows();
    DestroyImage(m_kRecvTag);
    DestroyFrameDataPass();
    DestroyOverlayPass();
    DestroyPostPass();
    if (m_kResolve.sampledView)
        vkDestroyImageView(m_hDevice, m_kResolve.sampledView, 0);
    if (m_kResolve.image)
        vmaDestroyImage(m_hAllocator, m_kResolve.image, m_kResolve.alloc);
    m_kResolve = GpuImage();
    if (m_hOcclusionPool)
        vkDestroyQueryPool(m_hDevice, m_hOcclusionPool, 0);
    m_hOcclusionPool = VK_NULL_HANDLE;
    for (auto& kv : m_kPipelines)
        vkDestroyPipeline(m_hDevice, kv.second, 0);
    m_kPipelines.clear();
    m_kPipelineUse.clear();
    for (auto& kv : m_kSamplers)
        vkDestroySampler(m_hDevice, kv.second, 0);
    m_kSamplers.clear();
    for (auto& kv : m_kFFShaders)
        vkDestroyShaderModule(m_hDevice, kv.second.module, 0);
    m_kFFShaders.clear();
    m_kDummy2D.Destroy();
    m_kDummyCube.Destroy();
    m_kDummy3D.Destroy();
    DestroyBuffer(m_kNullVertexBuffer);
    if (m_kPipelineCacheLoader.joinable())
        m_kPipelineCacheLoader.join();
    if (m_hPipelineCache)
    {
        SavePipelineCache();
        vkDestroyPipelineCache(m_hDevice, m_hPipelineCache, 0);
        m_hPipelineCache = VK_NULL_HANDLE;
    }
    if (m_hFirstPipelineCache)
    {
        vkDestroyPipelineCache(m_hDevice, m_hFirstPipelineCache, 0);
        m_hFirstPipelineCache = VK_NULL_HANDLE;
    }
    if (m_hPipelineLayout)
        vkDestroyPipelineLayout(m_hDevice, m_hPipelineLayout, 0);
    if (m_hSetLayout)
        vkDestroyDescriptorSetLayout(m_hDevice, m_hSetLayout, 0);
    if (m_hUboSetLayout)
        vkDestroyDescriptorSetLayout(m_hDevice, m_hUboSetLayout, 0);
    if (m_hUboPool)
        vkDestroyDescriptorPool(m_hDevice, m_hUboPool, 0);
    m_kUboSets.clear();
    m_kCompiler.Shutdown();
}

// ---- samplers -----------------------------------------------------------------------------------------------------

static VkSamplerAddressMode AddressMode(DWORD d)
{
    switch (d)
    {
    case D3DTADDRESS_MIRROR:
        return VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT;
    case D3DTADDRESS_CLAMP:
    case D3DTADDRESS_MIRRORONCE:
        return VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    case D3DTADDRESS_BORDER:
        return VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER;
    default:
        return VK_SAMPLER_ADDRESS_MODE_REPEAT;
    }
}

VkSampler VulkanDevice::GetSampler(uint32_t uiStage)
{
    const DWORD* s = m_adwSS[uiStage];
    // The anisotropy override is part of the key: samplers made before a change stay valid for frames in flight.
    int iForcedAniso = GetAnisotropy();
    bool bForceAniso = iForcedAniso > 1 && s[D3DSAMP_MINFILTER] == D3DTEXF_LINEAR && s[D3DSAMP_MIPFILTER] != D3DTEXF_NONE;
    uint64_t uiKey = HashBytes(s + 1, 13 * sizeof(DWORD)) ^ (bForceAniso ? (uint64_t)iForcedAniso << 56 : 0);
    auto it = m_kSamplers.find(uiKey);
    if (it != m_kSamplers.end())
        return it->second;
    VkSamplerCreateInfo k = {VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
    bool bAniso = s[D3DSAMP_MINFILTER] == D3DTEXF_ANISOTROPIC || s[D3DSAMP_MAGFILTER] == D3DTEXF_ANISOTROPIC;
    k.magFilter = s[D3DSAMP_MAGFILTER] == D3DTEXF_POINT || s[D3DSAMP_MAGFILTER] == D3DTEXF_NONE ? VK_FILTER_NEAREST : VK_FILTER_LINEAR;
    k.minFilter = s[D3DSAMP_MINFILTER] == D3DTEXF_POINT || s[D3DSAMP_MINFILTER] == D3DTEXF_NONE ? VK_FILTER_NEAREST : VK_FILTER_LINEAR;
    k.mipmapMode = s[D3DSAMP_MIPFILTER] == D3DTEXF_LINEAR ? VK_SAMPLER_MIPMAP_MODE_LINEAR : VK_SAMPLER_MIPMAP_MODE_NEAREST;
    k.addressModeU = AddressMode(s[D3DSAMP_ADDRESSU]);
    k.addressModeV = AddressMode(s[D3DSAMP_ADDRESSV]);
    k.addressModeW = AddressMode(s[D3DSAMP_ADDRESSW]);
    float fBiasMax = m_kProps.limits.maxSamplerLodBias;
    k.mipLodBias = m_kPortability.mipLodBias ? std::min(std::max(AsFloat(s[D3DSAMP_MIPMAPLODBIAS]), -fBiasMax), fBiasMax) : 0.0f;
    if (bAniso && s[D3DSAMP_MAXANISOTROPY] > 1 && m_bSamplerAnisotropy)
    {
        k.anisotropyEnable = VK_TRUE;
        k.maxAnisotropy = std::min((float)std::min<DWORD>(s[D3DSAMP_MAXANISOTROPY], 16), m_kProps.limits.maxSamplerAnisotropy);
    }
    else if (bForceAniso && m_bSamplerAnisotropy)
    {
        k.anisotropyEnable = VK_TRUE;
        k.maxAnisotropy = std::min((float)std::min(iForcedAniso, 16), m_kProps.limits.maxSamplerAnisotropy);
    }
    k.minLod = (float)s[D3DSAMP_MAXMIPLEVEL];
    k.maxLod = s[D3DSAMP_MIPFILTER] == D3DTEXF_NONE ? k.minLod + 0.25f : VK_LOD_CLAMP_NONE;
    DWORD b = s[D3DSAMP_BORDERCOLOR];
    k.borderColor = b == 0 ? VK_BORDER_COLOR_FLOAT_TRANSPARENT_BLACK
                    : (b & 0xFFFFFF) == 0xFFFFFF ? VK_BORDER_COLOR_FLOAT_OPAQUE_WHITE
                                                 : VK_BORDER_COLOR_FLOAT_OPAQUE_BLACK;
    VkSampler h = VK_NULL_HANDLE;
    VK_CHECK(vkCreateSampler(m_hDevice, &k, 0, &h));
    m_kSamplers[uiKey] = h;
    return h;
}

// ---- fixed function -----------------------------------------------------------------------------------------------

static DxsoSamplerType TexType(BaseTexture* p)
{
    if (!p)
        return DxsoSamplerType::None;
    switch (p->GetType())
    {
    case D3DRTYPE_CUBETEXTURE:
        return DxsoSamplerType::Cube;
    case D3DRTYPE_VOLUMETEXTURE:
        return DxsoSamplerType::Volume;
    default:
        return DxsoSamplerType::Tex2D;
    }
}

void VulkanDevice::FillFFInputs(FFInputs& k, std::vector<D3DLIGHT9>& kLights)
{
    k.renderStates = m_adwRS;
    k.textureStages = m_adwTSS;
    k.world = &m_akTransforms[D3DTS_WORLD];
    k.view = &m_akTransforms[D3DTS_VIEW];
    k.projection = &m_akTransforms[D3DTS_PROJECTION];
    k.textureTransforms = &m_akTransforms[D3DTS_TEXTURE0];
    k.material = &m_kMaterial;
    kLights.clear();
    for (size_t i = 0; i < m_kLights.size() && kLights.size() < 8; i++)
        if (m_kLightEnabled[i])
            kLights.push_back(m_kLights[i]);
    k.lights = kLights.data();
    k.enabledLightCount = (uint32_t)kLights.size();
    k.vertexElements = m_pDecl ? m_pDecl->m_kElements.data() : 0;
    for (int i = 0; i < 8; i++)
        k.textureTypes[i] = TexType(m_apTextures[i]);
    k.viewport = m_kViewport;
    k.vertexShaderBound = m_pVS != 0;
}

const ShaderModule* VulkanDevice::GetFFVertexShader(const FFInputs& kIn)
{
    FFVSKey kKey;
    BuildFFVSKey(kIn, kKey);
    uint64_t h = HashBytes(&kKey, sizeof(kKey), 0x5653ull);
    std::lock_guard<std::recursive_mutex> kLock(m_kFFMutex);   // the prewarm adds modules too
    auto it = m_kFFShaders.find(h);
    if (it != m_kFFShaders.end())
        return it->second.module ? &it->second : 0;
    ShaderModule& m = m_kFFShaders[h];
    std::string kGlsl = GenerateFFVertexShader(kKey, m.info);
    char acName[40];
    sprintf(acName, "ffvs_%016llx", (unsigned long long)h);
    if (!CompileModule(kGlsl, false, acName, m))
        return 0;
    m.ff = 1;
    memcpy(m.ffKey, &kKey, sizeof(kKey));
    PrecompileShaderLibrary(m.module, false);
    return &m;
}

const ShaderModule* VulkanDevice::GetFFPixelShader(const FFInputs& kIn)
{
    FFPSKey kKey;
    BuildFFPSKey(kIn, kKey);
    uint64_t h = HashBytes(&kKey, sizeof(kKey), 0x5053ull);
    std::lock_guard<std::recursive_mutex> kLock(m_kFFMutex);
    auto it = m_kFFShaders.find(h);
    if (it != m_kFFShaders.end())
        return it->second.module ? &it->second : 0;
    ShaderModule& m = m_kFFShaders[h];
    std::string kGlsl = GenerateFFPixelShader(kKey, m.info);
    char acName[40];
    sprintf(acName, "ffps_%016llx", (unsigned long long)h);
    if (!CompileModule(kGlsl, true, acName, m))
        return 0;
    m.ff = 1;
    memcpy(m.ffKey, &kKey, sizeof(kKey));
    PrecompileShaderLibrary(m.module, true);
    return &m;
}

// ---- matrices -----------------------------------------------------------------------------------------------------

static void MatMul(const float* a, const float* b, float* o)  // row-major 4x4, o = a * b
{
    float r[16];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            r[i * 4 + j] = a[i * 4 + 0] * b[0 * 4 + j] + a[i * 4 + 1] * b[1 * 4 + j] + a[i * 4 + 2] * b[2 * 4 + j] +
                           a[i * 4 + 3] * b[3 * 4 + j];
    memcpy(o, r, sizeof(r));
}

static bool MatInvert(const float* m, float* o)
{
    float inv[16];
    inv[0] = m[5] * m[10] * m[15] - m[5] * m[11] * m[14] - m[9] * m[6] * m[15] + m[9] * m[7] * m[14] + m[13] * m[6] * m[11] - m[13] * m[7] * m[10];
    inv[4] = -m[4] * m[10] * m[15] + m[4] * m[11] * m[14] + m[8] * m[6] * m[15] - m[8] * m[7] * m[14] - m[12] * m[6] * m[11] + m[12] * m[7] * m[10];
    inv[8] = m[4] * m[9] * m[15] - m[4] * m[11] * m[13] - m[8] * m[5] * m[15] + m[8] * m[7] * m[13] + m[12] * m[5] * m[11] - m[12] * m[7] * m[9];
    inv[12] = -m[4] * m[9] * m[14] + m[4] * m[10] * m[13] + m[8] * m[5] * m[14] - m[8] * m[6] * m[13] - m[12] * m[5] * m[10] + m[12] * m[6] * m[9];
    inv[1] = -m[1] * m[10] * m[15] + m[1] * m[11] * m[14] + m[9] * m[2] * m[15] - m[9] * m[3] * m[14] - m[13] * m[2] * m[11] + m[13] * m[3] * m[10];
    inv[5] = m[0] * m[10] * m[15] - m[0] * m[11] * m[14] - m[8] * m[2] * m[15] + m[8] * m[3] * m[14] + m[12] * m[2] * m[11] - m[12] * m[3] * m[10];
    inv[9] = -m[0] * m[9] * m[15] + m[0] * m[11] * m[13] + m[8] * m[1] * m[15] - m[8] * m[3] * m[13] - m[12] * m[1] * m[11] + m[12] * m[3] * m[9];
    inv[13] = m[0] * m[9] * m[14] - m[0] * m[10] * m[13] - m[8] * m[1] * m[14] + m[8] * m[2] * m[13] + m[12] * m[1] * m[10] - m[12] * m[2] * m[9];
    inv[2] = m[1] * m[6] * m[15] - m[1] * m[7] * m[14] - m[5] * m[2] * m[15] + m[5] * m[3] * m[14] + m[13] * m[2] * m[7] - m[13] * m[3] * m[6];
    inv[6] = -m[0] * m[6] * m[15] + m[0] * m[7] * m[14] + m[4] * m[2] * m[15] - m[4] * m[3] * m[14] - m[12] * m[2] * m[7] + m[12] * m[3] * m[6];
    inv[10] = m[0] * m[5] * m[15] - m[0] * m[7] * m[13] - m[4] * m[1] * m[15] + m[4] * m[3] * m[13] + m[12] * m[1] * m[7] - m[12] * m[3] * m[5];
    inv[14] = -m[0] * m[5] * m[14] + m[0] * m[6] * m[13] + m[4] * m[1] * m[14] - m[4] * m[2] * m[13] - m[12] * m[1] * m[6] + m[12] * m[2] * m[5];
    inv[3] = -m[1] * m[6] * m[11] + m[1] * m[7] * m[10] + m[5] * m[2] * m[11] - m[5] * m[3] * m[10] - m[9] * m[2] * m[7] + m[9] * m[3] * m[6];
    inv[7] = m[0] * m[6] * m[11] - m[0] * m[7] * m[10] - m[4] * m[2] * m[11] + m[4] * m[3] * m[10] + m[8] * m[2] * m[7] - m[8] * m[3] * m[6];
    inv[11] = -m[0] * m[5] * m[11] + m[0] * m[7] * m[9] + m[4] * m[1] * m[11] - m[4] * m[3] * m[9] - m[8] * m[1] * m[7] + m[8] * m[3] * m[5];
    inv[15] = m[0] * m[5] * m[10] - m[0] * m[6] * m[9] - m[4] * m[1] * m[10] + m[4] * m[2] * m[9] + m[8] * m[1] * m[6] - m[8] * m[2] * m[5];
    float det = m[0] * inv[0] + m[1] * inv[4] + m[2] * inv[8] + m[3] * inv[12];
    if (det == 0.0f)
        return false;
    det = 1.0f / det;
    for (int i = 0; i < 16; i++)
        o[i] = inv[i] * det;
    return true;
}

// ---- per-draw state -----------------------------------------------------------------------------------------------

static VkBlendFactor BlendFactor(DWORD d, bool bNoDstAlpha)
{
    switch (d)
    {
    case D3DBLEND_ZERO: return VK_BLEND_FACTOR_ZERO;
    case D3DBLEND_ONE: return VK_BLEND_FACTOR_ONE;
    case D3DBLEND_SRCCOLOR: return VK_BLEND_FACTOR_SRC_COLOR;
    case D3DBLEND_INVSRCCOLOR: return VK_BLEND_FACTOR_ONE_MINUS_SRC_COLOR;
    case D3DBLEND_SRCALPHA: return VK_BLEND_FACTOR_SRC_ALPHA;
    case D3DBLEND_INVSRCALPHA: return VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    case D3DBLEND_DESTALPHA: return bNoDstAlpha ? VK_BLEND_FACTOR_ONE : VK_BLEND_FACTOR_DST_ALPHA;
    case D3DBLEND_INVDESTALPHA: return bNoDstAlpha ? VK_BLEND_FACTOR_ZERO : VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA;
    case D3DBLEND_DESTCOLOR: return VK_BLEND_FACTOR_DST_COLOR;
    case D3DBLEND_INVDESTCOLOR: return VK_BLEND_FACTOR_ONE_MINUS_DST_COLOR;
    case D3DBLEND_SRCALPHASAT: return VK_BLEND_FACTOR_SRC_ALPHA_SATURATE;
    case D3DBLEND_BLENDFACTOR: return VK_BLEND_FACTOR_CONSTANT_COLOR;
    case D3DBLEND_INVBLENDFACTOR: return VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_COLOR;
    default: return VK_BLEND_FACTOR_ONE;
    }
}

static void ResolveBlend(DWORD src, DWORD dst, VkBlendFactor& s, VkBlendFactor& d, bool bNoDstAlpha)
{
    if (src == D3DBLEND_BOTHSRCALPHA)
    {
        s = VK_BLEND_FACTOR_SRC_ALPHA;
        d = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
        return;
    }
    if (src == D3DBLEND_BOTHINVSRCALPHA)
    {
        s = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
        d = VK_BLEND_FACTOR_SRC_ALPHA;
        return;
    }
    s = BlendFactor(src, bNoDstAlpha);
    d = BlendFactor(dst, bNoDstAlpha);
}

static VkBlendOp BlendOp(DWORD d)
{
    switch (d)
    {
    case D3DBLENDOP_SUBTRACT: return VK_BLEND_OP_SUBTRACT;
    case D3DBLENDOP_REVSUBTRACT: return VK_BLEND_OP_REVERSE_SUBTRACT;
    case D3DBLENDOP_MIN: return VK_BLEND_OP_MIN;
    case D3DBLENDOP_MAX: return VK_BLEND_OP_MAX;
    default: return VK_BLEND_OP_ADD;
    }
}

static VkCompareOp CompareOp(DWORD d) { return (d >= 1 && d <= 8) ? (VkCompareOp)(d - 1) : VK_COMPARE_OP_ALWAYS; }
static VkStencilOp StencilOp(DWORD d) { return (d >= 1 && d <= 8) ? (VkStencilOp)(d - 1) : VK_STENCIL_OP_KEEP; }

static VkPrimitiveTopology Topology(D3DPRIMITIVETYPE e)
{
    switch (e)
    {
    case D3DPT_POINTLIST: return VK_PRIMITIVE_TOPOLOGY_POINT_LIST;
    case D3DPT_LINELIST: return VK_PRIMITIVE_TOPOLOGY_LINE_LIST;
    case D3DPT_LINESTRIP: return VK_PRIMITIVE_TOPOLOGY_LINE_STRIP;
    case D3DPT_TRIANGLESTRIP: return VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP;
    case D3DPT_TRIANGLEFAN: return VK_PRIMITIVE_TOPOLOGY_TRIANGLE_FAN;
    default: return VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    }
}

static uint32_t VertexCount(D3DPRIMITIVETYPE e, UINT n)
{
    switch (e)
    {
    case D3DPT_POINTLIST: return n;
    case D3DPT_LINELIST: return n * 2;
    case D3DPT_LINESTRIP: return n + 1;
    case D3DPT_TRIANGLESTRIP:
    case D3DPT_TRIANGLEFAN: return n + 2;
    default: return n * 3;
    }
}

struct DrawBindings
{
    const ShaderModule* vs;
    const ShaderModule* ps;
    bool ff;
    PipelineKey key;
    uint16_t streamOf[17];  // Vulkan binding -> D3D stream (kNullStream for the null binding)
};

// Index of the lowest set bit (the value is not zero).
static inline uint32_t LowestBit(uint32_t v)
{
#ifdef _MSC_VER
    unsigned long i;
    _BitScanForward(&i, v);
    return (uint32_t)i;
#else
    return (uint32_t)__builtin_ctz(v);
#endif
}

static DrawBindings s_kDraw;   // draws are recorded on one thread at a time (the worker, else the engine)

// Receiver audit: what each pixel shader does with the sun cascades and the point-light shadows while they are on.
void VulkanDevice::CountReceiverAudit()
{
    if (m_uiPresents - m_uiReceiverAuditLogged >= 1200)
    {
        LogReceiverAudit();
        m_uiReceiverAuditLogged = m_uiPresents;
    }
    if (PointShadowFaceActive())
        return;
    bool bSun = m_kSunShadow.iCascades > 0;
    uint32_t uiSlots = 0;
    if (m_kPsh.iLights)
        for (int i = 0; i < 4; i++)
            if (m_aiPshRows[i] >= 0 && m_aiPshRows[i] < m_kPsh.iLights)
                uiSlots |= 1u << i;
    if (!bSun && !uiSlots)
        return;
    const ShaderModule* p = s_kDraw.ps;
    ReceiverAudit& a = m_kReceiverAudit[m_pPS->m_kModule.codeHash];
    if (bSun)
    {
        a.sunDraws++;
        a.sunLooked += p->sunShadow && m_bSunShadowsReady;
    }
    if (uiSlots)
    {
        a.pointDraws++;
        a.pointLooked += p->pointShadow && m_bPointShadowsReady;
        a.slots |= uiSlots;
    }
    a.replClass = m_pPS->m_kModule.replClass;
    a.replaced = p != &m_pPS->m_kModule;
}

void VulkanDevice::LogReceiverAudit()
{
    if (m_kReceiverAudit.empty())
        return;
    Log("Receiver audit: %zu pixel shaders by frame %llu", m_kReceiverAudit.size(), (unsigned long long)m_uiPresents);
    // Gap: draws of a lighting shader (one of the generated table's families) with the sun cascades or a shadowed point
    // light on that did not look them up. Other shaders (sky, the engine's fog pass SLS1030 with the sky's bytecode,
    // particles, effects; the water, which has its own class) are listed as not a lighting family, never a gap (as
    // coverage counts them). Per vertex: the shader sums some lights per vertex (hair, SpeedTree), so part of its
    // light stays unshadowed whatever it looks up.
    for (const auto& e : m_kReceiverAudit)
    {
        const ReceiverAudit& a = e.second;
        bool bPerVertex = false;
        const char* pName = LitShaderName(e.first, bPerVertex);
        bool bGap = pName && (a.sunLooked < a.sunDraws || a.pointLooked < a.pointDraws);
        Log("Receiver audit: ps %016llx %s sun %llu/%llu point %llu/%llu slots 0x%X class %u%s%s%s%s",
            (unsigned long long)e.first, pName ? pName : "-", (unsigned long long)a.sunLooked,
            (unsigned long long)a.sunDraws, (unsigned long long)a.pointLooked, (unsigned long long)a.pointDraws,
            a.slots, (unsigned)a.replClass, a.replaced ? " replaced" : "", bPerVertex ? " per-vertex lights" : "",
            pName ? "" : " not a lighting family", bGap ? " GAP" : "");
    }
}

void VulkanDevice::SetReceiverAudit(bool bOn)
{
    Emit([this, bOn]() { m_bReceiverAudit = bOn; });
}

static VkBuffer s_hIB;
static VkDeviceSize s_uiIBOffset;
static VkIndexType s_eIBType;

// Cap reached: the least recently bound quarter goes (rebuilt on demand from the libraries/pipeline cache).
void VulkanDevice::EvictPipelines()
{
    std::vector<std::pair<uint64_t, PipelineKey>> kAge;
    kAge.reserve(m_kPipelines.size());
    for (auto& kv : m_kPipelines)
    {
        auto it = m_kPipelineUse.find(kv.second);
        kAge.push_back(std::make_pair(it != m_kPipelineUse.end() ? it->second : 0, kv.first));
    }
    size_t n = std::max<size_t>(1, kAge.size() / 4);
    std::nth_element(kAge.begin(), kAge.begin() + (n - 1), kAge.end(),
                     [](const std::pair<uint64_t, PipelineKey>& a, const std::pair<uint64_t, PipelineKey>& b) {
                         return a.first < b.first;
                     });
    VkDevice hDevice = m_hDevice;
    for (size_t i = 0; i < n; i++)
    {
        auto it = m_kPipelines.find(kAge[i].second);
        if (it == m_kPipelines.end())
            continue;
        VkPipeline h = it->second;
        if (h)
        {
            m_kPipelineUse.erase(h);
            Defer([=]() { vkDestroyPipeline(hDevice, h, 0); });
        }
        m_kPipelines.erase(it);
    }
    m_hLastKeyPipeline = VK_NULL_HANDLE;
    m_hBoundPipeline = VK_NULL_HANDLE;
    Log("Vulkan: pipeline cap (%u) reached, %zu least recently used evicted", m_kLimits.maxPipelines, n);
}

bool VulkanDevice::PrepareDraw(D3DPRIMITIVETYPE eType)
{
    DrawBindings& db = s_kDraw;
    if (!m_pDecl)
    {
        if (!m_bLoggedDrawFail)
            Log("Vulkan: draw without a vertex declaration skipped");
        m_bLoggedDrawFail = true;
        return false;
    }
    // Held here, past the check: the analyzer forgets it over the member calls below.
    VkVertexDeclObj* const pDecl = m_pDecl;
    FFInputs kFF;
    std::vector<D3DLIGHT9> kLights;
    db.ff = !m_pVS || !m_pPS;
    if (db.ff)
        FillFFInputs(kFF, kLights);
    if (m_pVS)
        WaitShader(m_pVS->m_kModule);
    if (m_pPS)
        WaitShader(m_pPS->m_kModule);
    db.vs = m_pVS ? SelectReplacement(&m_pVS->m_kModule) : GetFFVertexShader(kFF);
    db.ps = m_pPS ? SelectReplacement(&m_pPS->m_kModule) : GetFFPixelShader(kFF);
    if (db.ps && db.ps->readsSunVarying && (!m_pVS || db.vs == &m_pVS->m_kModule))
        db.ps = &m_pPS->m_kModule;   // its vertex shader is the original: no sun term at location 3
    if (!db.vs || !db.ps || !db.vs->module || !db.ps->module)
        return false;
    // Probe mode (VkProbes.cpp): a draw that writes colour on the world target writes its draw ID into the tag.
    const ShaderModule* pSelectedPS = db.ps;
    bool bProbePass = m_bProbeMode && ProbeTagPass();
    if (bProbePass && (m_adwRS[D3DRS_COLORWRITEENABLE] & 0xF))
        db.ps = ProbeVariant(db.ps);
    VkCommandBuffer hCmd = MainCmd();

    // Textures: make every sampled image readable before the render pass starts.
    struct Bound
    {
        VkImageView view;
        VkSampler sampler;
        VkImageLayout layout;  // VK_IMAGE_LAYOUT_UNDEFINED: from the texture's storage (below)
    } akBound[kMaxTextureStages];
    uint32_t uiSamplerMask = 0;  // bit = stage index (0..15 pixel, 16..19 vertex)
    auto Collect = [&](const DxsoShaderInfo& info, uint32_t uiBase) {
        for (uint32_t uiBits = info.samplerMask & 0xFFFF; uiBits; uiBits &= uiBits - 1)
        {
            uint32_t i = LowestBit(uiBits);
            uint32_t uiStage = uiBase + i;
            if (uiStage >= kMaxTextureStages)
                continue;
            DxsoSamplerType eWant = info.samplers[i];
            TexStorage* s = m_akStageTex[uiStage].storage;
            bool bOk = s && s->hasImage && s->img.sampledView &&
                       m_akStageTex[uiStage].type == (eWant == DxsoSamplerType::None ? DxsoSamplerType::Tex2D : eWant);
            if (bOk)
            {
                for (VkSurfaceObj* rt : m_apRT)
                    if (rt && rt->m_pStorage == s)
                        bOk = false;  // feedback loop: D3D9 leaves it undefined, sample the dummy
                if (m_pDS && m_pDS->m_pStorage == s)
                    bOk = false;
            }
            if (!bOk)
                s = eWant == DxsoSamplerType::Cube ? &m_kDummyCube : eWant == DxsoSamplerType::Volume ? &m_kDummy3D : &m_kDummy2D;
            VkImageLayout eLayout = SampledLayout(s->img);
            if (s->img.layout != eLayout)
            {
                EndRendering();
                Transition(hCmd, s->img, eLayout);
            }
            s->img.lastUse = s->img.lastMainUse = m_uiSerial;
            akBound[uiStage].view = s->img.sampledView;
            if (!m_ahStageSampler[uiStage])
                m_ahStageSampler[uiStage] = GetSampler(uiStage);
            akBound[uiStage].sampler = m_ahStageSampler[uiStage];
            akBound[uiStage].layout = VK_IMAGE_LAYOUT_UNDEFINED;
            uiSamplerMask |= 1u << uiStage;
        }
    };
    Collect(db.ps->info, 0);
    Collect(db.vs->info, 16);
    bool bSunShadow = db.ps->sunShadow && m_bSunShadowsReady;
    if (bSunShadow)
    {
        VkImageView ahView[8];
        VkSampler ahSampler[8];
        VkImageLayout aeLayout[8];
        PrepareSunShadowSlots(hCmd, ahView, ahSampler, aeLayout);
        for (uint32_t i = 0; i < 8; i++)
        {
            akBound[kSunCascadeSlot0 + i] = {ahView[i], ahSampler[i], aeLayout[i]};
            uiSamplerMask |= 1u << (kSunCascadeSlot0 + i);
        }
    }
    bool bPointShadow = db.ps->pointShadow && m_bPointShadowsReady;
    if (bPointShadow)
    {
        VkImageView ahView[2];
        VkSampler ahSampler[2];
        VkImageLayout aeLayout[2];
        PreparePointShadowSlots(hCmd, ahView, ahSampler, aeLayout);
        akBound[kPointShadowSlot] = {ahView[0], ahSampler[0], aeLayout[0]};
        akBound[kPointShadowRawSlot] = {ahView[1], ahSampler[1], aeLayout[1]};
        uiSamplerMask |= (1u << kPointShadowSlot) | (1u << kPointShadowRawSlot);
    }
    if (db.ps->skyAmbient && m_bSkyAmbientReady)
    {
        // The previous frame's occlusion (GENERAL since its run); before any run, the 2D dummy (the block says off).
        GpuImage& ao = m_akGtaoImage[1];
        if (ao.image && ao.sampledView && ao.layout == VK_IMAGE_LAYOUT_GENERAL && m_hSkyAOSampler)
        {
            akBound[kSkyAOSlot] = {ao.sampledView, m_hSkyAOSampler, VK_IMAGE_LAYOUT_GENERAL};
            ao.lastUse = ao.lastMainUse = m_uiSerial;
        }
        else
        {
            GpuImage& d = m_kDummy2D.img;
            VkImageLayout eLayout = SampledLayout(d);
            if (d.layout != eLayout)
            {
                EndRendering();
                Transition(hCmd, d, eLayout);
            }
            d.lastUse = d.lastMainUse = m_uiSerial;
            if (!m_ahStageSampler[kSkyAOSlot])
                m_ahStageSampler[kSkyAOSlot] = GetSampler(kSkyAOSlot);
            akBound[kSkyAOSlot] = {d.sampledView, m_ahStageSampler[kSkyAOSlot], eLayout};
        }
        uiSamplerMask |= 1u << kSkyAOSlot;
    }
    if (db.ps->water && m_bWaterReady)
    {
        BindWaterDepth(hCmd, akBound[kWaterDepthSlot].view, akBound[kWaterDepthSlot].sampler,
                       akBound[kWaterDepthSlot].layout);
        uiSamplerMask |= 1u << kWaterDepthSlot;
    }

    BeginRenderingIfNeeded();

    // Pipeline key.
    PipelineKey& k = db.key;
    if (m_bKeyStateDirty)
    {
        PipelineKey& ks = m_kKeyState;
        memset(&ks, 0, sizeof(ks));
        bool bNoDstAlpha = false;
        for (uint32_t i = 0; i < kMaxRenderTargets; i++)
            if (m_apRT[i] && m_apRT[i]->m_pStorage->hasImage)
            {
                ks.rtFormats[i] = m_apRT[i]->m_pStorage->img.format;
                if (i == 0)
                    bNoDstAlpha = m_apRT[0]->m_pStorage->d3dFormat == D3DFMT_X8R8G8B8;
            }
        ks.dsFormat = (m_pDS && m_pDS->m_pStorage->hasImage) ? m_pDS->m_pStorage->img.format : VK_FORMAT_UNDEFINED;
        ks.samples = (uint8_t)(m_apRT[0] && m_apRT[0]->m_pStorage->hasImage ? m_apRT[0]->m_pStorage->img.samples
                               : m_pDS && m_pDS->m_pStorage->hasImage   ? m_pDS->m_pStorage->img.samples
                                                                        : 1);
        DWORD dwFill = m_adwRS[D3DRS_FILLMODE];
        if ((dwFill == D3DFILL_POINT && !m_kPortability.pointPolygons) || !m_bFillModeNonSolid)
            dwFill = D3DFILL_SOLID;
        ks.fillMode = (uint8_t)(dwFill == D3DFILL_POINT ? VK_POLYGON_MODE_POINT
                                : dwFill == D3DFILL_WIREFRAME ? VK_POLYGON_MODE_LINE : VK_POLYGON_MODE_FILL);
        ks.blendEnable = m_adwRS[D3DRS_ALPHABLENDENABLE] ? 1 : 0;
        if (ks.blendEnable)
        {
            VkBlendFactor s, d;
            ResolveBlend(m_adwRS[D3DRS_SRCBLEND], m_adwRS[D3DRS_DESTBLEND], s, d, bNoDstAlpha);
            ks.srcBlend = (uint8_t)s;
            ks.dstBlend = (uint8_t)d;
            ks.blendOp = (uint8_t)BlendOp(m_adwRS[D3DRS_BLENDOP]);
            if (m_adwRS[D3DRS_SEPARATEALPHABLENDENABLE])
            {
                ResolveBlend(m_adwRS[D3DRS_SRCBLENDALPHA], m_adwRS[D3DRS_DESTBLENDALPHA], s, d, bNoDstAlpha);
                ks.srcBlendAlpha = (uint8_t)s;
                ks.dstBlendAlpha = (uint8_t)d;
                ks.blendOpAlpha = (uint8_t)BlendOp(m_adwRS[D3DRS_BLENDOPALPHA]);
            }
            else
            {
                ks.srcBlendAlpha = ks.srcBlend;
                ks.dstBlendAlpha = ks.dstBlend;
                ks.blendOpAlpha = ks.blendOp;
            }
        }
        ks.writeMask[0] = (uint8_t)(m_adwRS[D3DRS_COLORWRITEENABLE] & 0xF);
        ks.writeMask[1] = (uint8_t)(m_adwRS[D3DRS_COLORWRITEENABLE1] & 0xF);
        ks.writeMask[2] = (uint8_t)(m_adwRS[D3DRS_COLORWRITEENABLE2] & 0xF);
        ks.writeMask[3] = (uint8_t)(m_adwRS[D3DRS_COLORWRITEENABLE3] & 0xF);
        if (!m_bIndependentBlend)  // every attachment must use the same blend state
            ks.writeMask[1] = ks.writeMask[2] = ks.writeMask[3] = ks.writeMask[0];
        m_bKeyStateDirty = false;
    }
    k = m_kKeyState;
    k.vs = db.vs->module;
    k.ps = db.ps->module;
    if (RecvTagInPass())
    {
        k.rtFormats[1] = m_kRecvTag.format;
        if (k.rtFormats[1] == VK_FORMAT_R32G32B32A32_UINT)  // probe mode: receivers all four, others the draw ID
            k.writeMask[1] = !db.ps->probe      ? 0
                             : db.ps->writesTag ? 0xF
                                                : VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
        else
            k.writeMask[1] = db.ps->writesTag ? 0x3 : 0;  // only receivers write the tag
    }
    if (PointShadowFaceActive())
    {
        // A point-light shadow face: depth only into the atlas, whatever the engine has bound.
        memset(k.rtFormats, 0, sizeof(k.rtFormats));
        memset(k.writeMask, 0, sizeof(k.writeMask));
        k.blendEnable = 0;
        k.dsFormat = m_kPshAtlas.format;
        k.samples = 1;
        m_uiPshFaceDraws++;
    }
    k.alphaTest = m_adwRS[D3DRS_ALPHATESTENABLE] && m_adwRS[D3DRS_ALPHAFUNC] != D3DCMP_ALWAYS;
    // Vertex attributes depend only on (vertex shader, declaration): cached for the last pair.
    static thread_local const ShaderModule* s_pAttrVS;
    static thread_local VkVertexDeclObj* s_pAttrDecl;
    static thread_local uint64_t s_uiAttrDeclHash;
    static thread_local uint32_t s_uiAttrCount, s_uiAttrMask;
    static thread_local VertexAttribKey s_akAttr[16];
    if (s_pAttrVS == db.vs && s_pAttrDecl == pDecl && s_uiAttrDeclHash == pDecl->m_uiHash)
    {
        k.attribCount = s_uiAttrCount;
        k.bindingMask = s_uiAttrMask;
        memcpy(k.attribs, s_akAttr, sizeof(s_akAttr));
    }
    else
    {
        const std::vector<D3DVERTEXELEMENT9>& kElems = pDecl->m_kElements;
        for (uint16_t& v : db.streamOf)
            v = 0xFFFF;
        for (const DxsoVertexInput& in : db.vs->info.vsInputs)
        {
            if (k.attribCount >= 16)
                break;
            const D3DVERTEXELEMENT9* pFound = 0;
            for (const D3DVERTEXELEMENT9& e : kElems)
                if (e.Stream != 0xFF && e.Usage == in.usage && e.UsageIndex == in.usageIndex)
                {
                    pFound = &e;
                    break;
                }
            if (!pFound && in.usage == D3DDECLUSAGE_POSITION)
                for (const D3DVERTEXELEMENT9& e : kElems)
                    if (e.Stream != 0xFF && e.Usage == D3DDECLUSAGE_POSITIONT && e.UsageIndex == in.usageIndex)
                    {
                        pFound = &e;
                        break;
                    }
            VertexAttribKey& a = k.attribs[k.attribCount++];
            a.location = (uint8_t)in.reg;
            if (pFound && pFound->Type < kNullDeclType && pFound->Stream < kMaxStreams)
            {
                a.binding = (uint8_t)pFound->Stream;
                a.format8 = (uint8_t)pFound->Type;
                a.offset = pFound->Offset;
            }
            else
            {
                a.binding = kNullStream;
                a.format8 = kNullDeclType;
                a.offset = 0;
            }
            k.bindingMask |= 1u << a.binding;
        }
        s_pAttrVS = db.vs;
        s_pAttrDecl = pDecl;
        s_uiAttrDeclHash = pDecl->m_uiHash;
        s_uiAttrCount = k.attribCount;
        s_uiAttrMask = k.bindingMask;
        memcpy(s_akAttr, k.attribs, sizeof(s_akAttr));
    }
    k.topology = (uint8_t)Topology(eType);

    VkPipeline hPipeline;
    auto it = m_kPipelines.end();
    if (m_hLastKeyPipeline && !memcmp(&k, &m_kLastKey, sizeof(k)))
        hPipeline = m_hLastKeyPipeline;
    else if ((it = m_kPipelines.find(k)) != m_kPipelines.end())
        hPipeline = it->second;
    else if (m_bDeferPipelines && !m_iCompleteRender && !m_kAsyncThreads.empty() && !db.ps->compare && !db.ps->probe &&
             QueueAsyncPipeline(k, db.vs, db.ps))
    {
        // In the world: the pipeline builds in the background and this draw is left out until it is ready, instead
        // of holding the frame (openspec: shader-preparation).
        m_kProf.drawsDeferred++;
        m_uiAsyncDeferredTotal++;
        return false;
    }
    else
    {
        int64_t tCreate = Ticks();
        if (m_kLimits.maxPipelines && m_kPipelines.size() >= m_kLimits.maxPipelines)
            EvictPipelines();
        hPipeline = CreatePipeline(k);
        m_kProf.pipelineTicks += Ticks() - tCreate;
        m_kProf.pipelinesCreated++;
        m_kPipelines[k] = hPipeline;
        if (hPipeline && !db.ps->compare && !db.ps->probe)  // comparison and probe modules: not prewarmed
            RecordPipeline(k, db.vs, db.ps);
    }
    if (!hPipeline)
        return false;
    m_kLastKey = k;
    m_hLastKeyPipeline = hPipeline;
    if (hPipeline != m_hBoundPipeline)
    {
        vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, hPipeline);
        m_hBoundPipeline = hPipeline;
        m_kPipelineUse[hPipeline] = m_uiPresents;
        m_kProf.pipelineBinds++;
    }

    // Dynamic state: recomputed when a render state, the viewport, scissor or targets changed (or SetTwoSidedCasters),
    // and recorded only where it differs from what this command buffer already has.
    if (m_bDynValid && !m_bDynDirty)
        goto SkipDynamic;
    {
    DynState ds;
    memset(&ds, 0, sizeof(ds));
    ds.vp.x = (float)m_kViewport.X + 0.5f;
    ds.vp.y = (float)(m_kViewport.Y + m_kViewport.Height) + 0.5f;
    ds.vp.width = (float)m_kViewport.Width;
    ds.vp.height = -(float)m_kViewport.Height;
    ds.vp.minDepth = std::min(std::max(m_kViewport.MinZ, 0.0f), 1.0f);
    ds.vp.maxDepth = std::min(std::max(m_kViewport.MaxZ, ds.vp.minDepth), 1.0f);
    uint32_t w = m_apRT[0] ? m_apRT[0]->Width() : (m_pDS ? m_pDS->Width() : 1);
    uint32_t h = m_apRT[0] ? m_apRT[0]->Height() : (m_pDS ? m_pDS->Height() : 1);
    ds.sc = {{0, 0}, {w, h}};
    if (PointShadowFaceActive())
    {
        // The face's rect in the atlas, whatever viewport the engine set (its cameras have the face's square frustum).
        VkRect2D r = PointShadowFaceRect();
        ds.vp.x = (float)r.offset.x + 0.5f;
        ds.vp.y = (float)(r.offset.y + (int32_t)r.extent.height) + 0.5f;
        ds.vp.width = (float)r.extent.width;
        ds.vp.height = -(float)r.extent.height;
        ds.vp.minDepth = 0.0f;
        ds.vp.maxDepth = 1.0f;
        ds.sc = r;
    }
    else if (m_adwRS[D3DRS_SCISSORTESTENABLE])
    {
        LONG x0 = std::max<LONG>(0, m_kScissor.left), y0 = std::max<LONG>(0, m_kScissor.top);
        LONG x1 = std::min<LONG>((LONG)w, m_kScissor.right), y1 = std::min<LONG>((LONG)h, m_kScissor.bottom);
        ds.sc = {{x0, y0}, {(uint32_t)std::max<LONG>(0, x1 - x0), (uint32_t)std::max<LONG>(0, y1 - y0)}};
    }
    DWORD dwCull = m_adwRS[D3DRS_CULLMODE];
    ds.cull = dwCull == D3DCULL_CW ? VK_CULL_MODE_FRONT_BIT : dwCull == D3DCULL_CCW ? VK_CULL_MODE_BACK_BIT : VK_CULL_MODE_NONE;
    if (m_bTwoSidedCasters)
        ds.cull = VK_CULL_MODE_NONE;
    bool bDepth = m_adwRS[D3DRS_ZENABLE] != D3DZB_FALSE && k.dsFormat != VK_FORMAT_UNDEFINED;
    ds.depthTest = bDepth;
    ds.depthWrite = bDepth && m_adwRS[D3DRS_ZWRITEENABLE];
    ds.depthOp = CompareOp(m_adwRS[D3DRS_ZFUNC]);
    ds.stencilTest = m_adwRS[D3DRS_STENCILENABLE] && HasStencilFormat(k.dsFormat);
    ds.front[0] = StencilOp(m_adwRS[D3DRS_STENCILFAIL]);
    ds.front[1] = StencilOp(m_adwRS[D3DRS_STENCILPASS]);
    ds.front[2] = StencilOp(m_adwRS[D3DRS_STENCILZFAIL]);
    ds.front[3] = CompareOp(m_adwRS[D3DRS_STENCILFUNC]);
    bool bTwoSided = m_adwRS[D3DRS_TWOSIDEDSTENCILMODE] != 0;
    ds.back[0] = bTwoSided ? StencilOp(m_adwRS[D3DRS_CCW_STENCILFAIL]) : ds.front[0];
    ds.back[1] = bTwoSided ? StencilOp(m_adwRS[D3DRS_CCW_STENCILPASS]) : ds.front[1];
    ds.back[2] = bTwoSided ? StencilOp(m_adwRS[D3DRS_CCW_STENCILZFAIL]) : ds.front[2];
    ds.back[3] = bTwoSided ? CompareOp(m_adwRS[D3DRS_CCW_STENCILFUNC]) : ds.front[3];
    ds.stencilMasks[0] = m_adwRS[D3DRS_STENCILMASK] & 0xFF;
    ds.stencilMasks[1] = m_adwRS[D3DRS_STENCILWRITEMASK] & 0xFF;
    ds.stencilMasks[2] = m_adwRS[D3DRS_STENCILREF] & 0xFF;
    // Depth of field's third person mask (SetPlayerMark): a draw that passes the depth test writes stencil bit 0x80,
    // set by the player's draws and cleared by the others, unless the draw uses the stencil itself.
    if (m_iPlayerMark != 0 && !ds.stencilTest && HasStencilFormat(k.dsFormat))
    {
        ds.stencilTest = true;
        ds.front[0] = ds.back[0] = VK_STENCIL_OP_KEEP;
        ds.front[1] = ds.back[1] = VK_STENCIL_OP_REPLACE;
        ds.front[2] = ds.back[2] = VK_STENCIL_OP_KEEP;
        ds.front[3] = ds.back[3] = VK_COMPARE_OP_ALWAYS;
        ds.stencilMasks[0] = 0xFF;
        ds.stencilMasks[1] = 0x80;
        ds.stencilMasks[2] = m_iPlayerMark == 2 ? 0x80 : 0;
    }
    float fBiasScale = DepthBiasScale(k.dsFormat);
    ds.bias[0] = AsFloat(m_adwRS[D3DRS_DEPTHBIAS]) * fBiasScale;
    ds.bias[1] = AsFloat(m_adwRS[D3DRS_SLOPESCALEDEPTHBIAS]);
    ds.biasEnable = ds.bias[0] != 0.0f || ds.bias[1] != 0.0f;  // zero bias with bias enabled costs on some GPUs
    ColorToFloat(m_adwRS[D3DRS_BLENDFACTOR], ds.blend);
    DynState& o = m_kDyn;
    bool bAll = !m_bDynValid;
    if (bAll || memcmp(&ds.vp, &o.vp, sizeof(ds.vp)))
        vkCmdSetViewport(hCmd, 0, 1, &ds.vp);
    if (bAll || memcmp(&ds.sc, &o.sc, sizeof(ds.sc)))
        vkCmdSetScissor(hCmd, 0, 1, &ds.sc);
    if (bAll || ds.cull != o.cull)
        vkCmdSetCullMode(hCmd, ds.cull);
    if (bAll)
        vkCmdSetFrontFace(hCmd, VK_FRONT_FACE_CLOCKWISE);
    if (bAll || ds.depthTest != o.depthTest)
        vkCmdSetDepthTestEnable(hCmd, ds.depthTest);
    if (bAll || ds.depthWrite != o.depthWrite)
        vkCmdSetDepthWriteEnable(hCmd, ds.depthWrite);
    if (bAll || ds.depthOp != o.depthOp)
        vkCmdSetDepthCompareOp(hCmd, ds.depthOp);
    if (bAll || ds.stencilTest != o.stencilTest)
        vkCmdSetStencilTestEnable(hCmd, ds.stencilTest);
    if (bAll || memcmp(ds.front, o.front, sizeof(ds.front)))
        vkCmdSetStencilOp(hCmd, VK_STENCIL_FACE_FRONT_BIT, (VkStencilOp)ds.front[0], (VkStencilOp)ds.front[1],
                          (VkStencilOp)ds.front[2], (VkCompareOp)ds.front[3]);
    if (bAll || memcmp(ds.back, o.back, sizeof(ds.back)))
        vkCmdSetStencilOp(hCmd, VK_STENCIL_FACE_BACK_BIT, (VkStencilOp)ds.back[0], (VkStencilOp)ds.back[1],
                          (VkStencilOp)ds.back[2], (VkCompareOp)ds.back[3]);
    if (bAll || ds.stencilMasks[0] != o.stencilMasks[0])
        vkCmdSetStencilCompareMask(hCmd, VK_STENCIL_FACE_FRONT_AND_BACK, ds.stencilMasks[0]);
    if (bAll || ds.stencilMasks[1] != o.stencilMasks[1])
        vkCmdSetStencilWriteMask(hCmd, VK_STENCIL_FACE_FRONT_AND_BACK, ds.stencilMasks[1]);
    if (bAll || ds.stencilMasks[2] != o.stencilMasks[2])
        vkCmdSetStencilReference(hCmd, VK_STENCIL_FACE_FRONT_AND_BACK, ds.stencilMasks[2]);
    if (bAll || ds.biasEnable != o.biasEnable)
        vkCmdSetDepthBiasEnable(hCmd, ds.biasEnable);
    if (bAll || memcmp(ds.bias, o.bias, sizeof(ds.bias)))
        vkCmdSetDepthBias(hCmd, ds.bias[0], 0.0f, ds.bias[1]);
    if (bAll || memcmp(ds.blend, o.blend, sizeof(ds.blend)))
        vkCmdSetBlendConstants(hCmd, ds.blend);
    o = ds;
    m_bDynValid = true;
    m_bDynDirty = false;
    }
SkipDynamic:

    // Uniform blocks.
    int64_t tConst0 = m_bProfile ? Ticks() : 0;
    bool bVSHeader = db.vs->info.usesIntConsts || db.vs->info.usesBoolConsts;
    if (m_bVSConstDirty || m_kVSConstUpload.buffer == VK_NULL_HANDLE ||
        m_uiVSConstUploadCount < db.vs->info.floatConstCount || (bVSHeader && !m_bVSConstHeader))
    {
        uint32_t n = std::max<uint32_t>(1, std::min<uint32_t>(256, db.vs->info.floatConstCount));
        VkDeviceSize uiSize = kConstHeaderBytes + 16 * n;
        uint8_t* p;
        if (RingAlloc(uiSize, m_kProps.limits.minUniformBufferOffsetAlignment, m_kVSConstUpload.buffer, m_kVSConstUpload.offset, p))
        {
            if (bVSHeader)
            {
                memcpy(p, m_aiVSConstI, 256);
                uint32_t b[4] = {m_uiVSConstB, 0, 0, 0};
                memcpy(p + 256, b, 16);
            }
            memcpy(p + kConstHeaderBytes, m_afVSConstF, 16 * n);
            m_kVSConstUpload.range = uiSize;
            m_uiVSConstUploadCount = n;
            m_bVSConstHeader = bVSHeader;
            m_bVSConstDirty = false;
        }
    }
    bool bPSHeader = db.ps->info.usesIntConsts || db.ps->info.usesBoolConsts;
    if (m_bPSConstDirty || m_kPSConstUpload.buffer == VK_NULL_HANDLE ||
        m_uiPSConstUploadCount < db.ps->info.floatConstCount || (bPSHeader && !m_bPSConstHeader))
    {
        uint32_t n = std::max<uint32_t>(1, std::min<uint32_t>(224, db.ps->info.floatConstCount));
        VkDeviceSize uiSize = kConstHeaderBytes + 16 * n;
        uint8_t* p;
        if (RingAlloc(uiSize, m_kProps.limits.minUniformBufferOffsetAlignment, m_kPSConstUpload.buffer, m_kPSConstUpload.offset, p))
        {
            if (bPSHeader)
            {
                memcpy(p, m_aiPSConstI, 256);
                uint32_t b[4] = {m_uiPSConstB, 0, 0, 0};
                memcpy(p + 256, b, 16);
            }
            memcpy(p + kConstHeaderBytes, m_afPSConstF, 16 * n);
            m_kPSConstUpload.range = uiSize;
            m_uiPSConstUploadCount = n;
            m_bPSConstHeader = bPSHeader;
            m_bPSConstDirty = false;
        }
    }
    static bool s_bLastFFClip;
    bool bFFClip = !m_pVS;
    if (m_bRSBlockDirty || m_kRSUpload.buffer == VK_NULL_HANDLE || bFFClip != s_bLastFFClip)
    {
        RenderStateBlock rs;
        memset(&rs, 0, sizeof(rs));
        ColorToFloat(m_adwRS[D3DRS_FOGCOLOR], rs.fogColor);
        float fStart = AsFloat(m_adwRS[D3DRS_FOGSTART]), fEnd = AsFloat(m_adwRS[D3DRS_FOGEND]);
        rs.fogParams[0] = fStart;
        rs.fogParams[1] = fEnd;
        rs.fogParams[2] = AsFloat(m_adwRS[D3DRS_FOGDENSITY]);
        rs.fogParams[3] = fEnd != fStart ? 1.0f / (fEnd - fStart) : 0.0f;
        rs.fogModes[0] = m_adwRS[D3DRS_FOGENABLE] ? 1 : 0;
        rs.fogModes[1] = (int32_t)m_adwRS[D3DRS_FOGTABLEMODE];
        rs.fogModes[2] = (int32_t)m_adwRS[D3DRS_FOGVERTEXMODE];
        rs.fogModes[3] = m_adwRS[D3DRS_RANGEFOGENABLE] ? 1 : 0;
        rs.alphaRef[0] = (m_adwRS[D3DRS_ALPHAREF] & 0xFF) / 255.0f;
        rs.miscI[0] = m_adwRS[D3DRS_ALPHATESTENABLE] ? (int32_t)m_adwRS[D3DRS_ALPHAFUNC] : D3DCMP_ALWAYS;
        rs.miscI[1] = (int32_t)(m_adwRS[D3DRS_CLIPPLANEENABLE] & 0x3F);
        float afInvVP[16];
        bool bInv = false;
        if (bFFClip && rs.miscI[1])
        {
            float afVP[16];
            MatMul(&m_akTransforms[D3DTS_VIEW]._11, &m_akTransforms[D3DTS_PROJECTION]._11, afVP);
            bInv = MatInvert(afVP, afInvVP);
        }
        for (int i = 0; i < 6; i++)
        {
            const float* p = m_aafClipPlanes[i];
            if (bInv)
                for (int j = 0; j < 4; j++)
                    rs.clipPlanes[i][j] = afInvVP[j * 4 + 0] * p[0] + afInvVP[j * 4 + 1] * p[1] + afInvVP[j * 4 + 2] * p[2] +
                                          afInvVP[j * 4 + 3] * p[3];
            else
                memcpy(rs.clipPlanes[i], p, 16);
        }
        for (int i = 0; i < 8; i++)
        {
            rs.bumpEnvMat[i][0] = AsFloat(m_adwTSS[i][D3DTSS_BUMPENVMAT00]);
            rs.bumpEnvMat[i][1] = AsFloat(m_adwTSS[i][D3DTSS_BUMPENVMAT01]);
            rs.bumpEnvMat[i][2] = AsFloat(m_adwTSS[i][D3DTSS_BUMPENVMAT10]);
            rs.bumpEnvMat[i][3] = AsFloat(m_adwTSS[i][D3DTSS_BUMPENVMAT11]);
            rs.bumpEnvLum[i][0] = AsFloat(m_adwTSS[i][D3DTSS_BUMPENVLSCALE]);
            rs.bumpEnvLum[i][1] = AsFloat(m_adwTSS[i][D3DTSS_BUMPENVLOFFSET]);
        }
        uint8_t* p;
        if (RingAlloc(sizeof(rs), m_kProps.limits.minUniformBufferOffsetAlignment, m_kRSUpload.buffer, m_kRSUpload.offset, p))
        {
            memcpy(p, &rs, sizeof(rs));
            m_kRSUpload.range = sizeof(rs);
            m_bRSBlockDirty = false;
            s_bLastFFClip = bFFClip;
        }
    }
    if (db.ff && (m_bFFDirty || m_kFFUpload.buffer == VK_NULL_HANDLE))
    {
        FFStateBlock kBlock;
        FillFFStateBlock(kFF, kBlock);
        uint8_t* p;
        if (RingAlloc(sizeof(kBlock), m_kProps.limits.minUniformBufferOffsetAlignment, m_kFFUpload.buffer, m_kFFUpload.offset, p))
        {
            memcpy(p, &kBlock, sizeof(kBlock));
            m_kFFUpload.range = sizeof(kBlock);
            m_bFFDirty = false;
        }
    }
    // All four blocks must live in one ring buffer (one descriptor set, four dynamic offsets). A block left in an
    // older buffer (the ring overflowed since it was written) is written again.
    VkBuffer hUbo = m_kVSConstUpload.buffer;
    for (int iRetry = 0; iRetry < 2; iRetry++)
    {
        hUbo = m_kVSConstUpload.buffer;
        bool bSame = m_kPSConstUpload.buffer == hUbo && m_kRSUpload.buffer == hUbo &&
                     (m_kFFUpload.buffer == hUbo || !m_kFFUpload.buffer);
        if (bSame && m_kFFUpload.buffer)
            break;
        // Find the buffer the ring writes to now and move every block there.
        VkBuffer hCur;
        VkDeviceSize uiOff;
        uint8_t* p;
        RingAlloc(16, 16, hCur, uiOff, p);
        auto Move = [&](ConstUpload& u, VkDeviceSize uiSize) {
            if (u.buffer == hCur || !u.buffer)
                return;
            const uint8_t* pOld = 0;
            for (FrameSlot& f : m_akFrames)
            {
                if (f.ring.buffer == u.buffer)
                    pOld = f.ring.mapped;
                for (GpuBuffer& b : f.overflow)
                    if (b.buffer == u.buffer)
                        pOld = b.mapped;
            }
            uint8_t* pNew;
            VkBuffer hNew;
            VkDeviceSize uiNewOff;
            if (pOld && RingAlloc(uiSize, m_kProps.limits.minUniformBufferOffsetAlignment, hNew, uiNewOff, pNew))
            {
                memcpy(pNew, pOld + u.offset, (size_t)uiSize);
                u.buffer = hNew;
                u.offset = uiNewOff;
            }
        };
        Move(m_kVSConstUpload, m_kVSConstUpload.range);
        Move(m_kPSConstUpload, m_kPSConstUpload.range);
        Move(m_kRSUpload, m_kRSUpload.range);
        if (!m_kFFUpload.buffer)
        {
            // No fixed-function block yet: point binding 3 at a valid (unused) range.
            m_kFFUpload.buffer = hCur;
            m_kFFUpload.offset = 0;
            m_kFFUpload.range = sizeof(FFStateBlock);
        }
        else
            Move(m_kFFUpload, m_kFFUpload.range);
    }
    if (tConst0)
        m_kProf.constTicks += Ticks() - tConst0;
    uint32_t auiOffsets[4] = {(uint32_t)m_kVSConstUpload.offset, (uint32_t)m_kPSConstUpload.offset,
                              (uint32_t)m_kRSUpload.offset, (uint32_t)m_kFFUpload.offset};
    if (hUbo != m_hBoundUboBuffer || memcmp(auiOffsets, m_auiBoundUboOffsets, sizeof(auiOffsets)))
    {
        VkDescriptorSet hSet = UboSetFor(hUbo);
        vkCmdBindDescriptorSets(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, m_hPipelineLayout, 1, 1, &hSet, 4, auiOffsets);
        m_kProf.uboBinds++;
        m_hBoundUboBuffer = hUbo;
        memcpy(m_auiBoundUboOffsets, auiOffsets, sizeof(auiOffsets));
    }

    // Samplers: pushed again only when something differs from the last push in this command buffer.
    PushedImage akImg[kMaxTextureStages];
    bool bPush = !m_bPushValid || uiSamplerMask != m_uiPushedMask;
    for (uint32_t i = 0; i < kMaxTextureStages; i++)
    {
        if (!(uiSamplerMask & (1u << i)))
            continue;
        akImg[i].sampler = akBound[i].sampler;
        akImg[i].view = akBound[i].view;
        TexStorage* s = StorageOf(m_apTextures[i]);
        akImg[i].layout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
        if (akBound[i].layout != VK_IMAGE_LAYOUT_UNDEFINED)
            akImg[i].layout = akBound[i].layout;
        else if (s && s->img.sampledView == akBound[i].view && (s->img.aspect & VK_IMAGE_ASPECT_DEPTH_BIT))
            akImg[i].layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL;
        if (!bPush && memcmp(&akImg[i], &m_akPushed[i], sizeof(PushedImage)))
            bPush = true;
    }
    if (bPush && uiSamplerMask)
    {
        VkWriteDescriptorSet akWrites[kMaxTextureStages];
        VkDescriptorImageInfo akInfo[kMaxTextureStages];
        uint32_t n = 0;
        for (uint32_t i = 0; i < kMaxTextureStages; i++)
        {
            if (!(uiSamplerMask & (1u << i)))
                continue;
            akInfo[n] = {akImg[i].sampler, akImg[i].view, akImg[i].layout};
            VkWriteDescriptorSet& w = akWrites[n];
            w = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
            w.dstBinding = i < 16 ? kBindingPSSampler0 + i : kBindingVSSampler0 + (i - 16);
            w.descriptorCount = 1;
            w.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            w.pImageInfo = &akInfo[n];
            n++;
            m_akPushed[i] = akImg[i];
        }
        vkCmdPushDescriptorSetKHR(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, m_hPipelineLayout, 0, n, akWrites);
        m_kProf.samplerPushes++;
        m_uiPushedMask = uiSamplerMask;
        m_bPushValid = true;
    }
    if (db.ps->compare)
        PushCompareBuffer(hCmd);
    if (bSunShadow)
        PushSunShadowBlock(hCmd);
    if (bPointShadow)
    {
        PushPointShadowBlock(hCmd);
        PushPointShadowRows(hCmd);
    }
    if (db.ps->skyAmbient && m_bSkyAmbientReady)
        PushSkyAmbientBlock(hCmd);
    if (db.ps->water && m_bWaterReady)
        PushWaterBlock(hCmd);
    if (m_bProbeMode)
    {
        if (db.ps->probe)
        {
            uint32_t uiId = m_uiProbeDraw;
            vkCmdPushConstants(hCmd, m_hPipelineLayout, VK_SHADER_STAGE_FRAGMENT_BIT, 16, 4, &uiId);
        }
        RecordProbeDraw(k, db.vs, pSelectedPS, db.ps, bProbePass);
    }
    return true;
}

void VulkanDevice::DoDraw(D3DPRIMITIVETYPE eType, uint32_t uiVertexCount, uint32_t uiFirst, int32_t iBaseVertex,
                          bool bIndexed, VkBuffer hUPBuffer, VkDeviceSize uiUPOffset, UINT uiUPStride)
{
    int64_t tDraw0 = m_bProfile ? Ticks() : 0;
    struct DrawTimer
    {
        VulkanDevice* d;
        int64_t t0;
        ~DrawTimer()
        {
            if (!t0)
                return;
            int64_t dt = Ticks() - t0;
            d->m_iTicksDraw += dt;
            d->m_kProf.drawTicks += dt;
        }
    } kTimer = {this, tDraw0};
    if (m_bTracing)
    {
        static const char* s_pEvery = getenv("VK_RHI_TRACE_DUMP_EVERY");
        if (s_pEvery && m_uiTraceDrawsInRT && m_uiTraceDrawsInRT % (uint32_t)atoi(s_pEvery) == 0)
        {
            uint32_t n = m_uiTraceDrawsInRT;
            TraceDumpRT("periodic");
            m_uiTraceDrawsInRT = n;
        }
    }
    if (!uiVertexCount || !PrepareDraw(eType))
    {
        Trace("Draw SKIPPED (prim %u n %u, vs %p ps %p decl %p)", (unsigned)eType, uiVertexCount, (void*)m_pVS,
              (void*)m_pPS, (void*)m_pDecl);
        return;
    }
    VkCommandBuffer hCmd = Frame().main;
    const PipelineKey& k = s_kDraw.key;
    VkBuffer ahBuf[17];
    VkDeviceSize auiOff[17], auiStride[17];
    for (uint32_t b = 0; b < 17; b++)
    {
        if (!(k.bindingMask & (1u << b)))
            continue;
        ahBuf[b] = m_kNullVertexBuffer.buffer;
        auiOff[b] = 0;
        auiStride[b] = b == kNullStream ? 16 : 0;  // the null binding is per instance: every vertex reads the first 16 bytes
        if (b == 0 && hUPBuffer)
        {
            ahBuf[b] = hUPBuffer;
            auiOff[b] = uiUPOffset;
            auiStride[b] = uiUPStride;
        }
        else if (b < kMaxStreams && m_akStreams[b].vb && m_akStreams[b].vb->m_kWorkerCurrent.buffer)
        {
            Stream& s = m_akStreams[b];
            ahBuf[b] = s.vb->m_kWorkerCurrent.buffer;
            auiOff[b] = s.offset;
            auiStride[b] = s.stride;
        }
    }
    // Bind contiguous runs of bindings that differ from what the command buffer has.
    uint32_t uiChanged = 0;
    for (uint32_t b = 0; b < 17; b++)
        if ((k.bindingMask & (1u << b)) &&
            (!m_bVBValid || ahBuf[b] != m_ahBoundVB[b] || auiOff[b] != m_auiBoundVBOff[b] ||
             auiStride[b] != m_auiBoundVBStride[b]))
        {
            uiChanged |= 1u << b;
            m_ahBoundVB[b] = ahBuf[b];
            m_auiBoundVBOff[b] = auiOff[b];
            m_auiBoundVBStride[b] = auiStride[b];
        }
    if (!m_bVBValid)
    {
        // bindings outside this draw's mask are unknown: mark them stale
        for (uint32_t b = 0; b < 17; b++)
            if (!(k.bindingMask & (1u << b)))
                m_ahBoundVB[b] = VK_NULL_HANDLE;
        m_bVBValid = true;
    }
    for (uint32_t b = 0; b < 17;)
    {
        if (!(uiChanged & (1u << b)))
        {
            b++;
            continue;
        }
        uint32_t e = b;
        while (e < 17 && (uiChanged & (1u << e)))
            e++;
        vkCmdBindVertexBuffers2(hCmd, b, e - b, ahBuf + b, auiOff + b, 0, auiStride + b);
        b = e;
    }
    m_uiDrawCount++;
    m_uiFrameDraws++;
    m_kProf.draws++;
    if (m_bReceiverAudit && m_pPS)
        CountReceiverAudit();
    if (m_bShaderUsage && m_pPS)
    {
        ShaderUsage& u = m_kShaderUsage[m_pPS->m_kModule.codeHash];
        u.draws++;
        if (u.lastFrame != m_uiPresents)
        {
            u.lastFrame = m_uiPresents;
            u.frames++;
        }
        u.replClass = m_pPS->m_kModule.replClass;
        if (s_kDraw.ps != &m_pPS->m_kModule)
            u.replacedDraws++;
    }
    if (m_bTracing)
    {
        m_uiTraceDrawsInRT++;
        const DrawBindings& db = s_kDraw;
        std::string kTex;
        for (uint32_t i = 0; i < 16; i++)
            if (db.ps->info.samplerMask & (1u << i))
                kTex += " t" + std::to_string(i) + "=[" + Describe(m_apTextures[i]) + "]";
        std::string kDecl;
        for (const D3DVERTEXELEMENT9& e : m_pDecl->m_kElements)
            if (e.Stream != 0xFF)
            {
                char ac[48];
                sprintf(ac, " s%u+%u:t%u:u%u.%u", e.Stream, e.Offset, e.Type, e.Usage, e.UsageIndex);
                kDecl += ac;
            }
        Trace("Draw%s prim %u n %u first %u base %d | vs %s %016llx v%u.%u c%u | ps %s %016llx v%u.%u c%u | stride0 %u |%s |%s | "
              "blend %u %u/%u z %u/%u/%u cull %u atest %u/%u/%u fog %u/%u/%u stencil %u cw 0x%X vp %u,%u %ux%u",
              bIndexed ? "Indexed" : "", (unsigned)eType, uiVertexCount, uiFirst, iBaseVertex,
              m_pVS ? "dxso" : "FF", (unsigned long long)db.vs->codeHash, db.vs->info.major, db.vs->info.minor,
              db.vs->info.floatConstCount, m_pPS ? "dxso" : "FF", (unsigned long long)db.ps->codeHash,
              db.ps->info.major, db.ps->info.minor, db.ps->info.floatConstCount,
              hUPBuffer ? uiUPStride : m_akStreams[0].stride, kDecl.c_str(), kTex.c_str(),
              m_adwRS[D3DRS_ALPHABLENDENABLE], m_adwRS[D3DRS_SRCBLEND], m_adwRS[D3DRS_DESTBLEND], m_adwRS[D3DRS_ZENABLE],
              m_adwRS[D3DRS_ZWRITEENABLE], m_adwRS[D3DRS_ZFUNC], m_adwRS[D3DRS_CULLMODE], m_adwRS[D3DRS_ALPHATESTENABLE],
              m_adwRS[D3DRS_ALPHAFUNC], m_adwRS[D3DRS_ALPHAREF], m_adwRS[D3DRS_FOGENABLE], m_adwRS[D3DRS_FOGTABLEMODE],
              m_adwRS[D3DRS_FOGVERTEXMODE], m_adwRS[D3DRS_STENCILENABLE], m_adwRS[D3DRS_COLORWRITEENABLE],
              m_kViewport.X, m_kViewport.Y, m_kViewport.Width, m_kViewport.Height);
    }
    if (bIndexed && (s_hIB != m_hBoundIB || s_uiIBOffset != m_uiBoundIBOff || s_eIBType != m_eBoundIBType))
    {
        vkCmdBindIndexBuffer(hCmd, s_hIB, s_uiIBOffset, s_eIBType);
        m_hBoundIB = s_hIB;
        m_uiBoundIBOff = s_uiIBOffset;
        m_eBoundIBType = s_eIBType;
    }
    if (bIndexed)
        vkCmdDrawIndexed(hCmd, uiVertexCount, 1, uiFirst, iBaseVertex, 0);
    else
        vkCmdDraw(hCmd, uiVertexCount, 1, uiFirst, 0);
}

bool VulkanDevice::DrawFanAsList(uint32_t uiPrims, uint32_t uiFirst, const uint8_t* pIndices, uint32_t uiIndexSize,
                                 VkBuffer hUPBuffer, VkDeviceSize uiUPOffset, UINT uiUPStride, int32_t iBaseVertex)
{
    VkBuffer hIB;
    VkDeviceSize uiOff;
    uint8_t* p;
    if (!uiPrims || !RingAlloc((VkDeviceSize)uiPrims * 3 * 4, 16, hIB, uiOff, p))
        return false;
    uint32_t* pOut = (uint32_t*)p;
    auto Idx = [&](uint32_t i) -> uint32_t {
        if (!pIndices)
            return uiFirst + i;
        return uiIndexSize == 4 ? ((const uint32_t*)pIndices)[uiFirst + i] : ((const uint16_t*)pIndices)[uiFirst + i];
    };
    for (uint32_t i = 0; i < uiPrims; i++)
    {
        pOut[i * 3 + 0] = Idx(0);
        pOut[i * 3 + 1] = Idx(i + 1);
        pOut[i * 3 + 2] = Idx(i + 2);
    }
    s_hIB = hIB;
    s_uiIBOffset = uiOff;
    s_eIBType = VK_INDEX_TYPE_UINT32;
    DoDraw(D3DPT_TRIANGLELIST, uiPrims * 3, 0, iBaseVertex, true, hUPBuffer, uiUPOffset, uiUPStride);
    return true;
}

HRESULT VulkanDevice::W_DrawPrimitive(D3DPRIMITIVETYPE PrimitiveType, UINT StartVertex, UINT PrimitiveCount)
{
    if (PrimitiveType == D3DPT_TRIANGLEFAN && !m_kPortability.triangleFans)
        return DrawFanAsList(PrimitiveCount, StartVertex, 0, 0, VK_NULL_HANDLE, 0, 0, 0) ? D3D_OK : D3DERR_INVALIDCALL;
    DoDraw(PrimitiveType, VertexCount(PrimitiveType, PrimitiveCount), StartVertex, 0, false, VK_NULL_HANDLE, 0, 0);
    return D3D_OK;
}

HRESULT VulkanDevice::W_DrawIndexedPrimitive(D3DPRIMITIVETYPE PrimitiveType, INT BaseVertexIndex, UINT, UINT,
                                           UINT startIndex, UINT primCount)
{
    if (!m_pIB || !m_pIB->m_kWorkerCurrent.buffer)
        return D3DERR_INVALIDCALL;
    if (PrimitiveType == D3DPT_TRIANGLEFAN && !m_kPortability.triangleFans)
    {
        // Fans from an index buffer: convert from its CPU copy (the GPU copy is not readable here).
        if (!m_pIB->m_pShadow)
        {
            static int s_iWarned;
            if (!s_iWarned++)
                Log("Vulkan: indexed triangle fan without a CPU copy skipped (no fan support)");
            return D3DERR_INVALIDCALL;
        }
        return DrawFanAsList(primCount, startIndex, m_pIB->m_pShadow, m_pIB->m_eFormat == D3DFMT_INDEX32 ? 4 : 2,
                             VK_NULL_HANDLE, 0, 0, BaseVertexIndex)
                   ? D3D_OK
                   : D3DERR_INVALIDCALL;
    }
    s_hIB = m_pIB->m_kWorkerCurrent.buffer;
    s_uiIBOffset = 0;
    s_eIBType = m_pIB->m_eFormat == D3DFMT_INDEX32 ? VK_INDEX_TYPE_UINT32 : VK_INDEX_TYPE_UINT16;
    DoDraw(PrimitiveType, VertexCount(PrimitiveType, primCount), startIndex, BaseVertexIndex, true, VK_NULL_HANDLE, 0, 0);
    return D3D_OK;
}

HRESULT VulkanDevice::W_DrawPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT PrimitiveCount, const void* pData, UINT Stride)
{
    uint32_t uiCount = VertexCount(PrimitiveType, PrimitiveCount);
    VkBuffer hBuf;
    VkDeviceSize uiOff;
    uint8_t* p;
    if (!pData || !RingAlloc((VkDeviceSize)uiCount * Stride, 16, hBuf, uiOff, p))
        return D3DERR_INVALIDCALL;
    memcpy(p, pData, (size_t)uiCount * Stride);
    m_kProf.uploadBytes += (uint64_t)uiCount * Stride;
    if (PrimitiveType == D3DPT_TRIANGLEFAN && !m_kPortability.triangleFans)
        DrawFanAsList(PrimitiveCount, 0, 0, 0, hBuf, uiOff, Stride, 0);
    else
        DoDraw(PrimitiveType, uiCount, 0, 0, false, hBuf, uiOff, Stride);
    W_SetStreamSource(0, 0, 0, 0);  // D3D9 unbinds stream 0 after a UP draw
    return D3D_OK;
}

HRESULT VulkanDevice::W_DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE PrimitiveType, UINT MinVertexIndex, UINT NumVertices,
                                             UINT PrimitiveCount, const void* pIndexData, D3DFORMAT IndexDataFormat,
                                             const void* pVertexData, UINT Stride)
{
    uint32_t uiCount = VertexCount(PrimitiveType, PrimitiveCount);
    uint32_t uiIndexSize = IndexDataFormat == D3DFMT_INDEX32 ? 4 : 2;
    VkBuffer hVB, hIB;
    VkDeviceSize uiVOff, uiIOff;
    uint8_t *pV, *pI;
    size_t uiVBytes = (size_t)(MinVertexIndex + NumVertices) * Stride;
    if (!pIndexData || !pVertexData || !RingAlloc(uiVBytes, 16, hVB, uiVOff, pV) ||
        !RingAlloc((VkDeviceSize)uiCount * uiIndexSize, 16, hIB, uiIOff, pI))
        return D3DERR_INVALIDCALL;
    memcpy(pV, pVertexData, uiVBytes);
    memcpy(pI, pIndexData, (size_t)uiCount * uiIndexSize);
    if (PrimitiveType == D3DPT_TRIANGLEFAN && !m_kPortability.triangleFans)
        DrawFanAsList(PrimitiveCount, 0, (const uint8_t*)pIndexData, uiIndexSize, hVB, uiVOff, Stride, 0);
    else
    {
        s_hIB = hIB;
        s_uiIBOffset = uiIOff;
        s_eIBType = uiIndexSize == 4 ? VK_INDEX_TYPE_UINT32 : VK_INDEX_TYPE_UINT16;
        DoDraw(PrimitiveType, uiCount, 0, 0, true, hVB, uiVOff, Stride);
    }
    W_SetStreamSource(0, 0, 0, 0);
    W_SetIndices(0);
    return D3D_OK;
}

}  // namespace vk
}  // namespace rhi
