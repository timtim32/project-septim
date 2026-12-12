// Replacement shaders: hand-written GLSL for known original shaders, used instead of the translated D3D9 bytecode.
//
// The registry below lists original shaders by the FNV-1a hash of their bytecode (as in the VkShaderCache names), the
// replacement class they belong to, the defines that select their permutation of the class source, and the interface
// the source expects (samplers and float constant registers). When BuildShader has translated a listed shader, the
// replacement is the same GLSL with the translated shader_main() swapped for the class source: every declaration
// (constant blocks, samplers, varyings, outputs, fog and alpha test) comes from the original's translation, so the
// replacement links and binds exactly like the original. A shader whose interface differs from the entry (a mod's
// package with the same name but other code has another hash and is simply not listed) keeps its translation, and
// the reason is logged once.
//
// Each module carries its replacement (repl) and, where fragment atomics exist, a comparison module (cmp) that runs
// the original and the replacement on the same inputs, counts how much they differ in a storage buffer and shows the
// original. SetReplacementShaders picks per class which one draws; the pipelines differ by module, so switching is
// immediate. Replacement modules are registered by GLSL hash like the originals, so the pipeline manifest records
// and prewarms them; comparison modules are not recorded.

#include "RHI/Vulkan/VkDevice.h"

#include <algorithm>
#include <atomic>
#include <string.h>
#include <string>

