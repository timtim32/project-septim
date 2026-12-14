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
#include <vector>

namespace rhi
{

ReplacementStatus g_kReplacementStatus = {};

namespace vk
{

namespace
{

// The shader hooks a registry row takes, where the backend has their resources (BuildReplacement).
enum : uint8_t
{
    kHookSun = 1,     // SUN_SHADOWS: the sun's terms take the cascades
    kHookSky = 2,     // SKY_AMBIENT: the flat ambient takes the sky ambient
    kHookPoint = 4,   // POINT_SHADOWS: each point light's terms take its slot's row
    kHookWater = 8,   // WATER_STYLES: the water style block
    kHookNoTag = 16,  // the pass adds to (or blends over) an earlier one: no sun record or sky mark (the receiver tag
                      // stays the earlier pass's)
};

struct ReplacementEntry
{
    uint64_t uiCode;     // FNV-1a 64 of the original bytecode
    bool bPixel;
    uint8_t uiClass;     // ReplacementClass
    const char* pName;   // package entry, for the log
    const char* pDefines;
    uint32_t uiSamplers; // the original's sampler mask the source expects
    uint32_t uiConsts;   // the original's float constant count the source expects
    const char* pSource;
    uint8_t uiHooks;     // kHook*
};

// Every pixel shader the engine compiles for lit world geometry, from its macro tables and the package-010
// bytecode (toolchain/tools/gen_replacement_table.py; replace-lighting-shader-families design D2).
struct GeneratedShader
{
    uint64_t uiCode;
    const char* pName;
    const char* pFamily;   // the HLSL file: ADTS, AD, DiffusePt, Specular, EnvMap, land, landlighting, hair, ...
    const char* pMacros;   // the engine's macros for this permutation
    uint32_t uiSamplers;
    uint32_t uiConsts;
};
const GeneratedShader kGenerated[] = {
#include "ReplacementTable.inc"
};

// The class of a generated shader: by its shader class (package prefix), the terrain by its HLSL file.
uint8_t ClassOf(const GeneratedShader& g)
{
    if (!strncmp(g.pName, "PAR", 3))
        return kReplaceParallax;
    if (!strncmp(g.pName, "SKIN", 4) || !strncmp(g.pName, "HAIR", 4) ||
        (!strcmp(g.pFamily, "EnvMap") && strstr(g.pMacros, "EYE")))
        return kReplaceSkin;
    if (!strncmp(g.pName, "GRASS", 5) || !strncmp(g.pName, "DISTLOD", 7) || !strncmp(g.pName, "ST", 2))
        return kReplaceVegetation;
    if (!strcmp(g.pFamily, "land") || !strcmp(g.pFamily, "landlighting"))
        return kReplaceLand;
    return kReplaceSLS;
}

// Sun shadow receivers, shared by the classes whose sun term takes the cascades (SLS and land.p). Spliced in front
// of the class source when the backend can bind the cascades (SUN_SHADOWS, and SUN_RECORD for the record).
// Sky ambient (VkSkyAmbient.cpp, RHI.h SkyAmbientParams): the world normal from the depth and the irradiance SH,
// times the previous frame's occlusion reprojected (s15). sky_ambient(flat) returns flat unchanged at strength 0 (and
// outside the world draw), so the receivers stay exact; sky_mark records the pixels that applied the occlusion.
const char kSkyAmbientPS[] = R"glsl(
layout(set = 0, binding = 51, std140) uniform SkyAmbient {
    vec4 sh[9];
    vec4 rot[3];    // view space -> world: world_i = dot(rot[i].xyz, v)
    vec4 proj;      // P00, P11, P20, P21
    vec4 proj2;     // P22, P32, strength (0: the flat ambient), unused
    vec4 viewport;  // x + 0.5, y + 0.5, width, height
    vec4 zrange;    // the viewport's MinZ and 1 / (MaxZ - MinZ), mark stride and rows (0: no occlusion)
    mat4 reproj;    // view space -> the previous frame's clip space
    vec4 aoView;    // the previous occlusion's world viewport (full pixels)
    vec4 aoMisc;    // 1 / its far plane, its half width and height
} sky;
layout(set = 0, binding = 31) uniform sampler2D sky_ao;   // s15: occlusion (r), linear depth (g), half size
float sky_z = 0.0;   // view depth when the occlusion was applied (0: not applied)
float sky_ao_factor = 1.0;

// The previous frame's occlusion at view-space position p: four half-size texels around its reprojection, weighted
// bilinearly and by depth similarity as the composite does; none similar (disoccluded) or outside: no occlusion.
// Fast path: one bilinear sample (linear sampler, s15) whose blended depth is within a quarter of the tolerance
// stands for the four texels (all of them similar, or the rest of tiny weight); elsewhere, at depth edges and
// disocclusions, the four taps.
float sky_occlusion(vec3 p) {
    vec4 c = sky.reproj * vec4(p, 1.0);
    if (c.w <= 0.0)
        return 1.0;
    vec2 ndc = c.xy / c.w;
    vec2 full = sky.aoView.xy + vec2(ndc.x * 0.5 + 0.5, 0.5 - ndc.y * 0.5) * sky.aoView.zw;
    if (any(lessThan(full, sky.aoView.xy)) || any(greaterThanEqual(full, sky.aoView.xy + sky.aoView.zw)))
        return 1.0;
    vec2 u = (full - 0.5) * 0.5;
    ivec2 b = ivec2(floor(u));
    vec2 f = u - vec2(b);
    ivec2 lo = ivec2((sky.aoView.xy + 1.0) * 0.5), hi = min(ivec2((sky.aoView.xy + sky.aoView.zw) * 0.5),
                                                            ivec2(sky.aoMisc.yz)) - 1;
    float zl = c.w * sky.aoMisc.x, tol = 0.05 * zl + sky.aoMisc.x, total = 0.0, wsum = 0.0;
    vec2 q = textureLod(sky_ao, (clamp(u, vec2(lo), vec2(hi)) + 0.5) / sky.aoMisc.yz, 0.0).rg;
    if (abs(q.y - zl) < 0.25 * tol)
        return q.x;
    for (int i = 0; i < 4; i++) {
        ivec2 e = ivec2(i & 1, i >> 1);
        vec2 v = texelFetch(sky_ao, clamp(b + e, lo, hi), 0).rg;
        float bw = (e.x != 0 ? f.x : 1.0 - f.x) * (e.y != 0 ? f.y : 1.0 - f.y);
        float w = bw * max(0.0, 1.0 - abs(v.y - zl) / tol);
        total += v.x * w;
        wsum += w;
    }
    return wsum > 0.05 ? total / wsum : 1.0;
}

vec3 sky_normal() {
    vec2 ndc = vec2(2.0 * (gl_FragCoord.x - sky.viewport.x) / sky.viewport.z - 1.0,
                    1.0 - 2.0 * (gl_FragCoord.y - sky.viewport.y) / sky.viewport.w);
    float z = sky.proj2.y / ((gl_FragCoord.z - sky.zrange.x) * sky.zrange.y - sky.proj2.x);
    vec3 p = vec3((ndc.x - sky.proj.z) * z / sky.proj.x, (ndc.y - sky.proj.w) * z / sky.proj.y, z);
    if (sky.zrange.z > 0.0) {
        sky_ao_factor = sky_occlusion(p);
        sky_z = z;
    }
    vec3 n = cross(dFdy(p), dFdx(p));
    float l = dot(n, n);
    if (!(l > 1e-30))
        return vec3(0.0, 0.0, 1.0);
    n *= inversesqrt(l);
    if (dot(n, p) > 0.0)
        n = -n;  // toward the camera
    return vec3(dot(sky.rot[0].xyz, n), dot(sky.rot[1].xyz, n), dot(sky.rot[2].xyz, n));
}

vec3 sky_F(vec3 n) {
    return sky.sh[0].rgb * 0.282095 + sky.sh[1].rgb * (0.488603 * n.y) + sky.sh[2].rgb * (0.488603 * n.z)
         + sky.sh[3].rgb * (0.488603 * n.x) + sky.sh[4].rgb * (1.092548 * n.x * n.y)
         + sky.sh[5].rgb * (1.092548 * n.y * n.z) + sky.sh[6].rgb * (0.315392 * (3.0 * n.z * n.z - 1.0))
         + sky.sh[7].rgb * (1.092548 * n.x * n.z) + sky.sh[8].rgb * (0.546274 * (n.x * n.x - n.y * n.y));
}

vec3 sky_ambient(vec3 flatAmb) {
    float s = sky.proj2.z;
    if (!(s > 0.0))
        return flatAmb;
    vec3 n = sky_normal();
    float lum = dot(flatAmb, vec3(0.2126, 0.7152, 0.0722)), c = sky.proj2.w;
    // Contrast c: the variation by direction times 1 + 2c, the floor down to (1 - c/2) of the flat ambient.
    vec3 F = max(1.0 + (sky_F(n) - 1.0) * (1.0 + 2.0 * c), 0.0);
    return max(flatAmb * (1.0 - 0.5 * c), mix(flatAmb, lum * F, s)) * sky_ao_factor;
}

// The alpha test of the draw (d3d_alpha_test) without the discard.
bool sky_alpha_pass(float a) {
    if (d3d_alpha_on == 0)
        return true;
    int func = rs.miscI.x;
    if (func == 8)
        return true;
    float av = round(clamp(a, 0.0, 1.0) * 255.0), rv = round(rs.alphaRef.x * 255.0);
    if (func == 1) return false;
    if (func == 2) return av < rv;
    if (func == 3) return av == rv;
    if (func == 4) return av <= rv;
    if (func == 5) return av > rv;
    if (func == 6) return av != rv;
    return av >= rv;
}

// After the colour: marks in the receiver tag (r) that this fragment applied the occlusion, unless it is killed or
// fails the alpha test. The tag keeps the last fragment that passed the depth test; the composite compares the
// depth.
void sky_mark(float alpha, bool killed) {
    if (sky_z <= 0.0 || killed || !sky_alpha_pass(alpha))
        return;
    repl_tag.x = floatBitsToUint(sky_z);
}
)glsl";

// The 16-tap Poisson disc of the PCSS filters (sun cascade 0 and the point-light atlas on Ultra), spliced in front
// of the sun and point shadow blocks.
const char kShadowDiskPS[] = R"glsl(
const vec2 shadow_disk[16] = vec2[](
    vec2(-0.94201624, -0.39906216), vec2(0.94558609, -0.76890725), vec2(-0.09418410, -0.92938870),
    vec2(0.34495938, 0.29387760), vec2(-0.91588581, 0.45771432), vec2(-0.81544232, -0.87912464),
    vec2(-0.38277543, 0.27676845), vec2(0.97484398, 0.75648379), vec2(0.44323325, -0.97511554),
    vec2(0.53742981, -0.47373420), vec2(-0.26496911, -0.41893023), vec2(0.79197514, 0.19090188),
    vec2(-0.24188840, 0.99706507), vec2(-0.81409955, 0.91437590), vec2(0.19984126, 0.78641367),
    vec2(0.14383161, -0.14100790));
// A per-pixel rotation of the disc (interleaved gradient noise), so the steps between taps turn into fine grain.
mat2 shadow_disk_rotation() {
    float a = 6.2831853 * fract(52.9829189 * fract(dot(gl_FragCoord.xy, vec2(0.06711056, 0.00583715))));
    return mat2(cos(a), sin(a), -sin(a), cos(a));
}
)glsl";

// Point-light shadow receivers (VkPointShadows.cpp): the atlas in s13 (comparison) and s14 (plain, the PCSS blocker
// search), the PointShadow block and the rows of light slots 0..3 (push constant). Spliced in front of the class
// sources whose permutation lights with point lights (POINT_SHADOWS). Each source multiplies only its point lights'
// terms by psh_visibility_for(term, slot); with no rows (psh.misc.x 0) the shaders stay exact copies.
const char kPointShadowPS[] = R"glsl(
layout(set = 0, binding = 53, std140) uniform PointShadow {
    vec4 proj;      // P00, P11, P20, P21 of the world camera
    vec4 proj2;     // P22, P32, softness (texels; PCSS light size scale), unused
    vec4 viewport;  // x + 0.5, y + 0.5, width, height
    vec4 zrange;    // the viewport's MinZ and 1 / (MaxZ - MinZ)
    vec4 atlas;     // 1 / width, 1 / height, face size, border texels
    vec4 rot[3];    // view space -> world: world_i = dot(rot[i].xyz, v)
    ivec4 misc;     // lights on, PCSS, debug, rows
    vec4 light[24]; // per row: [2r] position (view space), radius; [2r + 1] P22, P32, tan half angle, strength
    mat4 toFace[72];// per row and face (+X, -X, +Y, -Y, +Z, -Z): view space -> the face's clip space
} psh;
layout(push_constant) uniform PointShadowRows { ivec4 rows; } psh_rows;
layout(set = 0, binding = 29) uniform sampler2DShadow psh_atlas;
layout(set = 0, binding = 30) uniform sampler2D psh_raw;
vec3 psh_tint = vec3(1.0);
vec3 psh_p = vec3(0.0), psh_ng = vec3(0.0, 0.0, -1.0);
bool psh_on = false;

// At the top of the shader, in uniform control flow: the view position and the geometric normal from its derivatives.
void psh_prepare() {
    if (psh.misc.x <= 0)
        return;
    vec2 ndc = vec2(2.0 * (gl_FragCoord.x - psh.viewport.x) / psh.viewport.z - 1.0,
                    1.0 - 2.0 * (gl_FragCoord.y - psh.viewport.y) / psh.viewport.w);
    float z = psh.proj2.y / ((gl_FragCoord.z - psh.zrange.x) * psh.zrange.y - psh.proj2.x);
    vec3 p = vec3((ndc.x - psh.proj.z) * z / psh.proj.x, (ndc.y - psh.proj.w) * z / psh.proj.y, z);
    vec3 ng = cross(dFdy(p), dFdx(p));
    ng *= inversesqrt(max(dot(ng, ng), 1e-30));
    if (dot(ng, p) > 0.0)
        ng = -ng;  // toward the camera
    psh_p = p;
    psh_ng = ng;
    psh_on = true;
}

vec3 psh_world(vec3 v) {
    return vec3(dot(psh.rot[0].xyz, v), dot(psh.rot[1].xyz, v), dot(psh.rot[2].xyz, v));
}

float psh_gather(vec2 c, float z) {
    return dot(textureGather(psh_atlas, c, z), vec4(1.0));
}

// The sun's PCF (ssh_pcf) inside one face: a 3x3 grid of bilinear compares r texels apart, clamped to the face, with
// the gather early out at the corner taps (and the centre when r > 1).
float psh_pcf(vec2 s, float z, vec2 lo, vec2 hi, float r) {
    vec2 d = psh.atlas.xy * r;
    float g = psh_gather(clamp(s - d, lo, hi), z) + psh_gather(clamp(s + d, lo, hi), z)
            + psh_gather(clamp(s + vec2(d.x, -d.y), lo, hi), z) + psh_gather(clamp(s + vec2(-d.x, d.y), lo, hi), z);
    float gn = 16.0;
    if (r > 1.0) {
        g += psh_gather(s, z);
        gn = 20.0;
    }
    if (g == 0.0 || g == gn)
        return g / gn;
    float sum = 0.0;
    for (int y = -1; y <= 1; y++)
        for (int x = -1; x <= 1; x++)
            sum += textureLod(psh_atlas, vec3(clamp(s + vec2(float(x), float(y)) * d, lo, hi), z), 0.0);
    return sum * (1.0 / 9.0);
}

// The sun's PCSS (ssh_pcss) for a sphere light of radius 8 units times the softness: a blocker search over the raw
// depth (s14), the penumbra from the blockers' distance, filtered with the rotated disc; both radii stay inside the
// face's border.
float psh_pcss(vec2 s, float z, vec2 lo, vec2 hi, float dist, float texel, vec4 L1) {
    float size = 8.0 * max(psh.proj2.z, 0.05);
    float maxR = psh.atlas.w - 1.0;
    float search = clamp(size / texel, 1.0, maxR);
    mat2 rot = shadow_disk_rotation();
    float sum = 0.0, count = 0.0;
    for (int k = 0; k < 16; k++) {
        float b = textureLod(psh_raw, clamp(s + rot * shadow_disk[k] * (search * psh.atlas.xy), lo, hi), 0.0).r;
        if (b < z) {
            sum += L1.y / (b - L1.x);  // the blocker's distance along the face
            count += 1.0;
        }
    }
    if (count == 0.0)
        return 1.0;
    float blocker = max(sum / count, 1.0);
    float r = clamp((dist - blocker) * size / blocker / texel, 1.0, maxR);
    float vis = 0.0;
    for (int k = 0; k < 16; k++)
        vis += textureLod(psh_atlas, vec3(clamp(s + rot * shadow_disk[k] * (r * psh.atlas.xy), lo, hi), z), 0.0);
    return vis * (1.0 / 16.0);
}

// How much of the light in slot (0..3) reaches this pixel (1 = lit); the atlas is read only where the light's term is
// not zero (outside its radius or facing away the term is zero already).
float psh_visibility_for(vec3 term, int slot) {
    if (!psh_on || !any(notEqual(term, vec3(0.0))))
        return 1.0;
    int row = psh_rows.rows[slot];
    if (row < 0 || row >= psh.misc.w)
        return 1.0;
    vec4 L0 = psh.light[2 * row], L1 = psh.light[2 * row + 1];
    if (!(L1.w > 0.0))
        return 1.0;
    vec3 v = psh_p - L0.xyz;
    if (dot(v, v) >= L0.w * L0.w)
        return 1.0;
    float F = psh.atlas.z;
    vec3 a = abs(psh_world(v));
    float texel = 2.0 * max(max(a.x, a.y), a.z) * L1.z / F;
    // Normal offset (1.5 texels at this distance) against acne on slopes, one texel of depth against acne head on.
    vec3 pb = psh_p + psh_ng * (1.5 * texel);
    vec3 w = psh_world(pb - L0.xyz);
    vec3 b = abs(w);
    int face;
    float dist;
    if (b.x >= b.y && b.x >= b.z) {
        face = w.x > 0.0 ? 0 : 1;
        dist = b.x;
    } else if (b.y >= b.z) {
        face = w.y > 0.0 ? 2 : 3;
        dist = b.y;
    } else {
        face = w.z > 0.0 ? 4 : 5;
        dist = b.z;
    }
    vec4 c = psh.toFace[row * 6 + face] * vec4(pb, 1.0);
    vec2 uv = vec2(c.x / c.w * 0.5 + 0.5, 0.5 - c.y / c.w * 0.5);
    float z = L1.x + L1.y / max(dist - texel, 1.0);
    vec2 org = vec2(float(face), float(row)) * F;
    vec2 lo = (org + 0.5) * psh.atlas.xy, hi = (org + F - 0.5) * psh.atlas.xy;
    vec2 st = clamp((org + uv * F) * psh.atlas.xy, lo, hi);
    float vis = psh.misc.y != 0 ? psh_pcss(st, z, lo, hi, dist, texel, L1)
                                : psh_pcf(st, z, lo, hi, max(1.0, psh.proj2.z));
    vis = mix(1.0, vis, L1.w);
    if (psh.misc.z != 0) {
        const vec3 kTint[6] = vec3[](vec3(1.0, 0.45, 0.45), vec3(0.45, 1.0, 0.45), vec3(0.45, 0.6, 1.0),
                                     vec3(1.0, 1.0, 0.4), vec3(1.0, 0.5, 1.0), vec3(0.4, 1.0, 1.0));
        psh_tint = kTint[row % 6];
    }
    return vis;
}
)glsl";

