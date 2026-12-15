// Vulkan RHI backend: render probes (add-render-probes; RHI.h "Render probes").
//
// Probe mode widens the receiver tag (VkSkyAmbient.cpp) to R32G32B32A32_UINT and puts it on every pass of the world
// target, not only while the sky occlusion or the sun record is active. Every pipeline that writes colour there draws
// a probe variant of its pixel shader: the module's own GLSL with one more write at the end of main, the draw ID (a
// fragment push constant at offset 16) into the tag's b, and for receivers their light terms into a. The variants are
// built on first use and kept by the original's GLSL hash, so turning probe mode on again costs only pipelines; the
// pipelines with the four-channel tag are freed when it goes off. Outside probe mode nothing here runs.
//
// A capture (RequestProbe) copies a rectangle of the world target, its depth, the tag, the GTAO image and the contact
// shadow term at the world tap (Main::DrawWorld, before the first person pass), and of the back buffer at the final tap
// (after the post stage, before the debug views and the UI), with one GPU wait per tap; the game thread takes it with
// TakeProbeCapture. The draw table pairs the worker's view of each draw (pass, target, modules, blend) with the front
// end's (the geometry and its reference, DescribeDrawSource), by draw ID.
#include "RHI/Vulkan/VkDevice.h"

#include "DevTools/DevTools.h"
#include "RHI/Vulkan/ShaderSources.h"

#include <algorithm>
#include <math.h>
#include <string.h>