namespace rhi
{

ReplacementStatus g_kReplacementStatus = {};

namespace vk
{

namespace
{

struct ReplacementEntry
{
    uint64_t uiCode;     // FNV-1a 64 of the original bytecode
    bool bPixel;
    uint8_t uiClass;     // ReplacementClass
    const char* pName;   // package entry, for the log
    const char* pDefines;
    uint32_t uiSamplers; // the original's sampler mask the source expects
    uint32_t uiConsts;   // the original's float constant count the source expects
};

// ShadowLightShader exterior first pass, pixel stage (package 013, ps_2_x). One source for the family; the defines
// select the permutation as the original HLSL did. Inputs, all from the original vertex shaders:
//   t0.xy  base and normal map coordinates          t1.xyz  sun direction in tangent space
//   t2.xyz point light direction (POINT_LIGHT)      t3.xyz  half vector (SPECULAR)
//   t4     attenuation map coordinates, xy and zw (POINT_LIGHT)
//   t7     shadow map (xy) and shadow mask (zw) coordinates (SHADOW_MAP); fade (x, FADE_NOISE)
//   v0     vertex colour                             v1      fog colour (rgb) and fog amount (w)
// Constants: c1 AmbientColor (a = material alpha), c2 PSLightColor (sun), c3 the point light's colour, c6
// EmittanceColor, c7 Toggles (x > 0: vertex colours, y > 0: fog in the shader, z: specular power). Samplers: s0
// BaseMap, s1 NormalMap (a = gloss), s4 GlowMap, s5 AttenuationMap, s6 ShadowMap, s7 ShadowMaskMap.
// Defines:
//   SUN_SCALE    the sun is scaled by this constant (0.85 in SLS2006)
//   SHADOW_MAP   the sun is scaled by mask * (shadow - 1) + 1 (the canopy and actor shadow maps)
//   GLOW         the glow map times EmittanceColor adds to the ambient
//   POINT_LIGHT  one point light, attenuated by two lookups of the attenuation map
//   SPECULAR     specular from the half vector and the normal map's gloss, shadowed with the sun
//   FADE_NOISE   no vertex colours; discarded where t7.x > 0.1, darkened by a noise lookup of s6 at t0 * 20
// Every expression keeps the original's order of additions and multiply-adds, so both compile alike.
const char kSlsExteriorPS[] = R"glsl(
#define AmbientColor psc.c[1]
#define PSLightColor psc.c[2]
#define PointColor psc.c[3]
#define EmittanceColor psc.c[6]
#define Toggles psc.c[7]

vec3 sls_normalize(vec3 v) {
    return v * min(inversesqrt(dot(v, v)), 3.402823466e+38);
}

// p * q, fogged in the shader when Toggles.y > 0 in the originals' shape: w * (fog - p * q) + p * q.
vec3 sls_fog(vec3 p, vec3 q) {
    vec3 lit = p * q;
    vec3 fogged = v1.w * (p * -q + v1.rgb) + lit;
    return Toggles.y > 0.0 ? fogged : lit;
}

vec4 repl_main() {
#ifdef FADE_NOISE
    if (-(t7.x + -0.1) < 0.0) d3d_killed = true;
    float noise = texture(s6, t0.xy * 20.0).x;
#endif
    vec4 nmap = texture(s1, t0.xy);
    vec4 base = texture(s0, t0.xy);
    vec3 n = sls_normalize(nmap.xyz * 2.0 - 1.0);
#ifdef SPECULAR
    float ndl = dot(n, t1.xyz);
    float spec = nmap.a * d3d_pow(clamp(dot(n, sls_normalize(t3.xyz)), 0.0, 1.0), Toggles.z);
    float edge = spec * max(ndl + 0.5, -0.0);
    vec3 specular = clamp((-ndl + 0.2 >= 0.0 ? edge : spec) * PSLightColor.rgb, 0.0, 1.0);
    vec3 sun = clamp(ndl, 0.0, 1.0) * PSLightColor.rgb;
#else
    vec3 sun = PSLightColor.rgb * clamp(dot(n, t1.xyz), 0.0, 1.0);
#endif
#ifdef SUN_SCALE
    sun *= SUN_SCALE;
#endif
#ifdef SHADOW_MAP
    vec3 shadow = texture(s7, t7.zw).x * (texture(s6, t7.xy).rgb - 1.0) + 1.0;
    sun *= shadow;
#endif
#ifdef SPECULAR
#ifdef SHADOW_MAP
    specular *= shadow;
#endif
#endif
#ifdef GLOW
    vec3 ambient = EmittanceColor.rgb * texture(s4, t0.xy).rgb + AmbientColor.rgb;
#else
    vec3 ambient = AmbientColor.rgb;
#endif
#ifdef POINT_LIGHT
    float atten = clamp(-texture(s5, t4.zw).x + (-texture(s5, t4.xy).x + 1.0), 0.0, 1.0);
    vec3 point = atten * (clamp(dot(n, sls_normalize(t2.xyz)), 0.0, 1.0) * PointColor.rgb);
    vec3 light = max((sun + point) + ambient, 0.0);
#elif defined(SPECULAR)
    vec3 light = max(sun + ambient, -0.0);
#else
    vec3 light = max(sun + ambient, 0.0);
#endif
#ifdef FADE_NOISE
    vec3 color = sls_fog(base.rgb * light, vec3(noise * 0.5 + 0.5));
#else
    vec3 albedo = Toggles.x > 0.0 ? base.rgb * v0.rgb : base.rgb;
#ifdef SPECULAR
    vec3 lit = light * albedo + specular;
    vec3 color = Toggles.y > 0.0 ? mix(lit, v1.rgb, v1.www) : lit;
#else
    vec3 color = sls_fog(light, albedo);
#endif
#endif
    return vec4(color, base.a * AmbientColor.a);
}
)glsl";

const ReplacementEntry kEntries[] = {
    {0x1730d4b5ddbc93daull, true, kReplaceSLS, "SLS2000.pso", "", 0x03, 8},
    {0x4dd74cbc15f69576ull, true, kReplaceSLS, "SLS2001.pso", "FADE_NOISE", 0x43, 8},
    {0xe69ffe796cecd0c8ull, true, kReplaceSLS, "SLS2003.pso", "SHADOW_MAP", 0xC3, 8},
    {0x5400766592bb3925ull, true, kReplaceSLS, "SLS2005.pso", "SHADOW_MAP GLOW", 0xD3, 8},
    {0x4e18460f8526df27ull, true, kReplaceSLS, "SLS2006.pso", "SUN_SCALE=0.85", 0x03, 8},
    {0xa1743b488e3b5c9eull, true, kReplaceSLS, "SLS2012.pso", "SHADOW_MAP POINT_LIGHT", 0xE3, 8},
    {0xd4e10c7441c338b0ull, true, kReplaceSLS, "SLS2018.pso", "SHADOW_MAP SPECULAR", 0xC3, 8},
};

const char* SourceOf(uint8_t uiClass)
{
    return uiClass == kReplaceSLS ? kSlsExteriorPS : nullptr;
}

const ReplacementEntry* Find(uint64_t uiCode, bool bPixel)
{
    for (const ReplacementEntry& e : kEntries)
        if (e.uiCode == uiCode && e.bPixel == bPixel)
            return &e;
    return nullptr;
}

std::atomic<uint32_t> s_uiBuilt{0}, s_uiFailed{0};

const uint32_t kNumEntries = (uint32_t)(sizeof(kEntries) / sizeof(kEntries[0]));

// Comparison counters per registry entry (std430), one buffer per frame slot.
struct CompareCounters
{
    uint32_t uiMaxBits;  // floatBitsToUint of the largest channel difference (positive floats order as uints)
    uint32_t uiPixels;
    uint32_t auiOver[4];
};

const char kCompareBlock[] = R"glsl(
struct ReplCounters { uint maxBits; uint pixels; uint over[4]; };
layout(set = 0, binding = 48, std430) buffer ReplCompare { ReplCounters e[]; } rcmp;
void repl_compare(vec4 a, vec4 b) {
    if (gl_HelperInvocation) return;
    vec4 d = abs(b - a);
    float m = max(max(d.r, d.g), max(d.b, d.a));
    if (isnan(m) || isinf(m)) m = 1.0e30;
    atomicAdd(rcmp.e[REPL_INDEX].pixels, 1u);
    atomicMax(rcmp.e[REPL_INDEX].maxBits, floatBitsToUint(m));
    if (m > 1.0 / 4096.0) atomicAdd(rcmp.e[REPL_INDEX].over[0], 1u);
    if (m > 1.0 / 1024.0) atomicAdd(rcmp.e[REPL_INDEX].over[1], 1u);
    if (m > 1.0 / 256.0) atomicAdd(rcmp.e[REPL_INDEX].over[2], 1u);
    if (m > 1.0 / 64.0) atomicAdd(rcmp.e[REPL_INDEX].over[3], 1u);
}
)glsl";

}  // namespace