const char kSunShadowPS[] = R"glsl(
#ifdef SUN_SHADOWS
// Sun shadow cascades (VkSunShadows.cpp): the depth maps in s8..s11 (comparison) and s12 (plain, cascade 0), the
// block with the matrices from view space into each cascade, the projection and the draw's viewport.
layout(set = 0, binding = 49, std140) uniform SunShadow {
    mat4 toShadow[4];
    vec4 splitFar;
    vec4 texelWorld;
    vec4 depthRange;
    vec4 proj;      // P00, P11, P20, P21
    vec4 proj2;     // P22, P32, softness, fade share
    vec4 viewport;  // x + 0.5, y + 0.5, width, height
    vec4 zrange;    // the viewport's MinZ and 1 / (MaxZ - MinZ), the shadow's strength
    ivec4 misc;     // cascades, PCSS, debug, record stride (0: no record)
} ssh;
float ssh_z = 0.0;
layout(set = 0, binding = 24) uniform sampler2DShadow ssh_c0;
layout(set = 0, binding = 25) uniform sampler2DShadow ssh_c1;
layout(set = 0, binding = 26) uniform sampler2DShadow ssh_c2;
layout(set = 0, binding = 27) uniform sampler2DShadow ssh_c3;
layout(set = 0, binding = 28) uniform sampler2D ssh_r0;

vec3 ssh_tint = vec3(1.0);

// The pixel's position in the world camera's view space, from its depth and the projection.
vec3 ssh_view_pos() {
    vec2 ndc = vec2(2.0 * (gl_FragCoord.x - ssh.viewport.x) / ssh.viewport.z - 1.0,
                    1.0 - 2.0 * (gl_FragCoord.y - ssh.viewport.y) / ssh.viewport.w);
    float z = ssh.proj2.y / ((gl_FragCoord.z - ssh.zrange.x) * ssh.zrange.y - ssh.proj2.x);
    return vec3((ndc.x - ssh.proj.z) * z / ssh.proj.x, (ndc.y - ssh.proj.w) * z / ssh.proj.y, z);
}

// The filter runs only where the sun's term is not zero (ssh_sun_filter), outside uniform control flow, so the taps
// take level 0 explicitly (the maps have one level: the same result as the implicit level).
float ssh_tap(int i, vec3 c) {
    if (i == 0) return textureLod(ssh_c0, c, 0.0);
    if (i == 1) return textureLod(ssh_c1, c, 0.0);
    if (i == 2) return textureLod(ssh_c2, c, 0.0);
    return textureLod(ssh_c3, c, 0.0);
}

// The depth test of the 2x2 texels a bilinear tap at c.xy reads (1 = lit), summed.
float ssh_gather(int i, vec3 c) {
    vec4 g;
    if (i == 0) g = textureGather(ssh_c0, c.xy, c.z);
    else if (i == 1) g = textureGather(ssh_c1, c.xy, c.z);
    else if (i == 2) g = textureGather(ssh_c2, c.xy, c.z);
    else g = textureGather(ssh_c3, c.xy, c.z);
    return dot(g, vec4(1.0));
}

vec2 ssh_texel(int i) {
    if (i == 0) return 1.0 / vec2(textureSize(ssh_c0, 0));
    if (i == 1) return 1.0 / vec2(textureSize(ssh_c1, 0));
    if (i == 2) return 1.0 / vec2(textureSize(ssh_c2, 0));
    return 1.0 / vec2(textureSize(ssh_c3, 0));
}

// Texture coordinates (xy) and depth (z) of view-space p in cascade i.
vec3 ssh_coord(int i, vec3 p) {
    vec4 c = ssh.toShadow[i] * vec4(p, 1.0);
    return vec3(c.x * 0.5 + 0.5, 0.5 - c.y * 0.5, c.z);
}

// Filtered depth test: a 3x3 grid of bilinear comparisons, r texels apart (one texel: a smooth 4x4 footprint).
// Early out: gathers at the four corner taps (and the centre when r > 1) read the texels of those taps; all lit or
// all shadowed (most pixels: open sun or deep shadow) returns that value without the nine taps. At r = 1 the corner
// taps cover every texel the nine read, so the result is exact; at wider r only a caster thinner than the gaps between
// the gathered taps, away from the centre, could be missed.
float ssh_pcf(int i, vec3 s, float r) {
    vec2 d = ssh_texel(i) * r;
    float g = ssh_gather(i, vec3(s.xy - d, s.z)) + ssh_gather(i, vec3(s.xy + d, s.z))
            + ssh_gather(i, vec3(s.xy + vec2(d.x, -d.y), s.z)) + ssh_gather(i, vec3(s.xy + vec2(-d.x, d.y), s.z));
    float gn = 16.0;
    if (r > 1.0) {
        g += ssh_gather(i, s);
        gn = 20.0;
    }
    if (g == 0.0 || g == gn)
        return g / gn;
    float sum = 0.0;
    for (int y = -1; y <= 1; y++)
        for (int x = -1; x <= 1; x++)
            sum += ssh_tap(i, vec3(s.xy + vec2(float(x), float(y)) * d, s.z));
    return sum * (1.0 / 9.0);
}

// Soft shadows in cascade 0 on ultra (PCSS): sharp where a caster touches the receiver, wider with distance. The sun
// is a disc of angular radius 0.5 degrees times the softness setting (the real sun is 0.27; a wider disc reads
// better at Oblivion's scale). A blocker search over the raw depth (s12) finds the casters' mean depth; the penumbra
// is that distance times the disc's tangent. Both use a 16-tap Poisson disc turned per pixel, so the steps between
// taps turn into fine grain instead of bands (shadow_disk, kShadowDiskPS, shared with the point-light shadows).
float ssh_pcss(vec3 s) {
    vec2 tx = ssh_texel(0);
    float tanSun = 0.0087269 * max(ssh.proj2.z, 0.05);
    float texel = ssh.texelWorld[0];
    // Casters up to 1500 units above the receiver widen the search; at least two texels, at most 32.
    float search = clamp(1500.0 * tanSun / texel, 2.0, 32.0);
    mat2 rot = shadow_disk_rotation();
    float sum = 0.0, count = 0.0;
    for (int k = 0; k < 16; k++)
    {
        float d = textureLod(ssh_r0, s.xy + rot * shadow_disk[k] * (search * tx), 0.0).r;
        if (d < s.z)
        {
            sum += d;
            count += 1.0;
        }
    }
    if (count == 0.0)
        return 1.0;
    float penumbra = (s.z - sum / count) * ssh.depthRange[0] * tanSun / texel;
    float r = clamp(penumbra, 1.0, search);
    float vis = 0.0;
    for (int k = 0; k < 16; k++)
        vis += textureLod(ssh_c0, vec3(s.xy + rot * shadow_disk[k] * (r * tx), s.z), 0.0);
    return vis * (1.0 / 16.0);
}

// How much of the sun reaches this pixel (1 = lit), in two steps: ssh_sun_prepare at the top of the shader, in uniform
// control flow (view position, the geometric normal from its derivatives, the cascade and the biased coordinates),
// and ssh_sun_filter only where the sun's term is not zero (the filter's value is multiplied by zero elsewhere).
int ssh_i = -1;      // the cascade, -1: outside the cascades (lit)
vec3 ssh_s;          // coordinates and depth in cascade ssh_i
float ssh_r = 1.0;   // the PCF's width in texels
bool ssh_sun_prepare() {
    int n = ssh.misc.x;
    if (n <= 0)
        return false;
    vec3 p = ssh_view_pos();
    ssh_z = p.z;
    vec3 dpx = dFdx(p), dpy = dFdy(p);
    vec3 ng = cross(dpy, dpx);
    ng *= inversesqrt(max(dot(ng, ng), 1e-30));
    if (dot(ng, p) > 0.0)
        ng = -ng;  // toward the camera
    float z = p.z;
    if (z >= ssh.splitFar[n - 1])
        return false;
    int i = 0;
    while (i < n - 1 && z >= ssh.splitFar[i])
        i++;
    float texel = ssh.texelWorld[i];
    // Normal offset (1.5 texels) against acne on slopes, and one texel of depth against acne on flat ground.
    vec3 s = ssh_coord(i, p + ng * (1.5 * texel));
    s.z -= texel / ssh.depthRange[i];
    s.xy = clamp(s.xy, vec2(0.0), vec2(1.0));
    ssh_i = i;
    ssh_s = s;
    ssh_r = max(1.0, ssh.proj2.z * ssh.texelWorld[0] / texel);
    if (ssh.misc.z != 0)
        ssh_tint = i == 0 ? vec3(1.0, 0.45, 0.45) : i == 1 ? vec3(0.45, 1.0, 0.45) : i == 2 ? vec3(0.45, 0.6, 1.0)
                                                                                     : vec3(1.0, 1.0, 0.4);
    return true;
}

float ssh_sun_filter() {
    int i = ssh_i, n = ssh.misc.x;
    if (i < 0)
        return 1.0;
    float vis = i == 0 && ssh.misc.y != 0 ? ssh_pcss(ssh_s) : ssh_pcf(i, ssh_s, ssh_r);
    float start = i > 0 ? ssh.splitFar[i - 1] : 0.0;
    if (i == n - 1)
    {
        float fadeStart = ssh.splitFar[i] - ssh.proj2.w * (ssh.splitFar[i] - start);
        vis = mix(vis, 1.0, smoothstep(fadeStart, ssh.splitFar[i], ssh_z));
    }
    return mix(1.0, vis, ssh.zrange.z);
}

// The sun's visibility for a term: the filter only where the term is not zero.
float ssh_sun_visibility_for(vec3 term) {
    return any(notEqual(term, vec3(0.0))) ? ssh_sun_filter() : 1.0;
}
#ifdef SUN_RECORD
// Writes this fragment into the record (the receiver tag's g; per pixel of the world target: view depth as half in
// the high 16 bits, sun visibility and the sun's share of the light in 8 bits each): sun is the sun's term as lit,
// light the whole light it is part of, visAll how much of the sun the shadows leave. The contact shadows read it to
// take only the sun that is left, and compare the depth.
void ssh_record(vec3 sun, vec3 light, float visAll, bool killed) {
    if (ssh.misc.w > 0 && ssh.misc.x > 0 && !killed && ssh_z > 0.0)
    {
        const vec3 kLuma = vec3(0.2126, 0.7152, 0.0722);
        float shareSun = clamp(dot(sun, kLuma) / max(dot(light, kLuma), 1e-4), 0.0, 1.0);
        repl_tag.y = (packHalf2x16(vec2(ssh_z, 0.0)) << 16) | (uint(visAll * 255.0 + 0.5) << 8)
                     | uint(shareSun * 255.0 + 0.5);
    }
}
#endif
#endif
)glsl";

// ShadowLightShader's ADTS.p, pixel stage (package 010, ps_2_x): the first pass of a lit object (ambient, the sun or the
// first light, one more point light, specular, the texture), for SLS2000-2022 and the parallax and skin classes
// (replace-lighting-shader-families). The original macros select the permutation:
//   PROJ_SHADOW    the sun is scaled by mask * (shadow - 1) + 1 (the canopy and actor shadow maps, s6 at t7.xy and s7
//                  at t7.zw)
//   SI             the glow map (s4) times EmittanceColor (c6) adds to the ambient
//   HAIR           the hair layer (s4, blended by its alpha) over the base, tinted by c6 through v0.y; its highlight
//                  runs along the hair (SPECULAR)
//   LIGHTS=2       one point light (c3): direction t2, attenuation map s5 at t4 (with SPECULAR: t5, and t4 its half
//                  vector)
//   SPECULAR       the sun's highlight from the half vector t3 and the normal map's gloss (s1 alpha)
//   STBB           the sun scaled by 0.85 (SpeedTree branches)
//   LODLANDCLIP    no vertex colours; darkened by a noise lookup of s6 at t0 * 20, and without PROJ_SHADOW discarded
//                  where t7.x > 0.1 (MODELSPACENORM: the normal map is in model space, the same in the pixel stage)
// Other inputs: t0.xy base and normal map coordinates, t1.xyz the sun's direction, v0 vertex colour, v1 fog colour and
// amount. Constants: c1 AmbientColor (a = material alpha), c2 the sun's colour, c7 Toggles (x > 0: vertex colours,
// y > 0: fog in the shader, z: specular power). Every expression keeps the translation's order of additions and
// multiply-adds, so both compile alike; each light's terms take their own visibility (design D3).
const char kAdtsPS[] = R"glsl(
#ifdef PROJ_SHADOW
#define SHADOW_MAP
#endif
#ifdef SI
#define GLOW
#endif
#if defined(LIGHTS) && LIGHTS == 2
#define POINT_LIGHT
#endif
#ifdef STBB
#define SUN_SCALE 0.85
#endif
#ifdef LODLANDCLIP
#define FADE_NOISE
#endif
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

// PARALLAX (PAR2000-2011, PAR2026-2029): the base and normal maps are read at the coordinates shifted by the height in
// the base map's alpha along the view vector t6; the glow map stays at t0.
#ifdef PARALLAX
vec2 sls_uv() {
    float height = texture(s0, t0.xy).w;
    vec2 offset = vec2(min(inversesqrt(abs(dot(t6.xyz, t6.xyz))), 3.402823466e+38)) * t6.xy;
    return offset * vec2(height * 0.04 + -0.02) + t0.xy;
}
// The base map's alpha is the height there, so the output alpha is the material's alone.
float sls_alpha(vec4 base) {
    return AmbientColor.a;
}
#else
vec2 sls_uv() {
    return t0.xy;
}
float sls_alpha(vec4 base) {
    return base.a * AmbientColor.a;
}
#endif

