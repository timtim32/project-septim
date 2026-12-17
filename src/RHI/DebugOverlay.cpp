// In-game debug overlay: Dear ImGui driven by SDL events, drawn by the render backend at Present (see DebugOverlay.h).
#ifdef VIBLIVION_SDL

#include "RHI/DebugOverlay.h"
#include "DevTools/DevTools.h"
#include "RHI/RHI.h"
#include "Port/Platform.h"
#include "ThirdParty/imgui/imgui.h"
#include <SDL.h>

#include <cfloat>
#include <cmath>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

namespace overlay
{
namespace
{
struct Row
{
    enum Kind
    {
        INT,
        BOOL,
        TEXT,
        CHOICE,
        BUTTON,
        TOGGLE
    } eKind;
    const char* pLabel;
    int* pInt;
    bool* pBool;
    int iMin, iMax;
    const char* pFormat;
    const char* (*pfnText)();
    const char* const* ppNames;
    void (*pfnAction)(void*);
    void* pContext;
    bool bSameLine;
    bool (*pfnState)(void*);
    bool (*pfnActive)();   // SetDependency: the row has an effect only while this is true
    const char* pNeeds;
};
struct Section
{
    std::string kName;     // as registered, "Tab/Header" or "Header"
    std::string kTab;      // empty: the tab "Other"
    std::string kHeader;
    std::vector<Row> kRows;
};
struct Action
{
    void (*pfn)(void*);
    void* pContext;
};

std::recursive_mutex s_kLock;   // the intro movies pump and present from their own thread
std::vector<Section> s_kSections;
std::vector<std::string> s_kTabs;   // the declared tabs first (s_uiDeclaredTabs of them), then by first use
size_t s_uiDeclaredTabs = 0;
std::vector<Action> s_kPending;     // clicked buttons, for RunActions
const char kOtherTab[] = "Other";
ImGuiContext* s_pContext = nullptr;
rhi::Texture* s_pFont = nullptr;
rhi::Device* s_pFontDevice = nullptr;
float s_fFontScale = 0.0f;
bool s_bVisible = false;
bool s_bWasRelative = false;
int s_iWasCursor = SDL_DISABLE;
bool s_bStartedText = false;
UInt32 s_uiImageW = 1, s_uiImageH = 1;
Uint64 s_uiLastTicks = 0;
std::vector<uint8_t> s_kBlob;

size_t FindTab(const std::string& akName)
{
    for (size_t i = 0; i < s_kTabs.size(); i++)
        if (s_kTabs[i] == akName)
            return i;
    return s_kTabs.size();
}

Section& FindSection(const char* apName)
{
    for (Section& s : s_kSections)
        if (s.kName == apName)
            return s;
    s_kSections.push_back(Section());
    Section& s = s_kSections.back();
    s.kName = apName;
    const char* pSlash = strchr(apName, '/');
    if (pSlash)
    {
        s.kTab.assign(apName, pSlash - apName);
        s.kHeader = pSlash + 1;
        if (FindTab(s.kTab) == s_kTabs.size())
            s_kTabs.push_back(s.kTab);
    }
    else
        s.kHeader = apName;
    return s;
}

void EnsureContext()
{
    if (s_pContext)
        return;
    IMGUI_CHECKVERSION();
    s_pContext = ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;   // the window starts in the same place every time
    io.LogFilename = nullptr;
    io.BackendFlags |= ImGuiBackendFlags_RendererHasVtxOffset;
    ImGui::StyleColorsDark();
}

// The font for this image height: Dear ImGui's 13 pixel font at about 720 lines, rebuilt when the scale changes.
bool EnsureFont(rhi::Device* apDevice)
{
    float fScale = (float)s_uiImageH / 720.0f;
    fScale = fScale < 1.0f ? 1.0f : fScale > 4.0f ? 4.0f : fScale;
    fScale = (float)(int)(fScale * 4.0f + 0.5f) / 4.0f;
    if (s_pFont && s_pFontDevice == apDevice && s_fFontScale == fScale)
        return true;
    if (s_pFont)
        s_pFont->Release();
    s_pFont = nullptr;
    ImGuiIO& io = ImGui::GetIO();
    io.Fonts->Clear();
    ImFontConfig kConfig;
    kConfig.SizePixels = 13.0f * fScale;
    io.Fonts->AddFontDefault(&kConfig);
    unsigned char* pPixels = nullptr;
    int iW = 0, iH = 0;
    io.Fonts->GetTexDataAsAlpha8(&pPixels, &iW, &iH);
    rhi::Texture* pTex = nullptr;
    if (!pPixels || FAILED(apDevice->CreateTexture(iW, iH, 1, 0, D3DFMT_A8, D3DPOOL_MANAGED, &pTex, 0)) || !pTex)
        return false;
    D3DLOCKED_RECT kRect;
    if (FAILED(pTex->LockRect(0, &kRect, 0, 0)))
    {
        pTex->Release();
        return false;
    }
    for (int y = 0; y < iH; y++)
        memcpy((uint8_t*)kRect.pBits + (size_t)y * kRect.Pitch, pPixels + (size_t)y * iW, iW);
    pTex->UnlockRect(0);
    io.Fonts->SetTexID((ImTextureID)(intptr_t)1);
    s_pFont = pTex;
    s_pFontDevice = apDevice;
    ImGuiStyle kStyle;
    ImGui::StyleColorsDark(&kStyle);
    kStyle.ScaleAllSizes(fScale);
    kStyle.WindowRounding = 4.0f * fScale;
    kStyle.Colors[ImGuiCol_WindowBg].w = 0.85f;
    ImGui::GetStyle() = kStyle;
    s_fFontScale = fScale;
    return true;
}

void SetVisible(bool abVisible)
{
    if (abVisible == s_bVisible)
        return;
    s_bVisible = abVisible;
    if (abVisible)
    {
        s_bWasRelative = SDL_GetRelativeMouseMode() == SDL_TRUE;
        s_iWasCursor = SDL_ShowCursor(SDL_QUERY);
        SDL_SetRelativeMouseMode(SDL_FALSE);
        SDL_ShowCursor(SDL_ENABLE);
        s_bStartedText = !SDL_IsTextInputActive();
        if (s_bStartedText)
            SDL_StartTextInput();
        s_uiLastTicks = 0;
    }
    else
    {
        if (s_bStartedText)
            SDL_StopTextInput();
        SDL_ShowCursor(s_iWasCursor);
        SDL_SetRelativeMouseMode(s_bWasRelative ? SDL_TRUE : SDL_FALSE);
        if (s_pContext)
        {
            ImGuiIO& io = ImGui::GetIO();
            io.ClearInputKeys();
            io.AddMousePosEvent(-FLT_MAX, -FLT_MAX);
        }
    }
}

ImGuiKey MapKey(SDL_Keycode aeKey)
{
    switch (aeKey)
    {
    case SDLK_TAB: return ImGuiKey_Tab;
    case SDLK_LEFT: return ImGuiKey_LeftArrow;
    case SDLK_RIGHT: return ImGuiKey_RightArrow;
    case SDLK_UP: return ImGuiKey_UpArrow;
    case SDLK_DOWN: return ImGuiKey_DownArrow;
    case SDLK_HOME: return ImGuiKey_Home;
    case SDLK_END: return ImGuiKey_End;
    case SDLK_DELETE: return ImGuiKey_Delete;
    case SDLK_BACKSPACE: return ImGuiKey_Backspace;
    case SDLK_RETURN: return ImGuiKey_Enter;
    case SDLK_KP_ENTER: return ImGuiKey_KeypadEnter;
    case SDLK_ESCAPE: return ImGuiKey_Escape;
    case SDLK_SPACE: return ImGuiKey_Space;
    case SDLK_a: return ImGuiKey_A;
    case SDLK_c: return ImGuiKey_C;
    case SDLK_v: return ImGuiKey_V;
    case SDLK_x: return ImGuiKey_X;
    case SDLK_z: return ImGuiKey_Z;
    case SDLK_LCTRL: return ImGuiKey_LeftCtrl;
    case SDLK_RCTRL: return ImGuiKey_RightCtrl;
    case SDLK_LSHIFT: return ImGuiKey_LeftShift;
    case SDLK_RSHIFT: return ImGuiKey_RightShift;
    case SDLK_LALT: return ImGuiKey_LeftAlt;
    case SDLK_RALT: return ImGuiKey_RightAlt;
    case SDLK_LGUI: return ImGuiKey_LeftSuper;
    case SDLK_RGUI: return ImGuiKey_RightSuper;
    default: return ImGuiKey_None;
    }
}

bool IsToggle(const SDL_KeyboardEvent& akKey)
{
    if (akKey.keysym.sym == SDLK_F10)
        return true;
    return akKey.keysym.sym == SDLK_d && (akKey.keysym.mod & (KMOD_GUI | KMOD_CTRL));
}

void MousePos(SInt32 aiX, SInt32 aiY)
{
    float fX = 0.0f, fY = 0.0f;
    port::WindowToImage(aiX, aiY, s_uiImageW, s_uiImageH, fX, fY);
    ImGui::GetIO().AddMousePosEvent(fX * s_uiImageW, fY * s_uiImageH);
}

const void* RowValue(const Row& r) { return r.pInt ? (const void*)r.pInt : (const void*)r.pBool; }

bool (*s_pfnForced)(const void*);   // SetForced: values a master switch holds (Original Oblivion)
const char* s_pForcedNeeds = "";
char s_acForcedOff[64];             // "<name> off", what such a row needs

bool RowForced(const Row& r) { return s_pfnForced && (r.pInt || r.pBool) && s_pfnForced(RowValue(r)); }
bool RowActive(const Row& r) { return !RowForced(r) && (!r.pfnActive || r.pfnActive()); }
const char* RowNeeds(const Row& r) { return RowForced(r) ? s_acForcedOff : (r.pNeeds ? r.pNeeds : ""); }

Row* FindRow(const void* apValue)
{
    for (Section& s : s_kSections)
        for (Row& r : s.kRows)
            if ((r.pInt || r.pBool) && RowValue(r) == apValue)
                return &r;
    return nullptr;
}

void BuildRows(Section& s)
{
    ImGui::PushID(s.kName.c_str());
    int iRow = 0;
    for (Row& r : s.kRows)
    {
        ImGui::PushID(iRow++);
        // An inactive row looks disabled but stays editable (BeginDisabled would block it), so the value is ready when
        // its dependency comes on.
        bool bInactive = !RowActive(r);
        if (bInactive)
            ImGui::PushStyleVar(ImGuiStyleVar_Alpha, ImGui::GetStyle().Alpha * ImGui::GetStyle().DisabledAlpha);
        switch (r.eKind)
        {
            case Row::INT:
                ImGui::SliderInt(r.pLabel, r.pInt, r.iMin, r.iMax, r.pFormat, ImGuiSliderFlags_AlwaysClamp);
                break;
            case Row::BOOL: ImGui::Checkbox(r.pLabel, r.pBool); break;
            case Row::TEXT: ImGui::TextUnformatted(r.pfnText ? r.pfnText() : ""); break;
            case Row::CHOICE: ImGui::Combo(r.pLabel, r.pInt, r.ppNames, r.iMax); break;
            case Row::BUTTON:
                if (r.bSameLine && iRow > 1)
                    ImGui::SameLine();
                if (ImGui::Button(r.pLabel))
                    s_kPending.push_back(Action{r.pfnAction, r.pContext});
                break;
            case Row::TOGGLE:
            {
                if (r.bSameLine && iRow > 1)
                    ImGui::SameLine();
                bool bOn = r.pfnState && r.pfnState(r.pContext);
                if (ImGui::Checkbox(r.pLabel, &bOn))
                    s_kPending.push_back(Action{r.pfnAction, r.pContext});
                break;
            }
        }
        if (bInactive)
        {
            ImGui::SameLine();
            if (RowForced(r))
                ImGui::Text("(%s on)", s_pForcedNeeds);
            else
                ImGui::Text("(needs %s)", r.pNeeds ? r.pNeeds : "?");
            ImGui::PopStyleVar();
        }
        ImGui::PopID();
    }
    ImGui::PopID();
}

// The sections of one tab (akTab empty: those without a tab) in a region that scrolls when they are taller than the
// space left in the panel (akMax), so the frame rate and the tab bar stay in view.
void BuildTab(const std::string& akTab, float afMinWidth, const ImVec2& akMax)
{
    float fLeft = akMax.y - ImGui::GetCursorPosY() - ImGui::GetStyle().WindowPadding.y;
    float fMinHeight = ImGui::GetFrameHeightWithSpacing() * 3.0f;
    if (fLeft < fMinHeight)
        fLeft = fMinHeight;
    float fMaxWidth = akMax.x - 2.0f * ImGui::GetStyle().WindowPadding.x;
    if (afMinWidth > fMaxWidth)
        afMinWidth = fMaxWidth;
    ImGui::SetNextWindowSizeConstraints(ImVec2(afMinWidth, 0.0f), ImVec2(fMaxWidth, fLeft));
    if (ImGui::BeginChild("body", ImVec2(0.0f, 0.0f), ImGuiChildFlags_AutoResizeX | ImGuiChildFlags_AutoResizeY))
    {
        for (Section& s : s_kSections)
            if (s.kTab == akTab && ImGui::CollapsingHeader(s.kHeader.c_str(), ImGuiTreeNodeFlags_DefaultOpen))
                BuildRows(s);
    }
    ImGui::EndChild();
}

bool TabHasSections(const std::string& akTab)
{
    for (const Section& s : s_kSections)
        if (s.kTab == akTab)
            return true;
    return false;
}

void BuildPanel()
{
    ImGuiIO& io = ImGui::GetIO();
    // The panel stays inside the window: its size is capped here, its position is clamped after Begin.
    float fMargin = 20.0f * s_fFontScale;
    ImVec2 kMax(io.DisplaySize.x - 2.0f * fMargin, io.DisplaySize.y - 2.0f * fMargin);
    if (kMax.x < 1.0f || kMax.y < 1.0f)
    {
        fMargin = 0.0f;
        kMax = io.DisplaySize;
    }
    ImGui::SetNextWindowPos(ImVec2(fMargin, fMargin), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSizeConstraints(ImVec2(0.0f, 0.0f), kMax);
    if (ImGui::Begin("viblivion debug  (F10 / Cmd+D)", nullptr,
                     ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoScrollbar |
                         ImGuiWindowFlags_NoScrollWithMouse))
    {
        ImVec2 kPos = ImGui::GetWindowPos(), kSize = ImGui::GetWindowSize();
        ImVec2 kClamped(fmaxf(fMargin, fminf(kPos.x, io.DisplaySize.x - fMargin - kSize.x)),
                        fmaxf(fMargin, fminf(kPos.y, io.DisplaySize.y - fMargin - kSize.y)));
        if (kClamped.x != kPos.x || kClamped.y != kPos.y)
            ImGui::SetWindowPos(kClamped);
        ImGui::Text("%.1f fps  (%.2f ms)", io.Framerate, io.Framerate > 0.0f ? 1000.0f / io.Framerate : 0.0f);
        ImGui::TextDisabled("Ctrl+click a slider to type a value");
        float fMinWidth = 360.0f * s_fFontScale;
        if (ImGui::BeginTabBar("tabs", ImGuiTabBarFlags_FittingPolicyScroll))
        {
            for (const std::string& kTab : s_kTabs)
            {
                if (!TabHasSections(kTab) || !ImGui::BeginTabItem(kTab.c_str()))
                    continue;
                BuildTab(kTab, fMinWidth, kMax);
                ImGui::EndTabItem();
            }
            if (TabHasSections(std::string()) && ImGui::BeginTabItem(kOtherTab))
            {
                BuildTab(std::string(), fMinWidth, kMax);
                ImGui::EndTabItem();
            }
            ImGui::EndTabBar();
        }
    }
    ImGui::End();
}

// ImDrawData as the backend's OverlayFrame blob, all lists merged into one vertex and one index array.
bool PackFrame(const ImDrawData* apData)
{
    UInt32 uiCmds = 0;
    for (int n = 0; n < apData->CmdListsCount; n++)
        uiCmds += (UInt32)apData->CmdLists[n]->CmdBuffer.Size;
    if (!uiCmds || !apData->TotalVtxCount || !apData->TotalIdxCount)
        return false;
    static_assert(sizeof(ImDrawVert) == sizeof(rhi::OverlayVertex), "ImDrawVert layout");
    static_assert(sizeof(ImDrawIdx) == 2, "16-bit ImDrawIdx");
    rhi::OverlayFrame kHead = {uiCmds, (UInt32)apData->TotalVtxCount, (UInt32)apData->TotalIdxCount};
    size_t uiCmdBytes = uiCmds * sizeof(rhi::OverlayCommand);
    size_t uiVtxBytes = kHead.vertexCount * sizeof(ImDrawVert);
    size_t uiIdxBytes = kHead.indexCount * sizeof(ImDrawIdx);
    s_kBlob.resize(sizeof(kHead) + uiCmdBytes + uiVtxBytes + uiIdxBytes);
    uint8_t* p = s_kBlob.data();
    memcpy(p, &kHead, sizeof(kHead));
    rhi::OverlayCommand* pCmd = (rhi::OverlayCommand*)(p + sizeof(kHead));
    uint8_t* pVtx = p + sizeof(kHead) + uiCmdBytes;
    uint8_t* pIdx = pVtx + uiVtxBytes;
    UInt32 uiVtxBase = 0, uiIdxBase = 0;
    for (int n = 0; n < apData->CmdListsCount; n++)
    {
        const ImDrawList* pList = apData->CmdLists[n];
        memcpy(pVtx + (size_t)uiVtxBase * sizeof(ImDrawVert), pList->VtxBuffer.Data, pList->VtxBuffer.Size * sizeof(ImDrawVert));
        memcpy(pIdx + (size_t)uiIdxBase * sizeof(ImDrawIdx), pList->IdxBuffer.Data, pList->IdxBuffer.Size * sizeof(ImDrawIdx));
        for (const ImDrawCmd& c : pList->CmdBuffer)
        {
            rhi::OverlayCommand& o = *pCmd++;
            if (c.UserCallback)
            {
                memset(&o, 0, sizeof(o));   // skipped by the backend (no indices)
                continue;
            }
            o.clip[0] = c.ClipRect.x - apData->DisplayPos.x;
            o.clip[1] = c.ClipRect.y - apData->DisplayPos.y;
            o.clip[2] = c.ClipRect.z - apData->DisplayPos.x;
            o.clip[3] = c.ClipRect.w - apData->DisplayPos.y;
            o.indexOffset = uiIdxBase + c.IdxOffset;
            o.indexCount = c.ElemCount;
            o.vertexOffset = uiVtxBase + c.VtxOffset;
        }
        uiVtxBase += (UInt32)pList->VtxBuffer.Size;
        uiIdxBase += (UInt32)pList->IdxBuffer.Size;
    }
    return true;
}
}  // namespace

bool HandleEvent(const SDL_Event& e)
{
    std::lock_guard<std::recursive_mutex> kLock(s_kLock);
    // Shift+F10: an issue report bundle (src/DevTools/Report.cpp; nothing without VIBLIVION_DEV_TOOLS).
    if (e.type == SDL_KEYDOWN && !e.key.repeat && e.key.keysym.sym == SDLK_F10 && (e.key.keysym.mod & KMOD_SHIFT))
    {
        devtools::RequestReport();
        return true;
    }
    if (e.type == SDL_KEYDOWN && !e.key.repeat && IsToggle(e.key))
    {
        EnsureContext();
        SetVisible(!s_bVisible);
        return true;
    }
    if (e.type == SDL_KEYUP && IsToggle(e.key))
        return true;
    if (!s_bVisible || !s_pContext)
        return false;
    ImGuiIO& io = ImGui::GetIO();
    switch (e.type)
    {
    case SDL_MOUSEMOTION:
        MousePos(e.motion.x, e.motion.y);
        return true;
    case SDL_MOUSEBUTTONDOWN:
    case SDL_MOUSEBUTTONUP:
    {
        int iButton = e.button.button == SDL_BUTTON_LEFT ? 0 : e.button.button == SDL_BUTTON_RIGHT ? 1
                    : e.button.button == SDL_BUTTON_MIDDLE ? 2 : -1;
        MousePos(e.button.x, e.button.y);
        if (iButton >= 0)
            io.AddMouseButtonEvent(iButton, e.type == SDL_MOUSEBUTTONDOWN);
        return true;
    }
    case SDL_MOUSEWHEEL:
        io.AddMouseWheelEvent((float)e.wheel.x, (float)e.wheel.y);
        return true;
    case SDL_TEXTINPUT:
        io.AddInputCharactersUTF8(e.text.text);
        return true;
    case SDL_KEYDOWN:
    case SDL_KEYUP:
    {
        bool bDown = e.type == SDL_KEYDOWN;
        if (bDown && e.key.keysym.sym == SDLK_ESCAPE && !io.WantTextInput)
        {
            SetVisible(false);
            return true;
        }
        SDL_Keymod eMod = (SDL_Keymod)e.key.keysym.mod;
        io.AddKeyEvent(ImGuiMod_Ctrl, (eMod & KMOD_CTRL) != 0);
        io.AddKeyEvent(ImGuiMod_Shift, (eMod & KMOD_SHIFT) != 0);
        io.AddKeyEvent(ImGuiMod_Alt, (eMod & KMOD_ALT) != 0);
        io.AddKeyEvent(ImGuiMod_Super, (eMod & KMOD_GUI) != 0);
        ImGuiKey eKey = MapKey(e.key.keysym.sym);
        if (eKey != ImGuiKey_None)
            io.AddKeyEvent(eKey, bDown);
        return true;
    }
    default:
        return false;
    }
}

bool WantsInput()
{
    return s_bVisible;
}

// The vibctl status line (src/DevTools): one line at the bottom left, also with the panel closed. Drawn with the
// overlay, after the screenshot capture point, so shots never hold it.
void DrawStatusLine(const char* apText)
{
    ImDrawList* pList = ImGui::GetForegroundDrawList();
    ImVec2 kSize = ImGui::CalcTextSize(apText);
    float fPad = 6.0f * (s_fFontScale > 0.0f ? s_fFontScale : 1.0f);
    ImVec2 kPos(fPad * 2.0f, (float)s_uiImageH - kSize.y - fPad * 3.0f);
    pList->AddRectFilled(ImVec2(kPos.x - fPad, kPos.y - fPad), ImVec2(kPos.x + kSize.x + fPad, kPos.y + kSize.y + fPad),
                         IM_COL32(0, 0, 0, 170), fPad);
    pList->AddText(kPos, IM_COL32(255, 230, 140, 255), apText);
}

void Frame(rhi::Device* apDevice)
{
    const char* pStatus = devtools::StatusText();
    if ((!s_bVisible && !pStatus) || !apDevice)
        return;
    std::lock_guard<std::recursive_mutex> kLock(s_kLock);
    if (!s_bVisible && !pStatus)
        return;
    EnsureContext();
    if (!s_pContext)
        return;
    rhi::Surface* pBack = nullptr;
    D3DSURFACE_DESC kDesc = {};
    if (FAILED(apDevice->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &pBack)) || !pBack)
        return;
    pBack->GetDesc(&kDesc);
    pBack->Release();
    if (!kDesc.Width || !kDesc.Height)
        return;
    s_uiImageW = kDesc.Width;
    s_uiImageH = kDesc.Height;
    if (!EnsureFont(apDevice))
        return;
    ImGuiIO& io = ImGui::GetIO();
    io.DisplaySize = ImVec2((float)s_uiImageW, (float)s_uiImageH);
    Uint64 uiNow = SDL_GetPerformanceCounter();
    io.DeltaTime = s_uiLastTicks ? (float)((double)(uiNow - s_uiLastTicks) / (double)SDL_GetPerformanceFrequency()) : 1.0f / 60.0f;
    if (io.DeltaTime <= 0.0f)
        io.DeltaTime = 1.0f / 1000.0f;
    s_uiLastTicks = uiNow;
    ImGui::NewFrame();
    if (s_bVisible)
        BuildPanel();
    if (pStatus)
        DrawStatusLine(pStatus);
    ImGui::Render();
    if (PackFrame(ImGui::GetDrawData()))
        apDevice->DrawOverlay(s_pFont, s_kBlob.data(), (UINT)s_kBlob.size());
}

void AddInt(const char* apSection, const char* apLabel, int* apValue, int aiMin, int aiMax, const char* apFormat)
{
    std::lock_guard<std::recursive_mutex> kLock(s_kLock);
    Row r = {Row::INT, apLabel, apValue, nullptr, aiMin, aiMax, apFormat, nullptr, nullptr};
    FindSection(apSection).kRows.push_back(r);
}

void AddBool(const char* apSection, const char* apLabel, bool* apValue)
{
    std::lock_guard<std::recursive_mutex> kLock(s_kLock);
    Row r = {Row::BOOL, apLabel, nullptr, apValue, 0, 0, nullptr, nullptr, nullptr};
    FindSection(apSection).kRows.push_back(r);
}

void AddChoice(const char* apSection, const char* apLabel, int* apValue, const char* const* apNames, int aiCount)
{
    std::lock_guard<std::recursive_mutex> kLock(s_kLock);
    Row r = {Row::CHOICE, apLabel, apValue, nullptr, 0, aiCount, nullptr, nullptr, apNames};
    FindSection(apSection).kRows.push_back(r);
}

void AddText(const char* apSection, const char* (*apfnText)())
{
    std::lock_guard<std::recursive_mutex> kLock(s_kLock);
    Row r = {Row::TEXT, "", nullptr, nullptr, 0, 0, nullptr, apfnText, nullptr};
    FindSection(apSection).kRows.push_back(r);
}

void AddButton(const char* apSection, const char* apLabel, void (*apfnAction)(void*), void* apContext, bool abSameLine)
{
    std::lock_guard<std::recursive_mutex> kLock(s_kLock);
    Row r = {Row::BUTTON, apLabel, nullptr, nullptr,    0,         0,
             nullptr,     nullptr, nullptr, apfnAction, apContext, abSameLine};
    FindSection(apSection).kRows.push_back(r);
}

void AddToggle(const char* apSection, const char* apLabel, bool (*apfnState)(void*), void (*apfnAction)(void*),
               void* apContext, bool abSameLine)
{
    std::lock_guard<std::recursive_mutex> kLock(s_kLock);
    Row r = {Row::TOGGLE, apLabel, nullptr,    nullptr,   0,          0,        nullptr,
             nullptr,     nullptr, apfnAction, apContext, abSameLine, apfnState};
    FindSection(apSection).kRows.push_back(r);
}

void AddTab(const char* apName)
{
    std::lock_guard<std::recursive_mutex> kLock(s_kLock);
    std::string kName(apName);
    size_t i = FindTab(kName);
    if (i < s_uiDeclaredTabs)
        return;
    if (i < s_kTabs.size())
        s_kTabs.erase(s_kTabs.begin() + i);
    s_kTabs.insert(s_kTabs.begin() + s_uiDeclaredTabs++, kName);
}

void Show(bool abVisible)
{
    std::lock_guard<std::recursive_mutex> kLock(s_kLock);
    EnsureContext();
    if (s_bVisible != abVisible)
        SetVisible(abVisible);
}

bool IsBound(const void* apValue)
{
    std::lock_guard<std::recursive_mutex> kLock(s_kLock);
    return FindRow(apValue) != nullptr;
}

void SetDependency(const void* apValue, bool (*apfnActive)(), const char* apNeeds)
{
    std::lock_guard<std::recursive_mutex> kLock(s_kLock);
    if (Row* p = FindRow(apValue))
    {
        p->pfnActive = apfnActive;
        p->pNeeds = apNeeds;
    }
}

bool IsActive(const void* apValue, const char** appNeeds)
{
    std::lock_guard<std::recursive_mutex> kLock(s_kLock);
    const Row* p = FindRow(apValue);
    if (!p || RowActive(*p))
        return true;
    if (appNeeds)
        *appNeeds = RowNeeds(*p);
    return false;
}

void SetForced(bool (*apfnForced)(const void*), const char* apName)
{
    std::lock_guard<std::recursive_mutex> kLock(s_kLock);
    s_pfnForced = apfnForced;
    s_pForcedNeeds = apName;
    snprintf(s_acForcedOff, sizeof(s_acForcedOff), "%s off", apName);
}

void ForEachRow(void (*apfnRow)(const RowInfo& akRow, void* apContext), void* apContext)
{
    std::lock_guard<std::recursive_mutex> kLock(s_kLock);
    auto Sections = [&](const std::string& akTab) {
        for (const Section& s : s_kSections)
        {
            if (s.kTab != akTab)
                continue;
            for (const Row& r : s.kRows)
            {
                RowInfo k = {};
                if (r.eKind == Row::INT)
                    k.eKind = RowInfo::INT, k.iMin = r.iMin, k.iMax = r.iMax;
                else if (r.eKind == Row::BOOL)
                    k.eKind = RowInfo::BOOL, k.iMax = 1;
                else if (r.eKind == Row::CHOICE)
                    k.eKind = RowInfo::CHOICE, k.iMax = r.iMax - 1, k.ppNames = r.ppNames;
                else
                    continue;
                k.pSection = s.kName.c_str();
                k.pLabel = r.pLabel;
                k.pValue = RowValue(r);
                k.bActive = RowActive(r);
                k.pNeeds = k.bActive ? nullptr : RowNeeds(r);
                apfnRow(k, apContext);
            }
        }
    };
    for (const std::string& kTab : s_kTabs)
        Sections(kTab);
    Sections(std::string());
}

void RunActions()
{
    std::vector<Action> kActions;
    {
        std::lock_guard<std::recursive_mutex> kLock(s_kLock);
        if (s_kPending.empty())
            return;
        kActions.swap(s_kPending);
    }
    for (const Action& a : kActions)
        if (a.pfn)
            a.pfn(a.pContext);
}
}  // namespace overlay

#else   // no SDL: no overlay

#include "RHI/DebugOverlay.h"

namespace overlay
{
bool HandleEvent(const SDL_Event&) { return false; }
bool WantsInput() { return false; }
void Frame(rhi::Device*) {}
void AddInt(const char*, const char*, int*, int, int, const char*) {}
void AddBool(const char*, const char*, bool*) {}
void AddChoice(const char*, const char*, int*, const char* const*, int) {}
void AddText(const char*, const char* (*)()) {}
void AddButton(const char*, const char*, void (*)(void*), void*, bool) {}
void AddToggle(const char*, const char*, bool (*)(void*), void (*)(void*), void*, bool) {}
void AddTab(const char*) {}
void RunActions() {}
bool IsBound(const void*) { return false; }
void SetDependency(const void*, bool (*)(), const char*) {}
bool IsActive(const void*, const char**) { return true; }
void SetForced(bool (*)(const void*), const char*) {}
void ForEachRow(void (*)(const RowInfo&, void*), void*) {}
void Show(bool) {}
}

#endif