void VulkanDevice::BuildReplacement(ShaderModule& m, const std::string& kGlsl, bool bCount)
{
    const ReplacementEntry* e = Find(m.codeHash, m.pixel);
    if (!e)
        return;
    const char* pSource = SourceOf(e->uiClass);
    size_t uiMain = kGlsl.find("\nvoid shader_main() {");
    size_t uiEntry = kGlsl.find("\nvoid main() {");
    char acWhy[160] = "";
    if (!pSource)
        snprintf(acWhy, sizeof(acWhy), "no source for class %u", e->uiClass);
    else if (!m.pixel)
        snprintf(acWhy, sizeof(acWhy), "vertex shader replacements are not supported yet");
    else if (m.info.samplerMask != e->uiSamplers)
        snprintf(acWhy, sizeof(acWhy), "sampler mask 0x%X, the replacement expects 0x%X", m.info.samplerMask,
                 e->uiSamplers);
    else if (m.info.floatConstCount != e->uiConsts)
        snprintf(acWhy, sizeof(acWhy), "%u float constants, the replacement expects %u", m.info.floatConstCount,
                 e->uiConsts);
    else if (uiMain == std::string::npos || uiEntry == std::string::npos || uiEntry < uiMain)
        snprintf(acWhy, sizeof(acWhy), "translation has no shader_main()");
    if (acWhy[0])
    {
        Log("Vulkan: replacement for %s (%016llx) not used, original kept: %s", e->pName,
            (unsigned long long)m.codeHash, acWhy);
        s_uiFailed++;
        return;
    }
    // Declarations of the original, then the permutation's defines (after #version), the class source and the entry.
    size_t uiVersionEnd = kGlsl.find('\n') + 1;
    std::string kDefines;
    for (const char* p = e->pDefines; *p;)
    {
        const char* q = strchr(p, ' ');
        size_t n = q ? (size_t)(q - p) : strlen(p);
        if (n)
        {
            std::string kDef(p, n);
            size_t uiEq = kDef.find('=');
            if (uiEq != std::string::npos)
                kDef[uiEq] = ' ';
            kDefines += "#define " + kDef + "\n";
        }
        p += n + (q ? 1 : 0);
    }
    std::string kHead = kGlsl.substr(0, uiVersionEnd) + kDefines + kGlsl.substr(uiVersionEnd, uiMain - uiVersionEnd);
    std::string kEntry = kGlsl.substr(uiEntry);
    std::string kRepl = kHead + pSource + "\nvoid shader_main() {\n    oC0 = repl_main();\n}\n" + kEntry;

    auto NewModule = [&]() {
        std::unique_ptr<ShaderModule> r(new ShaderModule);
        r->info = m.info;
        r->pixel = m.pixel;
        r->owner = m.owner;
        r->ownerTryAddRef = m.ownerTryAddRef;
        r->codeHash = m.codeHash;
        r->replClass = e->uiClass;
        return r;
    };
    char acName[64];
    snprintf(acName, sizeof(acName), "%s_%016llx_repl", m.pixel ? "ps" : "vs", (unsigned long long)m.codeHash);
    std::unique_ptr<ShaderModule> r = NewModule();
    if (!CompileModule(kRepl, m.pixel, acName, *r, bCount))
    {
        Log("Vulkan: replacement for %s (%016llx) failed to compile, original kept", e->pName,
            (unsigned long long)m.codeHash);
        s_uiFailed++;
        return;
    }
    PrecompileShaderLibrary(r->module, m.pixel);
    RegisterModule(*r, true);

    // Comparison module: the original's shader_main(), then the replacement on the same inputs.
    std::unique_ptr<ShaderModule> c;
    const std::string kCall = "    shader_main();\n";
    size_t uiCall = kEntry.find(kCall);
    if (m_bFragmentAtomics && m.pixel && uiCall != std::string::npos)
    {
        std::string kCmpEntry = kEntry;
        kCmpEntry.insert(uiCall + kCall.size(), "    repl_compare(oC0, repl_main());\n");
        std::string kIndex = "#define REPL_INDEX " + std::to_string(e - kEntries) + "\n";
        std::string kCmp = kHead + kIndex + kCompareBlock + pSource + kGlsl.substr(uiMain, uiEntry - uiMain) + kCmpEntry;
        snprintf(acName, sizeof(acName), "ps_%016llx_cmp", (unsigned long long)m.codeHash);
        c = NewModule();
        c->compare = true;
        if (!CompileModule(kCmp, true, acName, *c, bCount))
        {
            Log("Vulkan: comparison module for %s failed to compile", e->pName);
            c.reset();
        }
    }
    m.repl = std::move(r);
    m.cmp = std::move(c);
    m.replClass = e->uiClass;
    s_uiBuilt++;
}