#ifdef HAIR
vec3 sls_hair_albedo(vec3 base) {
    vec4 layer = texture(s4, t0.xy);
    vec3 tint = v0.yyy * (vec3(-0.5) + EmittanceColor.rgb) + vec3(0.5);
    return (tint + tint) * mix(base, layer.rgb, layer.www);
}

#ifdef SPECULAR
// The hair's highlight: along the strand t (the normal bent toward +z), from the angle between the light and the half
// vector around it.
float sls_hair_spec(vec3 n, vec3 h, float gloss) {
    vec2 a = n.xy * 0.5;
    float aw = n.z * 0.5 + 1.0;
    vec3 b = n * 0.5 + vec3(-0.0, -0.0, 1.0);
    float d = a.x * b.x;
    d = a.y * b.y + d;
    d = aw * b.z + d;
    vec3 t = b * min(inversesqrt(abs(d)), 3.402823466e+38);
    float th = dot(t, h);
    float x = clamp(abs(-th + dot(t, t1.xyz)), 0.0, 1.0);
    return (gloss * 0.7) * d3d_pow(-x + 1.0, 30.0);
}
#endif
#endif

#if defined(SPECULAR) && defined(POINT_LIGHT)
// SPECULAR LIGHTS=2 (SLS2021, SLS2022 with SI): t3 and t4 the sun's and the point light's half vectors, t5 the
// attenuation map coordinates.
vec4 repl_main() {
    vec2 uv = sls_uv();
#ifdef SUN_SHADOWS
    ssh_sun_prepare();
#endif
#ifdef POINT_SHADOWS
    psh_prepare();
#endif
    vec4 nmap = texture(s1, uv);
    vec3 hp = sls_normalize(t4.xyz);
    vec3 nb = nmap.xyz + vec3(-0.5);
    nb = nb + nb;
    vec3 n = sls_normalize(nb);
    float specP = nmap.w * d3d_pow(clamp(dot(n, hp), 0.0, 1.0), Toggles.z);
    vec3 lp = sls_normalize(t2.xyz);
    float ndlP = dot(n, lp);
    float edgeP = specP * max(ndlP + 0.5, 0.0);
    float sP = (-ndlP + 0.2 >= 0.0) ? edgeP : specP;
    vec3 specPoint = vec3(sP) * PointColor.xyz;
    float atten = clamp(-texture(s5, t5.zw).x + (-texture(s5, t5.xy).x + 1.0), 0.0, 1.0);
    vec4 base = texture(s0, uv);
    vec3 hs = sls_normalize(t3.xyz);
    float specS = nmap.w * d3d_pow(clamp(dot(n, hs), 0.0, 1.0), Toggles.z);
    float ndlS = dot(n, t1.xyz);
    float edgeS = specS * max(ndlS + 0.5, 0.0);
    float sS = (-ndlS + 0.2 >= 0.0) ? edgeS : specS;
    vec3 pointSpec = clamp(specPoint * vec3(atten), 0.0, 1.0);
    vec3 sunSpec = clamp(vec3(sS) * PSLightColor.xyz, 0.0, 1.0);
    vec3 albedo = Toggles.x <= 0.0 ? base.xyz : base.xyz * v0.xyz;
    vec3 point = vec3(clamp(ndlP, 0.0, 1.0)) * PointColor.xyz;
    point = vec3(atten) * point;
    vec3 sun = PSLightColor.xyz * vec3(clamp(ndlS, 0.0, 1.0));
#ifdef SUN_SHADOWS
    float sunVis = ssh_sun_visibility_for(sun + sunSpec);
    sun *= sunVis;
    sunSpec *= sunVis;
#endif
#ifdef POINT_SHADOWS
    float pointVis = psh_visibility_for(point + pointSpec, 1);
    point *= pointVis;
    pointSpec *= pointVis;
#endif
    vec3 specular = pointSpec + sunSpec;
    vec3 ambientBase = AmbientColor.xyz;
#ifdef SKY_AMBIENT
    ambientBase = sky_ambient(ambientBase);
#endif
#ifdef GLOW
    vec3 ambient = EmittanceColor.xyz * texture(s4, t0.xy).xyz + ambientBase;
#else
    vec3 ambient = ambientBase;
#endif
    vec3 light = max((sun + point) + ambient, 0.0);
    vec3 lit = light * albedo + specular;
    vec3 color = Toggles.y <= 0.0 ? lit : mix(lit, v1.xyz, v1.www);
#ifdef SUN_SHADOWS
    color *= ssh_tint;
#endif
#ifdef POINT_SHADOWS
    color *= psh_tint;
#endif
#ifdef SUN_RECORD
    ssh_record(sun, light, sunVis, false);
#endif
#ifdef SKY_AMBIENT
    sky_mark(sls_alpha(base), false);
#endif
    return vec4(color, sls_alpha(base));
}
#else
vec4 repl_main() {
    vec2 uv = sls_uv();
#ifdef SUN_SHADOWS
    ssh_sun_prepare();
#endif
#ifdef POINT_SHADOWS
    psh_prepare();
#endif
#ifdef FADE_NOISE
#ifndef SHADOW_MAP
    if (-(t7.x + -0.1) < 0.0) d3d_killed = true;
#endif
    float noise = texture(s6, t0.xy * 20.0).x;
#endif
    vec4 nmap = texture(s1, uv);
    vec4 base = texture(s0, uv);
    vec3 n = sls_normalize(nmap.xyz * 2.0 - 1.0);
#ifdef SPECULAR
    float ndl = dot(n, t1.xyz);
#ifdef HAIR
    float spec = sls_hair_spec(n, sls_normalize(t3.xyz), nmap.a);
#else
    float spec = nmap.a * d3d_pow(clamp(dot(n, sls_normalize(t3.xyz)), 0.0, 1.0), Toggles.z);
#endif
    float edge = spec * max(ndl + 0.5, -0.0);
    vec3 specular = clamp((-ndl + 0.2 >= 0.0 ? edge : spec) * PSLightColor.rgb, 0.0, 1.0);
    vec3 sun = clamp(ndl, 0.0, 1.0) * PSLightColor.rgb;
#else
    vec3 sun = PSLightColor.rgb * clamp(dot(n, t1.xyz), 0.0, 1.0);
#endif
#ifdef SUN_SCALE
    sun *= SUN_SCALE;
#endif
#ifdef SUN_SHADOWS
#ifdef SPECULAR
    float sunVis = ssh_sun_visibility_for(sun + specular);
    specular *= sunVis;
#else
    float sunVis = ssh_sun_visibility_for(sun);
#endif
    sun *= sunVis;
#endif
#ifdef SHADOW_MAP
    vec3 shadow = texture(s7, t7.zw).x * (texture(s6, t7.xy).rgb - 1.0) + 1.0;
    sun *= shadow;
#ifdef SPECULAR
    specular *= shadow;
#endif
#endif
    vec3 ambientBase = AmbientColor.rgb;
#ifdef SKY_AMBIENT
    ambientBase = sky_ambient(ambientBase);
#endif
#ifdef GLOW
    vec3 ambient = EmittanceColor.rgb * texture(s4, t0.xy).rgb + ambientBase;
#else
    vec3 ambient = ambientBase;
#endif
#ifdef POINT_LIGHT
    float atten = clamp(-texture(s5, t4.zw).x + (-texture(s5, t4.xy).x + 1.0), 0.0, 1.0);
    vec3 point = atten * (clamp(dot(n, sls_normalize(t2.xyz)), 0.0, 1.0) * PointColor.rgb);
#ifdef POINT_SHADOWS
    point *= psh_visibility_for(point, 1);
#endif
    vec3 light = max((sun + point) + ambient, 0.0);
#elif defined(SPECULAR)
    vec3 light = max(sun + ambient, -0.0);
#else
    vec3 light = max(sun + ambient, 0.0);
#endif
#if defined(HAIR)
    vec3 albedo = sls_hair_albedo(base.rgb);
#elif !defined(FADE_NOISE)
    vec3 albedo = Toggles.x > 0.0 ? base.rgb * v0.rgb : base.rgb;
#endif
#if defined(SPECULAR)
    vec3 lit = light * albedo + specular;
    vec3 color = Toggles.y > 0.0 ? mix(lit, v1.rgb, v1.www) : lit;
#elif defined(FADE_NOISE)
    vec3 color = sls_fog(base.rgb * light, vec3(noise * 0.5 + 0.5));
#else
    vec3 color = sls_fog(light, albedo);
#endif
#ifdef SUN_SHADOWS
    color *= ssh_tint;
#endif
#ifdef POINT_SHADOWS
    color *= psh_tint;
#endif
#ifdef SUN_RECORD
#if defined(FADE_NOISE) && !defined(SHADOW_MAP)
    bool sshKilled = d3d_killed;
#else
    bool sshKilled = false;
#endif
    float visAll = sunVis;
#ifdef SHADOW_MAP
    visAll *= clamp(dot(shadow, vec3(0.2126, 0.7152, 0.0722)), 0.0, 1.0);
#endif
    ssh_record(sun, light, visAll, sshKilled);
#endif
#ifdef SKY_AMBIENT
#if defined(FADE_NOISE) && !defined(SHADOW_MAP)
    sky_mark(sls_alpha(base), d3d_killed);
#else
    sky_mark(sls_alpha(base), false);
#endif
#endif
    return vec4(color, sls_alpha(base));
}
#endif
)glsl";

// Specular.p, the additive highlight passes (SLS2037-2042 2x_SPECULARDIR/PT, PAR2023-2025): one light's highlight
// added over the lit object. Macros: POINT (the light is a point light in slot 0, attenuated by s3 at t5), HAIR (the
// strand highlight), PROJ_SHADOW (the canopy map: s4 at t6.xy, mask s5 at t6.zw), PARALLAX (the coordinates shifted by
// the height in s1's alpha along t7). Inputs: t0.xy normal map coordinates (s0, a = gloss), t1 the light's direction,
// t3 the half vector; c2 the light's colour, c7.z the specular power. Output: the highlight saturated, alpha its sum.
// The light's visibility scales the highlight before the canopy and the attenuation (design D3).
const char kSpecularPS[] = R"glsl(
vec3 spc_normalize(vec3 v) {
    return v * vec3(min(inversesqrt(dot(v, v)), FLT_MAX));
}

vec4 repl_main() {
#ifdef SUN_SHADOWS
    ssh_sun_prepare();
#endif
#ifdef POINT_SHADOWS
    psh_prepare();
#endif
#ifdef PARALLAX
    float height = texture(s1, t0.xy).w;
    vec2 offset = vec2(min(inversesqrt(abs(dot(t7.xyz, t7.xyz))), FLT_MAX)) * t7.xy;
    vec2 uv = offset * vec2(height * 0.04 + -0.02) + t0.xy;
#else
    vec2 uv = t0.xy;
#endif
    vec4 nmap = texture(s0, uv);
    vec3 nb = nmap.xyz + vec3(-0.5);
    nb = nb + nb;
    vec3 n = spc_normalize(nb);
#ifdef HAIR
    vec2 a = n.xy * 0.5;
    float aw = n.z * 0.5 + 1.0;
    vec3 b = n * 0.5 + vec3(-0.0, -0.0, 1.0);
    float d = a.x * b.x;
    d = a.y * b.y + d;
    d = aw * b.z + d;
    vec3 t = b * vec3(min(inversesqrt(abs(d)), FLT_MAX));
    float th = dot(t, spc_normalize(t3.xyz));
    vec3 l = spc_normalize(t1.xyz);
    float gloss = nmap.w * 0.7;
    float x = clamp(abs(-th + dot(t, l)), 0.0, 1.0);
    float spec = gloss * d3d_pow(-x + 1.0, 30.0);
#else
    float spec = nmap.w * d3d_pow(clamp(dot(n, spc_normalize(t3.xyz)), 0.0, 1.0), psc.c[7].z);
    vec3 l = spc_normalize(t1.xyz);
#endif
    float ndl = dot(n, l);
    float edge = spec * max(ndl + 0.5, -0.0);
    float sel = (-ndl + 0.2 >= 0.0) ? edge : spec;
    vec3 term = vec3(sel) * psc.c[2].xyz;
#if defined(POINT) && defined(POINT_SHADOWS)
    term *= psh_visibility_for(term, 0);
#elif !defined(POINT) && defined(SUN_SHADOWS)
    term *= ssh_sun_visibility_for(term);
#endif
#ifdef PROJ_SHADOW
    vec3 shadow = vec3(texture(s5, t6.zw).x) * (texture(s4, t6.xy).xyz + vec3(-1.0)) + vec3(1.0);
    term = term * shadow;
#endif
#ifdef POINT
    float atten = clamp(-texture(s3, t5.zw).x + (-texture(s3, t5.xy).x + 1.0), 0.0, 1.0);
    term = term * vec3(atten);
#endif
    vec4 color = vec4(clamp(term, 0.0, 1.0), dot(term, vec3(1.0)));
#if defined(SUN_SHADOWS) && !defined(POINT)
    color.rgb *= ssh_tint;
#endif
#if defined(POINT_SHADOWS) && defined(POINT)
    color.rgb *= psh_tint;
#endif
    return color;
}
)glsl";

// EnvMap.p EYE, the eyes' reflection pass (SLS2045; additive): the cube map (s1) along the reflection of the view (t2)
// about the normal (t1.xyz), times the base map's alpha (s0), the material alpha, the vertex colour (Toggles.x) and the
// sun's colour (c2), times t1.w and 3. The sun's visibility scales it after the sun's colour.
const char kEnvMapEyePS[] = R"glsl(
vec4 repl_main() {
#ifdef SUN_SHADOWS
    ssh_sun_prepare();
#endif
    vec3 nb = t1.xyz + vec3(-0.5);
    nb = nb + nb;
    vec3 e = t2.xyz * vec3(min(inversesqrt(dot(t2.xyz, t2.xyz)), FLT_MAX));
    float ne = dot(nb, e);
    float nn = dot(nb, nb);
    float ne2 = ne + ne;
    vec3 r = vec3(ne2) * nb + -(e * vec3(nn));
    vec3 env = texture(s1, r).xyz * vec3(texture(s0, t0.xy).w);
    env = env * psc.c[1].www;
    env = psc.c[7].x <= 0.0 ? env : env * v0.xyz;
    env = env * psc.c[2].xyz;
#ifdef SUN_SHADOWS
    env *= ssh_sun_visibility_for(env);
#endif
    env = env * t1.www;
    env = env * vec3(3.0);
#ifdef SUN_SHADOWS
    env *= ssh_tint;
#endif
    return vec4(env, 1.0);
}
)glsl";

// ADTS FACEGENBLEND, the FaceGen skin (SKIN2000-2003): the base map (s0) plus twice the detail offset (s2), times twice
// the tint map (s3), doubled; the sun's term (and the point light's with LIGHTS=2) has a rim, the cubed complement of
// N.V (t6 the view vector), at half the light's colour. PROJ_SHADOW: the canopy map (s6 at t7.xy, mask s7 at t7.zw)
// scales the sun's term; LIGHTS=2: the point light (t2 its direction, attenuation s5 at t4) in slot 1. The sun's
// visibility scales the sun's term with its rim, the point light's its term (design D3).
const char kSkinPS[] = R"glsl(
#ifdef PROJ_SHADOW
#define SHADOW_MAP
#endif
#if defined(LIGHTS) && LIGHTS == 2
#define POINT_LIGHT
#endif
#define AmbientColor psc.c[1]
#define PSLightColor psc.c[2]
#define PointColor psc.c[3]
#define Toggles psc.c[7]

vec3 skn_normalize(vec3 v) {
    return v * vec3(min(inversesqrt(dot(v, v)), FLT_MAX));
}

