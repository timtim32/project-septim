// Screen-space reflections on water, written into the water's own reflection texture.
//
// Sent by the first reflective exterior water draw of the world draw (WaterShader::SendScreenSpaceReflections): the
// opaque scene is in the colour and depth targets then, the water and what draws after it are not.
//   chain      half resolution, RG16F with a full mip chain: the depth pyramid's min/max chain of the depth as it is
//   march      half resolution, RGBA16F: every pixel's view ray meets the water plane (the plane the game's planar
//              reflection was rendered for) where nothing is in front of it; the ray reflected there about the water's
//              normal (world up) is traced through the min chain (Hi-Z: the ray climbs a level while all of it in a
//              cell stays in front of the cell's nearest depth, and descends where it may touch it); a level-0 cell
//              whose nearest full-precision depth the ray reaches within a thickness is a hit. Output: the scene colour
//              at the hit times its confidence (edge fade, a fade for rays that turn back toward the camera), and the
//              confidence.
//   write      into the reflection texture, blended by confidence x intensity: the water samples that texture at the
//              screen position of its (wave-displaced) surface point (0.5 * NDC + 0.5, so the texture's rows run from
//              the screen's bottom up), and applies its Fresnel term, tint and fog to it as to the game's reflection.
//              Where a ray missed (off screen, sky, behind everything), the confidence is 0 and the game's reflection
//              stays.
// The water's normal is straight up for the march: the waves are the water shader's, applied when it samples.
// Sky pixels never count as hits.

#include "RHI/Vulkan/VkDevice.h"

#include <algorithm>
#include <math.h>
#include <string.h>