const ShaderModule* VulkanDevice::SelectReplacement(const ShaderModule* p) const
{
    if (!p->replClass || !(m_uiReplMask & (1u << (p->replClass - 1))))
        return p;
    if (m_iReplCompare && p->cmp && p->cmp->module)
        return p->cmp.get();
    return p->repl && p->repl->module ? p->repl.get() : p;
}

void VulkanDevice::PushCompareBuffer(VkCommandBuffer hCmd)
{
    GpuBuffer& b = m_akCompareBuf[m_uiFrame];
    if (!b.buffer)
    {
        if (!CreateBuffer(sizeof(CompareCounters) * kNumEntries, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, true, b) ||
            !b.mapped)
            return;
        memset(b.mapped, 0, sizeof(CompareCounters) * kNumEntries);
    }
    VkDescriptorBufferInfo kInfo = {b.buffer, 0, sizeof(CompareCounters) * kNumEntries};
    VkWriteDescriptorSet w = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
    w.dstBinding = kBindingCompare;
    w.descriptorCount = 1;
    w.descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
    w.pBufferInfo = &kInfo;
    vkCmdPushDescriptorSetKHR(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, m_hPipelineLayout, 0, 1, &w);
}

// The current slot's submission has completed: add its counters to the frame's, and publish them at the end of a
// frame (the totals for the overlay; per registry entry in the log every 300 frames that drew any).
void VulkanDevice::CompareFrameEnd()
{
    static CompareCounters s_akFrame[kNumEntries];
    static bool s_bAny;
    static uint32_t s_uiFrames;
    GpuBuffer& b = m_akCompareBuf[m_uiFrame];
    if (b.mapped)
    {
        CompareCounters* pk = (CompareCounters*)b.mapped;
        for (uint32_t i = 0; i < kNumEntries; i++)
            if (pk[i].uiPixels)
            {
                s_bAny = true;
                s_akFrame[i].uiPixels += pk[i].uiPixels;
                s_akFrame[i].uiMaxBits = std::max(s_akFrame[i].uiMaxBits, pk[i].uiMaxBits);
                for (int j = 0; j < 4; j++)
                    s_akFrame[i].auiOver[j] += pk[i].auiOver[j];
                memset(&pk[i], 0, sizeof(CompareCounters));
            }
    }
    if (!Frame().apiFrame || !s_bAny)
        return;
    ReplacementStatus& k = g_kReplacementStatus;
    k.uiPixels = 0;
    memset(k.auiOver, 0, sizeof(k.auiOver));
    uint32_t uiMax = 0;
    bool bLog = ++s_uiFrames % 300 == 0;
    for (uint32_t i = 0; i < kNumEntries; i++)
    {
        const CompareCounters& c = s_akFrame[i];
        k.uiPixels += c.uiPixels;
        for (int j = 0; j < 4; j++)
            k.auiOver[j] += c.auiOver[j];
        uiMax = std::max(uiMax, c.uiMaxBits);
        if (bLog && c.uiPixels)
        {
            float f;
            memcpy(&f, &c.uiMaxBits, 4);
            Log("Vulkan: replacement comparison %s: %u px, max diff %.6f, over 1/4096 %u, 1/1024 %u, 1/256 %u, 1/64 %u",
                kEntries[i].pName, c.uiPixels, f, c.auiOver[0], c.auiOver[1], c.auiOver[2], c.auiOver[3]);
        }
    }
    memcpy(&k.fMaxDiff, &uiMax, 4);
    memset(s_akFrame, 0, sizeof(s_akFrame));
    s_bAny = false;
}

void VulkanDevice::W_SetReplacementShaders(uint32_t uiMask, int iCompare)
{
    m_uiReplMask = uiMask;
    m_iReplCompare = m_bFragmentAtomics ? iCompare : 0;
    g_kReplacementStatus.uiRegistered = kNumEntries;
    g_kReplacementStatus.uiBuilt = s_uiBuilt.load();
    g_kReplacementStatus.uiFailed = s_uiFailed.load();
    if (!m_iReplCompare)
        g_kReplacementStatus.uiPixels = 0;
}

void VulkanDevice::SetReplacementShaders(uint32_t uiMask, int iCompare)
{
    Emit([this, uiMask, iCompare]() { W_SetReplacementShaders(uiMask, iCompare); });
}

void VulkanDevice::DestroyReplacements()
{
    for (GpuBuffer& b : m_akCompareBuf)
        if (b.buffer)
            DestroyBuffer(b);
}

}  // namespace vk
}  // namespace rhi