vec4 repl_main() {
#ifdef SUN_SHADOWS
    ssh_sun_prepare();
#endif
#ifdef POINT_SHADOWS
    psh_prepare();
#endif
    vec3 nb = texture(s1, t0.xy).xyz + vec3(-0.5);
    nb = nb + nb;
    vec3 n = skn_normalize(nb);
    float rimBase = -max(dot(n, skn_normalize(t6.xyz)), 0.0) + 1.0;
    float rim = rimBase * (rimBase * rimBase);
    vec3 sun = PSLightColor.xyz * vec3(max(dot(n, t1.xyz), 0.0)) + (vec3(rim) * PSLightColor.xyz) * vec3(0.5);
#ifdef SUN_SHADOWS
    float sunVis = ssh_sun_visibility_for(sun);
    sun *= sunVis;
#endif
#ifdef POINT_LIGHT
    vec3 point = PointColor.xyz * vec3(max(dot(n, skn_normalize(t2.xyz)), 0.0)) + (vec3(rim) * PointColor.xyz) * vec3(0.5);
    float atten = clamp(-texture(s5, t4.zw).x + (-texture(s5, t4.xy).x + 1.0), 0.0, 1.0);
#ifdef POINT_SHADOWS
    point *= psh_visibility_for(point * vec3(atten), 1);
#endif
#endif
    vec3 ambient = AmbientColor.xyz;
#ifdef SKY_AMBIENT
    ambient = sky_ambient(ambient);
#endif
#ifdef SHADOW_MAP
    vec3 shadow = vec3(texture(s7, t7.zw).x) * (texture(s6, t7.xy).xyz + vec3(-1.0)) + vec3(1.0);
#ifdef POINT_LIGHT
    vec3 light = max((sun * shadow + vec3(atten) * point) + ambient, 0.0);
#else
    vec3 light = max(sun * shadow + ambient, 0.0);
#endif
#elif defined(POINT_LIGHT)
    vec3 light = max((point * vec3(atten) + sun) + ambient, 0.0);
#else
    vec3 light = max(sun + ambient, 0.0);
#endif
    vec4 base = texture(s0, t0.xy);
    vec3 tint = texture(s3, t0.xy).xyz;
    vec3 albedo = vec3(2.0) * (texture(s2, t0.xy).xyz + vec3(-0.5)) + base.xyz;
    albedo = (tint + tint) * albedo;
    albedo = albedo + albedo;
    albedo = Toggles.x <= 0.0 ? albedo : albedo * v0.xyz;
    vec3 lit = light * albedo;
    vec3 color = Toggles.y <= 0.0 ? lit : v1.www * (light * -albedo + v1.xyz) + lit;
#ifdef SUN_SHADOWS
    color *= ssh_tint;
#endif
#ifdef POINT_SHADOWS
    color *= psh_tint;
#endif
#ifdef SUN_RECORD
    float visAll = sunVis;
#ifdef SHADOW_MAP
    visAll *= clamp(dot(shadow, vec3(0.2126, 0.7152, 0.0722)), 0.0, 1.0);
#endif
    ssh_record(sun, light, visAll, false);
#endif
#ifdef SKY_AMBIENT
    sky_mark(base.w * AmbientColor.w, false);
#endif
    return vec4(color, base.w * AmbientColor.w);
}
)glsl";

// ShadowLightShader lighting pass with two point lights, AD.p LIGHTS=3 (SLS2031, package 010, ps_2_x; interiors): the
// light only, the texture multiplies in a later pass. Inputs: t0.xy normal map coordinates, t1.xyz sun direction, t2.xyz
// and t3.xyz the two point lights' directions, t4 and t5 their attenuation map coordinates (xy and zw). Constants: c1
// AmbientColor, c2 the sun's colour, c3 and c4 the point lights' (light slots 1 and 2). Samplers: s0 BaseMap (alpha
// only), s1 NormalMap, s4 AttenuationMap. The expression shape follows the translation (its c0_def stays).
const char kSlsAmbDiffPS[] = R"glsl(
vec3 sls_normalize(vec3 v) {
    return v * vec3(min(inversesqrt(dot(v, v)), FLT_MAX));
}

vec4 repl_main() {
#ifdef SUN_SHADOWS
    ssh_sun_prepare();
#endif
#ifdef POINT_SHADOWS
    psh_prepare();
#endif
    float atten1 = clamp(-texture(s4, t4.zw).x + (-texture(s4, t4.xy).x + c0_def.y), 0.0, 1.0);
    vec4 nmap = texture(s1, t0.xy);
    float atten2 = clamp(-texture(s4, t5.zw).x + (-texture(s4, t5.xy).x + c0_def.y), 0.0, 1.0);
    vec4 base = texture(s0, t0.xy);
    vec3 l1 = sls_normalize(t2.xyz);
    vec3 nb = nmap.xyz + c0_def.xxx;
    nb = nb + nb;
    vec3 n = sls_normalize(nb);
    vec3 point1 = vec3(clamp(dot(n, l1), 0.0, 1.0)) * psc.c[3].xyz;
    point1 = vec3(atten1) * point1;
    vec3 sun = psc.c[2].xyz * vec3(clamp(dot(n, t1.xyz), 0.0, 1.0));
    vec3 l2 = sls_normalize(t3.xyz);
    vec3 point2 = vec3(clamp(dot(n, l2), 0.0, 1.0)) * psc.c[4].xyz;
    point2 = point2 * vec3(atten2);
#ifdef SUN_SHADOWS
    float sunVis = ssh_sun_visibility_for(sun);
    sun *= sunVis;
#endif
#ifdef POINT_SHADOWS
    point1 *= psh_visibility_for(point1, 1);
    point2 *= psh_visibility_for(point2, 2);
#endif
    vec3 ambientBase = psc.c[1].xyz;
#ifdef SKY_AMBIENT
    ambientBase = sky_ambient(ambientBase);
#endif
    vec3 light = (point2 + (sun + point1)) + ambientBase;
#ifdef SUN_SHADOWS
    light *= ssh_tint;
#endif
#ifdef POINT_SHADOWS
    light *= psh_tint;
#endif
#ifdef SUN_RECORD
    ssh_record(sun, light, sunVis, false);
#endif
#ifdef SKY_AMBIENT
    sky_mark(base.w, false);
#endif
    return vec4(light, base.w);
}
)glsl";

// The extra point lights' pass, DiffusePt.p LIGHTS=2/3 (SLS2035 DIFFUSEPT2, SLS2036 DIFFUSEPT3; additive, points
// only, no texture). Inputs: t0.xy normal map coordinates (s0), t1-t3 the light directions of slots 0-2, t4-t6 their
// attenuation coordinates (s3, xy and zw); c2-c4 the slots' colours. Without POINT_SHADOWS the translation's shape.
const char kDiffusePtPS[] = R"glsl(
vec3 dpt_normalize(vec3 v) {
    return v * vec3(min(inversesqrt(dot(v, v)), FLT_MAX));
}
float dpt_atten(vec4 t) {
    return clamp(-texture(s3, t.zw).x + (-texture(s3, t.xy).x + c0_def.y), 0.0, 1.0);
}

vec4 repl_main() {
#ifdef POINT_SHADOWS
    psh_prepare();
#endif
    vec4 nmap = texture(s0, t0.xy);
    vec3 nb = nmap.xyz + c0_def.xxx;
    nb = nb + nb;
    vec3 n = dpt_normalize(nb);
    vec3 p1 = vec3(dpt_atten(t5)) * (vec3(clamp(dot(n, dpt_normalize(t2.xyz)), 0.0, 1.0)) * psc.c[3].xyz);
    vec3 d0 = vec3(clamp(dot(n, dpt_normalize(t1.xyz)), 0.0, 1.0)) * psc.c[2].xyz;
#if LIGHTS == 3
    vec3 d2 = vec3(clamp(dot(n, dpt_normalize(t3.xyz)), 0.0, 1.0)) * psc.c[4].xyz;
#endif
#ifdef POINT_SHADOWS
    vec3 p0 = d0 * vec3(dpt_atten(t4));
    p0 *= psh_visibility_for(p0, 0);
    p1 *= psh_visibility_for(p1, 1);
    vec3 light = p0 + p1;
#if LIGHTS == 3
    vec3 p2 = d2 * vec3(dpt_atten(t6));
    p2 *= psh_visibility_for(p2, 2);
    light = p2 + light;
#endif
    light *= psh_tint;
#else
    vec3 light = d0 * vec3(dpt_atten(t4)) + p1;
#if LIGHTS == 3
    light = d2 * vec3(dpt_atten(t6)) + light;
#endif
#endif
    return vec4(light, c0_def.y);
}
)glsl";

// Terrain, land.p (package 010, ps_2_b): the first pass and the alpha-blended texture layers. Inputs, from the land
// vertex shaders: t0.xy base map coordinates, t1.xy normal map coordinates, t2 vertex colour (rgb; LANDLO: a = alpha),
// t3.xyz the sun direction in tangent space (packed to 0..1 unless LIGHT_UNPACKED), t4 the canopy shadow map (xy)
// and its mask (zw) coordinates (PROJ_SHADOW), v0 and v1 the layer weights (LANDALPHA). Constants: c1 AmbientColor,
// c2 PSLightColor (sun), c3 and c4 pick this layer's weight out of v0 and v1 (LANDALPHA). Samplers: s0 BaseMap, s1
// NormalMap, s2 ShadowMap and s3 ShadowMaskMap (PROJ_SHADOW), s2 a noise map (LANDLO). c0_def is the original's
// defined constant, kept from its translation (its components differ per permutation). Defines:
//   PROJ_SHADOW    the sun is scaled by mask * (shadow - 1) + 1
//   LANDALPHA      alpha is the layer weight dot(c3, v0) + dot(c4, v1)
//   LANDLO         the colour is scaled by a noise map at 20x (0.5 + 0.5 noise); alpha is t2.a
//   LIGHT_UNPACKED t3 is the light direction as is
//   ALPHA          the constant alpha (one component of c0_def)
// The expression shape follows each translation (the multiply-add grouping and operand order), and the sun's term
// is the one variable `sun`, the hook for later lighting.
const char kLandPS[] = R"glsl(
vec4 repl_main() {
#ifdef SUN_SHADOWS
    ssh_sun_prepare();
#endif
    vec4 nmap = texture(s1, t1.xy);
    vec4 base = texture(s0, t0.xy);
    vec3 nb = nmap.xyz + c0_def.xxx;
    vec3 n2 = nb + nb;
    vec3 n = n2 * vec3(min(inversesqrt(dot(n2, n2)), FLT_MAX));
#ifdef LIGHT_UNPACKED
    float ndl = clamp(dot(n, t3.xyz), 0.0, 1.0);
#else
    vec3 lb = t3.xyz + c0_def.xxx;
    vec3 l = lb + lb;
    float ndl = clamp(dot(n, l), 0.0, 1.0);
#endif
    vec3 sun = vec3(ndl) * psc.c[2].xyz;
#ifdef SUN_SHADOWS
    float sunVis = ssh_sun_visibility_for(sun);
    sun *= sunVis;
#endif
#ifdef PROJ_SHADOW
    vec4 smask = texture(s3, vec2(t4.z, t4.w));
    vec4 smap = texture(s2, t4.xy);
    vec3 shadow = smask.xxx * (smap.xyz + c0_def.yyy) + c0_def.zzz;
    sun = sun * shadow;
#endif
    vec3 ambientBase = psc.c[1].xyz;
#ifdef SKY_AMBIENT
    ambientBase = sky_ambient(ambientBase);
#endif
    vec3 light = sun + ambientBase;
    vec3 albedo = base.xyz * t2.xyz;
    vec3 color = light * albedo;
#ifdef LANDLO
    vec4 noise = texture(s2, t0.xy * c0_def.yy);
    float lo = noise.x * c0_def.z + c0_def.z;
    color = color * vec3(lo);
    float alpha = t2.w;
#elif defined(LANDALPHA)
    float alpha = dot(psc.c[3], v0) + dot(psc.c[4], v1);
#else
    float alpha = ALPHA;
#endif
#ifdef SUN_SHADOWS
    color *= ssh_tint;
#endif
#ifdef SUN_RECORD
    float visAll = sunVis;
#ifdef PROJ_SHADOW
    visAll *= clamp(dot(shadow, vec3(0.2126, 0.7152, 0.0722)), 0.0, 1.0);
#endif
    ssh_record(sun, light, visAll, false);
#endif
#ifdef SKY_AMBIENT
    sky_mark(alpha, false);
#endif
    return vec4(color, alpha);
}
)glsl";

// Terrain point lights, landlighting.p (package 010, ps_2_b): an additive pass with three point lights and no sun.
// Inputs: t0.xy base and normal map coordinates, t1 vertex colour, t2, t3 and t4 the vectors to the three lights
// (xyz, tangent space) with the light's radius in w, v0 and v1 the layer weights (LANDALPHA). Constants: c2, c3 and
// c4 the lights' colours (for t2, t3 and t4); c1 and c6 pick the layer weight (LANDALPHA). Defines:
//   LANDALPHA  alpha is dot(c1, v0) + dot(c6, v1)
//   ALPHA      the constant alpha
const char kLandLightingPS[] = R"glsl(
// One light: (1 - saturate(distance / radius)) * saturate(dot(n, direction)), in the originals' shape.
float ll_light(vec4 t, vec3 n) {
    float d2 = dot(t.xyz, t.xyz);
    float rs = min(inversesqrt(abs(d2)), FLT_MAX);
    vec3 dir = vec3(rs) * t.xyz;
    float len = min(1.0 / rs, FLT_MAX);
    float att = -clamp(len * min(1.0 / t.w, FLT_MAX), 0.0, 1.0) + c0_def.y;
    return att * clamp(dot(n, dir), 0.0, 1.0);
}

vec4 repl_main() {
#ifdef POINT_SHADOWS
    psh_prepare();
#endif
    vec4 nmap = texture(s1, t0.xy);
    vec4 base = texture(s0, t0.xy);
    vec3 nb = nmap.xyz + c0_def.xxx;
    vec3 n2 = nb + nb;
    vec3 n = n2 * vec3(min(inversesqrt(dot(n2, n2)), FLT_MAX));
#ifdef POINT_SHADOWS
    // Each light's term shadowed by its own row (t2/c2 light slot 0, t3/c3 slot 1, t4/c4 slot 2).
    float l1 = ll_light(t3, n), l0 = ll_light(t2, n), l2 = ll_light(t4, n);
    l1 *= psh_visibility_for(vec3(l1), 1);
    l0 *= psh_visibility_for(vec3(l0), 0);
    l2 *= psh_visibility_for(vec3(l2), 2);
    vec3 light = vec3(l1) * psc.c[3].xyz;
    light = vec3(l0) * psc.c[2].xyz + light;
    light = vec3(l2) * psc.c[4].xyz + light;
#else
    vec3 light = vec3(ll_light(t3, n)) * psc.c[3].xyz;
    light = vec3(ll_light(t2, n)) * psc.c[2].xyz + light;
    light = vec3(ll_light(t4, n)) * psc.c[4].xyz + light;
#endif
    vec3 albedo = base.xyz * t1.xyz;
    vec3 color = light * albedo;
#ifdef POINT_SHADOWS
    color *= psh_tint;
#endif
#ifdef LANDALPHA
    float alpha = dot(psc.c[1], v0) + dot(psc.c[6], v1);
#else
    float alpha = ALPHA;
#endif
    return vec4(color, alpha);
}
)glsl";

// Water surface, water.p (package 010, ps_2_b; improve-water-shading design, "Water interfaces"). Inputs, from the
// water vertex shaders: t0.xyz the surface point and t2-t5 the projection rows for the reflection, t1.xyz the surface
// point in the space of EyePos, t6.xy the normal map coordinates (WADING: the displacement disc's, with the normal
// map's in t7.zw), t6.zw the depth map coordinates (DEPTH). Constants: c0 Scroll, c1 EyePos, c2 SunDir (w: sun
// visibility), c3 SunColor, c5 ShallowColor, c6 DeepColor, c7 ReflectionColor, c8 VarAmounts (x sun power, y
// reflection amount, z alpha, w texture blend), c9 FogParam, c10 FogColor, c11 FresnelRI, c12 BlendRadius (WADING).
// Samplers: s0 the reflection, s1 the wave normal map, s2 the water type's texture, s3 the depth map (DEPTH), s4 the
// displacement normals (WADING). The defined constants are the original's own (their registers differ per
// permutation); the K* names below pick them. Defines:
//   DEPTH   the depth map: no water at the shore, alpha ramps in over the shallows
//   WADING  the normal mixes in the displacement disc's, and the surface ends at the disc's edge
// The expression shape follows each translation (the multiply-add grouping and operand order).
// Split into two literals (concatenated, the same text): MSVC rejects one literal over 16380 characters (C2026).
const char kWaterPS[] = R"glsl(
#if defined(WADING)
#define KC2 c15_def.x
#define KCM1 c15_def.y
#define KC0 c15_def.z
#define KFADE c15_def.w
#define KHALF c4_def.x
#define KS2 c4_def.y
#define KDIST c4_def.z
#define KA c4_def.w
#define KREFL c13_def.x
#define KREFL0 c13_def.y
#define KZ0 c13_def.z
#define KZ1 c13_def.w
#define KRAMP c14_def.x
#define KONE c14_def.y
#elif defined(DEPTH)
#define KC2 c14_def.x
#define KCM1 c14_def.y
#define KC0 c14_def.z
#define KFADE c14_def.w
#define KS2 c4_def.x
#define KDIST c4_def.y
#define KREFL c4_def.z
#define KREFL0 c4_def.w
#define KA c13_def.x
#define KZ0 c13_def.y
#define KZ1 c13_def.z
#define KRAMP c12_def.x
#define KONE c12_def.y
#else
#define KC2 c12_def.x
#define KCM1 c12_def.y
#define KC0 c12_def.z
#define KFADE c12_def.w
#define KS2 c4_def.x
#define KDIST c4_def.y
#define KREFL c4_def.z
#define KREFL0 c4_def.w
#endif

