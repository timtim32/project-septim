// Interface contract between the Vulkan backend and the shaders it generates (translated D3D9 bytecode and
// fixed-function replacements). Every generated GLSL shader declares its resources exactly as described here, and
// the backend binds them the same way, so vertex and pixel shaders compiled independently always link.
//
// Descriptor set 0 is a push-descriptor set with the samplers:
//   binding 16 + n   combined image sampler for pixel sampler s<n>, n = 0..15
//   binding 32 + n   combined image sampler for vertex sampler n (D3DVERTEXTEXTURESAMPLER0 + n), n = 0..3
// Descriptor set 1 holds the uniform blocks as dynamic uniform buffers (one set per upload ring buffer; a draw only
// changes the dynamic offsets):
//   binding 0  uniform block VSConsts   (vertex shader constants)
//   binding 1  uniform block PSConsts   (pixel shader constants)
//   binding 2  uniform block D3DRenderState (fixed-function state the shaders emulate: fog, alpha test, clip planes)
//   binding 3  uniform block FFState    (fixed-function transform/lighting/texture-stage state, FF shaders only)
//
// Constant blocks put the integer and bool registers first so that the float array can be cut to the size the
// shader actually uses (the backend binds 16 * 17 + 16 * floatCount bytes):
//   layout(set = 1, binding = 0, std140) uniform VSConsts { ivec4 i[16]; uvec4 b; vec4 c[N]; } vsc;
//   (b.x bit n = boolean register b<n>)
//
// Vertex inputs: layout(location = r) in vec4 v<r>, r = the D3D input register number. The backend matches each
// register to the vertex declaration element with the same (usage, usage index) that the shader declared.
//
// Varyings (vertex outputs = pixel inputs), all vec4 except fog:
//   locations 0..7   TEXCOORD0..7          (oT0..oT7, or vs_3_0 outputs with that semantic)
//   locations 8..9   COLOR0..1             (oD0, oD1; saturated for shader model < 3)
//   location  10     FOG (float)           (oFog; defaults to 1.0 = unfogged when the shader does not write it)
// Every vertex shader writes all 11 locations (unwritten ones get their defaults: COLOR0 = 1, everything else 0,
// fog = 1) so any pixel shader links with any vertex shader.
// Position: gl_Position = oPos unchanged. The backend flips Y and applies D3D9's half-pixel offset through the
// viewport (x + 0.5, y + height + 0.5, height negated), so shaders do nothing about either.
// User clip planes: every vertex shader writes gl_ClipDistance[0..5] = enabled ? dot(oPos, plane) : 1.0.
//
// Pixel outputs: layout(location = n) out vec4 oC<n>; gl_FragDepth for oDepth.
// Pixel shaders below 3.0 apply fixed-function fog to oC0 and every pixel shader applies the alpha test to oC0.a
// (in that order, both driven by D3DRenderState).
//
// Ported/inspired notes: the fog and alpha-test semantics follow DXVK's d3d9 implementation
// (Copyright (c) 2017 Philip Rebohle, (c) 2019 Joshua Ashton, zlib licence).
#pragma once

#include <stdint.h>

