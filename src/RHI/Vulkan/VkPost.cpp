// The final post stage (Device::ApplyPostProcess): full-screen passes over the back buffer after the game's
// image-space effects and before the interface. The back buffer is copied to a scratch image, which the passes read.
// Effects run in a fixed order here: anti-aliasing first (FXAA or SMAA).
#include "RHI/Vulkan/VkDevice.h"

#include <algorithm>
#include <cstring>
#include <string>

namespace rhi
{
const char* volatile g_pTonemapStatus = "original";
const char* volatile g_pBloomStatus = "game bloom";
const char* volatile g_pPostProcessStatus = "not run yet";

namespace vk
{

enum PostShader : uint32_t
{
    POST_FXAA = 1,
    POST_SMAA_EDGES,
    POST_SMAA_WEIGHTS,
    POST_SMAA_BLEND,
    POST_CAS,
    POST_GRADE,
    POST_LENS,
    POST_TONEMAP,
    POST_BLOOM_PREFILTER,
    POST_BLOOM_DOWN,
    POST_BLOOM_UP,
};

static const char kPostVs[] =
    "#version 450\n"
    "layout(location = 0) out vec2 vUV;\n"
    "void main() {\n"
    "    vec2 p = vec2((gl_VertexIndex & 1) != 0 ? 3.0 : -1.0, (gl_VertexIndex & 2) != 0 ? 3.0 : -1.0);\n"
    "    vUV = p * 0.5 + 0.5;\n"
    "    gl_Position = vec4(p, 0.0, 1.0);\n"
    "}\n";

// Bindings 0-2 sample linear, 3 point; push constants: rcpFrame.xy, frame size.zw, then per-pass values.
static const char kPostCommon[] =
    "#version 450\n"
    "layout(set = 0, binding = 0) uniform sampler2D uTex0;\n"
    "layout(set = 0, binding = 1) uniform sampler2D uTex1;\n"
    "layout(set = 0, binding = 2) uniform sampler2D uTex2;\n"
    "layout(set = 0, binding = 3) uniform sampler2D uTex3;\n"
    "layout(push_constant) uniform PC { vec4 frame; vec4 a; vec4 b; vec4 c; } pc;\n"
    "layout(location = 0) in vec2 vUV;\n"
    "layout(location = 0) out vec4 outColor;\n";

// FXAA 3.11 (Timothy Lottes, NVIDIA, public domain), PC quality path with the steps of preset 29.
static const char kFxaa[] =
    "float Luma(vec2 p) { return dot(textureLod(uTex0, p, 0.0).rgb, vec3(0.299, 0.587, 0.114)); }\n"
    "#define LumaO(p, o) dot(textureLodOffset(uTex0, p, 0.0, o).rgb, vec3(0.299, 0.587, 0.114))\n"
    "const float kSteps[8] = float[8](1.0, 1.5, 2.0, 2.0, 2.0, 2.0, 4.0, 8.0);\n"
    "void main() {\n"
    "    const float subpix = 0.75, edgeThreshold = 0.166, edgeThresholdMin = 0.0833;\n"
    "    vec2 rcp = pc.frame.xy;\n"
    "    vec2 posM = vUV;\n"
    "    vec4 rgbyM = textureLod(uTex0, posM, 0.0);\n"
    "    float lumaM = dot(rgbyM.rgb, vec3(0.299, 0.587, 0.114));\n"
    "    float lumaS = LumaO(posM, ivec2(0, 1)), lumaE = LumaO(posM, ivec2(1, 0));\n"
    "    float lumaN = LumaO(posM, ivec2(0, -1)), lumaW = LumaO(posM, ivec2(-1, 0));\n"
    "    float rangeMax = max(max(lumaN, lumaW), max(lumaE, max(lumaS, lumaM)));\n"
    "    float rangeMin = min(min(lumaN, lumaW), min(lumaE, min(lumaS, lumaM)));\n"
    "    float range = rangeMax - rangeMin;\n"
    "    if (range < max(edgeThresholdMin, rangeMax * edgeThreshold)) { outColor = vec4(rgbyM.rgb, 1.0); return; }\n"
    "    float lumaNW = LumaO(posM, ivec2(-1, -1)), lumaSE = LumaO(posM, ivec2(1, 1));\n"
    "    float lumaNE = LumaO(posM, ivec2(1, -1)), lumaSW = LumaO(posM, ivec2(-1, 1));\n"
    "    float lumaNS = lumaN + lumaS, lumaWE = lumaW + lumaE;\n"
    "    float subpixRcpRange = 1.0 / range;\n"
    "    float subpixNSWE = lumaNS + lumaWE;\n"
    "    float edgeHorz1 = -2.0 * lumaM + lumaNS, edgeVert1 = -2.0 * lumaM + lumaWE;\n"
    "    float lumaNESE = lumaNE + lumaSE, lumaNWNE = lumaNW + lumaNE;\n"
    "    float edgeHorz2 = -2.0 * lumaE + lumaNESE, edgeVert2 = -2.0 * lumaN + lumaNWNE;\n"
    "    float lumaNWSW = lumaNW + lumaSW, lumaSWSE = lumaSW + lumaSE;\n"
    "    float edgeHorz4 = abs(edgeHorz1) * 2.0 + abs(edgeHorz2), edgeVert4 = abs(edgeVert1) * 2.0 + abs(edgeVert2);\n"
    "    float edgeHorz3 = -2.0 * lumaW + lumaNWSW, edgeVert3 = -2.0 * lumaS + lumaSWSE;\n"
    "    float edgeHorz = abs(edgeHorz3) + edgeHorz4, edgeVert = abs(edgeVert3) + edgeVert4;\n"
    "    float subpixNWSWNESE = lumaNWSW + lumaNESE;\n"
    "    float lengthSign = rcp.x;\n"
    "    bool horzSpan = edgeHorz >= edgeVert;\n"
    "    float subpixA = subpixNSWE * 2.0 + subpixNWSWNESE;\n"
    "    if (!horzSpan) { lumaN = lumaW; lumaS = lumaE; }\n"
    "    if (horzSpan) lengthSign = rcp.y;\n"
    "    float subpixB = subpixA * (1.0 / 12.0) - lumaM;\n"
    "    float gradientN = lumaN - lumaM, gradientS = lumaS - lumaM;\n"
    "    float lumaNN = lumaN + lumaM, lumaSS = lumaS + lumaM;\n"
    "    bool pairN = abs(gradientN) >= abs(gradientS);\n"
    "    float gradient = max(abs(gradientN), abs(gradientS));\n"
    "    if (pairN) lengthSign = -lengthSign;\n"
    "    float subpixC = clamp(abs(subpixB) * subpixRcpRange, 0.0, 1.0);\n"
    "    vec2 posB = posM;\n"
    "    vec2 offNP = vec2(horzSpan ? rcp.x : 0.0, horzSpan ? 0.0 : rcp.y);\n"
    "    if (!horzSpan) posB.x += lengthSign * 0.5;\n"
    "    if (horzSpan) posB.y += lengthSign * 0.5;\n"
    "    vec2 posN = posB - offNP * kSteps[0], posP = posB + offNP * kSteps[0];\n"
    "    float subpixD = -2.0 * subpixC + 3.0;\n"
    "    float lumaEndN = Luma(posN), lumaEndP = Luma(posP);\n"
    "    float subpixE = subpixC * subpixC;\n"
    "    if (!pairN) lumaNN = lumaSS;\n"
    "    float gradientScaled = gradient * 0.25;\n"
    "    float lumaMM = lumaM - lumaNN * 0.5;\n"
    "    float subpixF = subpixD * subpixE;\n"
    "    bool lumaMLTZero = lumaMM < 0.0;\n"
    "    lumaEndN -= lumaNN * 0.5;\n"
    "    lumaEndP -= lumaNN * 0.5;\n"
    "    bool doneN = abs(lumaEndN) >= gradientScaled, doneP = abs(lumaEndP) >= gradientScaled;\n"
    "    if (!doneN) posN -= offNP * kSteps[1];\n"
    "    if (!doneP) posP += offNP * kSteps[1];\n"
    "    for (int i = 2; i < 8 && !(doneN && doneP); i++) {\n"
    "        if (!doneN) lumaEndN = Luma(posN) - lumaNN * 0.5;\n"
    "        if (!doneP) lumaEndP = Luma(posP) - lumaNN * 0.5;\n"
    "        doneN = abs(lumaEndN) >= gradientScaled;\n"
    "        doneP = abs(lumaEndP) >= gradientScaled;\n"
    "        if (!doneN) posN -= offNP * kSteps[i];\n"
    "        if (!doneP) posP += offNP * kSteps[i];\n"
    "    }\n"
    "    float dstN = horzSpan ? posM.x - posN.x : posM.y - posN.y;\n"
    "    float dstP = horzSpan ? posP.x - posM.x : posP.y - posM.y;\n"
    "    bool goodSpanN = (lumaEndN < 0.0) != lumaMLTZero, goodSpanP = (lumaEndP < 0.0) != lumaMLTZero;\n"
    "    float spanLengthRcp = 1.0 / (dstP + dstN);\n"
    "    bool directionN = dstN < dstP;\n"
    "    float dst = min(dstN, dstP);\n"
    "    bool goodSpan = directionN ? goodSpanN : goodSpanP;\n"
    "    float subpixG = subpixF * subpixF;\n"
    "    float pixelOffset = dst * -spanLengthRcp + 0.5;\n"
    "    float subpixH = subpixG * subpix;\n"
    "    float pixelOffsetSubpix = max(goodSpan ? pixelOffset : 0.0, subpixH);\n"
    "    if (!horzSpan) posM.x += pixelOffsetSubpix * lengthSign;\n"
    "    if (horzSpan) posM.y += pixelOffsetSubpix * lengthSign;\n"
    "    outColor = vec4(textureLod(uTex0, posM, 0.0).rgb, 1.0);\n"
    "}\n";

// SMAA 1x (Jorge Jimenez et al., MIT), from src/ThirdParty/smaa/SMAA.hlsl in its GLSL mode. The vertex shader
// offsets are computed per pixel (they are affine in the texture coordinate). The area texture is A8L8 (R8G8 seen as
// luminance and alpha), so its two channels are .r and .a; the search texture is sampled through binding 3 (point).
static const char kSmaaPrefix[] =
    "#define SMAA_GLSL_4 1\n"
    "#define SMAA_PRESET_HIGH 1\n"
    "#define SMAA_RT_METRICS pc.frame\n"
    "#define SMAA_INCLUDE_VS 1\n"
    "#define SMAA_INCLUDE_PS 1\n"
    "#define SMAA_AREATEX_SELECT(sample) vec2(sample.r, sample.a)\n"
    "#define SMAA_SEARCHTEX_SELECT(sample) sample.r\n";
static const char kSmaaLibrary[] =
#include "ThirdParty/smaa/SMAAShader.inc"
    ;
static const char kSmaaEdges[] =
    "void main() {\n"
    "    vec4 offset[3];\n"
    "    SMAAEdgeDetectionVS(vUV, offset);\n"
    "    outColor = vec4(SMAALumaEdgeDetectionPS(vUV, offset, uTex0), 0.0, 0.0);\n"
    "}\n";
static const char kSmaaWeights[] =
    "void main() {\n"
    "    vec2 pixcoord;\n"
    "    vec4 offset[3];\n"
    "    SMAABlendingWeightCalculationVS(vUV, pixcoord, offset);\n"
    "    outColor = SMAABlendingWeightCalculationPS(vUV, pixcoord, offset, uTex0, uTex1, uTex3, vec4(0.0));\n"
    "}\n";
static const char kSmaaBlend[] =
    "void main() {\n"
    "    vec4 offset;\n"
    "    SMAANeighborhoodBlendingVS(vUV, offset);\n"
    "    outColor = vec4(SMAANeighborhoodBlendingPS(vUV, offset, uTex0, uTex1).rgb, 1.0);\n"
    "}\n";

// AMD FidelityFX CAS (MIT), the no-scaling filter of ffx_cas.h: a 3x3 cross whose negative lobe weight comes from the
// local min/max, so flat areas and strong edges get little sharpening and nothing rings. pc.a.x is the sharpness 0..1.
static const char kCas[] =
    "vec3 Tap(ivec2 p, int x, int y) {\n"
    "    ivec2 q = clamp(p + ivec2(x, y), ivec2(0), ivec2(pc.frame.zw) - 1);\n"
    "    return texelFetch(uTex0, q, 0).rgb;\n"
    "}\n"
    "void main() {\n"
    "    ivec2 p = ivec2(gl_FragCoord.xy);\n"
    "    vec3 a = Tap(p, -1, -1), b = Tap(p, 0, -1), c = Tap(p, 1, -1);\n"
    "    vec3 d = Tap(p, -1, 0), e = Tap(p, 0, 0), f = Tap(p, 1, 0);\n"
    "    vec3 g = Tap(p, -1, 1), h = Tap(p, 0, 1), i = Tap(p, 1, 1);\n"
    "    vec3 mnRGB = min(min(min(d, e), min(f, b)), h);\n"
    "    vec3 mnRGB2 = min(mnRGB, min(min(a, c), min(g, i)));\n"
    "    mnRGB += mnRGB2;\n"
    "    vec3 mxRGB = max(max(max(d, e), max(f, b)), h);\n"
    "    vec3 mxRGB2 = max(mxRGB, max(max(a, c), max(g, i)));\n"
    "    mxRGB += mxRGB2;\n"
    "    vec3 ampRGB = sqrt(clamp(min(mnRGB, 2.0 - mxRGB) / max(mxRGB, vec3(1e-5)), 0.0, 1.0));\n"
    "    float peak = -1.0 / mix(8.0, 5.0, clamp(pc.a.x, 0.0, 1.0));\n"
    "    vec3 wRGB = ampRGB * peak;\n"
    "    vec3 rcpWeightRGB = 1.0 / (1.0 + 4.0 * wRGB);\n"
    "    outColor = vec4(clamp((b * wRGB + d * wRGB + f * wRGB + h * wRGB + e) * rcpWeightRGB, 0.0, 1.0), 1.0);\n"
    "}\n";

// Color grading. White balance, lift and gain in (approximately) linear light, gamma, then contrast, saturation and
// vibrance on the display-encoded value, then the LUT strip (n^2 x n, blue picks the tile) with a manual blend
// between the two nearest blue tiles. The output is dithered against 8-bit banding.
// pc.a = (contrast, saturation, vibrance, -), pc.b = (temperature, tint, lift, gain), pc.c = (gamma, lut size, -, lut amount)
static const char kGrade[] =
    "vec3 Luma3(vec3 c) { return vec3(dot(c, vec3(0.2126, 0.7152, 0.0722))); }\n"
    "vec3 Lut(vec3 c) {\n"
    "    float n = pc.c.y;\n"
    "    c = clamp(c, 0.0, 1.0) * (n - 1.0);\n"
    "    float b0 = floor(c.b);\n"
    "    float b1 = min(b0 + 1.0, n - 1.0);\n"
    "    vec2 uv = vec2((c.r + 0.5) / (n * n), (c.g + 0.5) / n);\n"
    "    vec3 l0 = textureLod(uTex1, uv + vec2(b0 / n, 0.0), 0.0).rgb;\n"
    "    vec3 l1 = textureLod(uTex1, uv + vec2(b1 / n, 0.0), 0.0).rgb;\n"
    "    return mix(l0, l1, c.b - b0);\n"
    "}\n"
    "void main() {\n"
    "    vec3 c = texelFetch(uTex0, ivec2(gl_FragCoord.xy), 0).rgb;\n"
    "    vec3 lin = pow(c, vec3(2.2));\n"
    "    lin *= vec3(1.0 + 0.1 * pc.b.x, 1.0, 1.0 - 0.1 * pc.b.x);\n"
    "    lin *= vec3(1.0 + 0.05 * pc.b.y, 1.0 - 0.1 * pc.b.y, 1.0 + 0.05 * pc.b.y);\n"
    "    lin = pc.b.w * (lin + pc.b.z * (1.0 - lin));\n"
    "    lin = pow(max(lin, 0.0), vec3(1.0 / pc.c.x));\n"
    "    c = pow(lin, vec3(1.0 / 2.2));\n"
    "    c = (c - 0.5) * pc.a.x + 0.5;\n"
    "    c = mix(Luma3(c), c, pc.a.y);\n"
    "    float sat = clamp(max(c.r, max(c.g, c.b)) - min(c.r, min(c.g, c.b)), 0.0, 1.0);\n"
    "    c = clamp(mix(Luma3(c), c, 1.0 + pc.a.z * (1.0 - sat)), 0.0, 1.0);\n"
    "    if (pc.c.w > 0.0)\n"
    "        c = mix(c, Lut(c), pc.c.w);\n"
    "    float noise = fract(52.9829189 * fract(dot(gl_FragCoord.xy, vec2(0.06711056, 0.00583715))));\n"
    "    outColor = vec4(c + (noise - 0.5) / 255.0, 1.0);\n"
    "}\n";

// Lens effects in one pass: chromatic aberration (red and blue fetched along the radius, apart), a vignette whose
// corners match a 16:9 screen on wider ones (the falloff is an ellipse there, not darker corners), and film grain on
// luma, strongest in the midtones, from an integer hash (PCG) of pixel and frame, so it moves and stays exact on any
// GPU (a sin() hash loses precision at large pixel coordinates).
// pc.a = (vignette, vignette radius, grain, chromatic), pc.b.x = frame seed
static const char kLens[] =
    "uint Pcg(uint v) {\n"
    "    uint s = v * 747796405u + 2891336453u;\n"
    "    uint w = ((s >> ((s >> 28u) + 4u)) ^ s) * 277803737u;\n"
    "    return (w >> 22u) ^ w;\n"
    "}\n"
    "void main() {\n"
    "    vec2 d = vUV - 0.5;\n"
    "    vec3 c;\n"
    "    if (pc.a.w > 0.0) {\n"
    "        vec2 o = d * (pc.a.w * 0.012);\n"
    "        c = vec3(textureLod(uTex0, vUV + o, 0.0).r, textureLod(uTex0, vUV, 0.0).g, textureLod(uTex0, vUV - o, 0.0).b);\n"
    "    } else {\n"
    "        c = texelFetch(uTex0, ivec2(gl_FragCoord.xy), 0).rgb;\n"
    "    }\n"
    "    if (pc.a.x > 0.0) {\n"
    "        float k = min(pc.frame.z / pc.frame.w, 16.0 / 9.0);\n"
    "        float r = length(vec2(d.x * k, d.y)) / length(vec2(0.5 * k, 0.5));\n"
    "        float inner = mix(0.15, 0.85, pc.a.y);\n"
    "        float f = smoothstep(inner, 1.1, r);\n"
    "        c *= 1.0 - 0.75 * pc.a.x * f;\n"
    "    }\n"
    "    if (pc.a.z > 0.0) {\n"
    "        uvec2 q = uvec2(gl_FragCoord.xy);\n"
    "        uint h = Pcg(q.x + Pcg(q.y + Pcg(uint(pc.b.x))));\n"
    "        float n = float(h & 0xffffu) / 65535.0 + float(h >> 16u) / 65535.0 - 1.0;\n"
    "        float l = dot(c, vec3(0.2126, 0.7152, 0.0722));\n"
    "        c += n * pc.a.z * 0.10 * (0.35 + 2.6 * l * (1.0 - l));\n"
    "    }\n"
    "    outColor = vec4(clamp(c, 0.0, 1.0), 1.0);\n"
    "}\n";

// Filmic tonemapping of the HDR final combine (scene * target/adapted luminance + bloom, unclipped). That value is
// display-encoded (1 = the old clip point), so it is linearised with 2.2, mapped and encoded again. The white point W
// (pc.a.z, in the game's units, 2-6) is where both curves reach white. The game is graded for its own straight output,
// whose shadows the curves' toes would crush (0.1 became 0.04), so below 0.3 (brightest channel) the original value
// is kept and up to 0.8 it blends into the curve: only the highlights roll off. The exposure scales the whole image.
// pc.frame = (viewport x, y, 1/w, 1/h), pc.a = (mode, exposure, W, -).
static const char kTonemap[] =
    "vec3 Aces(vec3 x) { return (x * (2.51 * x + 0.03)) / (x * (2.43 * x + 0.59) + 0.14); }\n"
    "vec3 AgxContrast(vec3 x) {\n"
    "    vec3 x2 = x * x, x4 = x2 * x2;\n"
    "    return 15.5 * x4 * x2 - 40.14 * x4 * x + 31.96 * x4 - 6.868 * x2 * x + 0.4298 * x2 + 0.1191 * x - 0.00232;\n"
    "}\n"
    "vec3 Agx(vec3 v) {\n"
    "    const mat3 kIn = mat3(0.842479062253094, 0.0423282422610123, 0.0423756549057051,\n"
    "                          0.0784335999999992, 0.878468636469772, 0.0784336,\n"
    "                          0.0792237451477643, 0.0791661274605434, 0.879142973793104);\n"
    "    const mat3 kOut = mat3(1.19687900512017, -0.0528968517574562, -0.0529716355144438,\n"
    "                           -0.0980208811401368, 1.15190312990417, -0.0980434501171241,\n"
    "                           -0.0990297440797205, -0.0989611768448433, 1.15107367264116);\n"
    "    const float kMinEv = -12.47393, kMaxEv = 4.026069;\n"
    "    v = clamp(log2(max(kIn * v, vec3(1e-10))), kMinEv, kMaxEv);\n"
    "    v = AgxContrast((v - kMinEv) / (kMaxEv - kMinEv));\n"
    "    return kOut * v;\n"
    "}\n"
    "void main() {\n"
    "    vec2 uv = (gl_FragCoord.xy - pc.frame.xy) * pc.frame.zw;\n"
    "    vec3 x = max(textureLod(uTex0, uv, 0.0).rgb, vec3(0.0)) * pow(pc.a.y, 1.0 / 2.2);\n"
    "    float w = pow(clamp(pc.a.z, 2.0, 6.0), 2.2);\n"
    "    vec3 lin = pow(x, vec3(2.2));\n"
    "    vec3 c;\n"
    "    if (pc.a.x < 1.5)\n"
    "        c = pow(clamp(Aces(0.6 * lin) / Aces(vec3(0.6 * w)), 0.0, 1.0), vec3(1.0 / 2.2));\n"
    "    else\n"
    "        c = clamp(Agx(lin * (16.29 / w)), 0.0, 1.0);\n"
    "    float k = smoothstep(0.3, 0.8, max(x.r, max(x.g, x.b)));\n"
    "    outColor = vec4(mix(min(x, vec3(1.0)), c, k), 1.0);\n"
    "}\n";

// Mip-chain bloom (Jimenez, "Next generation post processing in Call of Duty: Advanced Warfare"): a thresholded copy,
// 13-tap downsamples (the first with Karis averaging against fireflies) and 3x3 tent upsamples, each level blended
// with the wider one below it by the scatter factor, so the result keeps the input's energy.
// Prefilter: pc.a = (threshold, knee, -, -).
static const char kBloomPrefilter[] =
    "void main() {\n"
    "    vec3 c = min(textureLod(uTex0, vUV, 0.0).rgb, vec3(256.0));\n"
    "    float t = pc.a.x, k = pc.a.y;\n"
    "    if (t > 0.0) {\n"
    "        float br = max(c.r, max(c.g, c.b));\n"
    "        float rq = clamp(br - t + k, 0.0, 2.0 * k);\n"
    "        rq = rq * rq / (4.0 * k + 1e-5);\n"
    "        c *= max(rq, br - t) / max(br, 1e-4);\n"
    "    }\n"
    "    outColor = vec4(max(c, vec3(0.0)), 1.0);\n"
    "}\n";
// Down: pc.b = (input texel w, h, karis, -).
static const char kBloomDown[] =
    "vec3 S(vec2 o) { return textureLod(uTex0, vUV + o * pc.b.xy, 0.0).rgb; }\n"
    "float W(vec3 c) { return 1.0 / (1.0 + dot(c, vec3(0.2126, 0.7152, 0.0722))); }\n"
    "void main() {\n"
    "    vec3 a = S(vec2(-2, -2)), b = S(vec2(0, -2)), c = S(vec2(2, -2));\n"
    "    vec3 d = S(vec2(-2, 0)), e = S(vec2(0, 0)), f = S(vec2(2, 0));\n"
    "    vec3 g = S(vec2(-2, 2)), h = S(vec2(0, 2)), i = S(vec2(2, 2));\n"
    "    vec3 j = S(vec2(-1, -1)), k = S(vec2(1, -1)), l = S(vec2(-1, 1)), m = S(vec2(1, 1));\n"
    "    vec3 r;\n"
    "    if (pc.b.z > 0.5) {\n"
    "        vec3 g0 = (j + k + l + m) * 0.25, g1 = (a + b + d + e) * 0.25, g2 = (b + c + e + f) * 0.25;\n"
    "        vec3 g3 = (d + e + g + h) * 0.25, g4 = (e + f + h + i) * 0.25;\n"
    "        float w0 = 0.5 * W(g0), w1 = 0.125 * W(g1), w2 = 0.125 * W(g2), w3 = 0.125 * W(g3), w4 = 0.125 * W(g4);\n"
    "        r = (g0 * w0 + g1 * w1 + g2 * w2 + g3 * w3 + g4 * w4) / (w0 + w1 + w2 + w3 + w4);\n"
    "    } else {\n"
    "        r = e * 0.125 + (a + c + g + i) * 0.03125 + (b + d + f + h) * 0.0625 + (j + k + l + m) * 0.125;\n"
    "    }\n"
    "    outColor = vec4(r, 1.0);\n"
    "}\n";
// Up: uTex0 = this level, uTex1 = the wider level below; pc.b = (wider level's texel w, h, scatter, intensity).
static const char kBloomUp[] =
    "vec3 T(vec2 o) { return textureLod(uTex1, vUV + o * pc.b.xy, 0.0).rgb; }\n"
    "void main() {\n"
    "    vec3 wide = (T(vec2(-1, -1)) + T(vec2(1, -1)) + T(vec2(-1, 1)) + T(vec2(1, 1))\n"
    "               + 2.0 * (T(vec2(0, -1)) + T(vec2(-1, 0)) + T(vec2(1, 0)) + T(vec2(0, 1))) + 4.0 * T(vec2(0, 0))) / 16.0;\n"
    "    vec3 here = textureLod(uTex0, vUV, 0.0).rgb;\n"
    "    outColor = vec4(mix(here, wide, pc.b.z) * pc.b.w, 1.0);\n"
    "}\n";

static std::string PostShaderSource(uint32_t uiShader)
{
    switch (uiShader)
    {
    case POST_FXAA: return kFxaa;
    case POST_CAS: return kCas;
    case POST_GRADE: return kGrade;
    case POST_LENS: return kLens;
    case POST_TONEMAP: return kTonemap;
    case POST_BLOOM_PREFILTER: return kBloomPrefilter;
    case POST_BLOOM_DOWN: return kBloomDown;
    case POST_BLOOM_UP: return kBloomUp;
    case POST_SMAA_EDGES: return std::string(kSmaaPrefix) + kSmaaLibrary + kSmaaEdges;
    case POST_SMAA_WEIGHTS: return std::string(kSmaaPrefix) + kSmaaLibrary + kSmaaWeights;
    case POST_SMAA_BLEND: return std::string(kSmaaPrefix) + kSmaaLibrary + kSmaaBlend;
    default: return std::string();
    }
}

void VulkanDevice::DestroyPostPass()
{
    for (auto& e : m_kPostPipes)
        vkDestroyPipeline(m_hDevice, e.second, 0);
    m_kPostPipes.clear();
    for (auto& e : m_kPostPS)
        vkDestroyShaderModule(m_hDevice, e.second, 0);
    m_kPostPS.clear();
    if (m_hPostVS)
        vkDestroyShaderModule(m_hDevice, m_hPostVS, 0);
    m_hPostVS = VK_NULL_HANDLE;
    if (m_hPostPipeLayout)
        vkDestroyPipelineLayout(m_hDevice, m_hPostPipeLayout, 0);
    m_hPostPipeLayout = VK_NULL_HANDLE;
    if (m_hPostSetLayout)
        vkDestroyDescriptorSetLayout(m_hDevice, m_hPostSetLayout, 0);
    m_hPostSetLayout = VK_NULL_HANDLE;
    if (m_hPostLinear)
        vkDestroySampler(m_hDevice, m_hPostLinear, 0);
    if (m_hPostPoint)
        vkDestroySampler(m_hDevice, m_hPostPoint, 0);
    m_hPostLinear = m_hPostPoint = VK_NULL_HANDLE;
    GpuImage* apImg[4] = {&m_kPostScratch, &m_kPostScratch2, &m_kSmaaEdges, &m_kSmaaWeights};
    for (GpuImage* p : apImg)
    {
        DestroyImage(*p);
        *p = GpuImage();
    }
}

bool VulkanDevice::EnsurePostPass()
{
    if (m_hPostVS && m_hPostPipeLayout && m_hPostLinear && m_hPostPoint)
        return true;
    if (!m_hPostSetLayout)
    {
        VkDescriptorSetLayoutBinding akBind[4];
        for (uint32_t i = 0; i < 4; i++)
            akBind[i] = {i, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0};
        VkDescriptorSetLayoutCreateInfo kSet = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
        kSet.flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR;
        kSet.bindingCount = 4;
        kSet.pBindings = akBind;
        if (vkCreateDescriptorSetLayout(m_hDevice, &kSet, 0, &m_hPostSetLayout) != VK_SUCCESS)
            return false;
    }
    if (!m_hPostPipeLayout)
    {
        VkPushConstantRange kRange = {VK_SHADER_STAGE_FRAGMENT_BIT, 0, 16 * sizeof(float)};
        VkPipelineLayoutCreateInfo kLayout = {VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        kLayout.setLayoutCount = 1;
        kLayout.pSetLayouts = &m_hPostSetLayout;
        kLayout.pushConstantRangeCount = 1;
        kLayout.pPushConstantRanges = &kRange;
        if (vkCreatePipelineLayout(m_hDevice, &kLayout, 0, &m_hPostPipeLayout) != VK_SUCCESS)
            return false;
    }
    VkSampler* aphSamp[2] = {&m_hPostLinear, &m_hPostPoint};
    for (int i = 0; i < 2; i++)
    {
        if (*aphSamp[i])
            continue;
        VkSamplerCreateInfo kSamp = {VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
        kSamp.magFilter = kSamp.minFilter = i == 0 ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
        kSamp.addressModeU = kSamp.addressModeV = kSamp.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        if (vkCreateSampler(m_hDevice, &kSamp, 0, aphSamp[i]) != VK_SUCCESS)
            return false;
    }
    if (!m_hPostVS)
    {
        ShaderModule kMod;
        if (!CompileModule(kPostVs, false, "post_vs", kMod, false))
            return false;
        m_hPostVS = kMod.module;
    }
    return true;
}

VkPipeline VulkanDevice::PostPipeline(uint32_t uiShader, VkFormat eFormat, uint32_t uiSamples)
{
    uint64_t uiKey = ((uint64_t)uiShader << 40) | ((uint64_t)uiSamples << 32) | (uint32_t)eFormat;
    for (auto& e : m_kPostPipes)
        if (e.first == uiKey)
            return e.second;
    VkShaderModule hPS = VK_NULL_HANDLE;
    for (auto& e : m_kPostPS)
        if (e.first == uiShader)
            hPS = e.second;
    if (!hPS)
    {
        std::string kBody = PostShaderSource(uiShader);
        ShaderModule kMod;
        if (kBody.empty() || !CompileModule(std::string(kPostCommon) + kBody, true, "post_ps", kMod, false))
            return VK_NULL_HANDLE;
        hPS = kMod.module;
        m_kPostPS.push_back(std::make_pair((uint64_t)uiShader, hPS));
    }
    VkPipelineShaderStageCreateInfo akStages[2] = {
        {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, 0, 0, VK_SHADER_STAGE_VERTEX_BIT, m_hPostVS, "main"},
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
    kMs.rasterizationSamples = (VkSampleCountFlagBits)uiSamples;
    VkPipelineDepthStencilStateCreateInfo kDs = {VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
    VkPipelineColorBlendAttachmentState kAtt = {};
    kAtt.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT |
                          VK_COLOR_COMPONENT_A_BIT;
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
    kInfo.layout = m_hPostPipeLayout;
    VkPipeline hPipe = VK_NULL_HANDLE;
    if (vkCreateGraphicsPipelines(m_hDevice, m_hPipelineCache, 1, &kInfo, 0, &hPipe) != VK_SUCCESS)
        return VK_NULL_HANDLE;
    m_kPostPipes.push_back(std::make_pair(uiKey, hPipe));
    return hPipe;
}

bool VulkanDevice::EnsurePostImage(GpuImage& r, uint32_t uiWidth, uint32_t uiHeight, VkFormat eFormat, const char* pName)
{
    if (r.image && r.width == uiWidth && r.height == uiHeight && r.format == eFormat)
        return true;
    DestroyImage(r);
    r = GpuImage();
    VkImageCreateInfo kInfo = {VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
    kInfo.imageType = VK_IMAGE_TYPE_2D;
    kInfo.format = eFormat;
    kInfo.extent = {uiWidth, uiHeight, 1};
    kInfo.mipLevels = kInfo.arrayLayers = 1;
    kInfo.samples = VK_SAMPLE_COUNT_1_BIT;
    kInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
    kInfo.usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    VmaAllocationCreateInfo kAlloc = {};
    kAlloc.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
    if (vmaCreateImage(m_hAllocator, &kInfo, &kAlloc, &r.image, &r.alloc, 0) != VK_SUCCESS)
    {
        r = GpuImage();
        return false;
    }
    r.format = kInfo.format;
    r.aspect = VK_IMAGE_ASPECT_COLOR_BIT;
    r.width = uiWidth;
    r.height = uiHeight;
    r.usage = kInfo.usage;
    r.viewType = VK_IMAGE_VIEW_TYPE_2D;
    r.layout = VK_IMAGE_LAYOUT_UNDEFINED;
    r.sampledView = CreateView(r, VK_IMAGE_VIEW_TYPE_2D, 0, 1, 0, 1, false, 0);
    NameObject(VK_OBJECT_TYPE_IMAGE, (uint64_t)r.image, pName);
    return r.sampledView != VK_NULL_HANDLE;
}

// One full-screen triangle into kTarget, sampling phInputs (all in SHADER_READ_ONLY layout) at bindings 0.., the
// fourth binding through the point sampler.
void VulkanDevice::PostDraw(VkCommandBuffer hCmd, GpuImage& kTarget, VkImageView hTargetView, VkPipeline hPipe,
                            const VkImageView* phInputs, uint32_t uiInputs, const float* pfPush, bool bClear)
{
    Transition(hCmd, kTarget, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    kTarget.lastUse = kTarget.lastMainUse = m_uiSerial;
    VkRenderingAttachmentInfo kAtt = {VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
    kAtt.imageView = hTargetView;
    kAtt.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    kAtt.loadOp = bClear ? VK_ATTACHMENT_LOAD_OP_CLEAR : VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    kAtt.clearValue.color = {{0.0f, 0.0f, 0.0f, 0.0f}};
    kAtt.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    VkRect2D kArea = {{0, 0}, {kTarget.width, kTarget.height}};
    VkRenderingInfo kPass = {VK_STRUCTURE_TYPE_RENDERING_INFO};
    kPass.renderArea = kArea;
    kPass.layerCount = 1;
    kPass.colorAttachmentCount = 1;
    kPass.pColorAttachments = &kAtt;
    vkCmdBeginRendering(hCmd, &kPass);
    vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, hPipe);
    VkViewport vp = {0.0f, 0.0f, (float)kTarget.width, (float)kTarget.height, 0.0f, 1.0f};
    vkCmdSetViewport(hCmd, 0, 1, &vp);
    vkCmdSetScissor(hCmd, 0, 1, &kArea);
    VkDescriptorImageInfo akImg[4];
    VkWriteDescriptorSet akWrites[4];
    for (uint32_t i = 0; i < uiInputs && i < 4; i++)
    {
        akImg[i] = {i == 3 ? m_hPostPoint : m_hPostLinear, phInputs[i], VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL};
        akWrites[i] = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
        akWrites[i].dstBinding = i;
        akWrites[i].descriptorCount = 1;
        akWrites[i].descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        akWrites[i].pImageInfo = &akImg[i];
    }
    vkCmdPushDescriptorSetKHR(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, m_hPostPipeLayout, 0, std::min(uiInputs, 4u),
                              akWrites);
    vkCmdPushConstants(hCmd, m_hPostPipeLayout, VK_SHADER_STAGE_FRAGMENT_BIT, 0, 16 * sizeof(float), pfPush);
    vkCmdDraw(hCmd, 3, 1, 0, 0);
    vkCmdEndRendering(hCmd);
}

void VulkanDevice::W_ApplyPostProcess(const PostProcessParams& k, TexStorage* pSmaaArea, TexStorage* pSmaaSearch,
                                      TexStorage* pLut)
{
    ProfEffectScope kProf(this, "fx_post");
    if (m_bPostFailed || !m_pBackBuffer || !m_pBackBuffer->m_pStorage->hasImage)
        return;
    GpuImage& kBack = m_pBackBuffer->m_pStorage->img;
    if (kBack.samples != 1 || !kBack.sampledView)
    {
        g_pPostProcessStatus = "skipped: multisampled back buffer (MSAA already smooths edges)";
        return;
    }
    bool bAA = k.iAAMode > 0;
    bool bSmaa = k.iAAMode == 2;
    bool bCas = k.fSharpen > 0.0f;
    bool bGrade = k.bGrade;
    bool bLens = k.fVignette > 0.0f || k.fGrain > 0.0f || k.fChromatic > 0.0f;
    if (pLut && (!pLut->hasImage || !pLut->img.sampledView))
        pLut = nullptr;
    int iPasses = (bAA ? 1 : 0) + (bGrade ? 1 : 0) + (bCas ? 1 : 0) + (bLens ? 1 : 0);
    if (bSmaa && (!pSmaaArea || !pSmaaArea->hasImage || !pSmaaArea->img.sampledView || !pSmaaSearch ||
                  !pSmaaSearch->hasImage || !pSmaaSearch->img.sampledView))
    {
        g_pPostProcessStatus = "skipped: SMAA lookup textures missing";
        return;
    }
    EndRendering();
    VkCommandBuffer hCmd = MainCmd();
    uint32_t w = kBack.width, h = kBack.height;
    bool bOk = EnsurePostPass() && EnsurePostImage(m_kPostScratch, w, h, kBack.format, "PostScratch");
    VkPipeline hFxaa = VK_NULL_HANDLE, hEdges = VK_NULL_HANDLE, hWeights = VK_NULL_HANDLE, hBlend = VK_NULL_HANDLE,
               hCas = VK_NULL_HANDLE, hGrade = VK_NULL_HANDLE, hLens = VK_NULL_HANDLE;
    if (bOk && bAA && !bSmaa)
        bOk = (hFxaa = PostPipeline(POST_FXAA, kBack.format)) != VK_NULL_HANDLE;
    if (bOk && bSmaa)
        bOk = EnsurePostImage(m_kSmaaEdges, w, h, VK_FORMAT_R8G8_UNORM, "SMAAEdges") &&
              EnsurePostImage(m_kSmaaWeights, w, h, VK_FORMAT_R8G8B8A8_UNORM, "SMAAWeights") &&
              (hEdges = PostPipeline(POST_SMAA_EDGES, VK_FORMAT_R8G8_UNORM)) &&
              (hWeights = PostPipeline(POST_SMAA_WEIGHTS, VK_FORMAT_R8G8B8A8_UNORM)) &&
              (hBlend = PostPipeline(POST_SMAA_BLEND, kBack.format));
    if (bOk && bCas)
        bOk = (hCas = PostPipeline(POST_CAS, kBack.format)) != VK_NULL_HANDLE;
    if (bOk && bGrade)
        bOk = (hGrade = PostPipeline(POST_GRADE, kBack.format)) != VK_NULL_HANDLE;
    if (bOk && bLens)
        bOk = (hLens = PostPipeline(POST_LENS, kBack.format)) != VK_NULL_HANDLE;
    // With more than one pass the passes ping-pong between the second scratch image and the first (free once read).
    if (bOk && iPasses > 1)
        bOk = EnsurePostImage(m_kPostScratch2, w, h, kBack.format, "PostScratch2");
    if (!bOk)
    {
        m_bPostFailed = true;
        Log("Vulkan: post process stage unavailable (pipeline or image creation failed)");
        g_pPostProcessStatus = "failed: pipeline or image creation (see log)";
        return;
    }

    // The frame so far into the scratch image, which the first pass reads.
    GpuImage& kScratch = m_kPostScratch;
    Transition(hCmd, kBack, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    Transition(hCmd, kScratch, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    VkImageCopy kCopy = {};
    kCopy.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
    kCopy.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
    kCopy.extent = {w, h, 1};
    vkCmdCopyImage(hCmd, kBack.image, kBack.layout, kScratch.image, kScratch.layout, 1, &kCopy);
    Transition(hCmd, kScratch, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    kScratch.lastUse = kScratch.lastMainUse = m_uiSerial;

    // Each pass reads pIn and writes the next ping-pong image, the last one the back buffer.
    GpuImage* pIn = &kScratch;
    GpuImage* apPing[2] = {&m_kPostScratch2, &m_kPostScratch};
    int iPing = 0;
    GpuImage* pOut = nullptr;
    VkImageView hOutView = VK_NULL_HANDLE;
    auto NextTarget = [&]()
    {
        if (--iPasses == 0)
        {
            pOut = &kBack;
            hOutView = m_pBackBuffer->AttachmentView();
        }
        else
        {
            pOut = apPing[iPing];
            iPing ^= 1;
            hOutView = pOut->sampledView;
        }
    };
    auto PassDone = [&]()
    {
        if (pOut != &kBack)
        {
            Transition(hCmd, *pOut, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
            pIn = pOut;
        }
    };

    float afPush[16] = {1.0f / w, 1.0f / h, (float)w, (float)h};
    if (bAA && !bSmaa)
    {
        NextTarget();
        PostDraw(hCmd, *pOut, hOutView, hFxaa, &pIn->sampledView, 1, afPush);
        PassDone();
    }
    else if (bSmaa)
    {
        TexStorage* apLut[2] = {pSmaaArea, pSmaaSearch};
        for (TexStorage* p : apLut)
        {
            Transition(hCmd, p->img, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
            p->img.lastUse = p->img.lastMainUse = m_uiSerial;
        }
        PostDraw(hCmd, m_kSmaaEdges, m_kSmaaEdges.sampledView, hEdges, &pIn->sampledView, 1, afPush, true);
        Transition(hCmd, m_kSmaaEdges, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        VkImageView ahWeightIn[4] = {m_kSmaaEdges.sampledView, pSmaaArea->img.sampledView, pSmaaArea->img.sampledView,
                                     pSmaaSearch->img.sampledView};
        PostDraw(hCmd, m_kSmaaWeights, m_kSmaaWeights.sampledView, hWeights, ahWeightIn, 4, afPush, true);
        Transition(hCmd, m_kSmaaWeights, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        NextTarget();
        VkImageView ahBlendIn[2] = {pIn->sampledView, m_kSmaaWeights.sampledView};
        PostDraw(hCmd, *pOut, hOutView, hBlend, ahBlendIn, 2, afPush);
        PassDone();
    }
    if (bGrade)
    {
        if (pLut)
        {
            Transition(hCmd, pLut->img, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
            pLut->img.lastUse = pLut->img.lastMainUse = m_uiSerial;
        }
        const float* g = k.afGrade;
        float afGrade[16] = {1.0f / w, 1.0f / h, (float)w, (float)h,
                             g[0], g[1], g[2], 0.0f,
                             g[3], g[4], g[5], g[7],
                             g[6] > 0.01f ? g[6] : 0.01f, pLut ? (float)k.iLutSize : 0.0f, 0.0f,
                             pLut ? k.fLutAmount : 0.0f};
        NextTarget();
        // Binding 1 always holds an image: the LUT, or the input again when there is none (the shader skips it).
        VkImageView ahIn[2] = {pIn->sampledView, pLut ? pLut->img.sampledView : pIn->sampledView};
        PostDraw(hCmd, *pOut, hOutView, hGrade, ahIn, 2, afGrade);
        PassDone();
    }
    if (bCas)
    {
        float afCas[16] = {1.0f / w, 1.0f / h, (float)w, (float)h, k.fSharpen};
        NextTarget();
        PostDraw(hCmd, *pOut, hOutView, hCas, &pIn->sampledView, 1, afCas);
        PassDone();
    }
    if (bLens)
    {
        float afLens[16] = {1.0f / w, 1.0f / h, (float)w, (float)h, k.fVignette, k.fVignetteRadius, k.fGrain,
                            k.fChromatic, (float)(m_uiSerial % 4096u)};
        NextTarget();
        PostDraw(hCmd, *pOut, hOutView, hLens, &pIn->sampledView, 1, afLens);
        PassDone();
    }
    static char s_acStatus[96];
    const char* apPart[4] = {bSmaa ? "SMAA" : bAA ? "FXAA" : nullptr,
                             bGrade ? (pLut ? "grading (LUT)" : "grading") : nullptr, bCas ? "CAS" : nullptr,
                             bLens ? "lens" : nullptr};
    s_acStatus[0] = 0;
    for (const char* p : apPart)
        if (p)
        {
            if (s_acStatus[0])
                strncat(s_acStatus, " + ", sizeof(s_acStatus) - strlen(s_acStatus) - 1);
            strncat(s_acStatus, p, sizeof(s_acStatus) - strlen(s_acStatus) - 1);
        }
    g_pPostProcessStatus = s_acStatus;

    // The engine's next draw binds its own pipeline, descriptors, buffers and dynamic state again.
    m_hBoundPipeline = VK_NULL_HANDLE;
    m_bDynValid = m_bPushValid = m_bVBValid = false;
    m_hBoundUboBuffer = VK_NULL_HANDLE;
    m_hBoundIB = VK_NULL_HANDLE;
    m_bDynDirty = m_bKeyStateDirty = true;
}

void VulkanDevice::W_ApplyTonemap(TexStorage* pHdr, const TonemapParams& k)
{
    ProfEffectScope kProf(this, "fx_tonemap");
    VkSurfaceObj* pRT = m_apRT[0];
    if (m_bPostFailed || !pRT || !pRT->m_pStorage->hasImage || !pHdr || !pHdr->hasImage || !pHdr->img.sampledView)
    {
        g_pTonemapStatus = "skipped: no target or HDR image";
        return;
    }
    GpuImage& kTarget = pRT->m_pStorage->img;
    GpuImage& kHdr = pHdr->img;
    uint32_t w = pRT->Width(), h = pRT->Height();
    int32_t iVX = std::max<int32_t>(0, (int32_t)m_kViewport.X), iVY = std::max<int32_t>(0, (int32_t)m_kViewport.Y);
    int32_t iVW = std::min<int32_t>((int32_t)m_kViewport.Width, (int32_t)w - iVX);
    int32_t iVH = std::min<int32_t>((int32_t)m_kViewport.Height, (int32_t)h - iVY);
    if (iVW <= 0 || iVH <= 0)
        return;
    EndRendering();
    VkCommandBuffer hCmd = MainCmd();
    VkPipeline hPipe = EnsurePostPass() ? PostPipeline(POST_TONEMAP, kTarget.format, kTarget.samples) : VK_NULL_HANDLE;
    if (!hPipe)
    {
        m_bPostFailed = true;
        Log("Vulkan: tonemapping unavailable (pipeline creation failed)");
        g_pTonemapStatus = "failed: pipeline creation (see log)";
        return;
    }
    Transition(hCmd, kHdr, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
    kHdr.lastUse = kHdr.lastMainUse = m_uiSerial;
    Transition(hCmd, kTarget, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    kTarget.lastUse = kTarget.lastMainUse = m_uiSerial;

    VkRenderingAttachmentInfo kAtt = {VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
    kAtt.imageView = pRT->AttachmentView();
    kAtt.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    kAtt.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    kAtt.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    VkRect2D kArea = {{iVX, iVY}, {(uint32_t)iVW, (uint32_t)iVH}};
    VkRenderingInfo kPass = {VK_STRUCTURE_TYPE_RENDERING_INFO};
    kPass.renderArea = kArea;
    kPass.layerCount = 1;
    kPass.colorAttachmentCount = 1;
    kPass.pColorAttachments = &kAtt;
    vkCmdBeginRendering(hCmd, &kPass);
    vkCmdBindPipeline(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, hPipe);
    VkViewport vp = {(float)iVX, (float)iVY, (float)iVW, (float)iVH, 0.0f, 1.0f};
    vkCmdSetViewport(hCmd, 0, 1, &vp);
    vkCmdSetScissor(hCmd, 0, 1, &kArea);
    VkDescriptorImageInfo kImg = {m_hPostLinear, kHdr.sampledView, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL};
    VkWriteDescriptorSet kWrite = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
    kWrite.dstBinding = 0;
    kWrite.descriptorCount = 1;
    kWrite.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
    kWrite.pImageInfo = &kImg;
    vkCmdPushDescriptorSetKHR(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, m_hPostPipeLayout, 0, 1, &kWrite);
    float afPush[16] = {(float)iVX, (float)iVY, 1.0f / iVW, 1.0f / iVH, (float)k.iMode, k.fExposure, k.fWhite};
    vkCmdPushConstants(hCmd, m_hPostPipeLayout, VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(afPush), afPush);
    vkCmdDraw(hCmd, 3, 1, 0, 0);
    vkCmdEndRendering(hCmd);
    g_pTonemapStatus = k.iMode == 2 ? "AgX" : "ACES";

    // The engine's next draw binds its own pipeline, descriptors, buffers and dynamic state again.
    m_hBoundPipeline = VK_NULL_HANDLE;
    m_bDynValid = m_bPushValid = m_bVBValid = false;
    m_hBoundUboBuffer = VK_NULL_HANDLE;
    m_hBoundIB = VK_NULL_HANDLE;
    m_bDynDirty = m_bKeyStateDirty = true;
}

void VulkanDevice::W_ApplyBloom(TexStorage* pBright, const BloomParams& k)
{
    ProfEffectScope kProf(this, "fx_bloom");
    VkSurfaceObj* pRT = m_apRT[0];
    if (m_bPostFailed || !pRT || !pRT->m_pStorage->hasImage || !pBright || !pBright->hasImage ||
        !pBright->img.sampledView || pRT->m_pStorage != pBright)
    {
        g_pBloomStatus = "skipped: the bright pass is not the render target";
        return;
    }
    GpuImage& kBright = pBright->img;
    uint32_t w = kBright.width, h = kBright.height;
    const VkFormat eFormat = VK_FORMAT_R16G16B16A16_SFLOAT;
    EndRendering();
    VkCommandBuffer hCmd = MainCmd();
    bool bOk = EnsurePostPass();
    for (uint32_t i = 0; bOk && i <= kBloomLevels; i++)
    {
        uint32_t lw = std::max(1u, w >> i), lh = std::max(1u, h >> i);
        bOk = EnsurePostImage(m_akBloomDown[i], lw, lh, eFormat, "BloomDown") &&
              (i == 0 || i == kBloomLevels || EnsurePostImage(m_akBloomUp[i], lw, lh, eFormat, "BloomUp"));
    }
    VkPipeline hPre = bOk ? PostPipeline(POST_BLOOM_PREFILTER, eFormat) : VK_NULL_HANDLE;
    VkPipeline hDown = bOk ? PostPipeline(POST_BLOOM_DOWN, eFormat) : VK_NULL_HANDLE;
    VkPipeline hUp = bOk ? PostPipeline(POST_BLOOM_UP, eFormat) : VK_NULL_HANDLE;
    VkPipeline hFinal = bOk ? PostPipeline(POST_BLOOM_UP, kBright.format, kBright.samples) : VK_NULL_HANDLE;
    if (!hPre || !hDown || !hUp || !hFinal)
    {
        m_bPostFailed = true;
        Log("Vulkan: bloom unavailable (pipeline or image creation failed)");
        g_pBloomStatus = "failed: pipeline or image creation (see log)";
        return;
    }
    auto Read = [&](GpuImage& r) {
        Transition(hCmd, r, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        r.lastUse = r.lastMainUse = m_uiSerial;
        return r.sampledView;
    };
    float afPush[16] = {};
    // Thresholded copy of the bright pass, so the final pass can read it while writing the render target.
    afPush[4] = k.fThreshold;
    afPush[5] = k.fThreshold * 0.5f;
    VkImageView hIn = Read(kBright);
    PostDraw(hCmd, m_akBloomDown[0], m_akBloomDown[0].sampledView, hPre, &hIn, 1, afPush);
    for (uint32_t i = 1; i <= kBloomLevels; i++)
    {
        GpuImage& kSrc = m_akBloomDown[i - 1];
        float afDown[16] = {0, 0, 0, 0, 0, 0, 0, 0, 1.0f / kSrc.width, 1.0f / kSrc.height, i == 1 ? 1.0f : 0.0f, 0};
        hIn = Read(kSrc);
        PostDraw(hCmd, m_akBloomDown[i], m_akBloomDown[i].sampledView, hDown, &hIn, 1, afDown);
    }
    // Up: Up[i] = mix(Down[i], tent(Up[i + 1]), scatter); the widest level has no wider one, Up[kBloomLevels] = Down.
    for (uint32_t i = kBloomLevels; i-- > 0;)
    {
        GpuImage& kWide = i + 1 == kBloomLevels ? m_akBloomDown[kBloomLevels] : m_akBloomUp[i + 1];
        float afUp[16] = {0, 0, 0, 0, 0, 0, 0, 0, 1.0f / kWide.width, 1.0f / kWide.height, k.fScatter,
                          i == 0 ? k.fIntensity : 1.0f};
        VkImageView ahIn[2] = {Read(m_akBloomDown[i]), Read(kWide)};
        if (i == 0)
        {
            Transition(hCmd, kBright, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
            PostDraw(hCmd, kBright, pRT->AttachmentView(), hFinal, ahIn, 2, afUp);
        }
        else
            PostDraw(hCmd, m_akBloomUp[i], m_akBloomUp[i].sampledView, hUp, ahIn, 2, afUp);
    }
    g_pBloomStatus = "mip chain";

    // The engine's next draw binds its own pipeline, descriptors, buffers and dynamic state again.
    m_hBoundPipeline = VK_NULL_HANDLE;
    m_bDynValid = m_bPushValid = m_bVBValid = false;
    m_hBoundUboBuffer = VK_NULL_HANDLE;
    m_hBoundIB = VK_NULL_HANDLE;
    m_bDynDirty = m_bKeyStateDirty = true;
}

}  // namespace vk
}  // namespace rhi