#ifdef WATER_STYLES
// Styles 1 and 2 (wtr.style.x): the same inputs and the same colour model as the original, with the wave normal
// built so that its pattern does not repeat, a GGX sun glint in place of the original's Phong specular, and a foam
// line along the shore. Tuning (WaterParams::afTune):
//   tune[0]  x scale of the second octave, y scale of the third, z their rotation (radians, + and -), w scale of the
//            large-scale variation (per normal-map tile)
//   tune[1]  x, y the variation's low and high wave strength, z glint roughness at no wind, w roughness per unit of
//            wind velocity
//   tune[2]  x foam band and soft edge (depth-map units past the waterline), y foam strength, z glint strength, w hex cell size
//            (normal-map tiles)
vec2 w_rot(vec2 v, float a) {
    float c = cos(a), s = sin(a);
    return vec2(c * v.x - s * v.y, s * v.x + c * v.y);
}
uvec2 w_ihash(vec2 p) {
    uvec2 q = uvec2(ivec2(floor(p))) * uvec2(1597334673u, 3812015801u);
    uint n = (q.x ^ q.y) * 1597334673u;
    return uvec2(n, n * 3812015801u);
}
vec2 w_hash2(vec2 p) { return vec2(w_ihash(p)) * (1.0 / 4294967296.0); }
float w_noise(vec2 p) {
    vec2 i = floor(p), f = fract(p);
    vec2 u = f * f * (3.0 - 2.0 * f);
    float a = w_hash2(i).x, b = w_hash2(i + vec2(1.0, 0.0)).x;
    float c = w_hash2(i + vec2(0.0, 1.0)).x, d = w_hash2(i + vec2(1.0, 1.0)).x;
    return mix(mix(a, b, u.x), mix(c, d, u.x), u.y);
}
// The depth map (s3) with a cubic B-spline from four bilinear taps: smooth contours where the bilinear map shows its
// texels.
#ifdef DEPTH
float w_depth_cubic(vec2 uv) {
    vec2 ts = vec2(textureSize(s3, 0));
    vec2 st = uv * ts - 0.5;
    vec2 i = floor(st), f = st - i, f2 = f * f, f3 = f2 * f;
    vec2 w0 = (1.0 - 3.0 * f + 3.0 * f2 - f3) / 6.0, w1 = (4.0 - 6.0 * f2 + 3.0 * f3) / 6.0;
    vec2 w2 = (1.0 + 3.0 * f + 3.0 * f2 - 3.0 * f3) / 6.0, w3 = f3 / 6.0;
    vec2 g0 = w0 + w1, g1 = w2 + w3;
    vec2 h0 = (i - 0.5 + w1 / g0) / ts, h1 = (i + 1.5 + w3 / g1) / ts;
    return g0.y * (g0.x * texture(s3, h0).x + g1.x * texture(s3, vec2(h1.x, h0.y)).x) +
           g1.y * (g0.x * texture(s3, vec2(h0.x, h1.y)).x + g1.x * texture(s3, h1).x);
}
#endif
// Cellular (Worley) noise: the distances to the nearest and the second-nearest feature point; F2 - F1 is 0 on the cell
// borders, the foam's lace.
vec2 w_cell(vec2 x) {
    vec2 i = floor(x), f = x - i;
    float f1 = 8.0, f2 = 8.0;
    for (int k = -1; k <= 1; k++)
        for (int j = -1; j <= 1; j++) {
            vec2 o = vec2(float(j), float(k));
            vec2 r = o + w_hash2(i + o) - f;
            float d = dot(r, r);
            if (d < f1) { f2 = f1; f1 = d; } else if (d < f2) f2 = d;
        }
    return sqrt(vec2(f1, f2));
}
// The foam's cover at past (0 at the waterline, 1 one foam band out) for the foam styles 2-4, 0 to 1; pw is the
// normal-map coordinates' change per pixel, so the lace thins to its average where its cells shrink below a few
// pixels. Tuning (lace and lapping): ftune[0] x cells and y bubbles per normal-map
// tile, z the hole radius one band out, w the opacity; ftune[1] (lapping) x crests per band, y their speed (bands per
// second), z crest width, w the swash's reach; ftune[2] x the rim's width, y the swash's speed (radians per second),
// z the cells' drift, w how much the crests break up.
float w_foam_cover(float past, vec2 p, float pw, float t, float fs) {
    if (past >= 1.6)
        return 0.0;
    float dens = 1.0 - smoothstep(0.0, 1.0, past);
    if (fs < 2.5) {
        // Edge: a dense rim along the waterline, its width wandering, and a detached thinner line further out.
        float w = 0.25 + 0.35 * w_noise(p * 7.0);
        float rim = 1.0 - smoothstep(w * 0.7, w, past);
        float at = 0.6 + 0.2 * w_noise(p * 5.0 + vec2(7.0, 3.0));
        float line = 1.0 - smoothstep(0.03, 0.08, abs(past - at));
        line *= smoothstep(0.4, 0.55, w_noise(p * 13.0 + vec2(1.0, 9.0)));
        return max(rim, line * 0.85);
    }
    // Lace: a foam mass with round holes (the distance to the nearest cell point under a hole radius), the holes
    // growing from none at the waterline until only thin strands are left one band out; a second, finer scale of
    // bubbles, and the cells warped so that no grid shows.
    vec2 warp = vec2(w_noise(p * 5.0), w_noise(p * 5.0 + vec2(3.0, 7.0))) - 0.5;
    float drift = t * wtr.ftune[2].z;
    vec2 c1 = w_cell(p * wtr.ftune[0].x + warp * 1.6 + vec2(0.0, drift * 0.02));
    vec2 c2 = w_cell(p * wtr.ftune[0].y + warp * 3.0 + vec2(5.3, 1.7) - vec2(drift * 0.03, 0.0));
    float open = 1.0 - dens;
    float hole = mix(-0.15, wtr.ftune[0].z, open);
    float lace = smoothstep(hole, hole + 0.12, c1.x);
    lace *= smoothstep(hole * 0.6, hole * 0.6 + 0.1, c2.x);
    lace *= smoothstep(0.0, 0.08, dens);
    float rim = 0.0;
    if (fs > 3.5) {
        // Lapping: crests rolling in to the shore, made of the same bubbles, and a solid swash that runs up and back.
        float ph = fract(past * wtr.ftune[1].x + t * wtr.ftune[1].y + 0.5 * w_noise(p * 2.5));
        float crest = smoothstep(0.95 - wtr.ftune[1].z, 0.95, ph) * (1.0 - smoothstep(0.95, 1.0, ph));
        float br = wtr.ftune[2].w;
        float bubbly = smoothstep(br, br + 0.15, c1.x) * smoothstep(br * 0.6, br * 0.6 + 0.15, c2.x);
        lace = max(lace * 0.8, crest * bubbly * smoothstep(0.0, 0.25, dens));
        float run = wtr.ftune[1].w * sin(t * wtr.ftune[2].y + 6.0 * w_noise(p * 1.5));
        float rw = wtr.ftune[2].x;
        rim = 1.0 - smoothstep(rw * 0.5 + run, rw * 1.5 + run, past + 0.12 * (w_noise(p * 6.0) - 0.5));
    }
    // Where the cells shrink below a few pixels the lace thins to its average cover.
    lace = mix(lace, dens * dens * 0.6, smoothstep(0.08, 0.25, pw * wtr.ftune[0].y));
    return max(rim, lace) * wtr.ftune[0].w;
}
// log2 of normal-map texels per pixel along uv: above 0 the map is minified (no mips: it aliases).
float w_lod(vec2 gx, vec2 gy) {
    return 0.5 * log2(max(max(dot(gx, gx), dot(gy, gy)), 1.0e-14)) + log2(float(textureSize(s1, 0).x));
}
// One octave of the wave normal map at p scaled by s and turned by a, its slope turned back. Its weight w fades out as
// its texels shrink below a pixel; kept and lost collect the weights for the normalisation and the glint roughness.
vec3 w_octave(vec2 p, float s, float a, vec2 off, float w, inout float kept, inout float lost) {
    vec2 uv = w_rot(p * s, a) + off;
    vec2 gx = dFdx(uv), gy = dFdy(uv);
    float k = w * (1.0 - smoothstep(0.0, 1.5, w_lod(gx, gy)));
    kept += k;
    lost += w - k;
    vec3 n = textureGrad(s1, uv, gx, gy).xyz * 2.0 - 1.0;
    return vec3(w_rot(n.xy, -a), n.z) * k;
}
// The base octave by hex tiling (Mikkelsen, "Practical Real-Time Hex-Tiling", JCGT 2022): three taps with a random
// offset per hex cell, blended with sharpened weights and renormalised so the slope keeps its contrast. No rotation,
// so the waves keep the wind's direction.
vec3 w_hex(vec2 p, float cell, inout float kept, inout float lost) {
    vec2 gx = dFdx(p), gy = dFdy(p);
    float k = 1.0 - smoothstep(0.0, 1.5, w_lod(gx, gy));
    kept += k;
    lost += 1.0 - k;
    vec2 u = p * (3.4641016 / cell);
    vec2 sk = vec2(u.x, -0.57735027 * u.x + 1.15470054 * u.y);
    vec2 base = floor(sk);
    vec3 t = vec3(fract(sk), 0.0);
    t.z = 1.0 - t.x - t.y;
    vec3 w;
    vec2 v1, v2, v3;
    if (t.z > 0.0) {
        w = vec3(t.z, t.y, t.x);
        v1 = base; v2 = base + vec2(0.0, 1.0); v3 = base + vec2(1.0, 0.0);
    } else {
        w = vec3(-t.z, 1.0 - t.y, 1.0 - t.x);
        v1 = base + vec2(1.0, 1.0); v2 = base + vec2(1.0, 0.0); v3 = base + vec2(0.0, 1.0);
    }
    w = w * w * w;
    w /= w.x + w.y + w.z;
    vec3 n1 = textureGrad(s1, p + w_hash2(v1), gx, gy).xyz * 2.0 - 1.0;
    vec3 n2 = textureGrad(s1, p + w_hash2(v2), gx, gy).xyz * 2.0 - 1.0;
    vec3 n3 = textureGrad(s1, p + w_hash2(v3), gx, gy).xyz * 2.0 - 1.0;
    vec2 xy = (n1.xy * w.x + n2.xy * w.y + n3.xy * w.z) * inversesqrt(dot(w, w));
    float z = n1.z * w.x + n2.z * w.y + n3.z * w.z;
    return vec3(xy, z) * k;
}

