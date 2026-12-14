// Volumetric lighting (add-volumetric-lighting): light scattered in the air, shadowed by the sun cascades.
//
// A camera-aligned froxel volume: x and y follow the world viewport, z is split into exponential slices of view depth
// from kVolNear to the volume's far distance. Three passes at the height fog point (after the world draw, before the
// first-person view and HDR):
//   inject     (compute, one thread per froxel): the medium's extinction from the height fog model (a haze that
//              fades with distance from the camera plus a * exp(-b * (height - base))) and the sun's in-scattering:
//              extinction * sun colour * phase * visibility through the cascades, with a Henyey-Greenstein phase
//              blended with an isotropic share. Plus the ambient light of the air (unshadowed) and, at Ultra, up to
//              eight point lights near the camera (unshadowed, attenuation (1 - (d / radius)^2)^2, isotropic).
//   temporal   (compute, one thread per froxel): the inject runs at a jittered point in each froxel (Halton, 16
//              frames); this pass reprojects the froxel's centre into last frame's volume, clamps that history to
//              the current neighbourhood and blends 10% of the new sample in. Two history volumes swap each frame.
//   integrate  (compute, one thread per column): front to back, the in-scattered light and the transmittance up to
//              each slice's far boundary (the energy-conserving form of Hillaire 2015).
//   apply      (full-screen fragment pass): the integrated volume at each pixel's depth (sky pixels untouched);
//              target = scene * transmittance + in-scattered light, by blending (ONE, SRC_ALPHA).
// Palette lock: lit air converges to the weather's fog colour, the colour the game gives air it has fogged: the
// in-scattered light per unit extinction is fog colour x phase where the phase is below its mean (1), and fog colour
// + (phase - 1) x sun colour toward the sun, times the sun's visibility. The fog wall: the engine has already blended
// the scene toward the fog colour by f = saturate((distance - fog near) / (fog far - fog near)); the volume acts only
// on the unfogged share 1 - f:
//   result = (1 - f) * (scene * T + L) + f * fog = engine image * T + (1 - f) * L + f * fog * (1 - T),
// so at and beyond fog far (f = 1) the image is the engine's. Sky pixels (depth at the far plane) take the volume at
// its far end, which is what terrain beyond the volume gets, with no engine fog (f = 0; the dome keeps its authored
// colours) and the optical depth scaled by the height fog's sky share s: T' = T^s, L' = L (1 - T') / (1 - T) (exact
// for a uniform medium). Behind the volume they add the height layer up to fog far in the fog colour, closed form, so
// the sky behind a ridge at the fog wall (fog colour) gets the layer as far as the ridge does, and the volume's light
// on the sky gives way to the fog colour by that layer's opacity, as the wall drops it. Otherwise a layer above
// the hill tops stops at their silhouette with a hard edge, because the sky behind them stayed clear
// (fix-fog-sky-edge). Share 0 leaves the sky as authored.
// Nothing in the world draws writes memory for it, so hidden surface removal is unaffected (reduce-lighting-cost).

#include "RHI/Vulkan/VkDevice.h"

#include <algorithm>
#include <math.h>
#include <string.h>
#include <string>