namespace rhi
{

const char* volatile g_pReflectionStatus = "not run yet";

namespace vk
{

namespace
{

// Push constants of both passes.
struct SsrPushConstants
{
    float afView[4];   // the full-resolution viewport: origin xy, size zw (pixels)
    float afProj[4];   // P00, P11, P20, P21 (D3D projection)
    float afProj2[4];  // P22, P32, far, near
    float afUp[4];     // xyz: world up in view space; w: the water plane's height above the camera (negative)
    float afMisc[4];   // x: march iterations, y: top pyramid level, z: thickness (share of depth), w: debug view
    float afSize[4];   // xy: the scene colour's size (march) or the reflection texture's (write); zw: the half image's
    float afExtra[4];  // x: intensity; y: the water's Fresnel F0 (interior composite)
};
static_assert(sizeof(SsrPushConstants) == 28 * sizeof(float), "m_afSsrPendingPC keeps these");
static_assert(sizeof(SsrPushConstants) <= 128, "push constants beyond the guaranteed 128 bytes");

const char kSsrCommon[] =
    "#version 450\n"
    "layout(push_constant) uniform PC { vec4 view; vec4 proj; vec4 proj2; vec4 up; vec4 misc; vec4 size; vec4 extra; } pc;\n"
    "layout(binding = 0) uniform sampler2D uTex;\n"        // linear: the scene (march) or the reflections (write)
    "layout(binding = 1) uniform sampler2D uDepth;\n"      // point: the depth buffer
    "layout(binding = 2) uniform sampler2D uPyr;\n"        // point: the min/max chain
    "layout(location = 0) out vec4 outColor;\n"
    // View-space position of a full-resolution pixel position at view depth z.
    "vec3 ViewPos(vec2 full, float z) {\n"
    "    vec2 ndc = vec2((full.x - pc.view.x) / pc.view.z * 2.0 - 1.0, 1.0 - (full.y - pc.view.y) / pc.view.w * 2.0);\n"
    "    return vec3((ndc - pc.proj.zw) * z / pc.proj.xy, z);\n"
    "}\n";

// One half-resolution texel h stands for the full-resolution pixel (2h) of the viewport (the depth pyramid's linear
// depth convention). The march runs in pyramid space (half-resolution texels of the depth buffer) and compares
// normalised view depth (z / far), interpolating 1/z along the screen-space ray (exact under perspective).
const char kSsrMarch[] =
    "vec2 ToPyr(vec3 p) {\n"
    "    vec2 ndc = p.xy * pc.proj.xy / p.z + pc.proj.zw;\n"
    "    return (pc.view.xy + vec2(ndc.x * 0.5 + 0.5, 0.5 - ndc.y * 0.5) * pc.view.zw) * 0.5;\n"
    "}\n"
    "void main() {\n"
    "    ivec2 h = ivec2(gl_FragCoord.xy);\n"
    "    ivec2 f = ivec2(pc.view.xy) + h * 2;\n"
    "    outColor = vec4(0.0);\n"
    "    float fFar = pc.proj2.z, fNear = pc.proj2.w;\n"
    // Where the pixel's view ray meets the water plane, if it does, in front of the far plane and of the scene.
    "    vec3 D = ViewPos(vec2(f) + 0.5, 1.0);\n"
    "    float fDown = dot(D, pc.up.xyz);\n"
    "    if (fDown >= -1e-6) return;\n"
    "    float zP = pc.up.w / fDown;\n"
    "    if (zP <= fNear || zP >= fFar * 0.999) return;\n"
    "    float d = texelFetch(uDepth, f, 0).r;\n"
    "    if (d < 1.0 && pc.proj2.y / (d - pc.proj2.x) < zP * 0.999) return;\n"
    "    if (pc.misc.w > 0.5 && pc.misc.w < 1.5) { outColor = vec4(0.0, 1.0, 1.0, 1.0); return; }\n"
    "    vec3 P = D * zP;\n"
    "    vec3 R = reflect(normalize(P), pc.up.xyz);\n"
    // The ray's end: toward the far plane, or just in front of the near plane for rays that come back.
    "    float L = fFar;\n"
    "    if (R.z > 1e-4) L = min(L, (fFar * 0.999 - P.z) / R.z);\n"
    "    if (R.z < -1e-4) L = min(L, (P.z - fNear * 2.0) / -R.z);\n"
    "    if (L <= 0.0) return;\n"
    "    vec3 Q = P + R * L;\n"
    "    vec2 s0 = (vec2(f) + 0.5) * 0.5, s1 = ToPyr(Q);\n"
    "    vec2 dS = s1 - s0;\n"
    "    float fLen = max(abs(dS.x), abs(dS.y));\n"
    "    if (fLen < 1.0) return;\n"
    "    vec2 dir = vec2(dS.x >= 0.0 ? 1.0 : -1.0, dS.y >= 0.0 ? 1.0 : -1.0);\n"
    "    vec2 invD = dir / max(abs(dS), vec2(1e-6));\n"
    // Clip the screen-space segment to the viewport.
    "    vec2 lo = pc.view.xy * 0.5, hi = (pc.view.xy + pc.view.zw) * 0.5;\n"
    "    vec2 tEdge = (mix(lo, hi, step(0.0, dS)) - s0) * invD;\n"
    "    float tMax = min(1.0, min(tEdge.x, tEdge.y));\n"
    "    float k0 = 1.0 / P.z, k1 = 1.0 / Q.z, invFar = 1.0 / fFar;\n"
    "    int iLevel = 0, iTop = int(pc.misc.y), iIters = int(pc.misc.x);\n"
    "    float t = 1.0 / fLen;\n"   // one texel along: the water's own texel is not a hit
    "    bool bHit = false;\n"
    "    float tHit = 0.0;\n"
    "    int i = 0;\n"
    "    for (; i < iIters && t < tMax; i++) {\n"
    "        vec2 s = s0 + dS * t;\n"
    "        float fCell = exp2(float(iLevel));\n"
    "        ivec2 lvl = textureSize(uPyr, iLevel);\n"
    "        vec2 c = min(floor((s + dir * 1e-3) / fCell), vec2(lvl - 1));\n"
    "        vec2 tb = ((c + step(0.0, dS)) * fCell - s0) * invD;\n"
    "        float tExit = clamp(min(tb.x, tb.y), t + 1e-6, tMax);\n"
    "        float zA = invFar / mix(k0, k1, t), zB = invFar / mix(k0, k1, tExit);\n"
    "        float zNear = min(zA, zB), zFar = max(zA, zB);\n"
    "        float zMin = texelFetch(uPyr, ivec2(c), iLevel).r;\n"
    "        if (zFar < zMin) {\n"   // all of the ray in this cell is in front of everything in it: skip it, climb
    "            t = tExit;\n"
    "            iLevel = min(iLevel + 1, iTop);\n"
    "        } else if (iLevel > 0) {\n"
    "            iLevel--;\n"
    "        } else {\n"
    // A level-0 cell the ray reaches: checked against the full-precision depth of its 2x2 pixels (the RG16F chain
    // alone is too coarse for grazing rays). A hit if the ray reaches the nearest surface and is not further behind
    // it than the thickness; never the sky.
    "            float zSurf = 2.0;\n"   // the nearest depth of the 2x2 full-resolution pixels, in full precision
    "            ivec2 q = ivec2(c) * 2, qMax = textureSize(uDepth, 0) - 1;\n"
    "            for (int k = 0; k < 4; k++) {\n"
    "                float dk = texelFetch(uDepth, min(q + ivec2(k & 1, k >> 1), qMax), 0).r;\n"
    "                if (dk < 1.0) zSurf = min(zSurf, pc.proj2.y / (dk - pc.proj2.x) * invFar);\n"
    "            }\n"
    "            if (zSurf < 0.9999 && zFar >= zSurf && zNear <= zSurf * (1.0 + pc.misc.z) + 1e-5) {\n"
    "                tHit = clamp((1.0 / (zSurf * fFar) - k0) / (k1 - k0), t, tExit);\n"
    "                bHit = true;\n"
    "                break;\n"
    "            }\n"
    "            t = tExit;\n"
    "        }\n"
    "    }\n"
    "    if (pc.misc.w > 2.5) { outColor = vec4(float(i) / float(iIters), t / tMax, bHit ? 1.0 : 0.0, 1.0); return; }\n"
    "    if (!bHit) return;\n"
    "    vec2 full = (s0 + dS * tHit) * 2.0;\n"
    "    vec2 uvv = (full - pc.view.xy) / pc.view.zw;\n"
    // Fade over the last tenth of the viewport's height toward every edge (the same width left and right on a wide
    // screen), and for rays that turn back toward the camera (they hit the back of what the screen shows).
    "    vec2 e = min(uvv, 1.0 - uvv) * vec2(pc.view.z / pc.view.w, 1.0);\n"
    "    float fEdge = smoothstep(0.0, 0.1, min(e.x, e.y));\n"
    "    float fBack = smoothstep(-0.15, 0.1, R.z);\n"
    "    float a = fEdge * fBack;\n"
    "    vec3 col = texture(uTex, full / pc.size.xy).rgb;\n"
    "    outColor = vec4(col * a, a);\n"
    "}\n";

// Into the reflection texture: texel (x, y) is what the water samples for the screen point (x, 1 - y) of the viewport.
// The hit (un-premultiplied) by its confidence x intensity, blended over the game's reflection.
const char kSsrComposite[] =
    "void main() {\n"
    "    vec2 uv = gl_FragCoord.xy / pc.size.xy;\n"
    "    vec2 full = pc.view.xy + vec2(uv.x, 1.0 - uv.y) * pc.view.zw;\n"
    "    vec4 c = texture(uTex, ((full - pc.view.xy - 0.5) * 0.5 + 0.5) / pc.size.zw);\n"
    "    int iDebug = int(pc.misc.w);\n"
    "    if (iDebug == 1) { outColor = vec4(0.0, 1.0, 1.0, 0.5 * c.a); return; }\n"
    "    if (iDebug == 2) { outColor = vec4(c.a > 1e-3 ? c.rgb / c.a : vec3(0.0), 1.0); return; }\n"
    "    if (iDebug == 3) { outColor = vec4(c.rgb, 1.0); return; }\n"
    "    if (c.a < 1e-3) discard;\n"
    "    outColor = vec4(c.rgb / c.a, min(1.0, c.a * pc.extra.x));\n"
    "}\n";

// Interior water (its reflection is a fixed cube map, not written): over the bound target after the world draw, on
// the pixels whose depth lies on or behind the water plane (interior water writes depth, a little above the cell's
// water height: within 2 units of height counts as on it), the kept hit (un-premultiplied) by its confidence x the
// game's Fresnel term (Schlick, F0 = the water's FresnelAmount, extra.y) x intensity. Debug 1 tints the mask cyan
// (brighter where a ray hit) and, red to yellow by z / plane z, the pixels where the scene lies in front of the plane.
const char kSsrOverlay[] =
    "void main() {\n"
    "    vec2 p = gl_FragCoord.xy;\n"
    "    vec3 D = ViewPos(p, 1.0);\n"
    "    float fDown = dot(D, pc.up.xyz);\n"
    "    if (fDown >= -1e-6) discard;\n"
    "    float zP = pc.up.w / fDown;\n"
    "    if (zP <= pc.proj2.w || zP >= pc.proj2.z * 0.999) discard;\n"
    "    float d = texelFetch(uDepth, ivec2(p), 0).r;\n"
    "    float z = d >= 1.0 ? pc.proj2.z : pc.proj2.y / (d - pc.proj2.x);\n"
    "    float fIn = zP * (1.0 - 2.0 / max(-pc.up.w, 4.0));\n"
    "    if (int(pc.misc.w) == 1 && z < fIn) { outColor = vec4(1.0, clamp(z / zP, 0.0, 1.0), 0.0, 0.6); return; }\n"
    "    if (z < fIn) discard;\n"
    "    vec4 c = texture(uTex, ((p - pc.view.xy - 0.5) * 0.5 + 0.5) / pc.size.zw);\n"
    "    int iDebug = int(pc.misc.w);\n"
    "    if (iDebug == 1) { outColor = vec4(0.0, 1.0, 1.0, c.a > 1e-3 ? 0.7 : 0.35); return; }\n"
    "    if (iDebug == 2) { outColor = vec4(c.a > 1e-3 ? c.rgb / c.a : vec3(0.0), 1.0); return; }\n"
    "    if (iDebug == 3) { outColor = vec4(c.rgb, 1.0); return; }\n"
    "    if (c.a < 1e-3) discard;\n"
    "    float fCos = clamp(-dot(normalize(D), pc.up.xyz), 0.0, 1.0);\n"
    "    float F = pc.extra.y + (1.0 - pc.extra.y) * pow(1.0 - fCos, 5.0);\n"
    "    outColor = vec4(c.rgb / c.a, min(1.0, c.a * F * pc.extra.x));\n"
    "}\n";

// Level 0 of the march's min/max chain: normalised view depth (z / far) of the 2x2 depth texels at (2x, 2y). Push
// constants as the depth pyramid's: a = P22, P32, 1 / far, 0; b = source
// width, height, target width, height.
const char kSsrPyrFirst[] =
    "#version 450\n"
    "layout(local_size_x = 8, local_size_y = 8) in;\n"
    "layout(push_constant) uniform PC { vec4 a; vec4 b; } pc;\n"
    "layout(binding = 0) uniform sampler2D uDepth;\n"
    "layout(binding = 1, rg16f) uniform writeonly image2D uDst;\n"
    "float Lin(ivec2 p) {\n"
    "    p = min(p, ivec2(pc.b.xy) - 1);\n"
    "    return clamp(pc.a.y / (texelFetch(uDepth, p, 0).r - pc.a.x) * pc.a.z, 0.0, 1.0);\n"
    "}\n"
    "void main() {\n"
    "    ivec2 o = ivec2(gl_GlobalInvocationID.xy);\n"
    "    if (any(greaterThanEqual(o, ivec2(pc.b.zw)))) return;\n"
    "    ivec2 s = o * 2;\n"
    "    float z0 = Lin(s), z1 = Lin(s + ivec2(1, 0)), z2 = Lin(s + ivec2(0, 1)), z3 = Lin(s + ivec2(1, 1));\n"
    "    imageStore(uDst, o, vec4(min(min(z0, z1), min(z2, z3)), max(max(z0, z1), max(z2, z3)), 0.0, 0.0));\n"
    "}\n";

}   // namespace

void VulkanDevice::DestroyReflectionPyramid()
{
    if (!m_kSsrPyrViews.empty())
    {
        std::vector<VkImageView> kViews;
        kViews.swap(m_kSsrPyrViews);
        VkDevice hDevice = m_hDevice;
        auto fn = [=]() {
            for (VkImageView h : kViews)
                vkDestroyImageView(hDevice, h, 0);
        };
        if (m_kSsrPyr.lastUse <= m_aCompletedSerial.load())
            fn();
        else
            DeferAnyThread(fn);
    }
    DestroyImage(m_kSsrPyr);
    m_kSsrPyr = GpuImage();
}

bool VulkanDevice::EnsureReflectionPyramid(uint32_t uiWidth, uint32_t uiHeight)
{
    if (m_kSsrPyr.image && m_kSsrPyr.width == uiWidth && m_kSsrPyr.height == uiHeight)
        return true;
    DestroyReflectionPyramid();
    uint32_t uiLevels = 1;   // a full mip chain: level i is max(1, size >> i)
    while ((std::max(uiWidth, uiHeight) >> uiLevels) > 0)
        uiLevels++;
    VkImageCreateInfo kInfo = {VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
    kInfo.imageType = VK_IMAGE_TYPE_2D;
    kInfo.format = VK_FORMAT_R16G16_SFLOAT;
    kInfo.extent = {uiWidth, uiHeight, 1};
    kInfo.mipLevels = uiLevels;
    kInfo.arrayLayers = 1;
    kInfo.samples = VK_SAMPLE_COUNT_1_BIT;
    kInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
    kInfo.usage = VK_IMAGE_USAGE_STORAGE_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
    VmaAllocationCreateInfo kAlloc = {};
    kAlloc.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
    kAlloc.flags = VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT;
    GpuImage& r = m_kSsrPyr;
    if (vmaCreateImage(m_hAllocator, &kInfo, &kAlloc, &r.image, &r.alloc, 0) != VK_SUCCESS)
    {
        r = GpuImage();
        return false;
    }
    r.format = kInfo.format;
    r.aspect = VK_IMAGE_ASPECT_COLOR_BIT;
    r.width = uiWidth;
    r.height = uiHeight;
    r.levels = uiLevels;
    r.usage = kInfo.usage;
    r.viewType = VK_IMAGE_VIEW_TYPE_2D;
    r.layout = VK_IMAGE_LAYOUT_UNDEFINED;
    r.sampledView = CreateView(r, VK_IMAGE_VIEW_TYPE_2D, 0, uiLevels, 0, 1, false, 0);
    NameObject(VK_OBJECT_TYPE_IMAGE, (uint64_t)r.image, "ReflectionDepthChain");
    for (uint32_t i = 0; i < uiLevels; i++)
        m_kSsrPyrViews.push_back(CreateView(r, VK_IMAGE_VIEW_TYPE_2D, i, 1, 0, 1, false, 0));
    return r.sampledView != VK_NULL_HANDLE;
}

void VulkanDevice::DestroyReflectionPass()
{
    for (auto& e : m_kSsrCompositePipes)
        vkDestroyPipeline(m_hDevice, e.second, 0);
    m_kSsrCompositePipes.clear();
    for (auto& e : m_kSsrOverlayPipes)
        vkDestroyPipeline(m_hDevice, e.second, 0);
    m_kSsrOverlayPipes.clear();
    m_uiSsrPendingPresent = ~0ull;
    if (m_hSsrMarchPipe)
        vkDestroyPipeline(m_hDevice, m_hSsrMarchPipe, 0);
    m_hSsrMarchPipe = VK_NULL_HANDLE;
    VkShaderModule* aphPS[3] = {&m_hSsrMarchPS, &m_hSsrCompositePS, &m_hSsrOverlayPS};
    for (VkShaderModule* p : aphPS)
    {
        if (*p)
            vkDestroyShaderModule(m_hDevice, *p, 0);
        *p = VK_NULL_HANDLE;
    }
    if (m_hSsrPipeLayout)
        vkDestroyPipelineLayout(m_hDevice, m_hSsrPipeLayout, 0);
    m_hSsrPipeLayout = VK_NULL_HANDLE;
    if (m_hSsrSetLayout)
        vkDestroyDescriptorSetLayout(m_hDevice, m_hSsrSetLayout, 0);
    m_hSsrSetLayout = VK_NULL_HANDLE;
    VkSampler* aphSamp[2] = {&m_hSsrLinear, &m_hSsrPoint};
    for (VkSampler* p : aphSamp)
    {
        if (*p)
            vkDestroySampler(m_hDevice, *p, 0);
        *p = VK_NULL_HANDLE;
    }
    DestroyImage(m_kSsrImage);
    m_kSsrImage = GpuImage();
    DestroyReflectionPyramid();
    if (m_hSsrPyrFirstPipe)
        vkDestroyPipeline(m_hDevice, m_hSsrPyrFirstPipe, 0);
    m_hSsrPyrFirstPipe = VK_NULL_HANDLE;
    if (m_hSsrPyrPipeLayout)
        vkDestroyPipelineLayout(m_hDevice, m_hSsrPyrPipeLayout, 0);
    m_hSsrPyrPipeLayout = VK_NULL_HANDLE;
    if (m_hSsrPyrSetLayout)
        vkDestroyDescriptorSetLayout(m_hDevice, m_hSsrPyrSetLayout, 0);
    m_hSsrPyrSetLayout = VK_NULL_HANDLE;
}

bool VulkanDevice::EnsureReflectionPass()
{
    if (!m_hSsrSetLayout)
    {
        VkDescriptorSetLayoutBinding akBind[3];
        for (uint32_t i = 0; i < 3; i++)
            akBind[i] = {i, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0};
        VkDescriptorSetLayoutCreateInfo kSet = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
        kSet.flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR;
        kSet.bindingCount = 3;
        kSet.pBindings = akBind;
        if (vkCreateDescriptorSetLayout(m_hDevice, &kSet, 0, &m_hSsrSetLayout) != VK_SUCCESS)
            return false;
    }
    if (!m_hSsrPipeLayout)
    {
        VkPushConstantRange kRange = {VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(SsrPushConstants)};
        VkPipelineLayoutCreateInfo kLayout = {VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        kLayout.setLayoutCount = 1;
        kLayout.pSetLayouts = &m_hSsrSetLayout;
        kLayout.pushConstantRangeCount = 1;
        kLayout.pPushConstantRanges = &kRange;
        if (vkCreatePipelineLayout(m_hDevice, &kLayout, 0, &m_hSsrPipeLayout) != VK_SUCCESS)
            return false;
    }
    VkSampler* aphSamp[2] = {&m_hSsrLinear, &m_hSsrPoint};
    for (int i = 0; i < 2; i++)
    {
        if (*aphSamp[i])
            continue;
        VkSamplerCreateInfo kSamp = {VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
        kSamp.magFilter = kSamp.minFilter = i == 0 ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
        kSamp.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
        kSamp.addressModeU = kSamp.addressModeV = kSamp.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        kSamp.maxLod = i == 0 ? 0.0f : VK_LOD_CLAMP_NONE;
        if (vkCreateSampler(m_hDevice, &kSamp, 0, aphSamp[i]) != VK_SUCCESS)
            return false;
    }
    if (!EnsureAOVertexShader())
        return false;
    struct
    {
        VkShaderModule* ph;
        const char* pBody;
        const char* pName;
    } akPS[3] = {{&m_hSsrMarchPS, kSsrMarch, "ssr_march_ps"}, {&m_hSsrCompositePS, kSsrComposite, "ssr_composite_ps"},
                 {&m_hSsrOverlayPS, kSsrOverlay, "ssr_overlay_ps"}};
    for (auto& e : akPS)
    {
        if (*e.ph)
            continue;
        ShaderModule kMod;
        if (!CompileModule(std::string(kSsrCommon) + e.pBody, true, e.pName, kMod, false))
            return false;
        *e.ph = kMod.module;
    }
    if (!m_hSsrMarchPipe)
        m_hSsrMarchPipe = AOPipeline(m_hSsrMarchPS, VK_FORMAT_R16G16B16A16_SFLOAT, kAOWriteAll, m_hSsrPipeLayout);
    if (!m_hSsrMarchPipe || !EnsurePyramidPass())   // the chain's levels below 0 use the pyramid's down pass
        return false;
    if (!m_hSsrPyrSetLayout)
    {
        VkDescriptorSetLayoutBinding akBind[2] = {
            {0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_COMPUTE_BIT, 0},
            {1, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1, VK_SHADER_STAGE_COMPUTE_BIT, 0},
        };
        VkDescriptorSetLayoutCreateInfo kSet = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
        kSet.flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR;
        kSet.bindingCount = 2;
        kSet.pBindings = akBind;
        if (vkCreateDescriptorSetLayout(m_hDevice, &kSet, 0, &m_hSsrPyrSetLayout) != VK_SUCCESS)
            return false;
    }
    if (!m_hSsrPyrPipeLayout)
    {
        VkPushConstantRange kRange = {VK_SHADER_STAGE_COMPUTE_BIT, 0, 8 * sizeof(float)};
        VkPipelineLayoutCreateInfo kLayout = {VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        kLayout.setLayoutCount = 1;
        kLayout.pSetLayouts = &m_hSsrPyrSetLayout;
        kLayout.pushConstantRangeCount = 1;
        kLayout.pPushConstantRanges = &kRange;
        if (vkCreatePipelineLayout(m_hDevice, &kLayout, 0, &m_hSsrPyrPipeLayout) != VK_SUCCESS)
            return false;
    }
    if (!m_hSsrPyrFirstPipe)
    {
        ShaderModule kMod;
        if (!CompileModule(kSsrPyrFirst, ShaderCompiler::STAGE_COMPUTE, "ssr_chain_first_cs", kMod, false))
            return false;
        VkComputePipelineCreateInfo kInfo = {VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO};
        kInfo.stage = {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, 0, 0, VK_SHADER_STAGE_COMPUTE_BIT,
                       kMod.module, "main"};
        kInfo.layout = m_hSsrPyrPipeLayout;
        VkResult r = vkCreateComputePipelines(m_hDevice, m_hPipelineCache, 1, &kInfo, 0, &m_hSsrPyrFirstPipe);
        vkDestroyShaderModule(m_hDevice, kMod.module, 0);
        if (r != VK_SUCCESS)
        {
            m_hSsrPyrFirstPipe = VK_NULL_HANDLE;
            return false;
        }
    }
    return true;
}

void VulkanDevice::W_ApplyReflections(const ReflectionParams& k)
{
    if (k.iMode == kReflectComposite)
    {
        W_CompositeReflections(k);
        return;
    }
    const bool bWrite = k.iMode == kReflectWrite;
    const float* P = k.afProj;
    if (P[11] == 0.0f || P[10] == 0.0f || P[10] == 1.0f)
    {
        g_pReflectionStatus = "skipped: orthographic camera";
        return;
    }
    // D3D projection: view depth z maps to (z * P22 + P32) / z, so near = -P32 / P22 and far = P32 / (1 - P22).
    const float fNear = -P[14] / P[10], fFar = P[14] / (1.0f - P[10]);

    ProfEffectScope kProf(this, "fx_ssr");
    VkSurfaceObj* pRT = m_apRT[0];
    VkSurfaceObj* pDS = m_pDS;
    TexStorage* pTarget = bWrite ? StorageOf(k.pTarget) : nullptr;
    if (m_bSsrFailed || !pRT || !pDS || !pRT->m_pStorage->hasImage || !pDS->m_pStorage->hasImage ||
        (bWrite && (!pTarget || !pTarget->hasImage || pTarget->attachmentViews.empty())))
        return;
    GpuImage& kColor = pRT->m_pStorage->img;
    GpuImage& kDepth = pDS->m_pStorage->img;
    GpuImage& kRefl = bWrite ? pTarget->img : kColor;   // the march-only mode writes no texture
    if ((bWrite && &kRefl == &kColor) || kColor.samples != 1 || kDepth.samples != 1 || kRefl.samples != 1 ||
        !kDepth.sampledView || !kColor.sampledView)
    {
        g_pReflectionStatus = "skipped: multisampled (MSAA) or unsampleable scene, depth or reflection";
        return;
    }
    uint32_t w = std::min(pRT->Width(), pDS->Width()), h = std::min(pRT->Height(), pDS->Height());
    int32_t iVX = std::max<int32_t>(0, (int32_t)m_kViewport.X), iVY = std::max<int32_t>(0, (int32_t)m_kViewport.Y);
    int32_t iVW = std::min<int32_t>((int32_t)m_kViewport.Width, (int32_t)w - iVX);
    int32_t iVH = std::min<int32_t>((int32_t)m_kViewport.Height, (int32_t)h - iVY);
    if (iVW <= 1 || iVH <= 1)
        return;
    uint32_t uiHW = (uint32_t)(iVW + 1) / 2, uiHH = (uint32_t)(iVH + 1) / 2;
    uint32_t uiPW = (w + 1) / 2, uiPH = (h + 1) / 2;   // the chain covers the depth buffer, as the depth pyramid

    VkPipeline hComposite = VK_NULL_HANDLE;
    bool bOk = EnsureReflectionPass() &&
               EnsurePostImage(m_kSsrImage, uiHW, uiHH, VK_FORMAT_R16G16B16A16_SFLOAT, "ScreenSpaceReflections") &&
               EnsureReflectionPyramid(uiPW, uiPH);
    if (bOk && !bWrite)
        hComposite = m_hSsrMarchPipe;   // no texture write: only the march pipeline is needed
    else if (bOk)
    {
        for (auto& e : m_kSsrCompositePipes)
            if (e.first == (int)kRefl.format)
                hComposite = e.second;
        if (!hComposite)
        {
            hComposite = AOPipeline(m_hSsrCompositePS, kRefl.format, kAOBlend, m_hSsrPipeLayout);
            if (hComposite)
                m_kSsrCompositePipes.push_back(std::make_pair((int)kRefl.format, hComposite));
        }
    }
    if (!hComposite)
    {
        m_bSsrFailed = true;
        Log("Vulkan: screen-space reflections unavailable (pipeline or image creation failed)");
        g_pReflectionStatus = "failed: pipeline or image creation (see log)";
        return;
    }
    VkImageView hReflView = VK_NULL_HANDLE;
    if (bWrite)
    {
        VkImageView& hView = pTarget->attachmentViews[0];
        if (!hView)
            hView = CreateView(kRefl, VK_IMAGE_VIEW_TYPE_2D, 0, 1, 0, 1, false, 0);
        if (!(hReflView = hView))
            return;
    }

    EndRendering();
    VkCommandBuffer hCmd = MainCmd();

    // The depth readable by compute and fragment work (a dependency on its writes, in the sampled layout); the chain
    // written again once earlier reads are done (the first use leaves UNDEFINED); the scene colour sampled.
    VkImageMemoryBarrier2 kBar = {VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2};
    kBar.srcStageMask = VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT;
    kBar.srcAccessMask = VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
    kBar.dstStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    kBar.dstAccessMask = VK_ACCESS_2_SHADER_SAMPLED_READ_BIT;
    kBar.oldLayout = kDepth.layout;
    kBar.newLayout = SampledLayout(kDepth);
    kBar.srcQueueFamilyIndex = kBar.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    kBar.image = kDepth.image;
    kBar.subresourceRange = {kDepth.aspect, 0, VK_REMAINING_MIP_LEVELS, 0, VK_REMAINING_ARRAY_LAYERS};
    VkImageMemoryBarrier2 kChain = {VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2};
    kChain.srcStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    kChain.dstStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    kChain.dstAccessMask = VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT | VK_ACCESS_2_SHADER_STORAGE_READ_BIT;
    kChain.oldLayout = m_kSsrPyr.layout == VK_IMAGE_LAYOUT_GENERAL ? VK_IMAGE_LAYOUT_GENERAL : VK_IMAGE_LAYOUT_UNDEFINED;
    kChain.newLayout = VK_IMAGE_LAYOUT_GENERAL;
    kChain.srcQueueFamilyIndex = kChain.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    kChain.image = m_kSsrPyr.image;
    kChain.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, VK_REMAINING_MIP_LEVELS, 0, 1};
    m_kSsrPyr.layout = VK_IMAGE_LAYOUT_GENERAL;
    VkImageMemoryBarrier2 akBar[2] = {kBar, kChain};
    VkDependencyInfo kDep = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    kDep.imageMemoryBarrierCount = 2;
    kDep.pImageMemoryBarriers = akBar;
    vkCmdPipelineBarrier2(hCmd, &kDep);
    kDepth.layout = SampledLayout(kDepth);
    Transition(hCmd, kColor, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);

    // The march's min chain: level 0 from the depth, then the depth pyramid's down pass.
    {
        VkMemoryBarrier2 kStep = {VK_STRUCTURE_TYPE_MEMORY_BARRIER_2};
        kStep.srcStageMask = kStep.dstStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
        kStep.srcAccessMask = VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT;
        kStep.dstAccessMask = VK_ACCESS_2_SHADER_STORAGE_READ_BIT | VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT;
        VkDependencyInfo kStepDep = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
        kStepDep.memoryBarrierCount = 1;
        kStepDep.pMemoryBarriers = &kStep;
        float afPC[8] = {P[10], P[14], 1.0f / fFar, 0.0f, (float)w, (float)h, (float)uiPW, (float)uiPH};
        vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_COMPUTE, m_hSsrPyrFirstPipe);
        VkDescriptorImageInfo akImg[2] = {{m_hSsrPoint, kDepth.sampledView, SampledLayout(kDepth)},
                                          {VK_NULL_HANDLE, m_kSsrPyrViews[0], VK_IMAGE_LAYOUT_GENERAL}};
        VkWriteDescriptorSet akWrites[2];
        for (uint32_t i = 0; i < 2; i++)
        {
            akWrites[i] = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
            akWrites[i].dstBinding = i;
            akWrites[i].descriptorCount = 1;
            akWrites[i].descriptorType = i == 0 ? VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER : VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
            akWrites[i].pImageInfo = &akImg[i];
        }
        vkCmdPushDescriptorSetKHR(hCmd, VK_PIPELINE_BIND_POINT_COMPUTE, m_hSsrPyrPipeLayout, 0, 2, akWrites);
        vkCmdPushConstants(hCmd, m_hSsrPyrPipeLayout, VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(afPC), afPC);
        vkCmdDispatch(hCmd, (uiPW + 7) / 8, (uiPH + 7) / 8, 1);
        vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_COMPUTE, m_hPyrDownPipe);
        for (uint32_t i = 1; i < m_kSsrPyrViews.size(); i++)
        {
            vkCmdPipelineBarrier2(hCmd, &kStepDep);
            afPC[4] = afPC[6];
            afPC[5] = afPC[7];
            afPC[6] = (float)std::max(1u, uiPW >> i);
            afPC[7] = (float)std::max(1u, uiPH >> i);
            VkDescriptorImageInfo akLvl[2] = {{VK_NULL_HANDLE, m_kSsrPyrViews[i], VK_IMAGE_LAYOUT_GENERAL},
                                              {VK_NULL_HANDLE, m_kSsrPyrViews[i - 1], VK_IMAGE_LAYOUT_GENERAL}};
            VkWriteDescriptorSet akW[2];
            for (uint32_t j = 0; j < 2; j++)
            {
                akW[j] = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
                akW[j].dstBinding = 2 + j;
                akW[j].descriptorCount = 1;
                akW[j].descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
                akW[j].pImageInfo = &akLvl[j];
            }
            vkCmdPushDescriptorSetKHR(hCmd, VK_PIPELINE_BIND_POINT_COMPUTE, m_hPyrPipeLayout, 0, 2, akW);
            vkCmdPushConstants(hCmd, m_hPyrPipeLayout, VK_SHADER_STAGE_COMPUTE_BIT, 0, sizeof(afPC), afPC);
            vkCmdDispatch(hCmd, ((uint32_t)afPC[6] + 7) / 8, ((uint32_t)afPC[7] + 7) / 8, 1);
        }
        VkMemoryBarrier2 kDone = {VK_STRUCTURE_TYPE_MEMORY_BARRIER_2};
        kDone.srcStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
        kDone.srcAccessMask = VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT;
        kDone.dstStageMask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
        kDone.dstAccessMask = VK_ACCESS_2_SHADER_SAMPLED_READ_BIT;
        VkDependencyInfo kDoneDep = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
        kDoneDep.memoryBarrierCount = 1;
        kDoneDep.pMemoryBarriers = &kDone;
        vkCmdPipelineBarrier2(hCmd, &kDoneDep);
    }

    const int iQuality = std::min(std::max(k.iQuality, 1), 3);
    SsrPushConstants kPC = {};
    kPC.afView[0] = (float)iVX;
    kPC.afView[1] = (float)iVY;
    kPC.afView[2] = (float)iVW;
    kPC.afView[3] = (float)iVH;
    kPC.afProj[0] = P[0];
    kPC.afProj[1] = P[5];
    kPC.afProj[2] = P[8];
    kPC.afProj[3] = P[9];
    kPC.afProj2[0] = P[10];
    kPC.afProj2[1] = P[14];
    kPC.afProj2[2] = fFar;
    kPC.afProj2[3] = fNear;
    // World up (0, 0, 1) in view space: row vectors, so the view matrix's third row.
    kPC.afUp[0] = k.afView[8];
    kPC.afUp[1] = k.afView[9];
    kPC.afUp[2] = k.afView[10];
    kPC.afUp[3] = k.fPlaneHeight;
    kPC.afMisc[0] = (float)(32 << (iQuality - 1));
    kPC.afMisc[1] = (float)(m_kSsrPyr.levels - 1);
    kPC.afMisc[2] = 0.03f;
    kPC.afMisc[3] = (float)std::min(std::max(k.iDebug, 0), 3);
    kPC.afSize[0] = (float)kColor.width;
    kPC.afSize[1] = (float)kColor.height;
    kPC.afSize[2] = (float)uiHW;
    kPC.afSize[3] = (float)uiHH;
    kPC.afExtra[0] = std::min(std::max(k.fIntensity, 0.0f), 3.0f);
    kPC.afExtra[1] = std::min(std::max(k.fFresnel, 0.0f), 1.0f);

    // One full-screen triangle into kTarget (rect kArea), sampling hTex (linear), the depth and the chain.
    auto Draw = [&](GpuImage& kTarget, VkImageView hTargetView, VkRect2D kArea, bool bLoad, VkPipeline hPipe,
                    VkImageView hTex) {
        Transition(hCmd, kTarget, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
        kTarget.lastUse = kTarget.lastMainUse = m_uiSerial;
        VkRenderingAttachmentInfo kAtt = {VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
        kAtt.imageView = hTargetView;
        kAtt.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        kAtt.loadOp = bLoad ? VK_ATTACHMENT_LOAD_OP_LOAD : VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        kAtt.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        VkRenderingInfo kPass = {VK_STRUCTURE_TYPE_RENDERING_INFO};
        kPass.renderArea = kArea;
        kPass.layerCount = 1;
        kPass.colorAttachmentCount = 1;
        kPass.pColorAttachments = &kAtt;
        vkCmdBeginRendering(hCmd, &kPass);
        vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, hPipe);
        VkViewport vp = {(float)kArea.offset.x, (float)kArea.offset.y, (float)kArea.extent.width,
                         (float)kArea.extent.height, 0.0f, 1.0f};
        vkCmdSetViewport(hCmd, 0, 1, &vp);
        vkCmdSetScissor(hCmd, 0, 1, &kArea);
        VkDescriptorImageInfo akImg[3] = {{m_hSsrLinear, hTex, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL},
                                          {m_hSsrPoint, kDepth.sampledView, SampledLayout(kDepth)},
                                          {m_hSsrPoint, m_kSsrPyr.sampledView, VK_IMAGE_LAYOUT_GENERAL}};
        VkWriteDescriptorSet akWrite[3];
        for (uint32_t i = 0; i < 3; i++)
        {
            akWrite[i] = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
            akWrite[i].dstBinding = i;
            akWrite[i].descriptorCount = 1;
            akWrite[i].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            akWrite[i].pImageInfo = &akImg[i];
        }
        vkCmdPushDescriptorSetKHR(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, m_hSsrPipeLayout, 0, 3, akWrite);
        vkCmdPushConstants(hCmd, m_hSsrPipeLayout, VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(kPC), &kPC);
        vkCmdDraw(hCmd, 3, 1, 0, 0);
        vkCmdEndRendering(hCmd);
    };

    // March into the half-resolution image.
    kColor.lastUse = kColor.lastMainUse = m_uiSerial;
    Draw(m_kSsrImage, m_kSsrImage.sampledView, {{0, 0}, {uiHW, uiHH}}, false, m_hSsrMarchPipe, kColor.sampledView);
    Transition(hCmd, m_kSsrImage, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    kDepth.lastUse = kDepth.lastMainUse = m_uiSerial;
    m_kSsrPyr.lastUse = m_kSsrPyr.lastMainUse = m_uiSerial;
    static char s_acStatus[112];
    if (bWrite)
    {
        // Write the hits into the reflection texture, which the water samples next.
        kPC.afSize[0] = (float)kRefl.width;
        kPC.afSize[1] = (float)kRefl.height;
        Draw(kRefl, hReflView, {{0, 0}, {kRefl.width, kRefl.height}}, true, hComposite, m_kSsrImage.sampledView);
        Transition(hCmd, kRefl, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        // The chain, built from the opaque depth before the water, is the water's object foam source this frame.
        m_uiWaterChainPresent = m_uiPresents;
        m_afWaterChain[0] = P[10];
        m_afWaterChain[1] = P[14];
        m_afWaterChain[2] = fFar;
        m_bWaterBlockDirty = true;
        snprintf(s_acStatus, sizeof(s_acStatus), "running, %dx%d march, %d iterations, into %dx%d", (int)uiHW,
                 (int)uiHH, (int)kPC.afMisc[0], (int)kRefl.width, (int)kRefl.height);
    }
    else
    {
        // Kept for the composite over the interior water after the world draw (this frame only).
        memcpy(m_afSsrPendingPC, &kPC, sizeof(kPC));
        m_uiSsrPendingPresent = m_uiPresents;
        snprintf(s_acStatus, sizeof(s_acStatus), "running (interior), %dx%d march, %d iterations", (int)uiHW,
                 (int)uiHH, (int)kPC.afMisc[0]);
    }
    g_pReflectionStatus = s_acStatus;

    // The engine's next draw binds its own pipeline, descriptors, buffers and dynamic state again, and begins
    // rendering into its targets again (they return to the attachment layout there).
    m_hBoundPipeline = VK_NULL_HANDLE;
    m_bDynValid = m_bPushValid = m_bVBValid = false;
    m_hBoundUboBuffer = VK_NULL_HANDLE;
    m_hBoundIB = VK_NULL_HANDLE;
    m_bDynDirty = m_bKeyStateDirty = true;
}

void VulkanDevice::W_CompositeReflections(const ReflectionParams& k)
{
    if (m_uiSsrPendingPresent != m_uiPresents || m_bSsrFailed)
        return;   // no interior march this frame
    m_uiSsrPendingPresent = ~0ull;
    ProfEffectScope kProf(this, "fx_ssr");
    VkSurfaceObj* pRT = m_apRT[0];
    VkSurfaceObj* pDS = m_pDS;
    if (!pRT || !pDS || !pRT->m_pStorage->hasImage || !pDS->m_pStorage->hasImage || !m_kSsrImage.image)
        return;
    GpuImage& kColor = pRT->m_pStorage->img;
    GpuImage& kDepth = pDS->m_pStorage->img;
    if (kColor.samples != 1 || kDepth.samples != 1 || !kDepth.sampledView)
        return;
    VkPipeline hPipe = VK_NULL_HANDLE;
    for (auto& e : m_kSsrOverlayPipes)
        if (e.first == (int)kColor.format)
            hPipe = e.second;
    if (!hPipe)
    {
        hPipe = AOPipeline(m_hSsrOverlayPS, kColor.format, kAOBlend, m_hSsrPipeLayout);
        if (!hPipe)
        {
            m_bSsrFailed = true;
            Log("Vulkan: screen-space reflections unavailable (interior composite pipeline creation failed)");
            g_pReflectionStatus = "failed: interior composite pipeline (see log)";
            return;
        }
        m_kSsrOverlayPipes.push_back(std::make_pair((int)kColor.format, hPipe));
    }
    SsrPushConstants kPC;
    memcpy(&kPC, m_afSsrPendingPC, sizeof(kPC));
    kPC.afExtra[0] = std::min(std::max(k.fIntensity, 0.0f), 3.0f);
    kPC.afMisc[3] = (float)std::min(std::max(k.iDebug, 0), 3);
    VkRect2D kView = {{(int32_t)kPC.afView[0], (int32_t)kPC.afView[1]}, {(uint32_t)kPC.afView[2], (uint32_t)kPC.afView[3]}};
    if (kView.offset.x + kView.extent.width > kColor.width || kView.offset.y + kView.extent.height > kColor.height)
        return;

    EndRendering();
    VkCommandBuffer hCmd = MainCmd();
    // The depth (with the water in it now) readable by the fragment shader.
    VkImageMemoryBarrier2 kBar = {VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2};
    kBar.srcStageMask = VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT;
    kBar.srcAccessMask = VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
    kBar.dstStageMask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    kBar.dstAccessMask = VK_ACCESS_2_SHADER_SAMPLED_READ_BIT;
    kBar.oldLayout = kDepth.layout;
    kBar.newLayout = SampledLayout(kDepth);
    kBar.srcQueueFamilyIndex = kBar.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    kBar.image = kDepth.image;
    kBar.subresourceRange = {kDepth.aspect, 0, VK_REMAINING_MIP_LEVELS, 0, VK_REMAINING_ARRAY_LAYERS};
    VkDependencyInfo kDep = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    kDep.imageMemoryBarrierCount = 1;
    kDep.pImageMemoryBarriers = &kBar;
    vkCmdPipelineBarrier2(hCmd, &kDep);
    kDepth.layout = SampledLayout(kDepth);

    Transition(hCmd, kColor, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    kColor.lastUse = kColor.lastMainUse = m_uiSerial;
    VkRenderingAttachmentInfo kAtt = {VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
    kAtt.imageView = pRT->AttachmentView();
    kAtt.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    kAtt.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    kAtt.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    VkRenderingInfo kPass = {VK_STRUCTURE_TYPE_RENDERING_INFO};
    kPass.renderArea = kView;
    kPass.layerCount = 1;
    kPass.colorAttachmentCount = 1;
    kPass.pColorAttachments = &kAtt;
    vkCmdBeginRendering(hCmd, &kPass);
    vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, hPipe);
    VkViewport vp = {(float)kView.offset.x, (float)kView.offset.y, (float)kView.extent.width,
                     (float)kView.extent.height, 0.0f, 1.0f};
    vkCmdSetViewport(hCmd, 0, 1, &vp);
    vkCmdSetScissor(hCmd, 0, 1, &kView);
    VkDescriptorImageInfo akImg[3] = {{m_hSsrLinear, m_kSsrImage.sampledView, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL},
                                      {m_hSsrPoint, kDepth.sampledView, SampledLayout(kDepth)},
                                      {m_hSsrPoint, m_kSsrPyr.sampledView, VK_IMAGE_LAYOUT_GENERAL}};
    VkWriteDescriptorSet akWrite[3];
    for (uint32_t i = 0; i < 3; i++)
    {
        akWrite[i] = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
        akWrite[i].dstBinding = i;
        akWrite[i].descriptorCount = 1;
        akWrite[i].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        akWrite[i].pImageInfo = &akImg[i];
    }
    vkCmdPushDescriptorSetKHR(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, m_hSsrPipeLayout, 0, 3, akWrite);
    vkCmdPushConstants(hCmd, m_hSsrPipeLayout, VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(kPC), &kPC);
    vkCmdDraw(hCmd, 3, 1, 0, 0);
    vkCmdEndRendering(hCmd);
    kDepth.lastUse = kDepth.lastMainUse = m_uiSerial;
    m_kSsrImage.lastUse = m_kSsrImage.lastMainUse = m_uiSerial;
    m_kSsrPyr.lastUse = m_kSsrPyr.lastMainUse = m_uiSerial;

    m_hBoundPipeline = VK_NULL_HANDLE;
    m_bDynValid = m_bPushValid = m_bVBValid = false;
    m_hBoundUboBuffer = VK_NULL_HANDLE;
    m_hBoundIB = VK_NULL_HANDLE;
    m_bDynDirty = m_bKeyStateDirty = true;
}

}   // namespace vk
}   // namespace rhi
