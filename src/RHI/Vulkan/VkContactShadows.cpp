// Vulkan RHI backend: screen-space contact shadows toward the sun.
//
// Runs where the ambient occlusion runs (Main::DrawWorld, once the world is drawn, before the first person pass clears
// the depth). A compute pass marches from every pixel of the world viewport toward the sun through the depth buffer
// and writes a full-size shadow term (1 lit, 0 shadowed); a full-screen triangle then multiplies the target by it,
// scaled by the strength and by how much the surface faces the sun. The engine's bound pipeline, push descriptors and
// dynamic state are invalidated afterwards, so its next draw rebinds everything.
//
// The march is a port of Bend Studio's screen-space shadows (bend_sss_cpu.h and bend_sss_gpu.h, "Inside Bend: Screen
// Space Shadows", https://www.bendstudio.com/blog/inside-bend-screen-space-shadows/):
//
//   Copyright 2023 Sony Interactive Entertainment.
//
//   Licensed under the Apache License, Version 2.0 (the "License");
//   you may not use this file except in compliance with the License.
//   You may obtain a copy of the License at
//
//       http://www.apache.org/licenses/LICENSE-2.0
//
//   Unless required by applicable law or agreed to in writing, software
//   distributed under the License is distributed on an "AS IS" BASIS,
//   WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
//   See the License for the specific language governing permissions and
//   limitations under the License.
//
// Changes from the original: BuildDispatchList and WriteScreenSpaceShadow translated to C++ and GLSL; the depth is
// read with texelFetch and a bounds test against the engine's viewport (far depth outside it) instead of a
// clamp-to-border sampler; the configuration is fixed at IgnoreEdgePixels, UsePrecisionOffset and
// BilinearSamplingOffsetMode off and no early-out; D3D depth (near 0, far 1); the sample count is the length setting.
#include "RHI/Vulkan/VkDevice.h"

#include <algorithm>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <string>