namespace rhi
{
namespace vk
{

enum : uint32_t
{
    kBindingVSConsts = 0,
    kBindingPSConsts = 1,
    kBindingRenderState = 2,
    kBindingFFState = 3,
    kBindingPSSampler0 = 16,
    kBindingVSSampler0 = 32,
    kBindingCompare = 48,  // storage buffer: replacement comparison counters (comparison modules only)
    kBindingSunShadow = 49,    // uniform block SunShadow (sun shadow receivers only)
    kBindingSkyAmbient = 51,   // uniform block SkyAmbient (sky ambient receivers only)
    kBindingWater = 52,        // uniform block Water (the replacement water shaders only)
    kBindingPointShadow = 53,  // uniform block PointShadow (point-light shadow receivers only)
    // Point-light shadow receivers take the atlas in s13 (comparison sampler) and, for the PCSS blocker search, s14
    // (plain sampler; they are never water draws), and the rows of light slots 0..3 as a 16-byte fragment push constant.
    kPointShadowSlot = 13,
    kPointShadowRawSlot = 14,
    // Sky ambient receivers read the previous frame's ambient occlusion in pixel sampler slot s15 (the sun cascades
    // leave s13..s15 unread).
    kSkyAOSlot = 15,
    // The replacement water shaders read the screen-space reflections' min/max depth chain (object foam) in pixel
    // sampler slot s14 (their originals use s0..s4).
    kWaterDepthSlot = 14,
    // Sun shadow receivers (replacement shaders whose originals use no sampler above s7) take the cascades in pixel
    // sampler slots: s8..s11 the depth with a comparison sampler, s12..s15 the same depth with a plain sampler.
    // Metal allows 16 samplers per stage, so they reuse slots instead of adding bindings.
    kSunCascadeSlot0 = 8,
    kSunRawSlot0 = 12,
    kNumPSSamplers = 16,
    kNumVSSamplers = 4,
};

enum : uint32_t
{
    kLocTexcoord0 = 0,
    kLocColor0 = 8,
    kLocFog = 10,
    kNumVaryings = 11,
};

// Byte size of the int + bool part of a constant block; the float array starts here.
enum : uint32_t { kConstHeaderBytes = 16 * 16 + 16 };

// Mirrors the GLSL block below (std140).
struct RenderStateBlock
{
    float fogColor[4];      // rgb
    float fogParams[4];     // start, end, density, scale = 1 / (end - start)
    int32_t fogModes[4];    // enable, table (pixel) mode, vertex mode, range fog
    float alphaRef[4];      // x = D3DRS_ALPHAREF / 255
    int32_t miscI[4];       // x = alpha func (D3DCMPFUNC, D3DCMP_ALWAYS when alpha test is off), y = clip plane mask
    float clipPlanes[6][4];
    float bumpEnvMat[8][4]; // per stage: m00, m01, m10, m11
    float bumpEnvLum[8][4]; // per stage: lscale, loffset
};

static const char kGlslRenderStateBlock[] =
    "layout(set = 1, binding = 2, std140) uniform D3DRenderState {\n"
    "    vec4 fogColor;\n"
    "    vec4 fogParams;\n"
    "    ivec4 fogModes;\n"
    "    vec4 alphaRef;\n"
    "    ivec4 miscI;\n"
    "    vec4 clipPlanes[6];\n"
    "    vec4 bumpEnvMat[8];\n"
    "    vec4 bumpEnvLum[8];\n"
    "} rs;\n";

// GLSL helpers every generated pixel shader below SM3 uses for fog, and every pixel shader for alpha test.
// D3DFOG_NONE = 0, EXP = 1, EXP2 = 2, LINEAR = 3. D3DCMP_NEVER = 1 ... ALWAYS = 8.
static const char kGlslPixelHelpers[] =
    // Off in pipelines whose draws do not alpha test: the discard then compiles out, which keeps early depth testing.
    "layout(constant_id = 0) const int d3d_alpha_on = 1;\n"
    "vec4 d3d_fog(vec4 color, float vfog, float depth) {\n"
    "    if (rs.fogModes.x == 0) return color;\n"
    "    float f;\n"
    "    int mode = rs.fogModes.y;\n"
    "    if (mode == 0) f = vfog;\n"
    "    else if (mode == 3) f = clamp((rs.fogParams.y - depth) * rs.fogParams.w, 0.0, 1.0);\n"
    "    else { float d = depth * rs.fogParams.z; if (mode == 2) d *= d; f = exp(-d); }\n"
    "    return vec4(mix(rs.fogColor.rgb, color.rgb, clamp(f, 0.0, 1.0)), color.a);\n"
    "}\n"
    "void d3d_alpha_test(float a) {\n"
    "    if (d3d_alpha_on == 0) return;\n"
    "    int func = rs.miscI.x;\n"
    "    if (func == 8) return;\n"
    "    float av = round(clamp(a, 0.0, 1.0) * 255.0), rv = round(rs.alphaRef.x * 255.0);\n"
    "    bool pass;\n"
    "    if (func == 1) pass = false;\n"
    "    else if (func == 2) pass = av < rv;\n"
    "    else if (func == 3) pass = av == rv;\n"
    "    else if (func == 4) pass = av <= rv;\n"
    "    else if (func == 5) pass = av > rv;\n"
    "    else if (func == 6) pass = av != rv;\n"
    "    else pass = av >= rv;\n"
    "    if (!pass) discard;\n"
    "}\n";

static const char kGlslVertexClip[] =
    "void d3d_clip(vec4 pos) {\n"
    "    for (int i = 0; i < 6; i++)\n"
    "        gl_ClipDistance[i] = ((rs.miscI.y >> i) & 1) != 0 ? dot(pos, rs.clipPlanes[i]) : 1.0;\n"
    "}\n";

}  // namespace vk
}  // namespace rhi
