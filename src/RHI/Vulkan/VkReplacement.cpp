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
#include "RHI/Vulkan/ShaderSources.h"
#include "RHI/Vulkan/DxsoTranslator.h"

#include <algorithm>
#include <atomic>
#include <string.h>
#include <string>
#include <thread>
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
static std::string kSkyAmbientPS() { return shaders::Source("replacement/sky_ambient_ps"); }

// The 16-tap Poisson disc of the PCSS filters (sun cascade 0 and the point-light atlas on Ultra), spliced in front
// of the sun and point shadow blocks.
static std::string kShadowDiskPS() { return shaders::Source("replacement/shadow_disk_ps"); }

// Point-light shadow receivers (VkPointShadows.cpp): the atlas in s13 (comparison) and s14 (plain, the PCSS blocker
// search), the PointShadow block and the rows of light slots 0..3 (push constant). Spliced in front of the class
// sources whose permutation lights with point lights (POINT_SHADOWS). Each source multiplies only its point lights'
// terms by psh_visibility_for(term, slot); with no rows (psh.misc.x 0) the shaders stay exact copies.
static std::string kPointShadowPS() { return shaders::Source("replacement/point_shadow_ps"); }

static std::string kSunShadowPS() { return shaders::Source("replacement/sun_shadow_ps"); }

// ShadowLightShader's ADTS.p, pixel stage (package 010, ps_2_x): the first pass of a lit object (ambient, the sun or
// the first light, one more point light, specular, the texture), for SLS2000-2022 and the parallax and skin classes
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
// kAdtsPS: shaders/replacement/adts_ps.glsl (the entry tables hold the name; ReplacementSource reads it)

// Specular.p, the additive highlight passes (SLS2037-2042 2x_SPECULARDIR/PT, PAR2023-2025): one light's highlight
// added over the lit object. Macros: POINT (the light is a point light in slot 0, attenuated by s3 at t5), HAIR (the
// strand highlight), PROJ_SHADOW (the canopy map: s4 at t6.xy, mask s5 at t6.zw), PARALLAX (the coordinates shifted by
// the height in s1's alpha along t7). Inputs: t0.xy normal map coordinates (s0, a = gloss), t1 the light's direction,
// t3 the half vector; c2 the light's colour, c7.z the specular power. Output: the highlight saturated, alpha its sum.
// The light's visibility scales the highlight before the canopy and the attenuation (design D3).
// kSpecularPS: shaders/replacement/specular_ps.glsl (the entry tables hold the name; ReplacementSource reads it)

// EnvMap.p EYE, the eyes' reflection pass (SLS2045; additive): the cube map (s1) along the reflection of the view (t2)
// about the normal (t1.xyz), times the base map's alpha (s0), the material alpha, the vertex colour (Toggles.x) and the
// sun's colour (c2), times t1.w and 3. The sun's visibility scales it after the sun's colour.
// kEnvMapEyePS: shaders/replacement/env_map_eye_ps.glsl (the entry tables hold the name; ReplacementSource reads it)

// ADTS FACEGENBLEND, the FaceGen skin (SKIN2000-2003): the base map (s0) plus twice the detail offset (s2), times twice
// the tint map (s3), doubled; the sun's term (and the point light's with LIGHTS=2) has a rim, the cubed complement of
// N.V (t6 the view vector), at half the light's colour. PROJ_SHADOW: the canopy map (s6 at t7.xy, mask s7 at t7.zw)
// scales the sun's term; LIGHTS=2: the point light (t2 its direction, attenuation s5 at t4) in slot 1. The sun's
// visibility scales the sun's term with its rim, the point light's its term (design D3).
// kSkinPS: shaders/replacement/skin_ps.glsl (the entry tables hold the name; ReplacementSource reads it)