namespace rhi
{
const char* volatile g_pContactShadowStatus = "not run yet";

namespace vk
{

// ---- Bend: the dispatch list (bend_sss_cpu.h) ----------------------------------------------------------------------

namespace
{
const int kWaveSize = 64;

struct CsDispatch
{
    int aiWaveCount[3];
    int aiWaveOffset[2];
};

struct CsDispatchList
{
    float afLight[4];   // light pixel x, y, depth, sign of w
    CsDispatch akDispatch[8];
    int iCount;
};

// afLight: the light's homogeneous clip position (for the sun float4(toward sun, 0) * view-projection, no divide);
// the viewport (aiMin inclusive, aiMax one past) in target pixels.
CsDispatchList BuildDispatchList(const float afLightProj[4], const int aiMin[2], const int aiMax[2], const int aiViewSize[2])
{
    CsDispatchList r = {};
    float fW = afLightProj[3];
    const float fLimit = 0.000002f * (float)kWaveSize;
    if (fW >= 0 && fW < fLimit)
        fW = fLimit;
    else if (fW < 0 && fW > -fLimit)
        fW = -fLimit;
    r.afLight[0] = (float)aiMin[0] + ((afLightProj[0] / fW) * +0.5f + 0.5f) * (float)aiViewSize[0];
    r.afLight[1] = (float)aiMin[1] + ((afLightProj[1] / fW) * -0.5f + 0.5f) * (float)aiViewSize[1];
    r.afLight[2] = afLightProj[3] == 0 ? 0 : (afLightProj[2] / afLightProj[3]);
    r.afLight[3] = afLightProj[3] > 0 ? 1.0f : -1.0f;

    const int aiLight[2] = {(int)(r.afLight[0] + 0.5f), (int)(r.afLight[1] + 0.5f)};
    const int aiBiased[4] = {aiMin[0] - aiLight[0], -(aiMax[1] - aiLight[1]), aiMax[0] - aiLight[0],
                             -(aiMin[1] - aiLight[1])};
    // Four quadrants around the light, each a rectangle with a corner on it, split in two when not square.
    for (int q = 0; q < 4; q++)
    {
        bool bVertical = q == 0 || q == 3;
        const int aiB[4] = {
            std::max(0, ((q & 1) ? aiBiased[0] : -aiBiased[2])) / kWaveSize,
            std::max(0, ((q & 2) ? aiBiased[1] : -aiBiased[3])) / kWaveSize,
            std::max(0, (((q & 1) ? aiBiased[2] : -aiBiased[0]) + kWaveSize * (bVertical ? 1 : 2) - 1)) / kWaveSize,
            std::max(0, (((q & 2) ? aiBiased[3] : -aiBiased[1]) + kWaveSize * (bVertical ? 2 : 1) - 1)) / kWaveSize,
        };
        if ((aiB[2] - aiB[0]) <= 0 || (aiB[3] - aiB[1]) <= 0)
            continue;
        int iBiasX = (q == 2 || q == 3) ? 1 : 0;
        int iBiasY = (q == 1 || q == 3) ? 1 : 0;
        CsDispatch& d = r.akDispatch[r.iCount++];
        d.aiWaveCount[0] = kWaveSize;
        d.aiWaveCount[1] = aiB[2] - aiB[0];
        d.aiWaveCount[2] = aiB[3] - aiB[1];
        d.aiWaveOffset[0] = ((q & 1) ? aiB[0] : -aiB[2]) + iBiasX;
        d.aiWaveOffset[1] = ((q & 2) ? -aiB[3] : aiB[1]) + iBiasY;

        // The far corner of this quadrant: where the diagonal light ray meets the bounds.
        int iAxisDelta = +aiBiased[0] - aiBiased[1];
        if (q == 1)
            iAxisDelta = +aiBiased[2] + aiBiased[1];
        if (q == 2)
            iAxisDelta = -aiBiased[0] - aiBiased[3];
        if (q == 3)
            iAxisDelta = -aiBiased[2] + aiBiased[3];
        iAxisDelta = (iAxisDelta + kWaveSize - 1) / kWaveSize;
        if (iAxisDelta <= 0)
            continue;
        CsDispatch& d2 = r.akDispatch[r.iCount++];
        d2 = d;
        if (q == 0)
        {
            d2.aiWaveCount[2] = std::min(d.aiWaveCount[2], iAxisDelta);
            d.aiWaveCount[2] -= d2.aiWaveCount[2];
            d2.aiWaveOffset[1] = d.aiWaveOffset[1] + d.aiWaveCount[2];
            d2.aiWaveOffset[0]--;
            d2.aiWaveCount[1]++;
        }
        if (q == 1)
        {
            d2.aiWaveCount[1] = std::min(d.aiWaveCount[1], iAxisDelta);
            d.aiWaveCount[1] -= d2.aiWaveCount[1];
            d2.aiWaveOffset[0] = d.aiWaveOffset[0] + d.aiWaveCount[1];
            d2.aiWaveCount[2]++;
        }
        if (q == 2)
        {
            d2.aiWaveCount[1] = std::min(d.aiWaveCount[1], iAxisDelta);
            d.aiWaveCount[1] -= d2.aiWaveCount[1];
            d.aiWaveOffset[0] += d2.aiWaveCount[1];
            d2.aiWaveCount[2]++;
            d2.aiWaveOffset[1]--;
        }
        if (q == 3)
        {
            d2.aiWaveCount[2] = std::min(d.aiWaveCount[2], iAxisDelta);
            d.aiWaveCount[2] -= d2.aiWaveCount[2];
            d.aiWaveOffset[1] += d2.aiWaveCount[2];
            d2.aiWaveCount[1]++;
        }
        // Remove either half when it is empty.
        if (d2.aiWaveCount[1] <= 0 || d2.aiWaveCount[2] <= 0)
            d2 = r.akDispatch[--r.iCount];
        if (d.aiWaveCount[1] <= 0 || d.aiWaveCount[2] <= 0)
            d = r.akDispatch[--r.iCount];
    }
    for (int i = 0; i < r.iCount; i++)
    {
        r.akDispatch[i].aiWaveOffset[0] *= kWaveSize;
        r.akDispatch[i].aiWaveOffset[1] *= kWaveSize;
    }
    return r;
}

// Push constants (112 bytes), shared by the march and the composite.
struct CsPushConstants
{
    float afLight[4];    // Bend's LightCoordinate
    int aiWave[4];       // Bend's WaveOffset, debug mode (1 edge mask, 2 wave index), 0
    int aiBounds[4];     // world viewport, inclusive: lo x, y, hi x, y
    float afPrm[4];      // surface thickness, bilinear threshold, shadow contrast, strength
    float afProj[4];     // P22, P32, strength setting (record pixels), sun shadow record stride (bits; 0: none)
    float afView[4];     // full pixel centre -> view x, y per unit depth: (x, y) * view.xy + view.zw
    float afSun[4];      // toward the sun in view space, 0
};
}  // namespace

// ---- Bend: the march (bend_sss_gpu.h) ------------------------------------------------------------------------------

static const char kCsCommon[] =
    "#version 450\n"
    "layout(push_constant) uniform PC {\n"
    "    vec4 light; ivec4 wave; ivec4 bounds; vec4 prm; vec4 proj; vec4 view; vec4 sun;\n"
    "} pc;\n"
    "layout(set = 0, binding = 0) uniform sampler2D uDepth;\n"
    "layout(set = 0, binding = 2) uniform sampler2D uShadow;\n"
    // Far depth outside the world viewport (Bend's clamp-to-border sampler).
    "float Depth(ivec2 p) {\n"
    "    return any(lessThan(p, pc.bounds.xy)) || any(greaterThan(p, pc.bounds.zw)) ? 1.0 : texelFetch(uDepth, p, 0).r;\n"
    "}\n";

// SAMPLE_COUNT and the storage format qualifier CS_FORMAT are prepended.
static const char kCsMarch[] =
    "#define WAVE_SIZE 64\n"
    "#define FADE_OUT_SAMPLES 8\n"
    "#define READ_COUNT (SAMPLE_COUNT / WAVE_SIZE + 2)\n"
    "layout(local_size_x = WAVE_SIZE) in;\n"
    "layout(set = 0, binding = 1, CS_FORMAT) uniform writeonly image2D uDst;\n"
    "shared float sDepth[READ_COUNT * WAVE_SIZE];\n"
    // ComputeWavefrontExtents: this thread's start pixel, the step to the pixel WAVE_SIZE further along the ray and
    // the distance to the light.
    "void Extents(ivec3 gid, int tid, out vec2 delta, out vec2 pixel, out float dist, out bool xMajor) {\n"
    "    ivec2 xy = gid.yz * WAVE_SIZE + pc.wave.xy;\n"
    "    vec2 lightXY = floor(pc.light.xy) + 0.5;\n"
    "    vec2 lightFrac = pc.light.xy - lightXY;\n"
    "    bool reverse = pc.light.w > 0.0;\n"
    "    ivec2 sxy = sign(xy);\n"
    "    bool horizontal = abs(xy.x + sxy.y) < abs(xy.y - sxy.x);\n"
    "    ivec2 axis = ivec2(horizontal ? sxy.y : 0, horizontal ? 0 : -sxy.x);\n"
    "    xy = axis * gid.x + xy;\n"
    "    vec2 xyf = vec2(xy);\n"
    "    xMajor = abs(xyf.x) > abs(xyf.y);\n"
    "    float major = xMajor ? xyf.x : xyf.y;\n"
    "    float majorStart = abs(major), majorEnd = abs(major) - float(WAVE_SIZE);\n"
    "    float maFrac = xMajor ? lightFrac.x : lightFrac.y;\n"
    "    maFrac = major > 0.0 ? -maFrac : maFrac;\n"
    "    vec2 startXY = xyf + lightXY;\n"
    "    vec2 endXY = mix(pc.light.xy, startXY, (majorEnd + maFrac) / (majorStart + maFrac));\n"
    "    delta = startXY - endXY;\n"
    "    float step = float(tid ^ (reverse ? 0 : (WAVE_SIZE - 1)));\n"
    "    pixel = mix(startXY, endXY, step / float(WAVE_SIZE));\n"
    "    dist = majorStart - step + maFrac;\n"
    "}\n"
    "void main() {\n"
    "    int tid = int(gl_LocalInvocationID.x);\n"
    "    vec2 delta, pixel;\n"
    "    float dist;\n"
    "    bool xMajor;\n"
    "    Extents(ivec3(gl_WorkGroupID), tid, delta, pixel, dist, xMajor);\n"
    "    float sampling[READ_COUNT], shadowing[READ_COUNT], thick[READ_COUNT], sdist[READ_COUNT];\n"
    "    float dir = -pc.light.w;\n"
    "    bool isEdge = false;\n"
    "    ivec2 writeXY = ivec2(floor(pixel));\n"
    "    for (int i = 0; i < READ_COUNT; i++) {\n"
    // Two depths per sample, interpolated on the ray's minor axis unless they differ like an edge.
    "        ivec2 rxy = ivec2(floor(pixel));\n"
    "        float minor = xMajor ? pixel.y : pixel.x;\n"
    "        int b = fract(minor) - 0.5 > 0.0 ? 1 : -1;\n"
    "        vec2 d = vec2(Depth(rxy), Depth(rxy + ivec2(xMajor ? 0 : b, xMajor ? b : 0)));\n"
    "        thick[i] = max(abs(1.0 - d.x), 1e-7);\n"
    "        bool point = abs(d.x - d.y) > thick[i] * pc.prm.y;\n"
    "        if (i == 0) isEdge = point;\n"
    "        sampling[i] = d.x;\n"
    "        shadowing[i] = point ? d.x : d.x + abs(d.x - d.y);\n"
    "        sdist[i] = dist + float(WAVE_SIZE * i) * dir;\n"
    "        pixel += delta * dir;\n"
    "    }\n"
    // Perspective corrected shadowing depths into shared memory: in this space all light rays are parallel.
    "    for (int i = 0; i < READ_COUNT; i++) {\n"
    "        float stored = (shadowing[i] - pc.light.z) / sdist[i];\n"
    "        if (i != 0) stored = sdist[i] > 0.0 ? stored : 1e10;\n"
    "        sDepth[i * WAVE_SIZE + tid] = stored;\n"
    "    }\n"
    "    barrier();\n"
    "    float startDepth = (sampling[0] - pc.light.z) / sdist[0];\n"
    "    int si = tid + 1;\n"
    "    vec4 shadow = vec4(1.0);\n"
    "    float hard = 1.0;\n"
    "    float depthScale = min(sdist[0] + dir, 1.0 / pc.prm.x) * sdist[0] / thick[0];\n"
    "    startDepth = startDepth * depthScale - 1.0;\n"
    "    for (int i = 0; i < HARD_SHADOW_SAMPLES; i++)\n"
    "        hard = min(hard, abs(startDepth - sDepth[si + i] * depthScale));\n"
    "    for (int i = HARD_SHADOW_SAMPLES; i < SAMPLE_COUNT - FADE_OUT_SAMPLES; i++)\n"
    "        shadow[i & 3] = min(shadow[i & 3], abs(startDepth - sDepth[si + i] * depthScale));\n"
    "    for (int i = SAMPLE_COUNT - FADE_OUT_SAMPLES; i < SAMPLE_COUNT; i++) {\n"
    "        float fade = float(i + 1 - (SAMPLE_COUNT - FADE_OUT_SAMPLES)) / float(FADE_OUT_SAMPLES + 1) * 0.75;\n"
    "        shadow[i & 3] = min(shadow[i & 3], abs(startDepth - sDepth[si + i] * depthScale) + fade);\n"
    "    }\n"
    "    shadow = clamp(shadow * pc.prm.z + (1.0 - pc.prm.z), 0.0, 1.0);\n"
    "    hard = clamp(hard * pc.prm.z + (1.0 - pc.prm.z), 0.0, 1.0);\n"
    "    float result = min(hard, dot(shadow, vec4(0.25)));\n"
    "    if (pc.wave.z == 1) result = isEdge ? 1.0 : 0.0;\n"
    "    if (pc.wave.z == 2) result = fract(float(gl_WorkGroupID.x) / float(WAVE_SIZE));\n"
    "    if (all(greaterThanEqual(writeXY, pc.bounds.xy)) && all(lessThanEqual(writeXY, pc.bounds.zw)))\n"
    "        imageStore(uDst, writeXY, vec4(result));\n"
    "}\n";

// Full size: target *= 1 - strength * (1 - shadow) * facing, where facing fades in as the surface turns toward the sun
// (surfaces turned away or grazed get little sunlight to take away). The sky stays exactly 1.
static const char kCsComposite[] =
    "layout(location = 0) out vec4 outColor;\n"
    // The sun shadow receivers' record (VkSunShadows.cpp): on their pixels the term takes only the sun the cascades
    // left (the darker of the two wins, so a contact shadow inside a cascade shadow adds nothing) and the light's
    // exact sun share replaces the estimate.
    "layout(set = 0, binding = 3) uniform usampler2D uRec;\n"   // the receiver tag (g: the sun record)
    "float ViewZ(float d) { return pc.proj.y / (d - pc.proj.x); }\n"
    "vec3 ViewPos(ivec2 p) {\n"
    "    float z = ViewZ(texelFetch(uDepth, p, 0).r);\n"
    "    return vec3(z * ((vec2(p) + 0.5) * pc.view.xy + pc.view.zw), z);\n"
    "}\n"
    "void main() {\n"
    "    ivec2 p = ivec2(gl_FragCoord.xy), lo = pc.bounds.xy, hi = pc.bounds.zw;\n"
    "    float d = texelFetch(uDepth, p, 0).r, m = 1.0;\n"
    "    if (d < 0.999999) {\n"
    // A depth-aware 3x3 average of the term: single-pixel hits from the hard samples (speckle on faces and other
    // small curved shapes) soften, edges across depth stay.
    "        float z0 = ViewZ(d), s = 0.0, ws = 0.0;\n"
    "        for (int y = -1; y <= 1; y++)\n"
    "            for (int x = -1; x <= 1; x++) {\n"
    "                ivec2 q = clamp(p + ivec2(x, y), lo, hi);\n"
    "                float w = max(0.0, 1.0 - abs(ViewZ(texelFetch(uDepth, q, 0).r) - z0) / (0.02 * z0));\n"
    "                s += texelFetch(uShadow, q, 0).r * w;\n"
    "                ws += w;\n"
    "            }\n"
    "        s /= max(ws, 1e-4);\n"
    "        if (s < 1.0) {\n"
    // The normal from the neighbour on the flatter side, so silhouettes do not bend it.
    "            vec3 P = ViewPos(p);\n"
    "            vec3 pr = ViewPos(min(p + ivec2(1, 0), hi)), pl = ViewPos(max(p - ivec2(1, 0), lo));\n"
    "            vec3 pd = ViewPos(min(p + ivec2(0, 1), hi)), pu = ViewPos(max(p - ivec2(0, 1), lo));\n"
    "            vec3 dx = abs(pr.z - P.z) < abs(P.z - pl.z) ? pr - P : P - pl;\n"
    "            vec3 dy = abs(pd.z - P.z) < abs(P.z - pu.z) ? pd - P : P - pu;\n"
    "            vec3 N = normalize(cross(dx, dy));\n"
    "            if (dot(N, P) > 0.0) N = -N;\n"
    "            float facing = smoothstep(0.1, 0.35, dot(N, pc.sun.xyz));\n"
    "            m = 1.0 - pc.prm.w * facing * (1.0 - s);\n"
    "            uint stride = floatBitsToUint(pc.proj.w);\n"
    "            if (stride > 0u) {\n"
    "                uint r = texelFetch(uRec, p, 0).g;\n"
    "                float zr = unpackHalf2x16(r >> 16).x;\n"
    "                if (r != 0xFFFFFFFFu && abs(zr - z0) <= 0.004 * z0) {\n"
    "                    float vis = float((r >> 8) & 255u) / 255.0, share = float(r & 255u) / 255.0;\n"
    "                    m = 1.0 - pc.proj.z * share * max(0.0, 1.0 - s / max(vis, 1e-3));\n"
    "                }\n"
    "            }\n"
    "        }\n"
    "    }\n"
    "    outColor = vec4(m, m, m, 1.0);\n"
    "}\n";

// Bend's recommended starting values; the bilinear threshold scales with the thickness (bend_sss_cpu.h notes).
static const float kCsContrast = 4.0f;
static const float kCsBilinearPerThickness = 4.0f;

void VulkanDevice::DestroyContactShadowPass()
{
    for (auto& e : m_kCsMarch)
        vkDestroyPipeline(m_hDevice, e.second, 0);
    m_kCsMarch.clear();
    for (auto& e : m_kCsComposite)
        vkDestroyPipeline(m_hDevice, e.second, 0);
    m_kCsComposite.clear();
    if (m_hCsCompositePS)
        vkDestroyShaderModule(m_hDevice, m_hCsCompositePS, 0);
    m_hCsCompositePS = VK_NULL_HANDLE;
    if (m_hCsPipeLayout)
        vkDestroyPipelineLayout(m_hDevice, m_hCsPipeLayout, 0);
    m_hCsPipeLayout = VK_NULL_HANDLE;
    if (m_hCsSetLayout)
        vkDestroyDescriptorSetLayout(m_hDevice, m_hCsSetLayout, 0);
    m_hCsSetLayout = VK_NULL_HANDLE;
    if (m_hCsSampler)
        vkDestroySampler(m_hDevice, m_hCsSampler, 0);
    m_hCsSampler = VK_NULL_HANDLE;
    DestroyImage(m_kCsImage);
}

bool VulkanDevice::EnsureContactShadowPass()
{
    if (!m_hCsSetLayout)
    {
        const VkShaderStageFlags eBoth = VK_SHADER_STAGE_COMPUTE_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
        VkDescriptorSetLayoutBinding akBind[4] = {
            {0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, eBoth, 0},
            {1, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1, VK_SHADER_STAGE_COMPUTE_BIT, 0},
            {2, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0},
            {3, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0},
        };
        VkDescriptorSetLayoutCreateInfo kSet = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
        kSet.flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR;
        kSet.bindingCount = 4;
        kSet.pBindings = akBind;
        if (vkCreateDescriptorSetLayout(m_hDevice, &kSet, 0, &m_hCsSetLayout) != VK_SUCCESS)
            return false;
    }
    if (!m_hCsPipeLayout)
    {
        VkPushConstantRange kRange = {VK_SHADER_STAGE_COMPUTE_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 0,
                                      sizeof(CsPushConstants)};
        VkPipelineLayoutCreateInfo kLayout = {VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        kLayout.setLayoutCount = 1;
        kLayout.pSetLayouts = &m_hCsSetLayout;
        kLayout.pushConstantRangeCount = 1;
        kLayout.pPushConstantRanges = &kRange;
        if (vkCreatePipelineLayout(m_hDevice, &kLayout, 0, &m_hCsPipeLayout) != VK_SUCCESS)
            return false;
    }
    if (!m_hCsSampler)
    {
        VkSamplerCreateInfo kSamp = {VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
        kSamp.magFilter = kSamp.minFilter = VK_FILTER_NEAREST;
        kSamp.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
        kSamp.addressModeU = kSamp.addressModeV = kSamp.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        if (vkCreateSampler(m_hDevice, &kSamp, 0, &m_hCsSampler) != VK_SUCCESS)
            return false;
    }
    if (!EnsureAOVertexShader())
        return false;
    if (!m_hCsCompositePS)
    {
        ShaderModule kMod;
        if (!CompileModule(std::string(kCsCommon) + kCsComposite, true, "contact_shadow_ps", kMod, false))
            return false;
        m_hCsCompositePS = kMod.module;
    }
    return true;
}

VkPipeline VulkanDevice::ContactShadowMarch(int iSamples)
{
    for (auto& e : m_kCsMarch)
        if (e.first == iSamples)
            return e.second;
    char acDefs[96];
    snprintf(acDefs, sizeof(acDefs), "#define SAMPLE_COUNT %d\n#define CS_FORMAT %s\n#define HARD_SHADOW_SAMPLES 4\n", iSamples,
             m_kCsImage.format == VK_FORMAT_R8_UNORM ? "r8" : "r16f");
    std::string kSrc = kCsCommon;
    kSrc.insert(kSrc.find('\n') + 1, acDefs);   // after #version
    kSrc += kCsMarch;
    ShaderModule kMod;
    if (!CompileModule(kSrc, ShaderCompiler::STAGE_COMPUTE, "contact_shadow_cs", kMod, false))
        return VK_NULL_HANDLE;
    VkComputePipelineCreateInfo kInfo = {VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO};
    kInfo.stage = {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, 0, 0, VK_SHADER_STAGE_COMPUTE_BIT, kMod.module,
                   "main"};
    kInfo.layout = m_hCsPipeLayout;
    VkPipeline hPipe = VK_NULL_HANDLE;
    VkResult r = vkCreateComputePipelines(m_hDevice, m_hPipelineCache, 1, &kInfo, 0, &hPipe);
    vkDestroyShaderModule(m_hDevice, kMod.module, 0);
    if (r != VK_SUCCESS)
        return VK_NULL_HANDLE;
    m_kCsMarch.push_back(std::make_pair(iSamples, hPipe));
    return hPipe;
}

void VulkanDevice::W_ApplyContactShadows(const ContactShadowParams& k)
{
    ProfEffectScope kProf(this, "fx_cs");
    VkSurfaceObj* pRT = m_apRT[0];
    VkSurfaceObj* pDS = m_pDS;
    if (m_bCsFailed || !pRT || !pDS || !pRT->m_pStorage->hasImage || !pDS->m_pStorage->hasImage)
        return;
    GpuImage& kColor = pRT->m_pStorage->img;
    GpuImage& kDepth = pDS->m_pStorage->img;
    if (kColor.samples != 1 || kDepth.samples != 1 || !kDepth.sampledView)
    {
        static int s_iLogged;
        if (!s_iLogged++)
            Log("Vulkan: contact shadows skipped: multisampled or unsampleable target");
        g_pContactShadowStatus = "skipped: multisampled (MSAA) or unsampleable depth";
        return;
    }
    const FrameParams& f = m_kFrameParams;
    if (!m_bHaveFrameParams || f.afProj[11] == 0.0f || f.afProj[0] == 0.0f || f.afProj[5] == 0.0f)
    {
        g_pContactShadowStatus = "skipped: no frame data or orthographic camera";
        return;
    }
    uint32_t w = std::min(pRT->Width(), pDS->Width()), h = std::min(pRT->Height(), pDS->Height());
    int32_t iVX = std::max<int32_t>(0, (int32_t)m_kViewport.X), iVY = std::max<int32_t>(0, (int32_t)m_kViewport.Y);
    int32_t iVW = std::min<int32_t>((int32_t)m_kViewport.Width, (int32_t)w - iVX);
    int32_t iVH = std::min<int32_t>((int32_t)m_kViewport.Height, (int32_t)h - iVY);
    if (iVW <= 0 || iVH <= 0)
        return;

    // The shadow term's image: R8 where it can be a storage image, else R16F.
    if (!m_kCsImage.image || m_kCsImage.width != w || m_kCsImage.height != h)
    {
        DestroyImage(m_kCsImage);
        VkFormatProperties kProps = {};
        vkGetPhysicalDeviceFormatProperties(m_hPhysical, VK_FORMAT_R8_UNORM, &kProps);
        VkImageCreateInfo kInfo = {VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
        kInfo.imageType = VK_IMAGE_TYPE_2D;
        kInfo.format = (kProps.optimalTilingFeatures & VK_FORMAT_FEATURE_STORAGE_IMAGE_BIT) ? VK_FORMAT_R8_UNORM
                                                                                            : VK_FORMAT_R16_SFLOAT;
        kInfo.extent = {w, h, 1};
        kInfo.mipLevels = kInfo.arrayLayers = 1;
        kInfo.samples = VK_SAMPLE_COUNT_1_BIT;
        kInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
        kInfo.usage = VK_IMAGE_USAGE_STORAGE_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
        VmaAllocationCreateInfo kAlloc = {};
        kAlloc.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
        kAlloc.flags = VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT;
        GpuImage& r = m_kCsImage;
        if (vmaCreateImage(m_hAllocator, &kInfo, &kAlloc, &r.image, &r.alloc, 0) == VK_SUCCESS)
        {
            r.format = kInfo.format;
            r.aspect = VK_IMAGE_ASPECT_COLOR_BIT;
            r.width = w;
            r.height = h;
            r.usage = kInfo.usage;
            r.viewType = VK_IMAGE_VIEW_TYPE_2D;
            r.layout = VK_IMAGE_LAYOUT_UNDEFINED;
            r.sampledView = CreateView(r, VK_IMAGE_VIEW_TYPE_2D, 0, 1, 0, 1, false, 0);
            NameObject(VK_OBJECT_TYPE_IMAGE, (uint64_t)r.image, "Contact shadows");
            Log("Vulkan: contact shadow image %ux%u (%s)", w, h, r.format == VK_FORMAT_R8_UNORM ? "R8" : "R16F");
        }
        else
            r = GpuImage();
    }
    int iSamples = std::min(std::max(k.iLength, 16), 124);
    VkPipeline hMarch = VK_NULL_HANDLE, hComposite = VK_NULL_HANDLE;
    if (m_kCsImage.image && EnsureContactShadowPass())
    {
        hMarch = ContactShadowMarch(iSamples);
        uint64_t uiKey = ((uint64_t)kColor.format << 1) | (k.bDebug ? 0 : 1);
        for (auto& e : m_kCsComposite)
            if (e.first == uiKey)
                hComposite = e.second;
        if (!hComposite)
        {
            hComposite = AOPipeline(m_hCsCompositePS, kColor.format, !k.bDebug, m_hCsPipeLayout);
            if (hComposite)
                m_kCsComposite.push_back(std::make_pair(uiKey, hComposite));
        }
    }
    if (!hMarch || !hComposite)
    {
        m_bCsFailed = true;
        Log("Vulkan: contact shadows unavailable (pipeline or image creation failed)");
        g_pContactShadowStatus = "failed: pipeline or image creation (see log)";
        return;
    }

    EndRendering();
    VkCommandBuffer hCmd = MainCmd();

    // The sun's clip position (a direction: w = 0 in the row-vector product) and the dispatch list over the viewport.
    const float* M = f.afViewProj;
    float afLight[4];
    for (int j = 0; j < 4; j++)
        afLight[j] = f.afSunDir[0] * M[j] + f.afSunDir[1] * M[4 + j] + f.afSunDir[2] * M[8 + j];
    const int aiMin[2] = {iVX, iVY}, aiMax[2] = {iVX + iVW, iVY + iVH}, aiSize[2] = {iVW, iVH};
    CsDispatchList kList = BuildDispatchList(afLight, aiMin, aiMax, aiSize);

    CsPushConstants kPC = {};
    memcpy(kPC.afLight, kList.afLight, sizeof(kPC.afLight));
    kPC.aiWave[2] = 0;
    kPC.aiBounds[0] = iVX;
    kPC.aiBounds[1] = iVY;
    kPC.aiBounds[2] = iVX + iVW - 1;
    kPC.aiBounds[3] = iVY + iVH - 1;
    float fThick = std::max(k.fThickness, 1e-5f);
    kPC.afPrm[0] = fThick;
    kPC.afPrm[1] = fThick * kCsBilinearPerThickness;
    kPC.afPrm[2] = kCsContrast;
    kPC.afPrm[3] = k.bDebug ? 1.0f : k.fStrength;
    const float P00 = f.afProj[0], P11 = f.afProj[5], P20 = f.afProj[8], P21 = f.afProj[9];
    kPC.afProj[0] = f.afProj[10];
    kPC.afProj[1] = f.afProj[14];
    // The sun shadow receivers' record, when they wrote it this frame and it covers the target.
    bool bRecord = m_bSunRecord && m_kRecvTag.image && m_uiSunRecordPresent == m_uiPresents &&
                   m_kRecvTag.width >= w && m_kRecvTag.height >= h && !k.bDebug;
    uint32_t uiStride = bRecord ? m_kRecvTag.width : 0;
    kPC.afProj[2] = k.fSetting;
    memcpy(&kPC.afProj[3], &uiStride, sizeof(uiStride));
    bool bTag = RecvTagReadable(hCmd);   // binding 3 holds the tag (1x1 before any receiver used it)
    // ndc = ((p - v.xy) / v.zw * 2 - 1) with y flipped; view = (ndc - P2x) / Pxx, per unit depth
    kPC.afView[0] = 2.0f / ((float)iVW * P00);
    kPC.afView[1] = -2.0f / ((float)iVH * P11);
    kPC.afView[2] = (-1.0f - 2.0f * (float)iVX / (float)iVW - P20) / P00;
    kPC.afView[3] = (1.0f + 2.0f * (float)iVY / (float)iVH - P21) / P11;
    // Toward the sun in view space (the view matrix's rotation, row vectors).
    const float* V = f.afView;
    float afSunV[3], fLen = 0.0f;
    for (int j = 0; j < 3; j++)
    {
        afSunV[j] = f.afSunDir[0] * V[j] + f.afSunDir[1] * V[4 + j] + f.afSunDir[2] * V[8 + j];
        fLen += afSunV[j] * afSunV[j];
    }
    fLen = fLen > 0.0f ? 1.0f / sqrtf(fLen) : 0.0f;
    for (int j = 0; j < 3; j++)
        kPC.afSun[j] = afSunV[j] * fLen;
    const VkShaderStageFlags eBoth = VK_SHADER_STAGE_COMPUTE_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;

    // The depth buffer readable by compute and fragment shaders (an execution and memory dependency on its writes even
    // when it already is in its sampled layout); the shadow image: earlier reads done, contents discarded.
    VkImageMemoryBarrier2 akBar[2];
    akBar[0] = {VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2};
    akBar[0].srcStageMask = VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT;
    akBar[0].srcAccessMask = VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
    akBar[0].dstStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    akBar[0].dstAccessMask = VK_ACCESS_2_SHADER_SAMPLED_READ_BIT;
    akBar[0].oldLayout = kDepth.layout;
    akBar[0].newLayout = SampledLayout(kDepth);
    akBar[0].srcQueueFamilyIndex = akBar[0].dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    akBar[0].image = kDepth.image;
    akBar[0].subresourceRange = {kDepth.aspect, 0, VK_REMAINING_MIP_LEVELS, 0, VK_REMAINING_ARRAY_LAYERS};
    akBar[1] = {VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2};
    akBar[1].srcStageMask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    akBar[1].dstStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    akBar[1].dstAccessMask = VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT;
    akBar[1].oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
    akBar[1].newLayout = VK_IMAGE_LAYOUT_GENERAL;
    akBar[1].srcQueueFamilyIndex = akBar[1].dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    akBar[1].image = m_kCsImage.image;
    akBar[1].subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
    VkDependencyInfo kDep = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    kDep.imageMemoryBarrierCount = 2;
    kDep.pImageMemoryBarriers = akBar;
    vkCmdPipelineBarrier2(hCmd, &kDep);
    kDepth.layout = SampledLayout(kDepth);
    m_kCsImage.layout = VK_IMAGE_LAYOUT_GENERAL;

    // Bindings: 0 depth, 1 the shadow term (compute writes), 2 the shadow term (composite reads).
    auto Push = [&](VkPipelineBindPoint eBind, bool bCompute) {
        VkDescriptorImageInfo akImg[3] = {{m_hCsSampler, kDepth.sampledView, SampledLayout(kDepth)},
                                          {VK_NULL_HANDLE, m_kCsImage.sampledView, VK_IMAGE_LAYOUT_GENERAL},
                                          {m_hCsSampler, m_kCsImage.sampledView, VK_IMAGE_LAYOUT_GENERAL}};
        VkWriteDescriptorSet akWrites[3];
        for (uint32_t i = 0; i < 2; i++)
        {
            uint32_t b = i == 0 ? 0 : (bCompute ? 1 : 2);
            VkWriteDescriptorSet& wr = akWrites[i];
            wr = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
            wr.dstBinding = b;
            wr.descriptorCount = 1;
            wr.descriptorType = b == 1 ? VK_DESCRIPTOR_TYPE_STORAGE_IMAGE : VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            wr.pImageInfo = &akImg[b];
        }
        uint32_t n = 2;
        VkDescriptorImageInfo kRec = {m_hCsSampler, m_kRecvTag.sampledView, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL};
        if (!bCompute && bTag)
        {
            VkWriteDescriptorSet& wr = akWrites[n++];
            wr = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
            wr.dstBinding = 3;
            wr.descriptorCount = 1;
            wr.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            wr.pImageInfo = &kRec;
        }
        vkCmdPushDescriptorSetKHR(hCmd, eBind, m_hCsPipeLayout, 0, n, akWrites);
    };

    // The dispatches write disjoint pixels: no barrier between them (bend_sss_cpu.h).
    vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_COMPUTE, hMarch);
    Push(VK_PIPELINE_BIND_POINT_COMPUTE, true);
    for (int i = 0; i < kList.iCount; i++)
    {
        const CsDispatch& d = kList.akDispatch[i];
        kPC.aiWave[0] = d.aiWaveOffset[0];
        kPC.aiWave[1] = d.aiWaveOffset[1];
        vkCmdPushConstants(hCmd, m_hCsPipeLayout, eBoth, 0, sizeof(kPC), &kPC);
        vkCmdDispatch(hCmd, (uint32_t)d.aiWaveCount[0], (uint32_t)d.aiWaveCount[1], (uint32_t)d.aiWaveCount[2]);
    }

    // The shadow term readable by the composite; the compute depth reads chained to the fragment stages the engine's
    // next depth transition waits on.
    VkMemoryBarrier2 kDone = {VK_STRUCTURE_TYPE_MEMORY_BARRIER_2};
    kDone.srcStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    kDone.srcAccessMask = VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT;
    kDone.dstStageMask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT |
                         VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT;
    kDone.dstAccessMask = VK_ACCESS_2_SHADER_SAMPLED_READ_BIT;
    // The receivers' record writes (fragment atomics in the world draw) visible to the composite.
    VkMemoryBarrier2 akDone[2] = {kDone, {VK_STRUCTURE_TYPE_MEMORY_BARRIER_2}};
    akDone[1].srcStageMask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    akDone[1].srcAccessMask = VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT;
    akDone[1].dstStageMask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    akDone[1].dstAccessMask = VK_ACCESS_2_SHADER_STORAGE_READ_BIT;
    VkDependencyInfo kDoneDep = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    kDoneDep.memoryBarrierCount = 2;
    kDoneDep.pMemoryBarriers = akDone;
    vkCmdPipelineBarrier2(hCmd, &kDoneDep);

    Transition(hCmd, kColor, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    VkRect2D kView = {{iVX, iVY}, {(uint32_t)iVW, (uint32_t)iVH}};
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
    vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, hComposite);
    VkViewport vp = {(float)iVX, (float)iVY, (float)iVW, (float)iVH, 0.0f, 1.0f};
    vkCmdSetViewport(hCmd, 0, 1, &vp);
    vkCmdSetScissor(hCmd, 0, 1, &kView);
    Push(VK_PIPELINE_BIND_POINT_GRAPHICS, false);
    vkCmdPushConstants(hCmd, m_hCsPipeLayout, eBoth, 0, sizeof(kPC), &kPC);
    vkCmdDraw(hCmd, 3, 1, 0, 0);
    vkCmdEndRendering(hCmd);

    kColor.lastUse = kColor.lastMainUse = m_uiSerial;
    kDepth.lastUse = kDepth.lastMainUse = m_uiSerial;
    m_kCsImage.lastUse = m_kCsImage.lastMainUse = m_uiSerial;
    g_pContactShadowStatus = k.bDebug ? "running (debug view)" : "running";

    // The engine's next draw binds its own pipeline, descriptors, buffers and dynamic state again.
    m_hBoundPipeline = VK_NULL_HANDLE;
    m_bDynValid = m_bPushValid = m_bVBValid = false;
    m_hBoundUboBuffer = VK_NULL_HANDLE;
    m_hBoundIB = VK_NULL_HANDLE;
    m_bDynDirty = m_bKeyStateDirty = true;
}

}  // namespace vk
}  // namespace rhi
