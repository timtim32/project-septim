// Vulkan RHI backend: the boot screen (openspec: loading-screen). From device creation until the game's first Present
// the render worker presents a loading screen of its own whenever it has nothing else to do: the launcher's colours
// and fonts, the current start-up step (rhi::BootStep), a bar when the step has a count, and an ornament that turns
// with time, so a busy main thread never looks like a hang. The frame is built with a Dear ImGui draw list without an
// ImGui context (the debug overlay owns the process's context), and drawn with the debug overlay's pipeline straight
// onto the swapchain image; the game's back buffer is not touched.
#include "RHI/Vulkan/VkDevice.h"
#include "RHI/Vulkan/VkPlatform.h"

#include "ThirdParty/imgui/imgui.h"
#include "ThirdParty/imgui/imgui_internal.h"

#include <algorithm>
#include <cmath>
#include <cstring>

// NOLINTBEGIN(bugprone-signed-bitwise): Dear ImGui's IM_COL32 and its flag enums are signed.
namespace rhi
{
namespace
{
// The step and its count, set from any thread (rhi::BootStep); the worker reads them for each boot frame.
std::atomic<const char*> s_pStep{"Starting the renderer"};
std::atomic<uint32_t> s_uiDone{0}, s_uiTotal{0};
std::atomic<int64_t> s_iStepStart{0};
std::atomic<bool> s_bDone{false};
std::atomic<bool> s_bNoticeAllowed{false};   // rhi::SetShaderNoticeAllowed
std::atomic<int64_t> s_iNoticeUntil{0};
std::atomic<uint32_t> s_uiShowRequests{0},
    s_uiShown{0};   // rhi::BootShowNextFrame   // rhi::BootDone: the game's own frames show from its next Present

struct BootFont
{
    const void* pData = nullptr;
    int iSize = 0;
};
BootFont s_akFonts[BOOT_FONT_COUNT];

int64_t NowTicks()
{
    LARGE_INTEGER k;
    QueryPerformanceCounter(&k);
    return k.QuadPart;
}

double TicksToMs(int64_t i)
{
    LARGE_INTEGER k;
    QueryPerformanceFrequency(&k);
    return (double)i * 1000.0 / (double)k.QuadPart;
}
}  // namespace

void BootShowNextFrame() { s_uiShowRequests++; }

void SetShaderNoticeAllowed(bool bAllowed) { s_bNoticeAllowed = bAllowed; }

void SetBootFont(BootFontKind eKind, const void* pData, int iSize)
{
    if ((int)eKind >= 0 && eKind < BOOT_FONT_COUNT)
        s_akFonts[eKind] = {pData, iSize};
}

void BootStep(const char* pStep, uint32_t uiDone, uint32_t uiTotal)
{
    if (pStep && pStep != s_pStep.load())
    {
        s_pStep = pStep;
        s_iStepStart = NowTicks();
    }
    s_uiTotal = uiTotal;
    s_uiDone = uiDone;
}

namespace vk
{
bool BootDoneRequested() { return s_bDone.load(); }
bool TakeBootShowRequest()
{
    uint32_t uiShown = s_uiShown.load();
    if (uiShown >= s_uiShowRequests.load())
        return false;
    s_uiShown = uiShown + 1;
    return true;
}
bool ShaderNoticeAllowed() { return s_bNoticeAllowed.load(); }
// iShaderNoticeMs -1: always shown (a test value, for a shot of the notice).
bool ShaderNoticeShowing() { return NowTicks() < s_iNoticeUntil.load() || ShaderNoticeMs() < 0; }
void ShowShaderNotice()
{
    LARGE_INTEGER k;
    QueryPerformanceFrequency(&k);
    s_iNoticeUntil = NowTicks() + 2 * k.QuadPart;
}
std::atomic<uint32_t> g_aShadersQueued{0}, g_aShadersBuilt{0};
std::atomic<uint32_t> g_aPrewarmPasses{0};
std::atomic<bool> g_aPrewarmActive{false};
}  // namespace vk

// Called on the main thread when the game's idle loop is about to start. The shaders the engine created during start-up
// and the pipelines the prewarm can build from them are finished first, while the boot screen shows the count, so the
// main menu and the first frames in the world do not wait for them.
void BootDone()
{
    if (s_bDone.load())
        return;
    int64_t iStart = NowTicks();
    BootStep("Preparing shaders");  // the count shows while shaders compile; the prewarm after them
    uint32_t uiQueued = vk::g_aShadersQueued.load();
    while (vk::g_aShadersBuilt.load() < vk::g_aShadersQueued.load() && TicksToMs(NowTicks() - iStart) < 180000.0)
        Sleep(10);
    double fShaders = TicksToMs(NowTicks() - iStart);
    // Two prewarm passes after the last shader: the entries those shaders resolved are built, for at most 3 s (with a
    // cold pipeline cache and a long manifest the prewarm takes far longer; the rest is built during play as before).
    uint32_t uiPass = vk::g_aPrewarmPasses.load();
    int64_t iPrewarm = NowTicks();
    while (vk::g_aPrewarmActive.load() && vk::g_aPrewarmPasses.load() < uiPass + 2 &&
           TicksToMs(NowTicks() - iPrewarm) < 3000.0)
        Sleep(10);
    Log("Vulkan: boot: waited %.0f ms for %u of %u shaders, then %.0f ms for the prewarm", fShaders,
        vk::g_aShadersBuilt.load(), uiQueued, TicksToMs(NowTicks() - iPrewarm));
    s_bDone = true;
}

namespace vk
{

namespace
{
// The launcher's palette (src/Launcher/Ui.cpp), and its background's colours from the centre to the corners.
const ImU32 kGold = IM_COL32(0xb8, 0x92, 0x4a, 0xff);
const ImU32 kGoldDim = IM_COL32(0xb8, 0x92, 0x4a, 0x73);
const ImU32 kGoldBright = IM_COL32(0xd4, 0xaf, 0x64, 0xff);
const ImU32 kHeading = IM_COL32(0xe8, 0xc7, 0x7a, 0xff);
const ImU32 kText = IM_COL32(0xef, 0xe2, 0xc4, 0xff);
const ImU32 kFaint = IM_COL32(0xa8, 0x91, 0x6a, 0xff);
const ImU32 kBgTop = IM_COL32(0x3a, 0x1d, 0x17, 0xff);
const ImU32 kBgMid = IM_COL32(0x1c, 0x0f, 0x0c, 0xff);
const ImU32 kBgBottom = IM_COL32(0x0f, 0x08, 0x07, 0xff);
const float kBgClear[4] = {0x1c / 255.0f, 0x0f / 255.0f, 0x0c / 255.0f, 1.0f};
}  // namespace

struct BootScreen
{
    ImFontAtlas kAtlas;
    ImFont* pTitle = nullptr;
    ImFont* pBody = nullptr;
    ImFont* pItalic = nullptr;
    float fFontPx = 1.0f;  // the window height the fonts were rasterized for, over 1080
    ImDrawListSharedData kShared;
    std::vector<uint8_t> kBlob;
};

// A draw list as an OverlayFrame blob (the debug overlay's format).
static bool PackDrawList(ImDrawList& d, std::vector<uint8_t>& kBlob)
{
    if (d.CmdBuffer.Size && d.CmdBuffer.back().ElemCount == 0)
        d.CmdBuffer.pop_back();
    if (!d.CmdBuffer.Size || !d.VtxBuffer.Size || !d.IdxBuffer.Size)
        return false;
    static_assert(sizeof(ImDrawVert) == sizeof(OverlayVertex), "ImDrawVert layout");
    static_assert(sizeof(ImDrawIdx) == 2, "16-bit ImDrawIdx");
    OverlayFrame kHead = {(uint32_t)d.CmdBuffer.Size, (uint32_t)d.VtxBuffer.Size, (uint32_t)d.IdxBuffer.Size};
    size_t uiCmdBytes = kHead.commandCount * sizeof(OverlayCommand);
    size_t uiVtxBytes = kHead.vertexCount * sizeof(ImDrawVert), uiIdxBytes = kHead.indexCount * sizeof(ImDrawIdx);
    kBlob.resize(sizeof(kHead) + uiCmdBytes + uiVtxBytes + uiIdxBytes);
    uint8_t* p = kBlob.data();
    memcpy(p, &kHead, sizeof(kHead));
    OverlayCommand* pCmd = (OverlayCommand*)(p + sizeof(kHead));
    for (const ImDrawCmd& c : d.CmdBuffer)
    {
        OverlayCommand& o = *pCmd++;
        o.clip[0] = c.ClipRect.x;
        o.clip[1] = c.ClipRect.y;
        o.clip[2] = c.ClipRect.z;
        o.clip[3] = c.ClipRect.w;
        o.indexOffset = c.IdxOffset;
        o.indexCount = c.ElemCount;
        o.vertexOffset = c.VtxOffset;
    }
    memcpy(p + sizeof(kHead) + uiCmdBytes, d.VtxBuffer.Data, uiVtxBytes);
    memcpy(p + sizeof(kHead) + uiCmdBytes + uiVtxBytes, d.IdxBuffer.Data, uiIdxBytes);
    return true;
}

void VulkanDevice::InitBootScreen()
{
    if (const char* p = getenv("VK_RHI_NO_BOOT_SCREEN"))
        if (*p == '1')
            return;
    if (!m_bCS)
    {
        Log("Vulkan: boot screen off (no render worker)");
        return;
    }
    int64_t iStart = NowTicks();
    uint32_t w = 0, h = 0;
    if (!platform::GetWindowClientSize(m_hWnd, w, h) || !h)
        h = m_kParams.BackBufferHeight ? m_kParams.BackBufferHeight : 720;
    m_pBoot = new BootScreen();
    BootScreen& b = *m_pBoot;
    b.fFontPx = std::max(0.5f, (float)h / 1080.0f);
    ImFontConfig c;
    c.FontDataOwnedByAtlas = false;
    static const ImWchar kaRanges[] = {0x0020, 0x00FF, 0x2014, 0x2014, 0x2026, 0x2026, 0};
    auto Add = [&](BootFontKind e, float fSize) -> ImFont* {
        if (!s_akFonts[e].pData)
            return nullptr;
        return b.kAtlas.AddFontFromMemoryTTF((void*)s_akFonts[e].pData, s_akFonts[e].iSize, fSize * b.fFontPx, &c,
                                             kaRanges);
    };
    b.pTitle = Add(BOOT_FONT_TITLE, 64.0f);
    b.pBody = Add(BOOT_FONT_BODY, 30.0f);
    b.pItalic = Add(BOOT_FONT_ITALIC, 26.0f);
    if (!b.pTitle || !b.pBody || !b.pItalic)
    {
        ImFontConfig d;
        d.SizePixels = 20.0f * b.fFontPx;
        ImFont* pDefault = b.kAtlas.AddFontDefault(&d);
        b.pTitle = b.pTitle ? b.pTitle : pDefault;
        b.pBody = b.pBody ? b.pBody : pDefault;
        b.pItalic = b.pItalic ? b.pItalic : b.pBody;
    }
    unsigned char* pPixels = nullptr;
    int iW = 0, iH = 0;
    b.kAtlas.GetTexDataAsAlpha8(&pPixels, &iW, &iH);
    Texture* pTex = nullptr;
    if (!pPixels || FAILED(CreateTexture(iW, iH, 1, 0, D3DFMT_A8, D3DPOOL_MANAGED, &pTex, 0)) || !pTex)
    {
        Log("Vulkan: boot screen off (font texture)");
        delete m_pBoot;
        m_pBoot = nullptr;
        return;
    }
    D3DLOCKED_RECT kRect;
    if (SUCCEEDED(pTex->LockRect(0, &kRect, 0, 0)))
    {
        for (int y = 0; y < iH; y++)
            memcpy((uint8_t*)kRect.pBits + (size_t)y * kRect.Pitch, pPixels + (size_t)y * iW, iW);
        pTex->UnlockRect(0);
    }
    b.kAtlas.SetTexID((ImTextureID)(intptr_t)1);
    b.kAtlas.ClearTexData();
    b.kShared.TexUvWhitePixel = b.kAtlas.TexUvWhitePixel;
    b.kShared.TexUvLines = b.kAtlas.TexUvLines;
    b.kShared.Font = b.pBody;
    b.kShared.FontSize = b.pBody->FontSize;
    b.kShared.FontScale = 1.0f;
    b.kShared.CurveTessellationTol = 1.25f;
    b.kShared.SetCircleTessellationMaxError(0.30f);
    b.kShared.InitialFlags = ImDrawListFlags_AntiAliasedLines | ImDrawListFlags_AntiAliasedFill;
    m_pBootFont = pTex;
    // VK_RHI_BOOT_SHOT=<prefix>: the agent check's shots of boot frames (<prefix>-step.png, <prefix>-count.png), drawn
    // again into a render target of the window's size, since a swapchain image cannot be read back.
    if (const char* pShot = getenv("VK_RHI_BOOT_SHOT"))
        if (*pShot && w && h)
        {
            m_kBootShotPrefix = pShot;
            if (FAILED(CreateRenderTarget(w, h, D3DFMT_A8R8G8B8, D3DMULTISAMPLE_NONE, 0, FALSE, &m_pBootShot, 0)))
                m_pBootShot = nullptr;
        }
    if (!s_iStepStart.load())
        s_iStepStart = NowTicks();
    m_iBootStart = NowTicks();
    m_bBootActive = true;
    Log("Vulkan: boot screen ready (fonts %s, %dx%d atlas, %.0f ms)",
        s_akFonts[BOOT_FONT_BODY].pData ? "launcher" : "built-in", iW, iH, TicksToMs(NowTicks() - iStart));
}

void VulkanDevice::DestroyBootScreen()
{
    m_bBootActive = false;
    if (m_pBootFont)
        m_pBootFont->Release();
    m_pBootFont = nullptr;
    if (m_pBootShot)
        m_pBootShot->Release();
    m_pBootShot = nullptr;
    delete m_pBoot;
    m_pBoot = nullptr;
}

// The boot frame's draw list, packed as an OverlayFrame blob (the debug overlay's format).
bool VulkanDevice::BuildBootFrame(uint32_t w, uint32_t h, std::vector<uint8_t>& kBlob)
{
    BootScreen& b = *m_pBoot;
    float W = (float)w, H = (float)h, s = H / 1080.0f;
    float fFont = s / b.fFontPx;  // font sizes follow the window if it changed since the atlas was made
    b.kShared.ClipRectFullscreen = ImVec4(0, 0, W, H);
    ImDrawList d(&b.kShared);
    d._ResetForNewFrame();
    d.PushClipRect(ImVec2(0, 0), ImVec2(W, H));
    d.PushTextureID((ImTextureID)(intptr_t)1);

    // The background: lighter at the top, darkest at the bottom, as the launcher's.
    d.AddRectFilledMultiColor(ImVec2(0, 0), ImVec2(W, H * 0.55f), kBgTop, kBgTop, kBgMid, kBgMid);
    d.AddRectFilledMultiColor(ImVec2(0, H * 0.55f), ImVec2(W, H), kBgMid, kBgMid, kBgBottom, kBgBottom);
    // The frame and its corner ornaments, as DrawFrame draws them.
    float m = 24 * s, m2 = 34 * s;
    d.AddRect(ImVec2(m, m), ImVec2(W - m, H - m), kGold, 0, 0, 1.5f * s);
    d.AddRect(ImVec2(m2, m2), ImVec2(W - m2, H - m2), kGoldDim, 0, 0, 1.0f * s);
    for (int c = 0; c < 4; c++)
    {
        float sx = c & 1 ? -1.0f : 1.0f, sy = c & 2 ? -1.0f : 1.0f;
        float ox = c & 1 ? W : 0, oy = c & 2 ? H : 0;
        auto Q = [&](float x, float y) { return ImVec2(ox + sx * x * s, oy + sy * y * s); };
        d.AddBezierCubic(Q(24, 90), Q(60, 90), Q(90, 60), Q(90, 24), kGoldBright, 1.4f * s);
        d.AddCircle(Q(57, 57), 9 * s, kGoldBright, 24, 1.4f * s);
        d.AddCircleFilled(Q(57, 57), 2.2f * s, kGoldBright, 12);
    }

    auto Centered = [&](ImFont* f, float fSize, float y, ImU32 col, const char* t) {
        ImVec2 k = f->CalcTextSizeA(fSize, FLT_MAX, 0.0f, t);
        d.AddText(f, fSize, ImVec2(std::floor((W - k.x) * 0.5f), std::floor(y)), col, t);
    };
    float cx = W * 0.5f, cy = H * 0.44f;
    Centered(b.pTitle, b.pTitle->FontSize * fFont, cy - 150 * s, kHeading, "Project Septim");
    // A rule under the title, fading out to both sides.
    ImU32 t = IM_COL32(0xb8, 0x92, 0x4a, 0);
    d.AddRectFilledMultiColor(ImVec2(cx - 260 * s, cy - 62 * s), ImVec2(cx, cy - 61 * s), t, kGold, kGold, t);
    d.AddRectFilledMultiColor(ImVec2(cx, cy - 62 * s), ImVec2(cx + 260 * s, cy - 61 * s), kGold, t, t, kGold);

    // The moving element: a gold arc that turns once every 1.6 s around a still ring and diamond.
    double fSec = TicksToMs(NowTicks() - m_iBootStart) / 1000.0;
    float fR = 26 * s;
    ImVec2 kC(cx, cy + 20 * s);
    d.AddCircle(kC, fR, kGoldDim, 48, 1.2f * s);
    float a0 = (float)std::fmod(fSec * 2.0 * IM_PI / 1.6, 2.0 * IM_PI);
    d.PathArcTo(kC, fR, a0, a0 + IM_PI * 0.6f, 24);
    d.PathStroke(kGoldBright, 0, 3.0f * s);
    float fD = 6 * s;
    d.AddQuadFilled(ImVec2(cx, kC.y - fD), ImVec2(cx + fD, kC.y), ImVec2(cx, kC.y + fD), ImVec2(cx - fD, kC.y), kGold);

    // The step, and its count as text and bar.
    const char* pStep = s_pStep.load();
    uint32_t uiDone = s_uiDone.load(), uiTotal = s_uiTotal.load();
    // Shaders still compiling on the workers: their count, whatever the engine's step.
    uint32_t uiQueued = g_aShadersQueued.load(), uiBuilt = g_aShadersBuilt.load();
    if (uiQueued > uiBuilt)
    {
        pStep = "Preparing shaders";
        uiDone = uiBuilt;
        uiTotal = uiQueued;
    }
    char ac[160];
    if (uiTotal)
        snprintf(ac, sizeof(ac), "%s: %u of %u", pStep, std::min(uiDone, uiTotal), uiTotal);
    else
        snprintf(ac, sizeof(ac), "%s\xE2\x80\xA6", pStep);
    float fBody = b.pBody->FontSize * fFont;
    Centered(b.pBody, fBody, cy + 76 * s, kText, ac);
    float fBarY = cy + 128 * s, fBarW = 420 * s, fBarH = 6 * s;
    if (uiTotal)
    {
        float fFrac = std::min(1.0f, (float)uiDone / (float)uiTotal);
        d.AddRect(ImVec2(cx - fBarW * 0.5f - 2 * s, fBarY - 2 * s),
                  ImVec2(cx + fBarW * 0.5f + 2 * s, fBarY + fBarH + 2 * s), kGoldDim, 0, 0, 1.0f * s);
        d.AddRectFilled(ImVec2(cx - fBarW * 0.5f, fBarY), ImVec2(cx - fBarW * 0.5f + fBarW * fFrac, fBarY + fBarH),
                        kGoldBright);
    }
    // After 20 s in one step: a word that this is expected on a first start.
    if (TicksToMs(NowTicks() - s_iStepStart.load()) > 20000.0)
        Centered(b.pItalic, b.pItalic->FontSize * fFont, fBarY + 34 * s, kFaint,
                 "This can take a minute on the first start.");

    d.PopTextureID();
    d.PopClipRect();
    return PackDrawList(d, kBlob);
}

// The in-world notice: "Preparing shaders..." with a small turning arc, bottom right, over the back buffer.
void VulkanDevice::RenderShaderNotice(VkCommandBuffer hCmd, GpuImage& kTarget, VkImageView hView)
{
    if (!m_pBoot || !hView || !ShaderNoticeShowing() || !s_bNoticeAllowed.load() || !EnsureOverlayPass())
        return;
    TexStorage* pFont = StorageOf(m_pBootFont);
    if (!pFont || !pFont->hasImage || !pFont->img.sampledView)
        return;
    BootScreen& b = *m_pBoot;
    float W = (float)kTarget.width, H = (float)kTarget.height, s = H / 1080.0f;
    b.kShared.ClipRectFullscreen = ImVec4(0, 0, W, H);
    ImDrawList d(&b.kShared);
    d._ResetForNewFrame();
    d.PushClipRect(ImVec2(0, 0), ImVec2(W, H));
    d.PushTextureID((ImTextureID)(intptr_t)1);
    const char* t = "Preparing shaders\xE2\x80\xA6";
    float fSize = b.pItalic->FontSize * (s / b.fFontPx);
    ImVec2 k = b.pItalic->CalcTextSizeA(fSize, FLT_MAX, 0.0f, t);
    float fPad = 14 * s, fR = 9 * s;
    ImVec2 kMax(W - 40 * s, H - 40 * s), kMin(kMax.x - k.x - fR * 2 - fPad * 3, kMax.y - k.y - fPad * 1.4f);
    d.AddRectFilled(kMin, kMax, IM_COL32(0x1c, 0x0f, 0x0c, 0xc8), 6 * s);
    d.AddRect(kMin, kMax, kGoldDim, 6 * s, 0, 1.0f * s);
    ImVec2 kC(kMin.x + fPad + fR, (kMin.y + kMax.y) * 0.5f);
    double fSec = TicksToMs(NowTicks()) / 1000.0;
    float a0 = (float)std::fmod(fSec * 2.0 * IM_PI / 1.2, 2.0 * IM_PI);
    d.AddCircle(kC, fR, kGoldDim, 24, 1.0f * s);
    d.PathArcTo(kC, fR, a0, a0 + IM_PI * 0.6f, 12);
    d.PathStroke(kGoldBright, 0, 2.0f * s);
    d.AddText(b.pItalic, fSize, ImVec2(kC.x + fR + fPad, std::floor((kMin.y + kMax.y - k.y) * 0.5f)), kText, t);
    d.PopTextureID();
    d.PopClipRect();
    if (!PackDrawList(d, b.kBlob))
        return;
    VkPipeline hPipe = OverlayPipeline(kTarget.format, kTarget.samples);
    if (!hPipe)
        return;
    EndRendering();
    Transition(hCmd, kTarget, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    kTarget.lastUse = kTarget.lastMainUse = m_uiSerial;
    DrawOverlayBlob(hCmd, b.kBlob, pFont, hView, hPipe, kTarget.width, kTarget.height, nullptr);
}

// Called by the worker between command chunks and when idle: presents a boot frame at most every 200 ms while the
// game has drawn nothing in its current frame, until the game's first shown frame (after rhi::BootDone). The game's
// own presents before BootDone are submitted but not shown (W_Present), so its black start-up frames never replace
// the boot screen.
void VulkanDevice::BootTick()
{
    if (!m_bBootActive || !m_pBoot || m_uiFrameDraws)
        return;  // also after BootDone: the engine loads its menu before its first shown frame
    int64_t iNow = NowTicks();
    if (m_iBootLast && TicksToMs(iNow - m_iBootLast) < 200.0)
        return;
    if (m_iBootGameShown && TicksToMs(iNow - m_iBootGameShown) < 250.0)
        return;  // an intro frame showed just now
    if (W_BootPresent())
    {
        int64_t iPrev = std::max(m_iBootLast, m_iBootGameShown);
        double fGap = TicksToMs(iNow - (iPrev ? iPrev : m_iBootStart));
        if (!m_uiBootFrames)
            Log("Vulkan: boot screen: first frame %.0f ms after the device", fGap);
        m_fBootLongestGap = std::max(m_fBootLongestGap, m_uiBootFrames ? fGap : 0.0);
        m_uiBootFrames++;
        m_iBootLast = NowTicks();
        BootShot();
        if (const char* p = getenv("VK_RHI_BOOT_TRACE"))  // the agent check: one line per boot frame
            if (*p == '1')
                Log("Vulkan: boot frame %u at %.0f ms: %s, shaders %u of %u", m_uiBootFrames,
                    TicksToMs(m_iBootLast - m_iBootStart), s_pStep.load(), g_aShadersBuilt.load(),
                    g_aShadersQueued.load());
    }
}

// The agent check's shots: the second boot frame (a step without a count) and the first with a shader count.
void VulkanDevice::BootShot()
{
    if (!m_pBootShot || m_pBoot->kBlob.empty())
        return;
    bool bCount = g_aShadersQueued.load() > g_aShadersBuilt.load();
    const char* pKind = nullptr;
    if (!m_bBootShotStep && !bCount && m_uiBootFrames >= 2)
        pKind = "step", m_bBootShotStep = true;
    else if (!m_bBootShotCount && bCount && g_aShadersBuilt.load() > 0)
        pKind = "count", m_bBootShotCount = true;
    if (!pKind)
        return;
    VkSurfaceObj* pSurf = static_cast<VkSurfaceObj*>(m_pBootShot);
    GpuImage& kImg = pSurf->m_pStorage->img;
    TexStorage* pFont = StorageOf(m_pBootFont);
    VkPipeline hPipe = OverlayPipeline(kImg.format, 1);
    if (!pFont || !hPipe)
        return;
    // The blob was built for the swapchain's size; the target has the window's size at start (the same unless the
    // window changed size since).
    VkCommandBuffer hCmd = MainCmd();
    Transition(hCmd, kImg, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    kImg.lastUse = kImg.lastMainUse = m_uiSerial;
    VkClearValue kClear = {};
    memcpy(kClear.color.float32, kBgClear, sizeof(kBgClear));
    DrawOverlayBlob(hCmd, m_pBoot->kBlob, pFont, pSurf->AttachmentView(), hPipe, kImg.width, kImg.height, &kClear);
    std::string kPath = m_kBootShotPrefix + "-" + pKind + ".png";
    int iW = 0, iH = 0;
    HRESULT hr = W_SaveSurfaceToFile(kPath.c_str(), m_pBootShot, nullptr, &iW, &iH);
    Log("Vulkan: boot shot %s: %s %dx%d", kPath.c_str(), SUCCEEDED(hr) ? "written" : "FAILED", iW, iH);
}

// A game frame shown during start-up (an intro movie frame): the boot screen waits; the gap since the last shown
// frame counts toward the longest gap.
void VulkanDevice::BootGameFrameShown()
{
    int64_t iNow = NowTicks();
    int64_t iPrev = std::max(m_iBootLast, m_iBootGameShown);
    if (iPrev)
        m_fBootLongestGap = std::max(m_fBootLongestGap, TicksToMs(iNow - iPrev));
    if (!m_uiBootGameFrames++)
        Log("Vulkan: boot screen: the game shows a start-up frame (intro) %.0f ms after the device",
            TicksToMs(iNow - m_iBootStart));
    m_iBootGameShown = iNow;
}

void VulkanDevice::EndBootScreen()
{
    if (!m_bBootActive)
        return;
    m_bBootActive = false;
    int64_t iPrev = std::max(m_iBootLast, m_iBootGameShown);
    double fSinceLast = iPrev ? TicksToMs(NowTicks() - iPrev) : 0.0;
    Log("Vulkan: boot screen ended by the game's first frame after BootDone (%u intro frames shown): %u boot frames "
        "over %.0f ms, longest gap "
        "%.0f ms, "
        "%.0f ms since the last",
        m_uiBootGameFrames, m_uiBootFrames, TicksToMs(NowTicks() - m_iBootStart),
        std::max(m_fBootLongestGap, fSinceLast), fSinceLast);
}

bool VulkanDevice::W_BootPresent()
{
    uint32_t w = 0, h = 0;
    if (!platform::GetWindowClientSize(m_hWnd, w, h) || !w || !h)
        return false;
    EndRendering();
    if (m_bSwapchainDirty || !m_hSwapchain || w != m_kSwapExtent.width || h != m_kSwapExtent.height)
    {
        vkDeviceWaitIdle(m_hDevice);
        CreateSwapchain();
    }
    if (!m_hSwapchain || !EnsureOverlayPass())
        return false;
    TexStorage* pFont = StorageOf(m_pBootFont);
    if (!pFont || !pFont->hasImage || !pFont->img.sampledView)
        return false;  // the font's upload has not run yet
    std::vector<uint8_t>& kBlob = m_pBoot->kBlob;
    if (!BuildBootFrame(m_kSwapExtent.width, m_kSwapExtent.height, kBlob))
        return false;
    VkPipeline hPipe = OverlayPipeline(m_eSwapFormat, 1);
    if (!hPipe)
        return false;
    uint32_t uiImage = 0;
    g_pWorkerStage = "acquire";
    VkResult r = vkAcquireNextImageKHR(m_hDevice, m_hSwapchain, UINT64_MAX, Frame().acquire, VK_NULL_HANDLE, &uiImage);
    g_pWorkerStage = "recording";
    if (r != VK_SUCCESS && r != VK_SUBOPTIMAL_KHR)
    {
        m_bSwapchainDirty = true;
        return false;
    }
    if (uiImage >= m_kSwapViews.size() || !m_kSwapViews[uiImage])
    {
        // The acquire semaphore is signalled: submit it away with an empty frame.
        m_bSubmittingFrame = true;
        Submit(false, VK_NULL_HANDLE);
        m_bSubmittingFrame = false;
        return false;
    }
    VkCommandBuffer hCmd = MainCmd();
    VkImage hSwap = m_kSwapImages[uiImage];
    RawBarrier(hCmd, hSwap, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    VkClearValue kClear = {};
    memcpy(kClear.color.float32, kBgClear, sizeof(kBgClear));
    DrawOverlayBlob(hCmd, kBlob, pFont, m_kSwapViews[uiImage], hPipe, m_kSwapExtent.width, m_kSwapExtent.height,
                    &kClear);
    RawBarrier(hCmd, hSwap, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
    VkSemaphore hPresentSem = m_kPresentSems[uiImage];
    m_bSubmittingFrame = true;
    Submit(true, hPresentSem);
    m_bSubmittingFrame = false;
    VkPresentInfoKHR kPresent = {VK_STRUCTURE_TYPE_PRESENT_INFO_KHR};
    kPresent.waitSemaphoreCount = 1;
    kPresent.pWaitSemaphores = &hPresentSem;
    kPresent.swapchainCount = 1;
    kPresent.pSwapchains = &m_hSwapchain;
    kPresent.pImageIndices = &uiImage;
    g_pWorkerStage = "present";
    r = vkQueuePresentKHR(m_hQueue, &kPresent);
    g_pWorkerStage = "recording";
    if (r == VK_ERROR_OUT_OF_DATE_KHR || r == VK_SUBOPTIMAL_KHR)
        m_bSwapchainDirty = true;
    return r == VK_SUCCESS || r == VK_SUBOPTIMAL_KHR;
}

}  // namespace vk
}  // namespace rhi
// NOLINTEND(bugprone-signed-bitwise)