vec4 water_styled() {
    vec2 eyeH = -t1.xy + psc.c[1].xy;
    float distH = length(eyeH);
    float fade = clamp(distH * KFADE + 1.0, 0.0, 1.0);
    float fade2 = fade * fade;
#ifdef WADING
    vec2 p = t7.zw + psc.c[0].xy;
#else
    vec2 p = t6.xy + psc.c[0].xy;
#endif)glsl"
                        R"glsl(
    float pw = length(fwidth(p));
    // The wave normal: octaves (style 1) or a hex-tiled base octave (style 2), times a large-scale variation.
    float kept = 0.0, lost = 0.0, total;
    vec3 ns;
    if (wtr.style.x < 1.5) {
        ns = w_octave(p, 1.0, 0.0, vec2(0.0), 1.0, kept, lost);
        ns += w_octave(p, wtr.tune[0].x, wtr.tune[0].z, vec2(0.37, 0.71), 0.7, kept, lost);
        ns += w_octave(p, wtr.tune[0].y, -wtr.tune[0].z, vec2(0.13, 0.53), 0.45, kept, lost);
        total = 2.15;
        ns.xy *= 1.0 / sqrt(1.0 + 0.49 + 0.2025);
    } else {
        ns = w_hex(p, wtr.tune[2].w, kept, lost);
        total = 1.0;
    }
    float nz = kept > 0.001 ? ns.z / kept : 1.0;
    vec2 pv = p * wtr.tune[0].w;
    float var = w_noise(pv) * 0.6 + w_noise(pv * 2.3 + vec2(17.0, 5.0)) * 0.4;
    float strength = mix(wtr.tune[1].x, wtr.tune[1].y, var);
    vec3 nw = vec3(ns.xy * (strength * fade2), nz);
#ifdef WADING
    vec2 disc = t6.xy - 0.5;
    float lenD = length(disc);
    float wBlend = clamp(max(KS2, (lenD + lenD) / psc.c[12].x), 0.0, 1.0);
    vec3 nd = texture(s4, t6.xy).xyz * 2.0 - 1.0;
    nw = mix(nw, nd, vec3((1.0 - wBlend) * psc.c[12].y));
#endif
    vec3 n = normalize(nw);
    // Glint roughness: the wind's, plus the slope the faded octaves and the distance fade took away.
    float rough = wtr.tune[1].z + wtr.tune[1].w * wtr.style.y;
    rough = min(sqrt(rough * rough + 0.12 * lost / total + 0.08 * (1.0 - fade2)), 0.6);

    float reflK = clamp(distH * KDIST, 0.0, 1.0) * KREFL + KREFL0;
    vec4 rp = vec4(reflK * n.xy + t0.xy, t0.z, 1.0);
    vec4 refl = textureProj(s0, vec4(dot(t2, rp), dot(t3, rp), dot(t4, rp), dot(t5, rp)));
    vec4 tex2 = texture(s2, n.xy * KS2 + p);
    vec3 eye = -t1.xyz + psc.c[1].xyz;
    float dist = length(eye);
    vec3 v = eye / max(dist, 1.0e-6);
    float ndv = clamp(dot(v, n), 0.0, 1.0);
    float fres = psc.c[11].x + (1.0 - psc.c[11].x) * pow(1.0 - ndv, 5.0);
    float alpha = max(psc.c[8].z, fres);
    vec3 rc = mix(psc.c[7].xyz, refl.xyz, psc.c[8].y);
    vec3 wc = mix(psc.c[6].xyz, psc.c[5].xyz, ndv);
    vec3 col = mix(wc, rc, fres);
    // GGX sun glint (Fresnel F0 0.02).
    vec3 l = normalize(psc.c[2].xyz);
    vec3 h = normalize(v + l);
    float a2 = rough * rough;
    float nh = clamp(dot(n, h), 0.0, 1.0);
    float dd = nh * nh * (a2 - 1.0) + 1.0;
    float ggx = a2 / (3.14159265 * dd * dd);
    float fh = 0.02 + 0.98 * pow(1.0 - clamp(dot(v, h), 0.0, 1.0), 5.0);
    // Like the original's Phong term only the game's sun visibility (c2.w) gates it: no n.l and no horizon fade, so
    // the path holds at sunset when the sun stands at the horizon.
    float glint = ggx * fh / (4.0 * max(ndv, 0.1));
    glint = min(glint * wtr.tune[2].z, 8.0);
    col += glint * psc.c[3].xyz * clamp(psc.c[2].w, 0.0, 1.0);
    col = mix(col, tex2.xyz, fade * psc.c[8].w);
#ifdef DEPTH
    // Shore. The depth map holds (water height + 50 - terrain height) / uDepthRange, so the waterline is at
    // wtr.style.w (0.4), not 0; at about 48 units a texel a steep bank runs from 0 to 1 within one texel and the
    // bilinear map can place the waterline a texel off. The shore therefore takes the least depth of the centre and
    // the four texels around it, so the band reaches out on the steep side too. The water fades in over tune[2].x past
    // the waterline (the original's deep alpha shaping kept), and a foam band lies over the same width, broken up by
    // noise that drifts with the waves and faded out before the depth map's coverage ends.
    // The shore depth: the cubic depth map, reaching out on steep banks by its slope (about one texel's worth) rather
    // than by the least of shifted taps, whose contours showed the texels as scallops along the foam's edge.
    float z = texture(s3, t6.zw).x;
    vec2 dt = vec2(1.0 / float(textureSize(s3, 0).x), 0.0);
    vec2 gz = vec2(texture(s3, t6.zw + dt.xy).x - texture(s3, t6.zw - dt.xy).x,
                   texture(s3, t6.zw + dt.yx).x - texture(s3, t6.zw - dt.yx).x) * 0.5;
    float zs = w_depth_cubic(t6.zw) - 0.75 * length(gz);
    float a = z >= 1.0 ? alpha : mix(0.25, alpha, z);
    float past = (zs - wtr.style.w) / max(wtr.tune[2].x, 0.01);
    // The soft edge: over the whole band for no foam and the soft line; for the foam styles 2-4 only under the foam's
    // solid rim, so that where the foam thins out there is water under it and not the ground.
    float fs = wtr.foam.x;
    a *= smoothstep(0.0, fs > 1.5 ? 0.12 : 1.0, past);
    // Foam styles (wtr.foam.x): 1 the soft line, its cover is also its opacity; 2-4 a cover that is opaque where
    // it lies (no see-through foam), the strength only tinting it.
    float far = 1.0 - smoothstep(3000.0, 4500.0, distH);
    vec3 foamCol = 0.85 * (psc.c[10].xyz * 0.6 + psc.c[3].xyz * clamp(psc.c[2].w, 0.0, 1.0) * clamp(l.z, 0.0, 1.0));
    if (fs > 0.5 && fs < 1.5) {
        float band = 1.0 - smoothstep(0.3, 1.0, past);
        float breakup = w_noise(p * 23.0) * 0.6 + w_noise(p * 61.0 + vec2(3.0, 11.0)) * 0.4;
        float foam = smoothstep(0.45, 0.8, band * (0.3 + 1.1 * breakup)) * wtr.tune[2].y * far;
        col = mix(col, foamCol, foam);
        a = max(a, foam);
    } else if (fs > 1.5) {
        // The foam's edge wanders a little in world space (the depth map's coordinates), so it does not trace the
        // terrain's contour line; the water's own edge above keeps the terrain.
        vec2 wq = t6.zw * float(textureSize(s3, 0).x);
        float wob = 0.35 * (w_noise(wq * 0.9) - 0.5) + 0.15 * (w_noise(wq * 3.1 + vec2(5.0, 2.0)) - 0.5);
        float pastF = past + wob * smoothstep(0.0, 0.3, past);   // none at the waterline: the rim stays on it
        float cover = w_foam_cover(pastF, p, pw, wtr.foam.y, fs);
        // Objects (rocks, posts, piers): the opaque surface behind this water pixel from the SSR depth chain (the
        // farthest of its 2x2 pixels, so a silhouette does not bleed onto the water beside it). Its distance from the
        // surface point along the view ray, in foam widths, drives the same cover; not where that surface lies as deep
        // as the terrain from the depth map (the lake bed: the shore foam covers it).
        // The distance is filtered bilinearly over the four nearest chain texels (half size would show steps); a
        // texel whose surface is in front of the water or the sky counts as far.
        float zw = wtr.obj.y / (gl_FragCoord.z - wtr.obj.x);
        if (wtr.obj.w > 0.5 && wtr.foam.z > 0.5 && zw > 0.0) {
            vec2 hp = gl_FragCoord.xy * 0.5 - 0.5;
            vec2 fw = fract(hp);
            vec4 g = textureGather(wtr_depth, (floor(hp) + 1.0) / vec2(textureSize(wtr_depth, 0)), 1);
            vec4 zb = g * wtr.obj.z;
            vec4 al = mix(vec4(1.0e4), dist * (zb / zw - 1.0), vec4(greaterThan(zb, vec4(zw))) * vec4(lessThan(g, vec4(0.9999))));
            float along = mix(mix(al.w, al.z, fw.x), mix(al.x, al.y, fw.x), fw.y);
            if (along < wtr.foam.z * 1.6) {
                float below = along * max(eye.z, 0.0) / max(dist, 1.0);
                float bed = z >= 1.0 ? 1.0e6 : (z - wtr.style.w) * 50.0 / max(wtr.style.w, 1.0e-3);
                float isObj = 1.0 - smoothstep(0.6, 0.85, below / max(bed, 1.0));
                cover = max(cover, w_foam_cover(along / wtr.foam.z, p, pw, wtr.foam.y, fs) * isObj);
            }
        }
        cover *= far;
        float shade = 0.82 + 0.18 * w_noise(p * 70.0 + vec2(9.0, 4.0));
        col = mix(col, foamCol * shade * (0.75 + 0.25 * wtr.tune[2].y), cover);
        a = mix(a, 1.0, cover);
    }
#ifdef WADING
    a = psc.c[12].x - 2.0 * lenD >= 0.0 ? a : 0.0;
#endif
    if (z <= 0.0)
        return vec4(0.0);
#else
    float a = alpha;
#endif
    float fogT = clamp((psc.c[9].x - dist) / psc.c[9].y, 0.0, 1.0);
    col = mix(col, psc.c[10].xyz, 1.0 - fogT);
    return vec4(col, a);
}
#endif

vec4 repl_main() {
#ifdef WATER_STYLES
    if (wtr.style.x >= 0.5)
        return water_styled();
#endif
    // Horizontal eye distance; the waves fade by (1 - d / 8192)^2.
    vec2 eyeH = -t1.xy + psc.c[1].xy;
    float rsH = min(inversesqrt(abs(dot(eyeH, eyeH) + KC0)), FLT_MAX);
    float distH = min(1.0 / rsH, FLT_MAX);
    float fade = clamp(distH * KFADE + -KCM1, 0.0, 1.0);
#ifdef WADING
    vec2 disc = t6.xy + vec2(KHALF);
    float rsD = min(inversesqrt(abs(dot(disc, disc) + KC0)), FLT_MAX);
    float lenD = min(1.0 / rsD, FLT_MAX);
    float discR = lenD + lenD;
    float wRad = min(1.0 / psc.c[12].x, FLT_MAX);
    wRad = discR * wRad;
    float wBlend = clamp(max(KS2, wRad), 0.0, 1.0);
    float wInv = -wBlend + -KCM1;
    float fade2 = fade * fade;
    vec2 nuv = vec2(t7.z + psc.c[0].x, t7.w + psc.c[0].y);
    vec4 nmap = texture(s1, nuv);
    vec4 dmap = texture(s4, t6.xy);
    vec3 nw = vec3(KC2) * nmap.xyz + vec3(KCM1);
    nw.xy = vec2(fade2) * nw.xy;
    float wB = wInv * psc.c[12].y;
    vec3 nd = vec3(KC2) * dmap.xyz + vec3(KCM1);
    float reflK = clamp(distH * KDIST, 0.0, 1.0);
    vec3 nsum = mix(nw, nd, vec3(wB));
    reflK = reflK * KREFL + KREFL0;
    vec3 n = nsum * vec3(min(inversesqrt(dot(nsum, nsum)), FLT_MAX));
#else
    float fade2 = fade * fade;
    vec2 nuv = t6.xy + psc.c[0].xy;
    vec4 nmap = texture(s1, nuv);
    vec3 nw = vec3(KC2) * nmap.xyz + vec3(KCM1);
    nw.xy = vec2(fade2) * nw.xy;
    float reflK = clamp(distH * KDIST, 0.0, 1.0);
    reflK = reflK * KREFL + KREFL0;
    vec3 n = nw * vec3(min(inversesqrt(dot(nw, nw)), FLT_MAX));
#endif
    // The reflection at the projected point, moved by the waves (more with distance).
    vec4 rp = vec4(vec2(reflK) * n.xy + t0.xy, t0.z, -KCM1);
    vec4 rproj = vec4(dot(t2, rp), dot(t3, rp), dot(t4, rp), dot(t5, rp));
#ifdef WADING
    float discEdge = KC2 * -lenD + psc.c[12].x;
#endif
    vec2 s2uv = n.xy * vec2(KS2) + nuv;
    float texBlend = fade * psc.c[8].w;
    vec4 refl = textureProj(s0, rproj);
    vec4 tex2 = texture(s2, s2uv);
#ifdef DEPTH
    vec4 depth = texture(s3, vec2(t6.z, t6.w));
#endif
    vec3 eye = -t1.xyz + psc.c[1].xyz;
    float eye2 = dot(eye, eye);
    float rsE = min(inversesqrt(abs(eye2)), FLT_MAX);
    vec3 v = eye * vec3(rsE);
    float dist = min(1.0 / rsE, FLT_MAX);
    // Schlick Fresnel with F0 = FresnelRI.
    float ndv = clamp(dot(v, n), 0.0, 1.0);
    float omc = -ndv + -KCM1;
    float omc4 = omc * omc;
    omc4 = omc4 * omc4;
    float omc5 = omc * omc4;
    float oneMinusF0 = -KCM1 + -psc.c[11].x;
    float rdn = dot(-v, n);
    float rdn2 = rdn + rdn;
    float fres = oneMinusF0 * omc5 + psc.c[11].x;
    vec3 r = n * vec3(-rdn2) + -v;
    float alpha = max(psc.c[8].z, fres);
    float rds = clamp(dot(r, psc.c[2].xyz), 0.0, 1.0);
    float spec = d3d_pow(rds, psc.c[8].x);
    float sunVis = clamp(psc.c[2].w, 0.0, 1.0);
    float fogT = -dist + psc.c[9].x;
    float fogR = min(1.0 / psc.c[9].y, FLT_MAX);
    fogT = clamp(fogT * fogR, 0.0, 1.0);
    float fogW = -fogT + -KCM1;
    // Colour: the water's colour by view angle, the tinted reflection by Fresnel, the sun's specular, the water type's
    // texture near the camera, fog.
    vec3 rc = refl.xyz + -psc.c[7].xyz;
    rc = vec3(psc.c[8].y) * rc + psc.c[7].xyz;
    vec3 dc = psc.c[6].xyz;
    dc = -dc + psc.c[5].xyz;
    vec3 wc = vec3(ndv) * dc + psc.c[6].xyz;
    vec3 col = mix(wc, rc, vec3(fres));
    vec3 sc = vec3(spec) * psc.c[3].xyz;
    col = sc * vec3(sunVis) + col;
    col = mix(col, tex2.xyz, vec3(texBlend));
    vec3 fogD = -col + psc.c[10].xyz;
    col = vec3(fogW) * fogD + col;
#ifdef DEPTH
    // Shore: none at depth 0, alpha 0 below 0.2, a 1 - t^3 ramp to 0.55, then towards 0.25 until depth 1.
    float z = depth.x;
    float aDeep = -alpha + KA;
    float zInv = -z + -KCM1;
    aDeep = zInv * aDeep + alpha;
    float zM1 = z + KCM1;
    float a = (zM1 >= 0.0) ? alpha : aDeep;
    float zS = z + KZ0;
    float t = zS * -KRAMP + KONE;
    float t2 = t * t;
    t = t * -t2 + -KCM1;
    float aRamp = a * t;
    float zR = z + KZ1;
    a = (zR >= 0.0) ? a : aRamp;
    a = (zS >= 0.0) ? a : KC0;
#ifdef WADING
    a = (discEdge >= 0.0) ? a : KC0;
#endif
    return mix(vec4(col, a), vec4(KC0), greaterThanEqual(vec4(-z), vec4(0.0)));
#else
    return vec4(col, alpha);
#endif
}
)glsl";

// The water style block (VkWater.cpp, WaterBlock), spliced in front of kWaterPS where the set layout has it
// (WATER_STYLES); without it the water draws style 0 only.
const char kWaterBlockPS[] = R"glsl(
layout(set = 0, binding = 52, std140) uniform Water {
    vec4 style;     // x style (0 the original, 1 multi-scale, 2 hex tiling), y wind velocity, z wind direction
                    // (radians), w the depth map's value at the waterline (50 / uDepthRange)
    vec4 tune[3];   // WaterParams::afTune
    vec4 foam;      // x foam style (0 off, 1 soft line, 2 edge, 3 lace, 4 lapping), y time (seconds), z object foam
                    // width (world units; 0 none)
    vec4 ftune[3];  // WaterParams::afFoamTune
    vec4 obj;       // object foam: x P22, y P32, z far, w 1 when wtr_depth holds this frame's depth chain
} wtr;
// s14: the screen-space reflections' min/max chain of the opaque depth (z / far; r the nearest, g the farthest of 2x2
// pixels, half size), or the 2D dummy when wtr.obj.w is 0.
layout(set = 0, binding = 30) uniform sampler2D wtr_depth;
)glsl";

// Lighting30Shader's SM3Lighting.p (SM3000-019, SM3LL000-019; design D7): no source of its own. The replacement is
// the translation's shader_main with the sun's visibility multiplied in after the instructions that form the sun's
// terms (PatchSm3Lighting); this marker selects that. FACEGENBLEND's first c9 multiply is its rim factor, which feeds
// the sun's diffuse term (multiplied by c9 again), so it is skipped.
const char kSm3LightingPatch[] = "";

// Patched translations by light colour (design D7): HairShader's hair.p (HAIR2000-2002, one bytecode; its point
// lights are per-vertex, in v0) and the AD and DiffusePt families' rows without a hand source (SLS2027-2034,
// PAR2012-2021, SKIN2004-2009). In these the light colours c2-c4 are read only as such and feed every term of their
// light (diffuse, rim, wrap, highlight), so the replacement is the translation's shader_main with each colour read as
// the colour times its light's visibility (PatchLightColours): c2 the sun (DiffusePt: point slot 0), c3 and c4 point
// slots 1 and 2. Exact with the features off. The visibility is looked up wherever the colour is non-zero, also on
// pixels facing away from the light.
const char kLightColourPatch[] = "";

// Tall grass, highDetail(_1pt).p (GRASS2002-2005, DISTLOD2001 shares GRASS2002's bytecode): the sun's term arrives
// per vertex in t5.xyz (the ambient in t4, the alpha in t5.w), the _1pt permutations add one point light at c2 * 0.4
// (attenuation s1, canopy and mask s2/s3 with PROJ_SHADOW). The replacement is the translation with t5.xyz read as the
// sun's term times its visibility and c2 as point slot 0 (PatchLightColours, bSunTerm).
const char kGrassPatch[] = "";

// SpeedTree leaves (design D5): leaf.v sums the sun, the ambient and the point light per vertex into T1, and leaf.p
// multiplies the texture by it. The replacement vertex shader (STLEAF000-003.vso) keeps the original's outputs and
// also writes the sun's share of T1 to the unused T3: its body runs a second time with the sun's colour c6 at zero
// (T1 is linear in c6) and T3 is the difference (PatchLeafVertex). The pixel shader (STLEAF2000/2001) reads T1 less
// the shadowed part of that share (PatchLeafPixel). VkDraw draws it only with the replaced vertex shader.
const char kLeafVertexPatch[] = "";
const char kLeafPixelPatch[] = "";