namespace rhi
{

const char* volatile g_pVolumetricStatus = "not run yet";

namespace vk
{

namespace
{

const float kVolNear = 100.0f;    // world units: the first slice's near boundary
const float kVolHazeFade = 6000.0f;   // world units per e-fold of the haze with distance from the camera
const uint32_t kVolBindings = 13;
const float kVolNewWeight = 0.1f;   // the new sample's share in the temporal blend

// Mirrors the GLSL block below (std140).
struct VolBlock
{
    float aafToShadow[kMaxSunCascades][16];   // camera view space -> each cascade's clip space (D3D row vectors)
    float afSplitFar[4];   // view depth where each cascade ends
    float afRay[4];        // view position per unit depth from the volume's uv: xy = uv * ray.xy + ray.zw
    float afR0[4];         // inverse view rotation rows (world = view.x * r0 + view.y * r1 + view.z * r2)
    float afR1[4];
    float afR2[4];         // w: camera height above the medium's base height
    float afSun[4];        // xyz toward the sun in view space; w: shadow strength (0: shadows have no effect)
    float afSunColor[4];   // rgb: the sun's colour times the scattering strength; w: anisotropy g
    float afMedium[4];     // x: extinction at the base height (per unit); y: height falloff (per unit); z: haze
                           // extinction (per unit); w: cascades
    float afSlices[4];     // near, far, log2(far / near), slices
    float afGrid[4];       // width, height, debug mode, debug slice
    float afDepth[4];      // P22, P32 (linear depth from the depth buffer), viewport x, y
    float afPix[4];        // viewport width, height, 1 / width, 1 / height
    float afMisc[4];       // x: sky share (0..1); y: fog near; z: fog far;
                           // w: scattering strength
    float afFog[4];        // rgb: the weather's fog colour
    float afPrevVP[16];    // camera-relative position -> last frame's clip space (D3D row vectors)
    float afTemporal[4];   // xyz: this frame's jitter (slices, froxels x, y; -0.5..0.5); w: new sample's weight (1: reset)
    float afHaze[4];       // x: 1 / the haze's fade distance
    float afAmbient[4];    // rgb: the ambient light of the air (times the scattering strength); w: the sun's share
    float afLightInfo[4];  // x: point lights; y: their strength
    float aafLights[VolumetricParams::kMaxLights][8];   // xyz camera-relative, w 1 / radius^2; rgb colour
};

const char kVolCommon[] =
    "#version 450\n"
    "layout(set = 0, binding = 0, std140) uniform Vol {\n"
    "    mat4 toShadow[4];\n"
    "    vec4 splitFar, ray, r0, r1, r2, sun, sunColor, medium, slices, grid, depth, pix, misc, fog;\n"
    "    mat4 prevVP;\n"
    "    vec4 temporal;\n"
    "    vec4 haze;\n"
    "    vec4 ambient;\n"
    "    vec4 lightInfo;\n"
    "    vec4 lights[16];\n"
    "} vol;\n"
    // View depth of slice boundary s (0 .. slices).
    "float SliceZ(float s) { return vol.slices.x * exp2(s / vol.slices.w * vol.slices.z); }\n"
    // Light per unit extinction of lit air along view direction d: fog colour x phase below the phase's mean (1),
    // fog colour + (phase - 1) x sun colour toward the sun. Henyey-Greenstein times 4 pi with a 30% isotropic share,
    // so that air away from the sun still shows its shadows.
    "vec3 Source(vec3 d) {\n"
    "    float gg = vol.sunColor.w, cs = dot(normalize(d), vol.sun.xyz);\n"
    "    float hg = (1.0 - gg * gg) / pow(max(1.0 + gg * gg - 2.0 * gg * cs, 1e-4), 1.5);\n"
    "    float phase = 0.3 + 0.7 * hg;\n"
    "    return vol.misc.w * (phase <= 1.0 ? vol.fog.rgb * phase : vol.fog.rgb + (phase - 1.0) * vol.sunColor.rgb);\n"
    "}\n";

const char kVolInject[] =
    "layout(local_size_x = 8, local_size_y = 8, local_size_z = 1) in;\n"
    "layout(set = 0, binding = 1, rgba16f) uniform writeonly image3D uInject;\n"
    "layout(set = 0, binding = 5) uniform sampler2DShadow uCascade0;\n"
    "layout(set = 0, binding = 6) uniform sampler2DShadow uCascade1;\n"
    "layout(set = 0, binding = 7) uniform sampler2DShadow uCascade2;\n"
    "layout(set = 0, binding = 8) uniform sampler2DShadow uCascade3;\n"
    "float CascadeVis(int c, vec3 v) {\n"
    "    vec4 s = vol.toShadow[c] * vec4(v, 1.0);\n"
    "    vec3 t = vec3(s.x * 0.5 + 0.5, 0.5 - s.y * 0.5, s.z);\n"
    "    if (any(lessThan(t.xy, vec2(0.0))) || any(greaterThan(t.xy, vec2(1.0))) || t.z >= 1.0) return 1.0;\n"
    "    t.z -= 1e-4;\n"
    "    return c == 0 ? texture(uCascade0, t) : c == 1 ? texture(uCascade1, t)\n"
    "         : c == 2 ? texture(uCascade2, t) : texture(uCascade3, t);\n"
    "}\n"
    "void main() {\n"
    "    ivec3 g = ivec3(gl_GlobalInvocationID);\n"
    "    if (g.x >= int(vol.grid.x) || g.y >= int(vol.grid.y) || g.z >= int(vol.slices.w)) return;\n"
    "    vec2 uv = (vec2(g.xy) + 0.5 + vol.temporal.yz) / vol.grid.xy;\n"
    "    float z = SliceZ(float(g.z) + 0.5 + vol.temporal.x);\n"
    "    vec3 dir = vec3(uv * vol.ray.xy + vol.ray.zw, 1.0);\n"
    "    vec3 v = dir * z;\n"
    // The medium: haze everywhere plus the height fog's exponential layer.
    "    float h = vol.r2.w + v.x * vol.r0.z + v.y * vol.r1.z + v.z * vol.r2.z;\n"
    // The haze fades with distance (the game's own fog is the distant haze); the height layer does not.
    "    float ext = vol.medium.z * exp(-length(v) * vol.haze.x) + vol.medium.x * exp(-clamp(vol.medium.y * h, -20.0, 80.0));\n"
    // The sun through the cascades (beyond the last: lit).
    "    float vis = 1.0;\n"
    "    int n = int(vol.medium.w);\n"
    "    if (n > 0 && z < vol.splitFar[n - 1]) {\n"
    "        int c = 0;\n"
    "        while (c < n - 1 && z > vol.splitFar[c]) c++;\n"
    "        vis = mix(1.0, CascadeVis(c, v), vol.sun.w);\n"
    "    }\n"
    "    vec3 c = vol.ambient.rgb + Source(dir) * (vol.ambient.w * vis);\n"
    "    int nl = int(vol.lightInfo.x);\n"
    "    if (nl > 0) {\n"
    "        vec3 p = v.x * vol.r0.xyz + v.y * vol.r1.xyz + v.z * vol.r2.xyz;\n"
    "        vec3 l = vec3(0.0);\n"
    "        for (int i = 0; i < nl; i++) {\n"
    "            vec3 d = vol.lights[2 * i].xyz - p;\n"
    "            float x = dot(d, d) * vol.lights[2 * i].w;\n"
    "            if (x < 1.0) l += vol.lights[2 * i + 1].rgb * ((1.0 - x) * (1.0 - x));\n"
    "        }\n"
    "        c += l * vol.lightInfo.y;\n"
    "    }\n"
    "    imageStore(uInject, g, vec4(c * ext, ext));\n"
    "}\n";

const char kVolTemporal[] =
    "layout(local_size_x = 8, local_size_y = 8, local_size_z = 1) in;\n"
    "layout(set = 0, binding = 10) uniform sampler3D uInjectT;\n"
    "layout(set = 0, binding = 11) uniform sampler3D uHistPrev;\n"
    "layout(set = 0, binding = 12, rgba16f) uniform writeonly image3D uHistCur;\n"
    "void main() {\n"
    "    ivec3 g = ivec3(gl_GlobalInvocationID);\n"
    "    ivec3 n = ivec3(vol.grid.xy, vol.slices.w);\n"
    "    if (any(greaterThanEqual(g, n))) return;\n"
    "    vec4 cur = texelFetch(uInjectT, g, 0);\n"
    "    vec4 o = cur;\n"
    "    if (vol.temporal.w < 1.0) {\n"
    "        vec2 uv = (vec2(g.xy) + 0.5) / vol.grid.xy;\n"
    "        vec3 v = vec3(uv * vol.ray.xy + vol.ray.zw, 1.0) * SliceZ(float(g.z) + 0.5);\n"
    "        vec3 p = v.x * vol.r0.xyz + v.y * vol.r1.xyz + v.z * vol.r2.xyz;\n"
    "        vec4 c = vol.prevVP * vec4(p, 1.0);\n"
    "        if (c.w > vol.slices.x) {\n"
    "            vec3 q = vec3(c.x / c.w * 0.5 + 0.5, 0.5 - c.y / c.w * 0.5, log2(c.w / vol.slices.x) / vol.slices.z);\n"
    "            if (all(greaterThanEqual(q, vec3(0.0))) && all(lessThanEqual(q, vec3(1.0)))) {\n"
    // The history clamped to the six neighbours' range (the jitter spans half a froxel each way).
    "                vec4 lo = cur, hi = cur;\n"
    "                for (int i = 0; i < 6; i++) {\n"
    "                    ivec3 d = ivec3(0); d[i >> 1] = (i & 1) == 0 ? -1 : 1;\n"
    "                    vec4 a = texelFetch(uInjectT, clamp(g + d, ivec3(0), n - 1), 0);\n"
    "                    lo = min(lo, a); hi = max(hi, a);\n"
    "                }\n"
    "                vec4 h = clamp(texture(uHistPrev, q), lo, hi);\n"
    "                o = mix(h, cur, vol.temporal.w);\n"
    "            }\n"
    "        }\n"
    "    }\n"
    "    imageStore(uHistCur, g, o);\n"
    "}\n";

const char kVolIntegrate[] =
    "layout(local_size_x = 8, local_size_y = 8, local_size_z = 1) in;\n"
    "layout(set = 0, binding = 2) uniform sampler3D uInjectRead;\n"
    "layout(set = 0, binding = 3, rgba16f) uniform writeonly image3D uInteg;\n"
    "void main() {\n"
    "    ivec2 g = ivec2(gl_GlobalInvocationID.xy);\n"
    "    if (g.x >= int(vol.grid.x) || g.y >= int(vol.grid.y)) return;\n"
    "    vec3 L = vec3(0.0);\n"
    "    float T = 1.0, zPrev = SliceZ(0.0);\n"
    "    int n = int(vol.slices.w);\n"
    "    for (int s = 0; s < n; s++) {\n"
    "        float z = SliceZ(float(s + 1));\n"
    "        vec4 a = texelFetch(uInjectRead, ivec3(g, s), 0);\n"
    // Distance along the ray, not view depth: the ray through this column is longer by |dir|.
    "        vec2 uv = (vec2(g) + 0.5) / vol.grid.xy;\n"
    "        float dl = (z - zPrev) * length(vec3(uv * vol.ray.xy + vol.ray.zw, 1.0));\n"
    "        float e = max(a.a, 1e-9), ts = exp(-e * dl);\n"
    "        L += T * a.rgb / e * (1.0 - ts);\n"
    "        T *= ts;\n"
    "        imageStore(uInteg, ivec3(g, s), vec4(L, T));\n"
    "        zPrev = z;\n"
    "    }\n"
    "}\n";

const char kVolApply[] =
    "layout(set = 0, binding = 2) uniform sampler3D uInjectRead;\n"
    "layout(set = 0, binding = 4) uniform sampler3D uIntegRead;\n"
    "layout(set = 0, binding = 9) uniform sampler2D uDepth;\n"
    "layout(location = 0) out vec4 outColor;\n"
    "void main() {\n"
    "    ivec2 p = ivec2(gl_FragCoord.xy);\n"
    "    vec2 uv = (vec2(p) + 0.5 - vol.depth.zw) * vol.pix.zw;\n"
    "    float d = texelFetch(uDepth, p, 0).r;\n"
    "    bool sky = d >= 0.999999;\n"
    "    if (sky && vol.misc.x <= 0.0) discard;\n"  // the sky: see the file's comment
    "    float zr = sky ? 1e30 : vol.depth.y / (d - vol.depth.x);\n"
    "    float z = min(zr, vol.slices.y);\n"
    "    float n = vol.slices.w;\n"
    "    vec3 dir = vec3(uv * vol.ray.xy + vol.ray.zw, 1.0);\n"
    // Slice boundary k holds the integral up to it in texel k - 1.
    "    float k = log2(max(z, vol.slices.x) / vol.slices.x) / vol.slices.z * n;\n"
    "    vec4 v = texture(uIntegRead, vec3(uv, clamp((k - 0.5) / n, 0.5 / n, 1.0 - 0.5 / n)));\n"
    "    if (z <= vol.slices.x) v = vec4(0.0, 0.0, 0.0, 1.0);\n"
    "    if (sky) {\n"
    "        float s = vol.misc.x;\n"
    "        float t = pow(max(v.a, 0.0), s);\n"
    "        v.rgb *= 1.0 - v.a > 1e-4 ? (1.0 - t) / (1.0 - v.a) : s;\n"
    "        v.a = t;\n"
    // Behind the volume: the height layer from its far end to fog far, in the fog colour (the colour the game gives
    // terrain at its fog wall), closed form as in the analytic height fog. At full strength, four times the volume's
    // share: the volume carries a quarter of the layer because the game's own fog is the distant haze on terrain, and
    // the sky has none. No haze: it fades with distance.
    "        float zf = vol.slices.y, zb = clamp(vol.misc.z / length(dir), zf, 1e6);\n"
    "        vec3 pa = dir * zf;\n"
    "        float ha = vol.r2.w + pa.x * vol.r0.z + pa.y * vol.r1.z + pa.z * vol.r2.z;\n"
    "        float dh = (zb - zf) * (dir.x * vol.r0.z + dir.y * vol.r1.z + dir.z * vol.r2.z);\n"
    "        float x = max(vol.medium.y * dh, -40.0);\n"
    "        float g = abs(x) < 1e-4 ? 1.0 - 0.5 * x : (1.0 - exp(-x)) / x;\n"
    "        float ext = 4.0 * s * vol.medium.x * exp(-clamp(vol.medium.y * ha, -20.0, 80.0));\n"
    "        float tb = exp(-ext * (zb - zf) * length(dir) * g);\n"
    // Where that layer is thick, the sky lies behind the game's fog wall, which drops the volume's light (f = 1): the
    // sky's light converges to the fog colour as the wall's does; where the ray leaves the layer the lit air and its
    // sun glow stay.
    "        v.rgb = mix(v.rgb, vol.fog.rgb * (1.0 - v.a), 1.0 - tb) + v.a * (1.0 - tb) * vol.fog.rgb;\n"
    "        v.a *= tb;\n"
    "    }\n"
    "    float f = sky ? 0.0 : clamp((zr * length(dir) - vol.misc.y) / max(vol.misc.z - vol.misc.y, 1.0), 0.0, 1.0);\n"
    "    vec4 o = vec4((1.0 - f) * v.rgb + f * vol.fog.rgb * (1.0 - v.a), v.a);\n"
    "    int dbg = int(vol.grid.z);\n"
    "    if (dbg == 1) outColor = vec4(o.rgb, 0.0);\n"  // the in-scattered light alone
    "    else if (dbg == 2) {\n"  // one slice of the inject volume: light per extinction
    "        vec4 a = texture(uInjectRead, vec3(uv, (vol.grid.w + 0.5) / n));\n"
    "        outColor = vec4(a.rgb / max(a.a, 1e-9) * 0.25, 0.0);\n"
    "    } else outColor = o;\n"
    "}\n";

}   // namespace

void VulkanDevice::DestroyVolumetricPass()
{
    for (VkPipeline* p : {&m_hVolInjectPipe, &m_hVolTemporalPipe, &m_hVolIntegratePipe})
    {
        if (*p)
            vkDestroyPipeline(m_hDevice, *p, 0);
        *p = VK_NULL_HANDLE;
    }
    for (auto& e : m_kVolApplyPipelines)
        vkDestroyPipeline(m_hDevice, e.second, 0);
    m_kVolApplyPipelines.clear();
    if (m_hVolApplyPS)
        vkDestroyShaderModule(m_hDevice, m_hVolApplyPS, 0);
    m_hVolApplyPS = VK_NULL_HANDLE;
    if (m_hVolPipeLayout)
        vkDestroyPipelineLayout(m_hDevice, m_hVolPipeLayout, 0);
    m_hVolPipeLayout = VK_NULL_HANDLE;
    if (m_hVolSetLayout)
        vkDestroyDescriptorSetLayout(m_hDevice, m_hVolSetLayout, 0);
    m_hVolSetLayout = VK_NULL_HANDLE;
    if (m_hVolSampler)
        vkDestroySampler(m_hDevice, m_hVolSampler, 0);
    m_hVolSampler = VK_NULL_HANDLE;
    DestroyImage(m_kVolInject);
    DestroyImage(m_kVolInteg);
    DestroyImage(m_akVolHist[0]);
    DestroyImage(m_akVolHist[1]);
    m_bVolHistValid = false;
}

bool VulkanDevice::EnsureVolumetricPass()
{
    if (!m_hVolSetLayout)
    {
        const VkShaderStageFlags eBoth = VK_SHADER_STAGE_COMPUTE_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
        VkDescriptorSetLayoutBinding akBind[kVolBindings] = {
            {0, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1, eBoth, 0},
            {1, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1, VK_SHADER_STAGE_COMPUTE_BIT, 0},
            {2, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, eBoth, 0},
            {3, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1, VK_SHADER_STAGE_COMPUTE_BIT, 0},
            {4, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0},
            {5, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_COMPUTE_BIT, 0},
            {6, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_COMPUTE_BIT, 0},
            {7, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_COMPUTE_BIT, 0},
            {8, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_COMPUTE_BIT, 0},
            {9, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0},
            {10, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_COMPUTE_BIT, 0},
            {11, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_COMPUTE_BIT, 0},
            {12, VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1, VK_SHADER_STAGE_COMPUTE_BIT, 0},
        };
        VkDescriptorSetLayoutCreateInfo kSet = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
        kSet.flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR;
        kSet.bindingCount = kVolBindings;
        kSet.pBindings = akBind;
        if (vkCreateDescriptorSetLayout(m_hDevice, &kSet, 0, &m_hVolSetLayout) != VK_SUCCESS)
            return false;
    }
    if (!m_hVolPipeLayout)
    {
        VkPipelineLayoutCreateInfo kLayout = {VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        kLayout.setLayoutCount = 1;
        kLayout.pSetLayouts = &m_hVolSetLayout;
        if (vkCreatePipelineLayout(m_hDevice, &kLayout, 0, &m_hVolPipeLayout) != VK_SUCCESS)
            return false;
    }
    if (!m_hVolSampler)
    {
        VkSamplerCreateInfo kSamp = {VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
        kSamp.magFilter = kSamp.minFilter = VK_FILTER_LINEAR;
        kSamp.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
        kSamp.addressModeU = kSamp.addressModeV = kSamp.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        if (vkCreateSampler(m_hDevice, &kSamp, 0, &m_hVolSampler) != VK_SUCCESS)
            return false;
    }
    struct
    {
        VkPipeline* p;
        const char* body;
        const char* name;
    } akCS[3] = {{&m_hVolInjectPipe, kVolInject, "volumetric_inject_cs"},
                 {&m_hVolTemporalPipe, kVolTemporal, "volumetric_temporal_cs"},
                 {&m_hVolIntegratePipe, kVolIntegrate, "volumetric_integrate_cs"}};
    for (auto& c : akCS)
    {
        if (*c.p)
            continue;
        ShaderModule kMod;
        if (!CompileModule(std::string(kVolCommon) + c.body, ShaderCompiler::STAGE_COMPUTE, c.name, kMod, false))
            return false;
        VkComputePipelineCreateInfo kInfo = {VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO};
        kInfo.stage = {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, 0, 0, VK_SHADER_STAGE_COMPUTE_BIT,
                       kMod.module, "main"};
        kInfo.layout = m_hVolPipeLayout;
        VkResult r = vkCreateComputePipelines(m_hDevice, m_hPipelineCache, 1, &kInfo, 0, c.p);
        vkDestroyShaderModule(m_hDevice, kMod.module, 0);
        if (r != VK_SUCCESS)
        {
            *c.p = VK_NULL_HANDLE;
            return false;
        }
    }
    if (!EnsureAOVertexShader())
        return false;
    if (!m_hVolApplyPS)
    {
        ShaderModule kMod;
        if (!CompileModule(std::string(kVolCommon) + kVolApply, true, "volumetric_apply_ps", kMod, false))
            return false;
        m_hVolApplyPS = kMod.module;
    }
    return true;
}

bool VulkanDevice::EnsureVolumeImages(uint32_t w, uint32_t h, uint32_t d)
{
    if (m_kVolInject.image && m_kVolInject.width == w && m_kVolInject.height == h && m_kVolDepth == d)
        return true;
    m_bVolHistValid = false;
    for (GpuImage* r : {&m_kVolInject, &m_kVolInteg, &m_akVolHist[0], &m_akVolHist[1]})
    {
        DestroyImage(*r);
        VkImageCreateInfo kInfo = {VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
        kInfo.imageType = VK_IMAGE_TYPE_3D;
        kInfo.format = VK_FORMAT_R16G16B16A16_SFLOAT;
        kInfo.extent = {w, h, d};
        kInfo.mipLevels = kInfo.arrayLayers = 1;
        kInfo.samples = VK_SAMPLE_COUNT_1_BIT;
        kInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
        kInfo.usage = VK_IMAGE_USAGE_STORAGE_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
        VmaAllocationCreateInfo kAlloc = {};
        kAlloc.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
        kAlloc.flags = VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT;
        if (vmaCreateImage(m_hAllocator, &kInfo, &kAlloc, &r->image, &r->alloc, 0) != VK_SUCCESS)
        {
            *r = GpuImage();
            return false;
        }
        r->format = kInfo.format;
        r->aspect = VK_IMAGE_ASPECT_COLOR_BIT;
        r->width = w;
        r->height = h;
        r->usage = kInfo.usage;
        r->viewType = VK_IMAGE_VIEW_TYPE_3D;
        r->layout = VK_IMAGE_LAYOUT_UNDEFINED;
        r->sampledView = CreateView(*r, VK_IMAGE_VIEW_TYPE_3D, 0, 1, 0, 1, false, 0);
        NameObject(VK_OBJECT_TYPE_IMAGE, (uint64_t)r->image,
                   r == &m_kVolInject ? "volumetric inject" : r == &m_kVolInteg ? "volumetric integral" : "volumetric history");
    }
    m_kVolDepth = d;
    Log("Vulkan: volumetric volume %ux%ux%u", w, h, d);
    return true;
}

void VulkanDevice::W_ApplyVolumetric(const VolumetricParams& k)
{
    ProfEffectScope kProf(this, "fx_vol");
    VkSurfaceObj* pRT = m_apRT[0];
    VkSurfaceObj* pDS = m_pDS;
    if (m_bVolFailed || !pRT || !pDS || !pRT->m_pStorage->hasImage || !pDS->m_pStorage->hasImage)
        return;
    GpuImage& kColor = pRT->m_pStorage->img;
    GpuImage& kDepth = pDS->m_pStorage->img;
    if (kColor.samples != 1 || kDepth.samples != 1 || !kDepth.sampledView)
    {
        g_pVolumetricStatus = "skipped: multisampled (MSAA) or unsampleable depth";
        return;
    }
    const FrameParams& f = m_kFrameParams;
    if (!m_bHaveFrameParams || f.afProj[11] == 0.0f || f.afProj[0] == 0.0f || f.afProj[5] == 0.0f)
    {
        g_pVolumetricStatus = "skipped: no frame data or orthographic camera";
        return;
    }
    uint32_t w = std::min(pRT->Width(), pDS->Width()), h = std::min(pRT->Height(), pDS->Height());
    int32_t iVX = std::max<int32_t>(0, (int32_t)m_kViewport.X), iVY = std::max<int32_t>(0, (int32_t)m_kViewport.Y);
    int32_t iVW = std::min<int32_t>((int32_t)m_kViewport.Width, (int32_t)w - iVX);
    int32_t iVH = std::min<int32_t>((int32_t)m_kViewport.Height, (int32_t)h - iVY);
    if (iVW <= 0 || iVH <= 0)
        return;

    // The grid: High 128x72x48 at 16:9; the width follows the quality, the height the viewport's aspect.
    static const uint32_t s_auiW[4] = {0, 96, 128, 160}, s_auiD[4] = {0, 32, 48, 64};
    int iQ = std::min(std::max(k.iQuality, 1), 3);
    uint32_t uiGW = s_auiW[iQ], uiGD = s_auiD[iQ];
    uint32_t uiGH = std::max<uint32_t>(8, (uint32_t)((float)uiGW * (float)iVH / (float)iVW + 0.5f));

    VkPipeline hApply = VK_NULL_HANDLE;
    if (EnsureVolumetricPass() && EnsureVolumeImages(uiGW, uiGH, uiGD))
    {
        for (auto& e : m_kVolApplyPipelines)
            if (e.first == (int)kColor.format)
                hApply = e.second;
        if (!hApply)
        {
            hApply = AOPipeline(m_hVolApplyPS, kColor.format, kAOVolume, m_hVolPipeLayout);
            if (hApply)
            {
                m_kVolApplyPipelines.push_back(std::make_pair((int)kColor.format, hApply));
                Log("Vulkan: volumetric apply pipeline for target format %d", (int)kColor.format);
            }
        }
    }
    if (!hApply)
    {
        m_bVolFailed = true;
        Log("Vulkan: volumetric lighting unavailable (pipeline or volume creation failed)");
        g_pVolumetricStatus = "failed: pipeline or volume creation (see log)";
        return;
    }

    // The cascades: sampleable depth images (the worker holds the surfaces through the emitted lambda).
    const SunShadowParams& s = k.kSun;
    GpuImage* apCascade[kMaxSunCascades] = {};
    int iCascades = 0;
    for (int i = 0; i < s.iCascades && i < kMaxSunCascades; i++)
    {
        TexStorage* t = s.apDepth[i] ? static_cast<VkSurfaceObj*>(s.apDepth[i])->m_pStorage : nullptr;
        if (!t || !t->hasImage || !t->img.sampledView || !(t->img.aspect & VK_IMAGE_ASPECT_DEPTH_BIT) ||
            t->img.samples != 1 || !m_bSunShadowsReady)
            break;
        apCascade[i] = &t->img;
        iCascades = i + 1;
    }

    EndRendering();
    VkCommandBuffer hCmd = MainCmd();

    VolBlock b = {};
    for (int i = 0; i < iCascades; i++)
    {
        memcpy(b.aafToShadow[i], s.aafViewToShadow[i], sizeof(b.aafToShadow[i]));
        b.afSplitFar[i] = s.afSplitFar[i];
    }
    const float P00 = f.afProj[0], P11 = f.afProj[5], P20 = f.afProj[8], P21 = f.afProj[9];
    // uv 0..1 across the viewport: ndc = (uv.x * 2 - 1, 1 - uv.y * 2); view per unit depth = (ndc - P2x) / Pxx
    b.afRay[0] = 2.0f / P00;
    b.afRay[1] = -2.0f / P11;
    b.afRay[2] = (-1.0f - P20) / P00;
    b.afRay[3] = (1.0f - P21) / P11;
    float* apRow[3] = {b.afR0, b.afR1, b.afR2};
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            apRow[i][j] = f.afInvView[i * 4 + j];
    b.afR2[3] = f.afCameraPos[2] - k.fBaseHeight;
    // Toward the sun in view space (the view matrix's rotation, row vectors).
    const float* V = f.afView;
    float fLen = 0.0f;
    for (int j = 0; j < 3; j++)
    {
        b.afSun[j] = f.afSunDir[0] * V[j] + f.afSunDir[1] * V[4 + j] + f.afSunDir[2] * V[8 + j];
        fLen += b.afSun[j] * b.afSun[j];
    }
    fLen = fLen > 0.0f ? 1.0f / sqrtf(fLen) : 0.0f;
    for (int j = 0; j < 3; j++)
        b.afSun[j] *= fLen;
    b.afSun[3] = iCascades > 0 ? s.fStrength : 0.0f;
    for (int j = 0; j < 3; j++)
    {
        b.afSunColor[j] = f.afSunColor[j] * f.fSunIntensity;
        b.afFog[j] = f.afFog[j];
    }
    b.afSunColor[3] = std::min(std::max(k.fAnisotropy, -0.95f), 0.95f);
    b.afMedium[0] = k.fExtinction;
    b.afMedium[1] = k.fFalloff;
    b.afMedium[2] = k.fHaze;
    b.afMedium[3] = (float)iCascades;
    float fFar = std::max(k.fFar, kVolNear * 2.0f);
    b.afSlices[0] = kVolNear;
    b.afSlices[1] = fFar;
    b.afSlices[2] = log2f(fFar / kVolNear);
    b.afSlices[3] = (float)uiGD;
    b.afGrid[0] = (float)uiGW;
    b.afGrid[1] = (float)uiGH;
    b.afGrid[2] = (float)k.iDebug;
    b.afGrid[3] = (float)std::min<int>(std::max(k.iDebugSlice, 0), (int)uiGD - 1);
    b.afDepth[0] = f.afProj[10];
    b.afDepth[1] = f.afProj[14];
    b.afDepth[2] = (float)iVX;
    b.afDepth[3] = (float)iVY;
    b.afPix[0] = (float)iVW;
    b.afPix[1] = (float)iVH;
    b.afPix[2] = 1.0f / (float)iVW;
    b.afPix[3] = 1.0f / (float)iVH;
    b.afMisc[0] = k.fSkyShare;
    b.afMisc[1] = k.fFogNear;
    b.afMisc[2] = k.fFogFar;
    b.afMisc[3] = k.fScattering;
    b.afHaze[0] = 1.0f / kVolHazeFade;
    for (int j = 0; j < 3; j++)
        b.afAmbient[j] = k.afAmbientAir[j] * k.fScattering;
    b.afAmbient[3] = k.fSunShare;
    int iLights = iQ >= 3 ? std::min<int>(std::max(k.iLights, 0), VolumetricParams::kMaxLights) : 0;
    b.afLightInfo[0] = (float)iLights;
    b.afLightInfo[1] = k.fLocalLights;
    for (int i = 0; i < iLights; i++)
    {
        const float* L = k.afLights[i];
        float r = std::max(L[3], 1.0f);
        b.aafLights[i][0] = L[0];
        b.aafLights[i][1] = L[1];
        b.aafLights[i][2] = L[2];
        b.aafLights[i][3] = 1.0f / (r * r);
        b.aafLights[i][4] = L[4];
        b.aafLights[i][5] = L[5];
        b.aafLights[i][6] = L[6];
    }
    // Temporal: jitter from Halton (2, 3, 5) over 16 frames; reset when the last frame had no volume (or another
    // size, quality or far end), or when the history is off.
    auto Halton = [](uint32_t i, uint32_t base) {
        float f = 1.0f, r = 0.0f;
        for (; i; i /= base)
        {
            f /= (float)base;
            r += f * (float)(i % base);
        }
        return r;
    };
    bool bTemporal = k.iTemporal != 0;
    uint32_t uiJ = (f.uiFrame & 15) + 1;
    b.afTemporal[0] = bTemporal ? Halton(uiJ, 2) - 0.5f : 0.0f;
    b.afTemporal[1] = bTemporal ? Halton(uiJ, 3) - 0.5f : 0.0f;
    b.afTemporal[2] = bTemporal ? Halton(uiJ, 5) - 0.5f : 0.0f;
    bool bHistory = bTemporal && m_bVolHistValid && m_uiVolFrame + 1 == f.uiFrame && m_fVolFar == fFar;
    b.afTemporal[3] = bHistory ? kVolNewWeight : 1.0f;
    memcpy(b.afPrevVP, f.afPrevViewProj, sizeof(b.afPrevVP));
    m_uiVolFrame = f.uiFrame;
    m_fVolFar = fFar;
    m_bVolHistValid = bTemporal;
    GpuImage& kHistCur = m_akVolHist[m_uiVolHist];
    GpuImage& kHistPrev = m_akVolHist[m_uiVolHist ^ 1];
    m_uiVolHist ^= 1;
    VkBuffer hUbo = VK_NULL_HANDLE;
    VkDeviceSize uiUboOff = 0;
    uint8_t* pMapped = nullptr;
    if (!RingAlloc(sizeof(VolBlock), 256, hUbo, uiUboOff, pMapped))
        return;
    memcpy(pMapped, &b, sizeof(b));

    // Barriers: the depth buffer (fragment reads) and the cascades (compute reads) after their writes; the volumes'
    // earlier reads done before they are written again (contents discarded).
    if (m_kSunDummy.image && m_kSunDummy.layout != VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL)
    {
        VkImageView ahView[8];
        VkSampler ahSampler[8];
        VkImageLayout aeLayout[8];
        PrepareSunShadowSlots(hCmd, ahView, ahSampler, aeLayout);   // clears the dummy cascade (depth 1)
        EndRendering();
    }
    for (int i = 0; i < iCascades; i++)
        Transition(hCmd, *apCascade[i], VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL);
    VkImageMemoryBarrier2 akBar[5];
    akBar[0] = {VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2};
    akBar[0].srcStageMask = VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT;
    akBar[0].srcAccessMask = VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
    akBar[0].dstStageMask = VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    akBar[0].dstAccessMask = VK_ACCESS_2_SHADER_SAMPLED_READ_BIT;
    akBar[0].oldLayout = kDepth.layout;
    akBar[0].newLayout = SampledLayout(kDepth);
    akBar[0].srcQueueFamilyIndex = akBar[0].dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    akBar[0].image = kDepth.image;
    akBar[0].subresourceRange = {kDepth.aspect, 0, VK_REMAINING_MIP_LEVELS, 0, VK_REMAINING_ARRAY_LAYERS};
    GpuImage* apVol[3] = {&m_kVolInject, &m_kVolInteg, &kHistCur};
    for (int i = 0; i < 3; i++)
    {
        VkImageMemoryBarrier2& r = akBar[1 + i];
        r = {VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2};
        r.srcStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
        r.dstStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
        r.dstAccessMask = VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT;
        r.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        r.newLayout = VK_IMAGE_LAYOUT_GENERAL;
        r.srcQueueFamilyIndex = r.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        r.image = apVol[i]->image;
        r.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
        apVol[i]->layout = VK_IMAGE_LAYOUT_GENERAL;
    }
    // Last frame's history: its compute writes visible to this frame's reads (a new image: defined, not read).
    uint32_t uiBars = 4;
    {
        VkImageMemoryBarrier2& r = akBar[uiBars++];
        r = {VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2};
        r.srcStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
        r.srcAccessMask = VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT;
        r.dstStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
        r.dstAccessMask = VK_ACCESS_2_SHADER_SAMPLED_READ_BIT;
        r.oldLayout = kHistPrev.layout == VK_IMAGE_LAYOUT_GENERAL ? VK_IMAGE_LAYOUT_GENERAL : VK_IMAGE_LAYOUT_UNDEFINED;
        r.newLayout = VK_IMAGE_LAYOUT_GENERAL;
        r.srcQueueFamilyIndex = r.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        r.image = kHistPrev.image;
        r.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
        kHistPrev.layout = VK_IMAGE_LAYOUT_GENERAL;
    }
    // The cascades' depth writes (their own passes, before the world draw) visible to compute.
    VkMemoryBarrier2 kCascades = {VK_STRUCTURE_TYPE_MEMORY_BARRIER_2};
    kCascades.srcStageMask = VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT;
    kCascades.srcAccessMask = VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
    kCascades.dstStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    kCascades.dstAccessMask = VK_ACCESS_2_SHADER_SAMPLED_READ_BIT;
    VkDependencyInfo kDep = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    kDep.memoryBarrierCount = 1;
    kDep.pMemoryBarriers = &kCascades;
    kDep.imageMemoryBarrierCount = uiBars;
    kDep.pImageMemoryBarriers = akBar;
    vkCmdPipelineBarrier2(hCmd, &kDep);
    kDepth.layout = SampledLayout(kDepth);

    // Bindings: 0 the block, 1 inject (write), 2 inject (read), 3 integral (write), 4 integral (read), 5..8 the
    // cascades (comparison sampler; the dummy where there is none), 9 the depth buffer.
    VkDescriptorBufferInfo kUbo = {hUbo, uiUboOff, sizeof(VolBlock)};
    auto Push = [&](VkPipelineBindPoint eBind) {
        VkDescriptorImageInfo akImg[kVolBindings] = {};
        akImg[1] = {VK_NULL_HANDLE, m_kVolInject.sampledView, VK_IMAGE_LAYOUT_GENERAL};
        // The integrate's source: the blended history, or the inject volume when the history is off.
        akImg[2] = {m_hVolSampler, bTemporal ? kHistCur.sampledView : m_kVolInject.sampledView, VK_IMAGE_LAYOUT_GENERAL};
        akImg[10] = {m_hVolSampler, m_kVolInject.sampledView, VK_IMAGE_LAYOUT_GENERAL};
        akImg[11] = {m_hVolSampler, kHistPrev.sampledView, VK_IMAGE_LAYOUT_GENERAL};
        akImg[12] = {VK_NULL_HANDLE, kHistCur.sampledView, VK_IMAGE_LAYOUT_GENERAL};
        akImg[3] = {VK_NULL_HANDLE, m_kVolInteg.sampledView, VK_IMAGE_LAYOUT_GENERAL};
        akImg[4] = {m_hVolSampler, m_kVolInteg.sampledView, VK_IMAGE_LAYOUT_GENERAL};
        for (int i = 0; i < 4; i++)
        {
            GpuImage& c = apCascade[i] ? *apCascade[i] : m_kSunDummy;
            akImg[5 + i] = {m_hSunCompareSampler, c.sampledView, VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL};
        }
        akImg[9] = {m_hHfSampler ? m_hHfSampler : m_hVolSampler, kDepth.sampledView, SampledLayout(kDepth)};
        VkWriteDescriptorSet akWrites[kVolBindings];
        uint32_t n = 0;
        for (uint32_t i = 0; i < kVolBindings; i++)
        {
            bool bCompute = eBind == VK_PIPELINE_BIND_POINT_COMPUTE;
            if ((bCompute && (i == 4 || i == 9)) || (!bCompute && (i == 1 || i == 3 || i >= 5) && i != 9))
                continue;
            VkWriteDescriptorSet& wr = akWrites[n++];
            wr = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
            wr.dstBinding = i;
            wr.descriptorCount = 1;
            if (i == 0)
            {
                wr.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
                wr.pBufferInfo = &kUbo;
            }
            else
            {
                wr.descriptorType = (i == 1 || i == 3 || i == 12) ? VK_DESCRIPTOR_TYPE_STORAGE_IMAGE
                                                       : VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
                wr.pImageInfo = &akImg[i];
            }
        }
        vkCmdPushDescriptorSetKHR(hCmd, eBind, m_hVolPipeLayout, 0, n, akWrites);
    };

    VkMemoryBarrier2 kStep = {VK_STRUCTURE_TYPE_MEMORY_BARRIER_2};
    kStep.srcStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    kStep.srcAccessMask = VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT;
    kStep.dstStageMask = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT;
    kStep.dstAccessMask = VK_ACCESS_2_SHADER_SAMPLED_READ_BIT;
    VkDependencyInfo kStepDep = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    kStepDep.memoryBarrierCount = 1;
    kStepDep.pMemoryBarriers = &kStep;

    vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_COMPUTE, m_hVolInjectPipe);
    Push(VK_PIPELINE_BIND_POINT_COMPUTE);
    vkCmdDispatch(hCmd, (uiGW + 7) / 8, (uiGH + 7) / 8, uiGD);
    vkCmdPipelineBarrier2(hCmd, &kStepDep);
    if (bTemporal)
    {
        vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_COMPUTE, m_hVolTemporalPipe);
        Push(VK_PIPELINE_BIND_POINT_COMPUTE);
        vkCmdDispatch(hCmd, (uiGW + 7) / 8, (uiGH + 7) / 8, uiGD);
        vkCmdPipelineBarrier2(hCmd, &kStepDep);
    }
    vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_COMPUTE, m_hVolIntegratePipe);
    Push(VK_PIPELINE_BIND_POINT_COMPUTE);
    vkCmdDispatch(hCmd, (uiGW + 7) / 8, (uiGH + 7) / 8, 1);
    vkCmdPipelineBarrier2(hCmd, &kStepDep);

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
    vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, hApply);
    VkViewport vp = {(float)iVX, (float)iVY, (float)iVW, (float)iVH, 0.0f, 1.0f};
    vkCmdSetViewport(hCmd, 0, 1, &vp);
    vkCmdSetScissor(hCmd, 0, 1, &kView);
    Push(VK_PIPELINE_BIND_POINT_GRAPHICS);
    vkCmdDraw(hCmd, 3, 1, 0, 0);
    vkCmdEndRendering(hCmd);