// ShadowLightShader lighting pass with two point lights, AD.p LIGHTS=3 (SLS2031, package 010, ps_2_x; interiors): the
// light only, the texture multiplies in a later pass. Inputs: t0.xy normal map coordinates, t1.xyz sun direction,
// t2.xyz and t3.xyz the two point lights' directions, t4 and t5 their attenuation map coordinates (xy and zw).
// Constants: c1 AmbientColor, c2 the sun's colour, c3 and c4 the point lights' (light slots 1 and 2). Samplers: s0
// BaseMap (alpha only), s1 NormalMap, s4 AttenuationMap. The expression shape follows the translation (its c0_def
// stays). kSlsAmbDiffPS: shaders/replacement/sls_amb_diff_ps.glsl (the entry tables hold the name; ReplacementSource
// reads it)

// The extra point lights' pass, DiffusePt.p LIGHTS=2/3 (SLS2035 DIFFUSEPT2, SLS2036 DIFFUSEPT3; additive, points
// only, no texture). Inputs: t0.xy normal map coordinates (s0), t1-t3 the light directions of slots 0-2, t4-t6 their
// attenuation coordinates (s3, xy and zw); c2-c4 the slots' colours. Without POINT_SHADOWS the translation's shape.
// kDiffusePtPS: shaders/replacement/diffuse_pt_ps.glsl (the entry tables hold the name; ReplacementSource reads it)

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
// kLandPS: shaders/replacement/land_ps.glsl (the entry tables hold the name; ReplacementSource reads it)

// Terrain point lights, landlighting.p (package 010, ps_2_b): an additive pass with three point lights and no sun.
// Inputs: t0.xy base and normal map coordinates, t1 vertex colour, t2, t3 and t4 the vectors to the three lights
// (xyz, tangent space) with the light's radius in w, v0 and v1 the layer weights (LANDALPHA). Constants: c2, c3 and
// c4 the lights' colours (for t2, t3 and t4); c1 and c6 pick the layer weight (LANDALPHA). Defines:
//   LANDALPHA  alpha is dot(c1, v0) + dot(c6, v1)
//   ALPHA      the constant alpha
// kLandLightingPS: shaders/replacement/land_lighting_ps.glsl (the entry tables hold the name; ReplacementSource reads
// it)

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
// kWaterPS: shaders/replacement/water_ps.glsl (the entry tables hold the name; ReplacementSource reads it)

// The water style block (VkWater.cpp, WaterBlock), spliced in front of kWaterPS where the set layout has it
// (WATER_STYLES); without it the water draws style 0 only.
static std::string kWaterBlockPS() { return shaders::Source("replacement/water_block_ps"); }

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

// An entry's pSource: null (no source), one of the patch markers above (empty text, selected by its address), or the
// name of a hand-written source under shaders/ ("replacement/adts_ps"), read when the entry is compiled so that a
// development build picks up an edit (shader reload).
std::string ReplacementSource(const char* apSource)
{
    if (!apSource || apSource == kSm3LightingPatch || apSource == kLightColourPatch || apSource == kGrassPatch ||
        apSource == kLeafVertexPatch || apSource == kLeafPixelPatch)
        return std::string();
    return shaders::Source(apSource);
}