// The translation's shader_main (from "\nvoid shader_main() {" to the entry point) as repl_main: oC0 becomes a local
// that is returned, and after each multiply by c9 (the sun's colour: the diffuse term, then in the SPECULAR
// permutations the highlight) the result takes the sun's visibility, computed at the first. Empty when the code has
// no such multiply.
std::string PatchSm3Lighting(std::string kMain, int iSkip)
{
    // The body ends with shader_main's closing brace; anything after it (none today) is kept as it is.
    size_t uiClose = kMain.find("\n}\n");
    if (uiClose == std::string::npos)
        return std::string();
    std::string kTail = kMain.substr(uiClose + 3);
    kMain.resize(uiClose + 1);
    std::string kOut;
    int iSun = 0;
    size_t uiPos = 0;
    while (uiPos < kMain.size())
    {
        size_t uiEnd = kMain.find('\n', uiPos);
        if (uiEnd == std::string::npos)
            uiEnd = kMain.size();
        std::string kLine = kMain.substr(uiPos, uiEnd - uiPos);
        uiPos = uiEnd + 1;
        if (kLine.rfind("void shader_main() {", 0) == 0)
        {
            kOut += "vec4 repl_main() {\n    vec4 repl_c = vec4(0.0);\n    float repl_sunVis = 1.0;\n"
                    "#ifdef SUN_SHADOWS\n    ssh_sun_prepare();\n#endif\n";
            continue;
        }
        for (size_t i = 0; (i = kLine.find("oC0", i)) != std::string::npos; i += 6)
            kLine.replace(i, 3, "repl_c");
        for (size_t i = 0; (i = kLine.find("return;", i)) != std::string::npos; i += 14)
            kLine.replace(i, 7, "return repl_c;");
        kOut += kLine + "\n";
        // "    // mul_pp r1.xyz, r2.w, c9" followed by its assignment line.
        size_t uiC = kLine.find("// mul");
        if (uiC != std::string::npos && kLine.size() > 4 && kLine.compare(kLine.size() - 4, 4, ", c9") == 0)
        {
            size_t uiR = kLine.find(" r", uiC);
            size_t uiDot = kLine.find(".xyz,", uiC);
            if (uiR == std::string::npos || uiDot == std::string::npos)
                continue;
            if (iSkip > 0)
            {
                iSkip--;
                continue;
            }
            std::string kReg = kLine.substr(uiR + 1, uiDot - uiR - 1);
            uiEnd = kMain.find('\n', uiPos);
            kOut += kMain.substr(uiPos, uiEnd - uiPos + 1);   // the assignment
            uiPos = uiEnd + 1;
            kOut += "#ifdef SUN_SHADOWS\n";
            if (iSun++ == 0)
                kOut += "    repl_sunVis = ssh_sun_visibility_for(" + kReg + ".xyz);\n";
            kOut += "    " + kReg + ".xyz *= repl_sunVis;\n#endif\n";
        }
    }
    kOut += "#ifdef SUN_SHADOWS\n    repl_c.rgb *= ssh_tint;\n#endif\n    return repl_c;\n}\n" + kTail;
    return iSun ? kOut : std::string();
}

// The translation's shader_main as repl_main with the reads of the light colours psc.c[2]-psc.c[4] replaced by
// repl_l0-repl_l2, each its colour times its light's visibility (bPointsOnly: c2 is point slot 0, not the sun).
// Empty when the code reads none of them.
std::string PatchLightColours(std::string kMain, bool bPointsOnly, bool bSunTerm = false)
{
    size_t uiClose = kMain.rfind("\n}\n");
    if (kMain.rfind("void shader_main() {\n", 0) != 0 || uiClose == std::string::npos)
        return std::string();
    std::string kBody = kMain.substr(21, uiClose + 1 - 21);
    std::string kTail = kMain.substr(uiClose + 3);
    bool abUsed[3] = {};
    for (int iSlot = 0; iSlot < 3; iSlot++)
    {
        char acFrom[16], acTo[16];
        snprintf(acFrom, sizeof(acFrom), "psc.c[%d]", iSlot + 2);
        snprintf(acTo, sizeof(acTo), "repl_l%d", iSlot);
        for (size_t i = 0; (i = kBody.find(acFrom, i)) != std::string::npos; i += 7)
        {
            kBody.replace(i, 8, acTo);
            abUsed[iSlot] = true;
        }
    }
    bool bT5 = false;
    if (bSunTerm)
        for (size_t i = 0; (i = kBody.find("t5.xyz", i)) != std::string::npos; i += 7)
        {
            kBody.replace(i, 6, "repl_t5");
            bT5 = true;
        }
    if (!abUsed[0] && !abUsed[1] && !abUsed[2] && !bT5)
        return std::string();
    for (size_t i = 0; (i = kBody.find("oC0", i)) != std::string::npos; i += 6)
        kBody.replace(i, 3, "repl_c");
    for (size_t i = 0; (i = kBody.find("return;", i)) != std::string::npos; i += 14)
        kBody.replace(i, 7, "return repl_c;");
    std::string kHead = "vec4 repl_main() {\n    vec4 repl_c = vec4(0.0);\n";
    std::string kPoint;
    for (int iSlot = 0; iSlot < 3; iSlot++)
    {
        if (!abUsed[iSlot])
            continue;
        char acLine[160];
        snprintf(acLine, sizeof(acLine), "    vec4 repl_l%d = psc.c[%d];\n", iSlot, iSlot + 2);
        kHead += acLine;
        if (iSlot == 0 && !bPointsOnly)
            continue;
        snprintf(acLine, sizeof(acLine), "    repl_l%d.xyz *= psh_visibility_for(psc.c[%d].xyz, %d);\n", iSlot, iSlot + 2,
                 iSlot);
        kPoint += acLine;
    }
    if (bT5)
        kHead += "    vec3 repl_t5 = t5.xyz;\n#ifdef SUN_SHADOWS\n    ssh_sun_prepare();\n"
                 "    repl_t5 *= ssh_sun_visibility_for(t5.xyz);\n#endif\n";
    else if (abUsed[0] && !bPointsOnly)
        kHead += "#ifdef SUN_SHADOWS\n    ssh_sun_prepare();\n    repl_l0.xyz *= ssh_sun_visibility_for(psc.c[2].xyz);\n"
                 "#endif\n";
    if (!kPoint.empty())
        kHead += "#ifdef POINT_SHADOWS\n    psh_prepare();\n" + kPoint + "#endif\n";
    return kHead + kBody +
           "#ifdef SUN_SHADOWS\n    repl_c.rgb *= ssh_tint;\n#endif\n"
           "#ifdef POINT_SHADOWS\n    repl_c.rgb *= psh_tint;\n#endif\n    return repl_c;\n}\n" + kTail;
}

// The leaf vertex translation (all of it, from #version) with the sun's share of T1 written to T3: shader_main runs
// as the original, then a copy with vsc.c[6] at zero and its output writes renamed apart; T3 = T1 - the copy's T1.
// Empty when the code does not read c6 once, writes T3, or has no "out_T3 = vec4(0.0);" in its entry point.
std::string PatchLeafVertex(const std::string& kGlsl)
{
    size_t uiMain = kGlsl.find("\nvoid shader_main() {\n");
    size_t uiEntry = kGlsl.find("\nvoid main() {");
    const std::string kZeroT3 = "    out_T3 = vec4(0.0);\n";
    size_t uiT3 = kGlsl.find(kZeroT3, uiEntry == std::string::npos ? 0 : uiEntry);
    if (uiMain == std::string::npos || uiEntry == std::string::npos || uiEntry < uiMain || uiT3 == std::string::npos)
        return std::string();
    std::string kMain = kGlsl.substr(uiMain + 1, uiEntry - uiMain - 1);
    size_t uiC6 = kMain.find("vsc.c[6]");
    if (uiC6 == std::string::npos || kMain.find("vsc.c[6]", uiC6 + 1) != std::string::npos ||
        kMain.find("oT3") != std::string::npos || kMain.find("oT1") == std::string::npos)
        return std::string();
    std::string kCopy = kMain;
    kCopy.replace(kCopy.find("void shader_main() {"), 20, "void repl_nosun() {");
    kCopy.replace(kCopy.find("vsc.c[6]"), 8, "vec4(0.0)");
    // The copy's output writes go to locals of the same names with a repl_n prefix (the outputs are globals).
    std::string kDecl;
    static const char* const kOuts[] = {"oPos", "oT0", "oT1", "oT2", "oT4", "oT5", "oT6", "oT7", "oD0", "oD1",
                                        "oFog", "oPts"};
    for (const char* pOut : kOuts)
    {
        bool bFound = false;
        size_t n = strlen(pOut);
        for (size_t i = 0; (i = kCopy.find(pOut, i)) != std::string::npos;)
        {
            char cNext = i + n < kCopy.size() ? kCopy[i + n] : ' ';
            char cPrev = i ? kCopy[i - 1] : ' ';
            if (isalnum((unsigned char)cNext) || cNext == '_' || isalnum((unsigned char)cPrev) || cPrev == '_')
            {
                i += n;
                continue;
            }
            kCopy.replace(i, n, std::string("repl_n") + pOut);
            i += n + 6;
            bFound = true;
        }
        if (bFound)
            kDecl += std::string(strcmp(pOut, "oFog") && strcmp(pOut, "oPts") ? "vec4" : "float") + " repl_n" + pOut +
                     ";\n";
    }
    std::string kOut = kGlsl.substr(0, uiMain + 1);
    kOut += "vec3 repl_sun = vec3(0.0);\n" + kDecl + kCopy;
    // shader_main: the original body, then the copy, then the sun's share.
    size_t uiClose = kMain.rfind("\n}\n");
    if (uiClose == std::string::npos)
        return std::string();
    kOut += kMain.substr(0, uiClose + 1) + "    repl_nosun();\n    repl_sun = oT1.xyz - repl_noT1.xyz;\n}\n" +
            kMain.substr(uiClose + 3);
    std::string kEntry = kGlsl.substr(uiEntry);
    size_t uiEntryT3 = kEntry.find(kZeroT3);
    kEntry.replace(uiEntryT3, kZeroT3.size(), "    out_T3 = vec4(repl_sun, 0.0);\n");
    return kOut + kEntry;
}

// The leaf pixel translation's shader_main as repl_main reading T1 as T1 + sun * (visibility - 1), the sun's share
// from the replaced vertex shader at location 3. Exact with the sun shadows off (visibility 1). Empty without t1.xyz.
std::string PatchLeafPixel(std::string kMain)
{
    size_t uiClose = kMain.rfind("\n}\n");
    if (kMain.rfind("void shader_main() {\n", 0) != 0 || uiClose == std::string::npos ||
        kMain.find("t1.xyz") == std::string::npos)
        return std::string();
    std::string kBody = kMain.substr(21, uiClose + 1 - 21);
    std::string kTail = kMain.substr(uiClose + 3);
    for (size_t i = 0; (i = kBody.find("t1.xyz", i)) != std::string::npos; i += 7)
        kBody.replace(i, 6, "repl_t1");
    for (size_t i = 0; (i = kBody.find("oC0", i)) != std::string::npos; i += 6)
        kBody.replace(i, 3, "repl_c");
    for (size_t i = 0; (i = kBody.find("return;", i)) != std::string::npos; i += 14)
        kBody.replace(i, 7, "return repl_c;");
    return "#ifdef SUN_SHADOWS\nlayout(location = 3) in vec4 repl_inSun;\n#endif\n"
           "vec4 repl_main() {\n    vec4 repl_c = vec4(0.0);\n    vec3 repl_t1 = t1.xyz;\n"
           "#ifdef SUN_SHADOWS\n    ssh_sun_prepare();\n"
           "    repl_t1 += repl_inSun.xyz * vec3(ssh_sun_visibility_for(repl_inSun.xyz) - 1.0);\n#endif\n" +
           kBody + "#ifdef SUN_SHADOWS\n    repl_c.rgb *= ssh_tint;\n#endif\n    return repl_c;\n}\n" + kTail;
}

// The hand-written sources still in use, by package entry: the generated row gives the hash, sampler mask and
// constant count, this table the source, its defines and hooks. The family sources (FamilyRow) replace them.
struct HandRow
{
    const char* pName;
    const char* pDefines;
    const char* pSource;
    uint8_t uiHooks;
};
const HandRow kHandRows[] = {
    // The lighting pass with two point lights (add-point-light-shadows survey, Vilverin).
    {"SLS2031.pso", "", kSlsAmbDiffPS, kHookSun | kHookSky | kHookPoint},
    // The extra point lights of a mesh with more lights than its first pass takes (DIFFUSEPT2/3, interiors).
    {"SLS2035.pso", "LIGHTS=2", kDiffusePtPS, kHookPoint},
    {"SLS2036.pso", "LIGHTS=3", kDiffusePtPS, kHookPoint},
    // Terrain (package 010 hashes; the 002-009 packages hold other bytecode for the same entries). The permutations
    // that drew in the survey (extend-replacement-shaders design); SI, the ambient-free land passes and the specular
    // and shadowed landlighting passes never drew, so they keep their translations.
    {"SLS2048.pso", "PROJ_SHADOW ALPHA=c0_def.z", kLandPS, kHookSun | kHookSky},
    {"SLS2049.pso", "PROJ_SHADOW LANDALPHA", kLandPS, kHookSun | kHookSky},
    {"SLS2066.pso", "ALPHA=c0_def.y", kLandPS, kHookSun | kHookSky},
    {"SLS2067.pso", "LANDALPHA", kLandPS, kHookSun | kHookSky},
    {"SLS2068.pso", "LANDLO LIGHT_UNPACKED", kLandPS, kHookSun | kHookSky},
    {"SLS2050.pso", "ALPHA=c0_def.y", kLandLightingPS, kHookPoint},
    {"SLS2053.pso", "LANDALPHA", kLandLightingPS, kHookPoint},
};

// Rows outside the generated table.
const ReplacementEntry kExtraRows[] = {
    // Water surface (package 010 hashes, the same in 003-019): the permutations with the wave normal map that drew at
    // City Isle. LOD water (WATER012) has no normal map and interior water (WATER004) did not draw: translations.
    {0x9a8b3ecb02535001ull, true, kReplaceWater, "WATER000.pso", "DEPTH", 0x0F, 12, kWaterPS, kHookWater},
    {0xd7bdd3b9bc457e42ull, true, kReplaceWater, "WATER001.pso", "", 0x07, 12, kWaterPS, kHookWater},
    {0xde23dfa951c9b4e4ull, true, kReplaceWater, "WATER007.pso", "DEPTH WADING", 0x1F, 13, kWaterPS, kHookWater},
};

// A generated shader's row from its family source, or false when its family has no source yet (it keeps its
// translation).
bool FamilyRow(const GeneratedShader& g, ReplacementEntry& e)
{
    bool bPoint = strstr(g.pMacros, "LIGHTS=2") != nullptr;
    if (!strcmp(g.pFamily, "SM3Lighting"))
    {
        e.pSource = kSm3LightingPatch;
        e.uiHooks = kHookSun | kHookNoTag;   // also draws alpha-blended objects
        return true;
    }
    if (!strcmp(g.pFamily, "hair"))
    {
        e.pSource = kLightColourPatch;
        e.uiHooks = kHookSun | kHookNoTag;
        return true;
    }
    if (!strcmp(g.pFamily, "leaf"))
    {
        bool bVertex = strstr(g.pName, ".vso") != nullptr;
        e.pSource = bVertex ? kLeafVertexPatch : kLeafPixelPatch;
        e.uiHooks = bVertex ? 0 : kHookSun | kHookNoTag;
        return true;
    }
    if (!strncmp(g.pFamily, "highDetail", 10) && !strstr(g.pMacros, "SHADOWMAP"))
    {
        e.pSource = kGrassPatch;
        e.uiHooks = kHookSun | (strstr(g.pFamily, "1pt") ? kHookPoint : 0) | kHookNoTag;
        return true;
    }
    if (!strcmp(g.pFamily, "AD") || !strcmp(g.pFamily, "DiffusePt"))
    {
        e.pSource = kLightColourPatch;
        e.uiHooks = (!strcmp(g.pFamily, "AD") ? kHookSun : 0) | kHookPoint | kHookNoTag;
        return true;
    }
    if (!strcmp(g.pFamily, "EnvMap") && strstr(g.pMacros, "EYE"))
    {
        e.pSource = kEnvMapEyePS;
        e.uiHooks = kHookSun | kHookNoTag;
        return true;
    }
    if (!strcmp(g.pFamily, "Specular"))
    {
        e.pSource = kSpecularPS;
        e.uiHooks = (strstr(g.pMacros, "POINT") ? kHookPoint : kHookSun) | kHookNoTag;
        return true;
    }
    if (!strcmp(g.pFamily, "ADTS") && strstr(g.pMacros, "FACEGENBLEND"))
    {
        e.pSource = kSkinPS;
        e.uiHooks = kHookSun | kHookSky | (bPoint ? kHookPoint : 0);
        return true;
    }
    if (!strcmp(g.pFamily, "ADTS") && (e.uiClass == kReplaceSLS || e.uiClass == kReplaceParallax))
    {
        e.pSource = kAdtsPS;
        e.uiHooks = kHookSun | kHookSky | (bPoint ? kHookPoint : 0);
        return true;
    }
    return false;
}