    kColor.lastUse = kColor.lastMainUse = m_uiSerial;
    kDepth.lastUse = kDepth.lastMainUse = m_uiSerial;
    for (GpuImage* r : apVol)
        r->lastUse = r->lastMainUse = m_uiSerial;
    for (int i = 0; i < iCascades; i++)
        apCascade[i]->lastUse = apCascade[i]->lastMainUse = m_uiSerial;
    static char s_acStatus[96];
    snprintf(s_acStatus, sizeof(s_acStatus), "running, %ux%ux%u, %d cascades, history %s", uiGW, uiGH, uiGD,
             iCascades, bTemporal ? (bHistory ? "on" : "reset") : "off");
    g_pVolumetricStatus = s_acStatus;

    // The engine's next draw binds its own pipeline, descriptors, buffers and dynamic state again.
    m_hBoundPipeline = VK_NULL_HANDLE;
    m_bDynValid = m_bPushValid = m_bVBValid = false;
    m_hBoundUboBuffer = VK_NULL_HANDLE;
    m_hBoundIB = VK_NULL_HANDLE;
    m_bDynDirty = m_bKeyStateDirty = true;
}

void VulkanDevice::ApplyVolumetric(const VolumetricParams& kParams)
{
    VolumetricParams k = kParams;
    // The cascade surfaces stay alive while the worker uses them.
    CsRef<Surface> r0(k.kSun.apDepth[0]), r1(k.kSun.apDepth[1]), r2(k.kSun.apDepth[2]), r3(k.kSun.apDepth[3]);
    Emit([this, k, r0 = std::move(r0), r1 = std::move(r1), r2 = std::move(r2), r3 = std::move(r3)]() {
        W_ApplyVolumetric(k);
    });
}

}   // namespace vk
}   // namespace rhi