// The translation's shader_main (from "\nvoid shader_main() {" to the entry point) as repl_main: oC0 becomes a local
// that is returned, and after each multiply by c9 (the sun's colour: the diffuse term, then in the SPECULAR
// permutations the highlight; HAIR has its highlight first) the result takes the sun's visibility, computed at the
// first such term that is not zero. A zero term reads visibility 1 without sampling, so taking it at the first term
// would leave the later ones unshadowed wherever that one vanishes (the hair's highlight lookup on top of the head,
// where its diffuse is strongest). Empty when the code has no such multiply.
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
            kOut += "vec4 repl_main() {\n    vec4 repl_c = vec4(0.0);\n";
            kOut += "    float repl_sunVis = 1.0;\n    bool repl_sunSet = false;\n"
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
            iSun++;
            kOut += "#ifdef SUN_SHADOWS\n";
            kOut += "    if (!repl_sunSet && any(notEqual(" + kReg + ".xyz, vec3(0.0))))\n    {\n";
            kOut += "        repl_sunVis = ssh_sun_visibility_for(" + kReg + ".xyz);\n";
            kOut += "        repl_sunSet = true;\n    }\n";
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
    {"SLS2031.pso", "", "replacement/sls_amb_diff_ps", kHookSun | kHookSky | kHookPoint},
    // The extra point lights of a mesh with more lights than its first pass takes (DIFFUSEPT2/3, interiors).
    {"SLS2035.pso", "LIGHTS=2", "replacement/diffuse_pt_ps", kHookPoint},
    {"SLS2036.pso", "LIGHTS=3", "replacement/diffuse_pt_ps", kHookPoint},
    // Terrain (package 010 hashes; the 002-009 packages hold other bytecode for the same entries). The permutations
    // that drew in the survey (extend-replacement-shaders design); SI, the ambient-free land passes and the specular
    // and shadowed landlighting passes never drew, so they keep their translations.
    {"SLS2048.pso", "PROJ_SHADOW ALPHA=c0_def.z", "replacement/land_ps", kHookSun | kHookSky},
    {"SLS2049.pso", "PROJ_SHADOW LANDALPHA", "replacement/land_ps", kHookSun | kHookSky},
    {"SLS2066.pso", "ALPHA=c0_def.y", "replacement/land_ps", kHookSun | kHookSky},
    {"SLS2067.pso", "LANDALPHA", "replacement/land_ps", kHookSun | kHookSky},
    {"SLS2068.pso", "LANDLO LIGHT_UNPACKED", "replacement/land_ps", kHookSun | kHookSky},
    {"SLS2050.pso", "ALPHA=c0_def.y", "replacement/land_lighting_ps", kHookPoint},
    {"SLS2053.pso", "LANDALPHA", "replacement/land_lighting_ps", kHookPoint},
};

// Rows outside the generated table.
const ReplacementEntry kExtraRows[] = {
    // Water surface (package 010 hashes, the same in 003-019): the permutations with the wave normal map that drew at
    // City Isle. LOD water (WATER012) has no normal map and interior water (WATER004) did not draw: translations.
    {0x9a8b3ecb02535001ull, true, kReplaceWater, "WATER000.pso", "DEPTH", 0x0F, 12, "replacement/water_ps", kHookWater},
    {0xd7bdd3b9bc457e42ull, true, kReplaceWater, "WATER001.pso", "", 0x07, 12, "replacement/water_ps", kHookWater},
    {0xde23dfa951c9b4e4ull, true, kReplaceWater, "WATER007.pso", "DEPTH WADING", 0x1F, 13, "replacement/water_ps",
     kHookWater},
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
        e.pSource = "replacement/env_map_eye_ps";
        e.uiHooks = kHookSun | kHookNoTag;
        return true;
    }
    if (!strcmp(g.pFamily, "Specular"))
    {
        e.pSource = "replacement/specular_ps";
        e.uiHooks = (strstr(g.pMacros, "POINT") ? kHookPoint : kHookSun) | kHookNoTag;
        return true;
    }
    if (!strcmp(g.pFamily, "ADTS") && strstr(g.pMacros, "FACEGENBLEND"))
    {
        e.pSource = "replacement/skin_ps";
        e.uiHooks = kHookSun | kHookSky | (bPoint ? kHookPoint : 0);
        return true;
    }
    if (!strcmp(g.pFamily, "ADTS") && (e.uiClass == kReplaceSLS || e.uiClass == kReplaceParallax))
    {
        e.pSource = "replacement/adts_ps";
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

static std::string kCompareBlock() { return shaders::Source("replacement/compare_block"); }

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

}  // namespace vk