namespace rhi
{
namespace vk
{

// ---- the GLSL of every pixel module, for its probe variant ----------------------------------------------------------

namespace
{
std::mutex s_kGlslMutex;
std::unordered_map<uint64_t, std::string> s_kGlsl;  // GLSL hash -> text (pixel stage)

const char kPshRowsDecl[] = "layout(push_constant) uniform PointShadowRows { ivec4 rows; } psh_rows;";
const char kTagDecl[] = "layout(location = 1) out uvec2 repl_oTag;";
const char kTagWrite[] = "    repl_oTag = repl_tag;\n";

// The probe variant's source: `#define PROBES` after #version; the draw ID from the push constants (shared with the
// point shadow rows' block where the shader has it); the tag output widened to four channels, b the draw ID and a the
// terms (probe_terms, from the light-term helpers when they recorded any). Empty when the text has an unexpected shape.
std::string ProbeSource(const std::string& g, bool bReceiver)
{
    size_t uiVersion = g.find("#version");
    size_t uiAfterVersion = uiVersion == std::string::npos ? std::string::npos : g.find('\n', uiVersion);
    size_t uiMain = g.rfind("\nvoid main() {");
    if (uiAfterVersion == std::string::npos || uiMain == std::string::npos || g.size() < 3 ||
        g.compare(g.size() - 2, 2, "}\n") != 0 || uiMain < uiAfterVersion)
        return std::string();
    std::string s = g;
    // The light-term helpers (sun_shadow_ps, point_shadow_ps, sky_ambient_ps) record into these under PROBES.
    std::string kHead = "\n#define PROBES\n"
                        "float probe_sun = 1.0;\nint probe_cascade = -1;\nfloat probe_sky = 1.0;\n"
                        "float probe_point[3] = float[3](1.0, 1.0, 1.0);\nuint probe_flags = 0u;\n";
    size_t uiRows = s.find(kPshRowsDecl);
    if (uiRows != std::string::npos)
    {
        s.replace(uiRows, sizeof(kPshRowsDecl) - 1,
                  "layout(push_constant) uniform PointShadowRows { ivec4 rows; uint probeDrawId; } psh_rows;");
        kHead += "#define PROBE_DRAW_ID psh_rows.probeDrawId\n";
    }
    else
        kHead += "layout(push_constant) uniform ProbeDrawBlock { layout(offset = 16) uint probeDrawId; } probe_pc;\n"
                 "#define PROBE_DRAW_ID probe_pc.probeDrawId\n";
    std::string kWrite;
    if (bReceiver)
    {
        size_t uiDecl = s.find(kTagDecl), uiTagWrite = s.find(kTagWrite);
        if (uiDecl == std::string::npos || uiTagWrite == std::string::npos)
            return std::string();
        s.replace(uiTagWrite, sizeof(kTagWrite) - 1, "    repl_oTag = uvec4(repl_tag, 0u, 0u);\n");
        s.replace(uiDecl, sizeof(kTagDecl) - 1, "layout(location = 1) out uvec4 repl_oTag;");
        kWrite = "    repl_oTag.z = PROBE_DRAW_ID;\n    repl_oTag.w = probe_terms();\n";
    }
    else
    {
        kHead += "layout(location = 1) out uvec4 probe_oTag;\n";
        // b the draw ID and a its terms (mask B and A: the pixel's a always belongs to its b). A module with hooks
        // but no tag of its own (additive passes) still records its terms; one without hooks writes none.
        kWrite = "    probe_oTag = uvec4(0xFFFFFFFFu, 0xFFFFFFFFu, PROBE_DRAW_ID, probe_terms());\n";
    }
    // probe_terms: the helpers' records packed as RHI.h "Render probes" gives them.
    std::string kTerms = "uint probe_terms() {\n"
                         "    uint t = probe_flags | uint(clamp(probe_sun, 0.0, 1.0) * 63.0 + 0.5);\n"
                         "    t |= uint(clamp(probe_sky, 0.0, 2.0) * 31.5 + 0.5) << 6;\n"
                         "    for (int i = 0; i < 3; i++)\n"
                         "        t |= uint(clamp(probe_point[i], 0.0, 1.0) * 15.0 + 0.5) << (12 + 4 * i);\n"
                         "    t |= uint(probe_cascade < 0 ? 7 : min(probe_cascade, 6)) << 24;\n"
                         "    return t;\n"
                         "}\n";
    uiMain = s.rfind("\nvoid main() {");
    s.insert(uiMain + 1, kTerms);
    s.insert(s.size() - 2, kWrite);
    s.insert(s.find('\n', s.find("#version")), kHead.substr(0, kHead.size() - 1));
    return s;
}
}  // namespace

void ProbeRememberGlsl(uint64_t uiHash, const std::string& kGlsl)
{
#ifdef VIBLIVION_DEV_TOOLS
    std::lock_guard<std::mutex> kLock(s_kGlslMutex);
    s_kGlsl[uiHash] = kGlsl;
#else
    (void)uiHash;
    (void)kGlsl;
#endif
}

const ShaderModule* VulkanDevice::ProbeVariant(const ShaderModule* p)
{
    if (!p || !p->pixel || !p->hash || p->probe)
        return p;
    auto it = m_kProbeModules.find(p->hash);
    if (it != m_kProbeModules.end())
        return it->second->module ? it->second.get() : p;
    std::unique_ptr<ShaderModule> v(new ShaderModule);
    v->info = p->info;
    v->pixel = true;
    v->codeHash = p->codeHash;
    v->replClass = p->replClass;
    v->compare = p->compare;
    v->sunShadow = p->sunShadow;
    v->skyAmbient = p->skyAmbient;
    v->water = p->water;
    v->writesTag = p->writesTag;
    v->pointShadow = p->pointShadow;
    v->readsSunVarying = p->readsSunVarying;
    v->probe = true;
    std::string kGlsl;
    {
        std::lock_guard<std::mutex> kLock(s_kGlslMutex);
        auto g = s_kGlsl.find(p->hash);
        if (g != s_kGlsl.end())
            kGlsl = g->second;
    }
    std::string kSrc = kGlsl.empty() ? std::string() : ProbeSource(kGlsl, p->writesTag);
    char acName[48];
    snprintf(acName, sizeof(acName), "probe_%016llx", (unsigned long long)p->hash);
    if (kSrc.empty())
        Log("Vulkan: probes: no variant for %s (%s)", acName, kGlsl.empty() ? "no source kept" : "unexpected source");
    else if (!CompileModule(kSrc, true, acName, *v, false))
        v->module = VK_NULL_HANDLE;
    m_uiProbeBuilt++;
    const ShaderModule* r = v->module ? v.get() : p;
    m_kProbeModules[p->hash] = std::move(v);
    return r;
}

// ---- front end ------------------------------------------------------------------------------------------------------

void VulkanDevice::SetProbeMode(bool bOn)
{
    if (bOn == m_bProbeModeFront)
        return;
    m_bProbeModeFront = bOn;
    g_bProbeMode = bOn;
    Emit([this, bOn]() { W_SetProbeMode(bOn); });
}

void VulkanDevice::SetWorldFrozen(bool bOn)
{
    Emit([this, bOn]() { W_SetWorldFrozen(bOn); });
}

uint32_t VulkanDevice::ProbeWorldBegin()
{
    if (!m_bProbeModeFront)
        return 0;
    uint32_t uiFrame = ++m_uiProbeFrameFront;
    ProbeSourceFrame& f = m_akProbeSources[uiFrame % 4];
    f.uiFrame = uiFrame;
    f.kSources.clear();
    f.kKnown.clear();
    m_uiProbeDrawFront = 0;
    Emit([this, uiFrame]() { W_ProbeWorldBegin(uiFrame); });
    return uiFrame;
}

void VulkanDevice::SetDrawSource(const void* pGeometry) { m_pProbeSource = pGeometry; }

void VulkanDevice::ProbeFrontDraw(uint32_t uiPrimitives)
{
    uint32_t uiId = m_uiProbeDrawFront++;
    ProbeSourceFrame& f = m_akProbeSources[m_uiProbeFrameFront % 4];
    if (f.uiFrame == m_uiProbeFrameFront && m_uiProbeFrameFront)
    {
        ProbeDrawSource s = {};
        if (m_pProbeSource)
        {
            auto it = f.kKnown.find(m_pProbeSource);
            if (it != f.kKnown.end())
                s = f.kSources[it->second];
            else
            {
                if (ProbeDescribeFn pfn = GetProbeDescriber())
                    pfn(m_pProbeSource, s);
                f.kKnown[m_pProbeSource] = (uint32_t)f.kSources.size();
            }
            s.pGeometry = m_pProbeSource;
        }
        s.uiPrimitives = uiPrimitives;
        f.kSources.push_back(s);
    }
    Emit([this, uiId]() { m_uiProbeDraw = uiId; });
}

void VulkanDevice::ProbeTap(int iTap)
{
    if (!m_bProbeModeFront)
        return;
    Emit([this, iTap]() { W_ProbeTap(iTap); });
}

void VulkanDevice::RequestProbe(const ProbeRequest& kRequest)
{
    ProbeRequest k = kRequest;
    Emit([this, k]() {
        m_kProbeRequest = k;
        m_bProbeRequest = true;
        m_kProbeWork = ProbeCapture();
        m_kProbeWork.uiId = k.uiId;
    });
}

bool VulkanDevice::TakeProbeCapture(uint32_t uiId, ProbeCapture& kOut)
{
    std::lock_guard<std::mutex> kLock(m_kProbeMutex);
    for (auto it = m_kProbeDone.begin(); it != m_kProbeDone.end(); ++it)
        if (it->uiId == uiId)
        {
            kOut = std::move(*it);
            m_kProbeDone.erase(it);
            return true;
        }
    return false;
}

bool VulkanDevice::GetProbeSources(uint32_t uiProbeFrame, std::vector<ProbeDrawSource>& kOut)
{
    const ProbeSourceFrame& f = m_akProbeSources[uiProbeFrame % 4];
    if (!uiProbeFrame || f.uiFrame != uiProbeFrame)
        return false;
    kOut = f.kSources;
    return true;
}

// ---- worker ---------------------------------------------------------------------------------------------------------

void VulkanDevice::W_SetProbeMode(bool bOn)
{
    m_bProbeMode = bOn;
    Log("Vulkan: probe mode %s (%zu probe variants kept)", bOn ? "on" : "off", m_kProbeModules.size());
    if (!bOn)
    {
        EvictProbePipelines();
        m_bProbeRequest = false;
    }
}

void VulkanDevice::W_SetWorldFrozen(bool bOn)
{
    m_bWorldFrozen = bOn;
    m_bFrozenGrainSet = m_bFrozenVolSet = false;
}

// The pipelines drawn with the four-channel tag: only probe mode makes them. The probe modules stay (by GLSL hash, for
// the next time), so no module handle is ever reused under a cached key.
void VulkanDevice::EvictProbePipelines()
{
    EndRendering();
    VkDevice hDevice = m_hDevice;
    size_t n = 0;
    for (auto it = m_kPipelines.begin(); it != m_kPipelines.end();)
    {
        if (it->first.rtFormats[1] != VK_FORMAT_R32G32B32A32_UINT)
        {
            ++it;
            continue;
        }
        VkPipeline h = it->second;
        if (h)
        {
            m_kPipelineUse.erase(h);
            Defer([=]() { vkDestroyPipeline(hDevice, h, 0); });
        }
        it = m_kPipelines.erase(it);
        n++;
    }
    m_hLastKeyPipeline = VK_NULL_HANDLE;
    m_hBoundPipeline = VK_NULL_HANDLE;
    Log("Vulkan: probes: %zu probe pipelines freed", n);
    devtools::Event(devtools::EV_PIPELINE, "probe pipelines freed: %zu", n);
}

void VulkanDevice::W_ProbeWorldBegin(uint32_t uiFrame)
{
    m_uiProbeFrame = uiFrame;
    m_uiProbeDraw = ~0u;
    m_kProbeDraws.clear();
    m_uiProbeBuilt = 0;
    if (m_bProbeMode)
        ActivateRecvTag();
}

void VulkanDevice::RecordProbeDraw(const PipelineKey& k, const ShaderModule* vs, const ShaderModule* psSelected,
                                   const ShaderModule* ps, bool bTagPass)
{
    if (m_uiProbeDraw == ~0u || m_kProbeDraws.size() > 200000)
        return;
    ProbeDrawInfo d = {};
    d.uiId = m_uiProbeDraw;
    if (!m_kEventStack.empty())
        snprintf(d.acPass, sizeof(d.acPass), "%s", m_kEventStack.back().c_str());
    if (m_apRT[0])
    {
        d.uiTargetW = m_apRT[0]->Width();
        d.uiTargetH = m_apRT[0]->Height();
        d.uiTargetFormat = (uint32_t)k.rtFormats[0];
    }
    d.bTagPass = bTagPass;
    d.uiVSHash = vs ? vs->codeHash : 0;
    d.uiPSHash = ps ? ps->codeHash : 0;
    d.ucReplClass = psSelected ? psSelected->replClass : 0;
    // Drawn with the replacement: the selected module is not the shader object's own (and not a comparison module).
    d.bReplaced = psSelected && m_pPS && psSelected != &m_pPS->m_kModule && !psSelected->compare;
    d.bTerms = ps && (ps->sunShadow || ps->skyAmbient || ps->pointShadow);
    d.bBlend = k.blendEnable != 0;
    d.ucSrcBlend = k.srcBlend;
    d.ucDstBlend = k.dstBlend;
    d.ucWriteMask = k.writeMask[0];
    m_kProbeDraws.push_back(d);
}

namespace
{
// One rectangle of an image copied into a host-visible buffer.
struct ProbeCopy
{
    GpuImage* img = nullptr;
    VkImageAspectFlags aspect = VK_IMAGE_ASPECT_COLOR_BIT;
    int x = 0, y = 0, w = 0, h = 0;
    uint32_t bpp = 0;
    VkDeviceSize offset = 0;
};

float HalfToFloat(uint16_t hv)
{
    uint32_t s = (hv >> 15) & 1, e = (hv >> 10) & 31, m = hv & 1023;
    float f = e == 0 ? m / 16777216.0f : e == 31 ? 65504.0f : (1.0f + m / 1024.0f) * (float)(1 << e) / 32768.0f;
    return s ? -f : f;
}

uint32_t ColorBytes(VkFormat e)
{
    switch (e)
    {
        case VK_FORMAT_R16G16B16A16_SFLOAT: return 8;
        case VK_FORMAT_B8G8R8A8_UNORM:
        case VK_FORMAT_R8G8B8A8_UNORM:
        case VK_FORMAT_A2B10G10R10_UNORM_PACK32:
        case VK_FORMAT_A2R10G10B10_UNORM_PACK32:
        case VK_FORMAT_B10G11R11_UFLOAT_PACK32: return 4;
        case VK_FORMAT_R32G32B32A32_SFLOAT: return 16;
        default: return 0;
    }
}

void ColorToFloat(VkFormat e, const uint8_t* p, float* o)
{
    switch (e)
    {
        case VK_FORMAT_R16G16B16A16_SFLOAT:
        {
            const uint16_t* q = (const uint16_t*)p;
            for (int i = 0; i < 4; i++)
                o[i] = HalfToFloat(q[i]);
            break;
        }
        case VK_FORMAT_B8G8R8A8_UNORM:
            o[0] = p[2] / 255.0f, o[1] = p[1] / 255.0f, o[2] = p[0] / 255.0f, o[3] = p[3] / 255.0f;
            break;
        case VK_FORMAT_R8G8B8A8_UNORM:
            for (int i = 0; i < 4; i++)
                o[i] = p[i] / 255.0f;
            break;
        case VK_FORMAT_A2B10G10R10_UNORM_PACK32:
        case VK_FORMAT_A2R10G10B10_UNORM_PACK32:
        {
            uint32_t v;
            memcpy(&v, p, 4);
            float a = (v & 1023) / 1023.0f, b = ((v >> 10) & 1023) / 1023.0f, c = ((v >> 20) & 1023) / 1023.0f;
            bool bBGR = e == VK_FORMAT_A2B10G10R10_UNORM_PACK32;
            o[0] = bBGR ? a : c, o[1] = b, o[2] = bBGR ? c : a, o[3] = (v >> 30) / 3.0f;
            break;
        }
        case VK_FORMAT_R32G32B32A32_SFLOAT: memcpy(o, p, 16); break;
        default: o[0] = o[1] = o[2] = o[3] = 0.0f;
    }
}
}  // namespace

void VulkanDevice::W_ProbeTap(int iTap)
{
    if (!m_bProbeRequest || !m_pBackBuffer)
        return;
    ProbeCapture& c = m_kProbeWork;
    const ProbeRequest& r = m_kProbeRequest;
    int iBackW = (int)m_pBackBuffer->Width(), iBackH = (int)m_pBackBuffer->Height();
    c.iBackW = iBackW;
    c.iBackH = iBackH;
    // The request's rectangle (back-buffer pixels) on an image of w x h, clipped.
    auto Map = [&](uint32_t w, uint32_t h, int& x0, int& y0, int& cw, int& ch) {
        double sx = (double)w / std::max(iBackW, 1), sy = (double)h / std::max(iBackH, 1);
        x0 = std::max(0, std::min((int)w - 1, (int)(r.x0 * sx)));
        y0 = std::max(0, std::min((int)h - 1, (int)(r.y0 * sy)));
        int x1 = std::max(x0 + 1, std::min((int)w, (int)ceil(r.x1 * sx)));
        int y1 = std::max(y0 + 1, std::min((int)h, (int)ceil(r.y1 * sy)));
        cw = x1 - x0;
        ch = y1 - y0;
    };
    std::vector<ProbeCopy> kCopies;
    VkDeviceSize uiTotal = 0;
    auto Add = [&](GpuImage& img, VkImageAspectFlags aspect, uint32_t bpp, int x, int y, int w, int h) -> int {
        if (!img.image || img.samples > 1 || !bpp || w <= 0 || h <= 0)
            return -1;
        ProbeCopy k;
        k.img = &img;
        k.aspect = aspect;
        k.x = x, k.y = y, k.w = w, k.h = h;
        k.bpp = bpp;
        k.offset = uiTotal;
        uiTotal += ((VkDeviceSize)w * h * bpp + 15) & ~(VkDeviceSize)15;
        kCopies.push_back(k);
        return (int)kCopies.size() - 1;
    };
    int iColor = -1, iDepth = -1, iTag = -1, iAO = -1, iCs = -1, iFinal = -1;
    VkFormat eColor = VK_FORMAT_UNDEFINED, eDepth = VK_FORMAT_UNDEFINED, eFinal = VK_FORMAT_UNDEFINED;
    uint32_t uiAOW = 0, uiAOH = 0;
    if (iTap == kProbeTapWorld)
    {
        VkSurfaceObj* pRT = m_apRT[0];
        if (!pRT || !pRT->m_pStorage->hasImage)
            return;
        GpuImage& kRT = pRT->m_pStorage->img;
        c.iWorldW = (int)pRT->Width();
        c.iWorldH = (int)pRT->Height();
        Map(c.iWorldW, c.iWorldH, c.wx0, c.wy0, c.ww, c.wh);
        eColor = kRT.format;
        iColor = Add(kRT, VK_IMAGE_ASPECT_COLOR_BIT, ColorBytes(eColor), c.wx0, c.wy0, c.ww, c.wh);
        if (m_pDS && m_pDS->m_pStorage->hasImage && m_pDS->Width() == pRT->Width() && m_pDS->Height() == pRT->Height())
        {
            GpuImage& d = m_pDS->m_pStorage->img;
            eDepth = d.format;
            uint32_t bpp = eDepth == VK_FORMAT_D16_UNORM || eDepth == VK_FORMAT_D16_UNORM_S8_UINT ? 2 : 4;
            iDepth = Add(d, VK_IMAGE_ASPECT_DEPTH_BIT, bpp, c.wx0, c.wy0, c.ww, c.wh);
        }
        if (m_kRecvTag.format == VK_FORMAT_R32G32B32A32_UINT && m_uiRecvTagPresent == m_uiPresents &&
            m_pRecvTagTarget == pRT->m_pStorage && m_kRecvTag.width >= pRT->Width() &&
            m_kRecvTag.height >= pRT->Height())
            iTag = Add(m_kRecvTag, VK_IMAGE_ASPECT_COLOR_BIT, 16, c.wx0, c.wy0, c.ww, c.wh);
        GpuImage& ao = m_akGtaoImage[1];
        if (m_uiGtaoPresent == m_uiPresents && ao.image && ao.format == VK_FORMAT_R16G16_SFLOAT)
        {
            // Half size: the texels under the rectangle.
            uiAOW = ao.width, uiAOH = ao.height;
            int x0 = std::min((int)uiAOW - 1, c.wx0 / 2), y0 = std::min((int)uiAOH - 1, c.wy0 / 2);
            int x1 = std::min((int)uiAOW, (c.wx0 + c.ww + 1) / 2), y1 = std::min((int)uiAOH, (c.wy0 + c.wh + 1) / 2);
            iAO = Add(ao, VK_IMAGE_ASPECT_COLOR_BIT, 4, x0, y0, std::max(1, x1 - x0), std::max(1, y1 - y0));
        }
        if (m_uiCsPresent == m_uiPresents && m_kCsImage.image && m_kCsImage.width >= pRT->Width() &&
            m_kCsImage.height >= pRT->Height())
            iCs = Add(m_kCsImage, VK_IMAGE_ASPECT_COLOR_BIT, m_kCsImage.format == VK_FORMAT_R8_UNORM ? 1 : 2, c.wx0,
                      c.wy0, c.ww, c.wh);
    }
    else
    {
        GpuImage& kBB = m_pBackBuffer->m_pStorage->img;
        if (!m_pBackBuffer->m_pStorage->hasImage)
            return;
        Map(iBackW, iBackH, c.fx0, c.fy0, c.fw, c.fh);
        eFinal = kBB.format;
        iFinal = Add(kBB, VK_IMAGE_ASPECT_COLOR_BIT, ColorBytes(eFinal), c.fx0, c.fy0, c.fw, c.fh);
    }
    GpuBuffer kBuf;
    if (uiTotal && CreateBuffer(uiTotal, VK_BUFFER_USAGE_TRANSFER_DST_BIT, true, kBuf))
    {
        EndRendering();
        VkCommandBuffer hCmd = MainCmd();
        for (ProbeCopy& k : kCopies)
        {
            GpuImage& img = *k.img;
            VkImageLayout eOld = img.layout == VK_IMAGE_LAYOUT_UNDEFINED ? SampledLayout(img) : img.layout;
            Transition(hCmd, img, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
            img.lastUse = img.lastMainUse = m_uiSerial;
            VkBufferImageCopy kCopy = {};
            kCopy.bufferOffset = k.offset;
            kCopy.imageSubresource = {k.aspect, 0, 0, 1};
            kCopy.imageOffset = {k.x, k.y, 0};
            kCopy.imageExtent = {(uint32_t)k.w, (uint32_t)k.h, 1};
            vkCmdCopyImageToBuffer(hCmd, img.image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, kBuf.buffer, 1, &kCopy);
            Transition(hCmd, img, eOld);
        }
        FlushAndWait();
        vmaInvalidateAllocation(m_hAllocator, kBuf.alloc, 0, VK_WHOLE_SIZE);
        auto Src = [&](int i) { return kBuf.mapped + kCopies[i].offset; };
        size_t n = (size_t)c.ww * c.wh;
        if (iColor >= 0)
        {
            c.bWorld = true;
            c.kWorld.resize(n * 4);
            for (size_t i = 0; i < n; i++)
                ColorToFloat(eColor, Src(iColor) + i * kCopies[iColor].bpp, &c.kWorld[i * 4]);
        }
        if (iDepth >= 0)
        {
            c.kDepth.resize(n);
            const uint8_t* p = Src(iDepth);
            for (size_t i = 0; i < n; i++)
            {
                if (kCopies[iDepth].bpp == 2)
                {
                    uint16_t v;
                    memcpy(&v, p + i * 2, 2);
                    c.kDepth[i] = v / 65535.0f;
                }
                else if (eDepth == VK_FORMAT_D24_UNORM_S8_UINT || eDepth == VK_FORMAT_X8_D24_UNORM_PACK32)
                {
                    uint32_t v;
                    memcpy(&v, p + i * 4, 4);
                    c.kDepth[i] = (v & 0xFFFFFF) / 16777215.0f;
                }
                else
                    memcpy(&c.kDepth[i], p + i * 4, 4);
            }
        }
        if (iTag >= 0)
        {
            c.bTag = true;
            c.kTag.resize(n * 4);
            memcpy(c.kTag.data(), Src(iTag), n * 16);
        }
        if (iAO >= 0)
        {
            // Each pixel takes the half-size texel it lies in.
            const ProbeCopy& k = kCopies[iAO];
            c.bAO = true;
            c.kAO.resize(n);
            for (int y = 0; y < c.wh; y++)
                for (int x = 0; x < c.ww; x++)
                {
                    int ax = std::min(k.w - 1, std::max(0, (c.wx0 + x) / 2 - k.x));
                    int ay = std::min(k.h - 1, std::max(0, (c.wy0 + y) / 2 - k.y));
                    uint16_t v;
                    memcpy(&v, Src(iAO) + ((size_t)ay * k.w + ax) * 4, 2);
                    c.kAO[(size_t)y * c.ww + x] = HalfToFloat(v);
                }
        }
        if (iCs >= 0)
        {
            c.bContact = true;
            c.kContact.resize(n);
            for (size_t i = 0; i < n; i++)
            {
                if (kCopies[iCs].bpp == 1)
                    c.kContact[i] = Src(iCs)[i] / 255.0f;
                else
                {
                    uint16_t v;
                    memcpy(&v, Src(iCs) + i * 2, 2);
                    c.kContact[i] = HalfToFloat(v);
                }
            }
        }
        if (iFinal >= 0)
        {
            size_t nf = (size_t)c.fw * c.fh;
            c.bFinal = true;
            c.kFinal.resize(nf * 4);
            bool bRamp = !m_bGammaIdentity && kCopies[iFinal].bpp == 4 && eFinal != VK_FORMAT_B10G11R11_UFLOAT_PACK32;
            for (size_t i = 0; i < nf; i++)
            {
                float* o = &c.kFinal[i * 4];
                ColorToFloat(eFinal, Src(iFinal) + i * kCopies[iFinal].bpp, o);
                if (bRamp)  // as the shot applies it: the presented colour
                {
                    o[0] = m_kGammaRamp.red[std::min(255, (int)(o[0] * 255.0f + 0.5f))] / 65535.0f;
                    o[1] = m_kGammaRamp.green[std::min(255, (int)(o[1] * 255.0f + 0.5f))] / 65535.0f;
                    o[2] = m_kGammaRamp.blue[std::min(255, (int)(o[2] * 255.0f + 0.5f))] / 65535.0f;
                }
            }
        }
        DestroyBuffer(kBuf);
    }
    if (iTap != kProbeTapFinal)
        return;
    // The final tap ends the capture.
    c.uiProbeFrame = m_uiProbeFrame;
    c.uiVariantsBuilt = m_uiProbeBuilt;
    c.uiVariants = (uint32_t)m_kProbeModules.size();
    c.bProbeMode = m_bProbeMode;
    c.uiDrawCount = m_uiProbeDraw == ~0u ? 0 : m_uiProbeDraw + 1;
    if (r.bDraws)
        c.kDraws = m_kProbeDraws;
    uint32_t uiId = c.uiId;
    {
        std::lock_guard<std::mutex> kLock(m_kProbeMutex);
        m_kProbeDone.push_back(std::move(c));
        while (m_kProbeDone.size() > 512)
            m_kProbeDone.pop_front();
    }
    m_kProbeWork = ProbeCapture();
    m_kProbeWork.uiId = uiId;
    if (m_kProbeRequest.uiFrames > 1)
        m_kProbeRequest.uiFrames--;
    else
        m_bProbeRequest = false;
}

// ---- the buffer view ------------------------------------------------------------------------------------------------

void VulkanDevice::DestroyProbeView()
{
    for (auto& e : m_kProbeViewPipes)
        vkDestroyPipeline(m_hDevice, e.second, 0);
    m_kProbeViewPipes.clear();
    if (m_hProbeViewVS)
        vkDestroyShaderModule(m_hDevice, m_hProbeViewVS, 0);
    if (m_hProbeViewPS)
        vkDestroyShaderModule(m_hDevice, m_hProbeViewPS, 0);
    if (m_hProbeViewLayout)
        vkDestroyPipelineLayout(m_hDevice, m_hProbeViewLayout, 0);
    if (m_hProbeViewSetLayout)
        vkDestroyDescriptorSetLayout(m_hDevice, m_hProbeViewSetLayout, 0);
    if (m_hProbeViewSampler)
        vkDestroySampler(m_hDevice, m_hProbeViewSampler, 0);
    m_hProbeViewVS = m_hProbeViewPS = VK_NULL_HANDLE;
    m_hProbeViewLayout = VK_NULL_HANDLE;
    m_hProbeViewSetLayout = VK_NULL_HANDLE;
    m_hProbeViewSampler = VK_NULL_HANDLE;
}

VkPipeline VulkanDevice::ProbeViewPipeline(VkFormat eFormat)
{
    for (auto& e : m_kProbeViewPipes)
        if (e.first == eFormat)
            return e.second;
    if (!m_hProbeViewSetLayout)
    {
        VkDescriptorSetLayoutBinding akBind[4] = {
            {0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0},
            {1, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0},
            {2, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0},
            {3, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, 0},
        };
        VkDescriptorSetLayoutCreateInfo kSet = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
        kSet.flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR;
        kSet.bindingCount = 4;
        kSet.pBindings = akBind;
        if (vkCreateDescriptorSetLayout(m_hDevice, &kSet, 0, &m_hProbeViewSetLayout) != VK_SUCCESS)
            return VK_NULL_HANDLE;
    }
    if (!m_hProbeViewLayout)
    {
        VkPushConstantRange kRange = {VK_SHADER_STAGE_FRAGMENT_BIT, 0, 32};
        VkPipelineLayoutCreateInfo kLayout = {VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
        kLayout.setLayoutCount = 1;
        kLayout.pSetLayouts = &m_hProbeViewSetLayout;
        kLayout.pushConstantRangeCount = 1;
        kLayout.pPushConstantRanges = &kRange;
        if (vkCreatePipelineLayout(m_hDevice, &kLayout, 0, &m_hProbeViewLayout) != VK_SUCCESS)
            return VK_NULL_HANDLE;
    }
    if (!m_hProbeViewSampler)
    {
        VkSamplerCreateInfo kSamp = {VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
        kSamp.magFilter = kSamp.minFilter = VK_FILTER_NEAREST;
        kSamp.addressModeU = kSamp.addressModeV = kSamp.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        if (vkCreateSampler(m_hDevice, &kSamp, 0, &m_hProbeViewSampler) != VK_SUCCESS)
            return VK_NULL_HANDLE;
    }
    if (!m_hProbeViewVS || !m_hProbeViewPS)
    {
        ShaderModule kVs, kPs;
        if (!CompileModule(shaders::Source("framedata/vs"), false, "probe_view_vs", kVs, false) ||
            !CompileModule(shaders::Source("framedata/probe_view_ps"), true, "probe_view_ps", kPs, false))
        {
            if (kVs.module)
                vkDestroyShaderModule(m_hDevice, kVs.module, 0);
            return VK_NULL_HANDLE;
        }
        m_hProbeViewVS = kVs.module;
        m_hProbeViewPS = kPs.module;
    }
    VkPipelineShaderStageCreateInfo akStages[2] = {
        {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, 0, 0, VK_SHADER_STAGE_VERTEX_BIT, m_hProbeViewVS, "main"},
        {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, 0, 0, VK_SHADER_STAGE_FRAGMENT_BIT, m_hProbeViewPS,
         "main"},
    };
    VkPipelineVertexInputStateCreateInfo kVi = {VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
    VkPipelineInputAssemblyStateCreateInfo kIa = {VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
    kIa.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    VkPipelineViewportStateCreateInfo kVp = {VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
    kVp.viewportCount = kVp.scissorCount = 1;
    VkPipelineRasterizationStateCreateInfo kRs = {VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
    kRs.polygonMode = VK_POLYGON_MODE_FILL;
    kRs.cullMode = VK_CULL_MODE_NONE;
    kRs.lineWidth = 1.0f;
    VkPipelineMultisampleStateCreateInfo kMs = {VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
    kMs.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
    VkPipelineDepthStencilStateCreateInfo kDs = {VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
    VkPipelineColorBlendAttachmentState kAtt = {};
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
    kInfo.layout = m_hProbeViewLayout;
    VkPipeline hPipe = VK_NULL_HANDLE;
    if (vkCreateGraphicsPipelines(m_hDevice, m_hPipelineCache, 1, &kInfo, 0, &hPipe) != VK_SUCCESS)
        return VK_NULL_HANDLE;
    m_kProbeViewPipes.push_back(std::make_pair(eFormat, hPipe));
    return hPipe;
}

// The family code of each draw of the frame, for the family view: 0 unknown, 1 original lit shader, 2 other original,
// 3 + class - 1 drawn with a replacement of that class.
static uint32_t FamilyCode(const ProbeDrawInfo& d)
{
    if (d.bReplaced && d.ucReplClass)
        return 2u + d.ucReplClass;
    bool bPerVertex;
    return d.uiPSHash && LitShaderName(d.uiPSHash, bPerVertex) ? 1u : 2u;
}

void VulkanDevice::W_DrawProbeView(int iView)
{
    if (m_bProbeViewFailed || !m_pBackBuffer || !m_pBackBuffer->m_pStorage->hasImage)
        return;
    GpuImage& kBack = m_pBackBuffer->m_pStorage->img;
    if (kBack.samples != 1)
        return;
    EndRendering();
    VkPipeline hPipe = ProbeViewPipeline(kBack.format);
    if (!hPipe)
    {
        m_bProbeViewFailed = true;
        Log("Vulkan: probe buffer view unavailable (pipeline creation failed)");
        return;
    }
    VkCommandBuffer hCmd = MainCmd();
    // The tag of this frame (four channels), the AO and contact-shadow terms if they ran, the draws' family codes.
    bool bTag = m_kRecvTag.format == VK_FORMAT_R32G32B32A32_UINT && m_uiRecvTagPresent == m_uiPresents &&
                m_kRecvTag.image && RecvTagReadable(hCmd);
    bool bAO = m_uiGtaoPresent == m_uiPresents && m_akGtaoImage[1].image;
    bool bCs = m_uiCsPresent == m_uiPresents && m_kCsImage.image;
    GpuImage& d2 = m_kDummy2D.img;
    VkImageLayout eDummy = SampledLayout(d2);
    Transition(hCmd, d2, eDummy);
    d2.lastUse = d2.lastMainUse = m_uiSerial;
    uint32_t n = std::max<uint32_t>(1, (uint32_t)m_kProbeDraws.size());
    uint32_t uiMaxId = 0;
    for (const ProbeDrawInfo& d : m_kProbeDraws)
        uiMaxId = std::max(uiMaxId, d.uiId + 1);
    n = std::max(n, uiMaxId);
    GpuBuffer kFam;
    if (!CreateBuffer((VkDeviceSize)n * 4, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT, true, kFam))
        return;
    uint32_t* pCodes = (uint32_t*)kFam.mapped;
    memset(pCodes, 0, (size_t)n * 4);
    for (const ProbeDrawInfo& d : m_kProbeDraws)
        pCodes[d.uiId] = FamilyCode(d);
    vmaFlushAllocation(m_hAllocator, kFam.alloc, 0, VK_WHOLE_SIZE);
    {
        VmaAllocator hAllocator = m_hAllocator;
        VkBuffer hBuf = kFam.buffer;
        VmaAllocation hAlloc = kFam.alloc;
        Defer([=]() { vmaDestroyBuffer(hAllocator, hBuf, hAlloc); });
    }
    VkImageLayout eAO = VK_IMAGE_LAYOUT_GENERAL;
    if (bAO && m_akGtaoImage[1].layout != VK_IMAGE_LAYOUT_GENERAL)
        Transition(hCmd, m_akGtaoImage[1], eAO);
    if (bCs && m_kCsImage.layout != VK_IMAGE_LAYOUT_GENERAL)
        Transition(hCmd, m_kCsImage, VK_IMAGE_LAYOUT_GENERAL);
    // The tag in its own size (four uints): bound only when present; the dummy is a float image, never read then.
    VkDescriptorImageInfo akImg[3] = {
        {m_hProbeViewSampler, bTag ? m_kRecvTag.sampledView : VK_NULL_HANDLE, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL},
        {m_hProbeViewSampler, bAO ? m_akGtaoImage[1].sampledView : d2.sampledView, bAO ? eAO : eDummy},
        {m_hProbeViewSampler, bCs ? m_kCsImage.sampledView : d2.sampledView, bCs ? VK_IMAGE_LAYOUT_GENERAL : eDummy}};
    if (!bTag)
    {
        // A uint image is needed at binding 0: without the tag, a 1x1 one (EnsureRecvTag makes it when it is absent).
        if (!m_kRecvTag.image && !(m_bRecvTagReady && EnsureRecvTag(1, 1)))
            return;
        if (!RecvTagReadable(hCmd))
            return;
        akImg[0].imageView = m_kRecvTag.sampledView;
    }
    if (bAO)
        m_akGtaoImage[1].lastUse = m_akGtaoImage[1].lastMainUse = m_uiSerial;
    if (bCs)
        m_kCsImage.lastUse = m_kCsImage.lastMainUse = m_uiSerial;
    VkDescriptorBufferInfo kBufInfo = {kFam.buffer, 0, VK_WHOLE_SIZE};
    VkWriteDescriptorSet akWrites[4];
    for (uint32_t i = 0; i < 4; i++)
    {
        akWrites[i] = {VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
        akWrites[i].dstBinding = i;
        akWrites[i].descriptorCount = 1;
        akWrites[i].descriptorType =
            i < 3 ? VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER : VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
        if (i < 3)
            akWrites[i].pImageInfo = &akImg[i];
        else
            akWrites[i].pBufferInfo = &kBufInfo;
    }
    uint32_t w = kBack.width, h = kBack.height;
    struct
    {
        float size[4];
        uint32_t mode[4];
    } pc;
    pc.size[0] = (float)w;
    pc.size[1] = (float)h;
    const TexStorage* pWorld = m_pRecvTagTarget;
    pc.size[2] = (float)(pWorld ? pWorld->width : w);
    pc.size[3] = (float)(pWorld ? pWorld->height : h);
    pc.mode[0] = (uint32_t)iView;
    pc.mode[1] = n;
    pc.mode[2] = (bAO ? 1u : 0u) | (bCs ? 2u : 0u) | (bTag ? 4u : 0u);
    pc.mode[3] = 0;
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
    vkCmdPushDescriptorSetKHR(hCmd, VK_PIPELINE_BIND_POINT_GRAPHICS, m_hProbeViewLayout, 0, 4, akWrites);
    vkCmdPushConstants(hCmd, m_hProbeViewLayout, VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(pc), &pc);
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