// The registry: one row per bytecode, in the generated table's order, then the extra rows. A bytecode that two
// package entries share (GRASS2002 and DISTLOD2001, HAIR2000-2002) takes the first entry's row.
const std::vector<ReplacementEntry>& Entries()
{
    static const std::vector<ReplacementEntry> s_kEntries = []() {
        std::vector<ReplacementEntry> v;
        auto Seen = [&](uint64_t h) {
            for (const ReplacementEntry& e : v)
                if (e.uiCode == h)
                    return true;
            return false;
        };
        for (const GeneratedShader& g : kGenerated)
        {
            if (Seen(g.uiCode))
                continue;
            bool bPixel = strstr(g.pName, ".pso") != nullptr;
            ReplacementEntry e = {g.uiCode, bPixel, ClassOf(g), g.pName, g.pMacros, g.uiSamplers, g.uiConsts, nullptr, 0};
            for (const HandRow& h : kHandRows)
                if (!strcmp(h.pName, g.pName))
                {
                    e.pDefines = h.pDefines;
                    e.pSource = h.pSource;
                    e.uiHooks = h.uiHooks;
                }
            if (e.pSource || FamilyRow(g, e))
                v.push_back(e);
        }
        for (const ReplacementEntry& e : kExtraRows)
            v.push_back(e);
        uint32_t auiClass[kReplaceClassCount] = {};
        for (const ReplacementEntry& e : v)
            auiClass[e.uiClass - 1]++;
        Log("Vulkan: replacement registry: %u rows (SLS %u, terrain %u, water %u, parallax %u, skin and hair %u, "
            "vegetation %u) from %u generated shaders",
            (uint32_t)v.size(), auiClass[kReplaceSLS - 1], auiClass[kReplaceLand - 1], auiClass[kReplaceWater - 1],
            auiClass[kReplaceParallax - 1], auiClass[kReplaceSkin - 1], auiClass[kReplaceVegetation - 1],
            (uint32_t)(sizeof(kGenerated) / sizeof(kGenerated[0])));
        return v;
    }();
    return s_kEntries;
}

const ReplacementEntry* Find(uint64_t uiCode, bool bPixel)
{
    for (const ReplacementEntry& e : Entries())
        if (e.uiCode == uiCode && e.bPixel == bPixel)
            return &e;
    return nullptr;
}

std::atomic<uint32_t> s_uiBuilt{0}, s_uiFailed{0};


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
    // The slot after the entries holds the negative control's offset (comparison mode 2), else 0.
    vec4 d = abs((b + uintBitsToFloat(rcmp.e[REPL_COUNT].maxBits)) - a);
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

const char* LitShaderName(uint64_t uiCode, bool& bPerVertex)
{
    for (const GeneratedShader& g : kGenerated)
        if (g.uiCode == uiCode)
        {
            bPerVertex = !strcmp(g.pFamily, "hair") || !strcmp(g.pFamily, "leaf") || !strcmp(g.pFamily, "frond");
            return g.pName;
        }
    bPerVertex = false;
    return nullptr;
}

void VulkanDevice::BuildReplacement(ShaderModule& m, const std::string& kGlsl, bool bCount)
{
    const ReplacementEntry* e = Find(m.codeHash, m.pixel);
    if (!e)
        return;
    if (!m.pixel)
    {
        // Vertex rows (the SpeedTree leaves, design D5): the patched translation, no comparison module.
        std::string kVs = e->pSource == kLeafVertexPatch ? PatchLeafVertex(kGlsl) : std::string();
        if (kVs.empty())
        {
            Log("Vulkan: replacement for %s (%016llx) not used, original kept: %s", e->pName,
                (unsigned long long)m.codeHash,
                e->pSource == kLeafVertexPatch ? "the translation does not read c6 once into T1 with T3 free"
                                               : "no vertex source");
            s_uiFailed++;
            return;
        }
        std::unique_ptr<ShaderModule> r(new ShaderModule);
        r->info = m.info;
        r->pixel = false;
        r->owner = m.owner;
        r->ownerTryAddRef = m.ownerTryAddRef;
        r->codeHash = m.codeHash;
        r->replClass = e->uiClass;
        char acVsName[64];
        snprintf(acVsName, sizeof(acVsName), "vs_%016llx_repl", (unsigned long long)m.codeHash);
        bool bVsShared = ShareModule(*r, HashBytes(kVs.data(), kVs.size()));
        if (!bVsShared && !CompileModule(kVs, false, acVsName, *r, bCount))
        {
            Log("Vulkan: replacement for %s (%016llx) failed to compile, original kept", e->pName,
                (unsigned long long)m.codeHash);
            s_uiFailed++;
            return;
        }
        if (!bVsShared && RegisterModule(*r, true))
            PrecompileShaderLibrary(r->module, false);
        m.repl = std::move(r);
        m.replClass = e->uiClass;
        s_uiBuilt++;
        return;
    }
    size_t uiMain = kGlsl.find("\nvoid shader_main() {");
    size_t uiEntry = kGlsl.find("\nvoid main() {");
    std::string kSource = e->pSource ? e->pSource : "";
    if (e->pSource == kSm3LightingPatch && uiMain != std::string::npos && uiEntry != std::string::npos &&
        uiEntry > uiMain)
        kSource = PatchSm3Lighting(kGlsl.substr(uiMain + 1, uiEntry - uiMain - 1),
                                   strstr(e->pDefines, "FACEGENBLEND") ? 1 : 0);
    if (e->pSource == kLeafPixelPatch && uiMain != std::string::npos && uiEntry != std::string::npos && uiEntry > uiMain)
        kSource = PatchLeafPixel(kGlsl.substr(uiMain + 1, uiEntry - uiMain - 1));
    if (e->pSource == kGrassPatch && uiMain != std::string::npos && uiEntry != std::string::npos && uiEntry > uiMain)
        kSource = PatchLightColours(kGlsl.substr(uiMain + 1, uiEntry - uiMain - 1), true, true);
    if (e->pSource == kLightColourPatch && uiMain != std::string::npos && uiEntry != std::string::npos &&
        uiEntry > uiMain)
        kSource = PatchLightColours(kGlsl.substr(uiMain + 1, uiEntry - uiMain - 1),
                                    strstr(e->pDefines, "LIGHTS=") && !(e->uiHooks & kHookSun));
    const char* pSource = e->pSource && !kSource.empty() ? kSource.c_str() : nullptr;
    char acWhy[160] = "";
    if (!pSource)
    {
        if (e->pSource == kSm3LightingPatch)
            snprintf(acWhy, sizeof(acWhy), "no sun term (c9 multiply) in the translation");
        else if (e->pSource == kLeafPixelPatch)
            snprintf(acWhy, sizeof(acWhy), "the translation reads no light (t1)");
        else if (e->pSource == kGrassPatch)
            snprintf(acWhy, sizeof(acWhy), "the translation reads no sun term (t5)");
        else if (e->pSource == kLightColourPatch)
            snprintf(acWhy, sizeof(acWhy), "the translation reads no light colour (c2-c4)");
        else
            snprintf(acWhy, sizeof(acWhy), "no source for class %u", (unsigned)e->uiClass);
    }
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
    // The row's hooks, where the backend has their resources: the sun's terms take the cascades, the flat ambient the
    // sky ambient, the point lights' terms their rows, the water the style block.
    bool bSunShadow = (e->uiHooks & kHookSun) && m_bSunShadowsReady;
    bool bRecord = bSunShadow && m_bSunRecord && !(e->uiHooks & kHookNoTag);
    if (bSunShadow)
        kDefines += bRecord ? "#define SUN_SHADOWS\n#define SUN_RECORD\n" : "#define SUN_SHADOWS\n";
    bool bSky = (e->uiHooks & kHookSky) && m_bSkyAmbientReady;
    if (bSky)
        kDefines += "#define SKY_AMBIENT\n";
    bool bPointShadow = (e->uiHooks & kHookPoint) && m_bPointShadowsReady;
    if (bPointShadow)
        kDefines += "#define POINT_SHADOWS\n";
    bool bWater = (e->uiHooks & kHookWater) && m_bWaterReady;
    if (bWater)
        kDefines += "#define WATER_STYLES\n";
    std::string kHead = kGlsl.substr(0, uiVersionEnd) + kDefines + kGlsl.substr(uiVersionEnd, uiMain - uiVersionEnd);
    // The receiver tag (VkDevice.h m_kRecvTag): sky marks and the sun record, written at location 1 at the end. With
    // no tag attachment in the pass the write is dropped.
    bool bTag = (bSky && m_bSkyMarkReady && !(e->uiHooks & kHookNoTag)) || bRecord;
    if (bSky || bSunShadow)
        kHead += "uvec2 repl_tag = uvec2(0xFFFFFFFFu);\n";
    if (bTag)
        kHead += "layout(location = 1) out uvec2 repl_oTag;\n";
    if (bSky)
        kHead += kSkyAmbientPS;
    if (bSunShadow || bPointShadow)
        kHead += kShadowDiskPS;
    if (bSunShadow)
        kHead += kSunShadowPS;
    if (bPointShadow)
        kHead += kPointShadowPS;
    if (bWater)
        kHead += kWaterBlockPS;
    std::string kEntry = kGlsl.substr(uiEntry);
    std::string kRepl = kHead + pSource + "\nvoid shader_main() {\n    oC0 = repl_main();\n" +
                        (bTag ? "    repl_oTag = repl_tag;\n" : "") + "}\n" + kEntry;

    auto NewModule = [&]() {
        std::unique_ptr<ShaderModule> r(new ShaderModule);
        r->info = m.info;
        r->pixel = m.pixel;
        r->owner = m.owner;
        r->ownerTryAddRef = m.ownerTryAddRef;
        r->codeHash = m.codeHash;
        r->replClass = e->uiClass;
        r->sunShadow = bSunShadow;
        r->skyAmbient = bSky;
        r->water = bWater;
        r->writesTag = bTag;
        r->pointShadow = bPointShadow;
        r->readsSunVarying = e->pSource == kLeafPixelPatch && bSunShadow;
        return r;
    };
    char acName[64];
    snprintf(acName, sizeof(acName), "%s_%016llx_repl", m.pixel ? "ps" : "vs", (unsigned long long)m.codeHash);
    std::unique_ptr<ShaderModule> r = NewModule();
    bool bShared = ShareModule(*r, HashBytes(kRepl.data(), kRepl.size()));   // the same shader in another object
    if (!bShared && !CompileModule(kRepl, m.pixel, acName, *r, bCount))
    {
        Log("Vulkan: replacement for %s (%016llx) failed to compile, original kept", e->pName,
            (unsigned long long)m.codeHash);
        s_uiFailed++;
        return;
    }
    if (!bShared && RegisterModule(*r, true))
        PrecompileShaderLibrary(r->module, m.pixel);

    // Comparison module: the original's shader_main(), then the replacement on the same inputs.
    std::unique_ptr<ShaderModule> c;
    const std::string kCall = "    shader_main();\n";
    size_t uiCall = kEntry.find(kCall);
    if (m_bFragmentAtomics && m.pixel && uiCall != std::string::npos)
    {
        std::string kCmpEntry = kEntry;
        kCmpEntry.insert(uiCall + kCall.size(), "    repl_compare(oC0, repl_main());\n");
        std::string kIndex = "#define REPL_INDEX " + std::to_string(e - Entries().data()) +
                             "\n#define REPL_COUNT " + std::to_string(Entries().size()) + "\n";
        std::string kCmp = kHead + kIndex + kCompareBlock + pSource + kGlsl.substr(uiMain, uiEntry - uiMain) + kCmpEntry;
        snprintf(acName, sizeof(acName), "ps_%016llx_cmp", (unsigned long long)m.codeHash);
        c = NewModule();
        c->compare = true;
        c->writesTag = false;   // its shader_main is the original's: location 1 stays unwritten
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
    const uint32_t kNumEntries = (uint32_t)Entries().size();
    GpuBuffer& b = m_akCompareBuf[m_uiFrame];
    if (!b.buffer)
    {
        if (!CreateBuffer(sizeof(CompareCounters) * (kNumEntries + 1), VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, true, b) ||
            !b.mapped)
            return;
        memset(b.mapped, 0, sizeof(CompareCounters) * (kNumEntries + 1));
    }
    // Negative control (mode 2): every replacement output is offset by 1/512 before the comparison.
    float fOffset = m_iReplCompare == 2 ? 1.0f / 512.0f : 0.0f;
    memcpy(&((CompareCounters*)b.mapped)[kNumEntries].uiMaxBits, &fOffset, 4);
    VkDescriptorBufferInfo kInfo = {b.buffer, 0, sizeof(CompareCounters) * (kNumEntries + 1)};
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
    const std::vector<ReplacementEntry>& kEntries = Entries();
    const uint32_t kNumEntries = (uint32_t)kEntries.size();
    static std::vector<CompareCounters> s_akFrame(kNumEntries);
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
    uint64_t auiClass[kReplaceClassCount] = {};
    for (uint32_t i = 0; i < kNumEntries; i++)
    {
        const CompareCounters& c = s_akFrame[i];
        k.uiPixels += c.uiPixels;
        for (int j = 0; j < 4; j++)
            k.auiOver[j] += c.auiOver[j];
        uiMax = std::max(uiMax, c.uiMaxBits);
        if (kEntries[i].uiClass >= 1 && kEntries[i].uiClass <= kReplaceClassCount)
            auiClass[kEntries[i].uiClass - 1] += c.uiPixels;
        if (bLog && c.uiPixels)
        {
            float f;
            memcpy(&f, &c.uiMaxBits, 4);
            Log("Vulkan: replacement comparison %s: %u px, max diff %.6f, over 1/4096 %u, 1/1024 %u, 1/256 %u, 1/64 %u",
                kEntries[i].pName, c.uiPixels, f, c.auiOver[0], c.auiOver[1], c.auiOver[2], c.auiOver[3]);
        }
    }
    memcpy(&k.fMaxDiff, &uiMax, 4);
    double fScreen = (double)m_kSwapExtent.width * m_kSwapExtent.height;
    for (uint32_t i = 0; i < kReplaceClassCount; i++)
        k.afShaded[i] = fScreen > 0 ? (float)(auiClass[i] / fScreen) : 0.0f;
    if (bLog)
        Log("Vulkan: replacement coverage: SLS %.3f, terrain %.3f, water %.3f, parallax %.3f, skin and hair %.3f, "
            "vegetation %.3f shaded pixels per screen pixel (%ux%u)",
            k.afShaded[kReplaceSLS - 1], k.afShaded[kReplaceLand - 1], k.afShaded[kReplaceWater - 1],
            k.afShaded[kReplaceParallax - 1], k.afShaded[kReplaceSkin - 1], k.afShaded[kReplaceVegetation - 1],
            m_kSwapExtent.width, m_kSwapExtent.height);
    memset(s_akFrame.data(), 0, sizeof(CompareCounters) * s_akFrame.size());
    s_bAny = false;
}

void VulkanDevice::W_SetReplacementShaders(uint32_t uiMask, int iCompare)
{
    if (uiMask != m_uiReplMask || iCompare != m_iReplCompare)
        Log("Vulkan: replacement mask 0x%X, comparison %d from frame %llu", uiMask, iCompare,
            (unsigned long long)m_uiPresents);
    m_uiReplMask = uiMask;
    m_iReplCompare = m_bFragmentAtomics ? iCompare : 0;
    g_kReplacementStatus.uiRegistered = (uint32_t)Entries().size();
    g_kReplacementStatus.uiBuilt = s_uiBuilt.load();
    g_kReplacementStatus.uiFailed = s_uiFailed.load();
    if (!m_iReplCompare)
        g_kReplacementStatus.uiPixels = 0;
}

void VulkanDevice::SetReplacementShaders(uint32_t uiMask, int iCompare)
{
    Emit([this, uiMask, iCompare]() { W_SetReplacementShaders(uiMask, iCompare); });
}

void VulkanDevice::SetShaderUsageLog(bool bOn)
{
    Emit([this, bOn]() { m_bShaderUsage = bOn; });
}

// At exit: one line per original pixel shader that drew, most draws first. The hash is the FNV-1a of the bytecode, as
// in the registry; toolchain/tools/shader_names.py maps it to its package entry (SLS2xxx.pso).
void VulkanDevice::LogShaderUsage()
{
    if (m_kShaderUsage.empty())
        return;
    std::vector<std::pair<uint64_t, ShaderUsage>> v(m_kShaderUsage.begin(), m_kShaderUsage.end());
    std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.second.draws > b.second.draws; });
    Log("Shader usage: %zu pixel shaders over %llu frames", v.size(), (unsigned long long)m_uiPresents);
    for (const auto& e : v)
        Log("Shader usage: ps %016llx draws %llu frames %llu replaced %llu class %u", (unsigned long long)e.first,
            (unsigned long long)e.second.draws, (unsigned long long)e.second.frames,
            (unsigned long long)e.second.replacedDraws, (unsigned)e.second.replClass);
    m_kShaderUsage.clear();
}

void VulkanDevice::DestroyReplacements()
{
    for (GpuBuffer& b : m_akCompareBuf)
        if (b.buffer)
            DestroyBuffer(b);
}

}  // namespace vk
}  // namespace rhi