// Render probes: what a pixel shader's bytecode is (the generated table and the replacement registry).
bool DescribePixelShader(uint64_t uiCode, PixelShaderDescription& k)
{
    k = PixelShaderDescription();
    for (const vk::GeneratedShader& g : vk::kGenerated)
        if (g.uiCode == uiCode)
        {
            k.pName = g.pName;
            k.pFamily = g.pFamily;
            k.pMacros = g.pMacros;
            break;
        }
    if (const vk::ReplacementEntry* e = vk::Find(uiCode, true))
    {
        k.bRow = true;
        k.iClass = e->uiClass;
        if (!k.pName)
            k.pName = e->pName;
        k.pSource = e->pSource && *e->pSource ? e->pSource : "patched translation";
    }
    return k.pName != nullptr;
}

namespace vk
{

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
    std::string kSource = ReplacementSource(e->pSource);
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
        kHead += kSkyAmbientPS();
    if (bSunShadow || bPointShadow)
        kHead += kShadowDiskPS();
    if (bSunShadow)
        kHead += kSunShadowPS();
    if (bPointShadow)
        kHead += kPointShadowPS();
    if (bWater)
        kHead += kWaterBlockPS();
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
        std::string kCmp =
            kHead + kIndex + kCompareBlock() + pSource + kGlsl.substr(uiMain, uiEntry - uiMain) + kCmpEntry;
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

// Shader reload (VkReload.cpp), on the worker: every engine shader with a registry row builds its replacement again
// from the current sources. A new module replaces the old one, whose pipelines are purged and whose handle is freed
// once nothing holds it; a build that fails keeps the old one. Returns the replacements rebuilt.
int VulkanDevice::RebuildReplacements()
{
    struct Pinned
    {
        ShaderModule* m;
        CsRef<Unknown> owner;
    };
    std::vector<Pinned> kMods;
    {
        std::lock_guard<std::mutex> kLock(m_kModuleMapMutex);
        for (auto& e : m_kModuleByHash)
            for (ShaderModule* p : e.second)
            {
                if (!p->code || p->ff || p->compare ||
                    p->state.load(std::memory_order_acquire) != ShaderModule::kReady || !Find(p->codeHash, p->pixel))
                    continue;
                bool bSeen = false;
                for (const Pinned& k : kMods)
                    bSeen |= k.m == p;
                if (bSeen || (p->owner && p->ownerTryAddRef && !p->ownerTryAddRef(p->owner)))
                    continue;  // seen, or its shader object is being released
                Pinned k = {p, CsRef<Unknown>(nullptr)};
                k.owner.p = p->owner;  // the reference TryAddRef took
                kMods.push_back(std::move(k));
            }
    }
    auto Drop = [this](std::unique_ptr<ShaderModule>& r) {
        if (!r)
            return;
        bool bLast = RegisterModule(*r, false);
        if (r->module && bLast)
        {
            VkShaderModule h = r->module;
            PurgeModule(h);
            VkDevice hDev = m_hDevice;
            Defer([hDev, h]() { vkDestroyShaderModule(hDev, h, 0); });
        }
        r.reset();
    };
    int iRebuilt = 0;
    for (Pinned& k : kMods)
    {
        ShaderModule& m = *k.m;
        std::string kGlsl, kError;
        DxsoOptions kOpt;
        DxsoShaderInfo kInfo;
        if (!TranslateDxso((const uint32_t*)m.code->data(), m.code->size(), kOpt, kGlsl, kInfo, kError))
            continue;
        std::unique_ptr<ShaderModule> kOldRepl = std::move(m.repl), kOldCmp = std::move(m.cmp);
        uint8_t uiOldClass = m.replClass;
        BuildReplacement(m, kGlsl, false);
        if (!m.repl)
        {
            m.repl = std::move(kOldRepl);  // not built: the old one stays
            m.cmp = std::move(kOldCmp);
            m.replClass = uiOldClass;
            continue;
        }
        Drop(kOldRepl);  // unchanged text: the new one shares its module, which then stays
        Drop(kOldCmp);
        iRebuilt++;
    }
    // The pins are released off the worker: a last release destroys its shader object, which emits to the worker.
    std::thread([](std::vector<Pinned> v) { v.clear(); }, std::move(kMods)).detach();
    return iRebuilt;
}

}  // namespace vk
}  // namespace rhi
