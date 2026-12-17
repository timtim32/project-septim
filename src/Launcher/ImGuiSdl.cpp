// See ImGuiSdl.h.
#include "Launcher/ImGuiSdl.h"
#include "imgui.h"
#include <vector>

// NOLINTBEGIN(bugprone-signed-bitwise): ImGui's IM_COL32 and its and SDL's flag enums are signed ints by design.

namespace launcher
{
namespace
{
SDL_Window* s_pWindow;
SDL_Renderer* s_pRenderer;
SDL_Texture* s_pFont;
std::vector<SDL_Texture*> s_kTextures;
SDL_GameController* s_pPad;
Uint64 s_uiLast;

ImGuiKey KeyOf(SDL_Keycode k)
{
    switch (k)
    {
        case SDLK_TAB: return ImGuiKey_Tab;
        case SDLK_LEFT: return ImGuiKey_LeftArrow;
        case SDLK_RIGHT: return ImGuiKey_RightArrow;
        case SDLK_UP: return ImGuiKey_UpArrow;
        case SDLK_DOWN: return ImGuiKey_DownArrow;
        case SDLK_PAGEUP: return ImGuiKey_PageUp;
        case SDLK_PAGEDOWN: return ImGuiKey_PageDown;
        case SDLK_HOME: return ImGuiKey_Home;
        case SDLK_END: return ImGuiKey_End;
        case SDLK_DELETE: return ImGuiKey_Delete;
        case SDLK_BACKSPACE: return ImGuiKey_Backspace;
        case SDLK_SPACE: return ImGuiKey_Space;
        case SDLK_RETURN: return ImGuiKey_Enter;
        case SDLK_KP_ENTER: return ImGuiKey_KeypadEnter;
        case SDLK_ESCAPE: return ImGuiKey_Escape;
        case SDLK_LSHIFT: return ImGuiKey_LeftShift;
        case SDLK_RSHIFT: return ImGuiKey_RightShift;
        case SDLK_LCTRL: return ImGuiKey_LeftCtrl;
        case SDLK_RCTRL: return ImGuiKey_RightCtrl;
        case SDLK_LGUI: return ImGuiKey_LeftSuper;
        case SDLK_RGUI: return ImGuiKey_RightSuper;
        case SDLK_LALT: return ImGuiKey_LeftAlt;
        case SDLK_RALT: return ImGuiKey_RightAlt;
        case SDLK_a: return ImGuiKey_A;
        case SDLK_c: return ImGuiKey_C;
        case SDLK_v: return ImGuiKey_V;
        case SDLK_x: return ImGuiKey_X;
        case SDLK_z: return ImGuiKey_Z;
        default: return ImGuiKey_None;
    }
}

void OpenPad()
{
    for (int i = 0; !s_pPad && i < SDL_NumJoysticks(); i++)
        if (SDL_IsGameController(i))
            s_pPad = SDL_GameControllerOpen(i);
}

void PollPad(ImGuiIO& io)
{
    if (!s_pPad)
        return;
    io.BackendFlags |= ImGuiBackendFlags_HasGamepad;
    struct
    {
        ImGuiKey eKey;
        SDL_GameControllerButton eButton;
    } kaMap[] = {
        {ImGuiKey_GamepadStart, SDL_CONTROLLER_BUTTON_START},
        {ImGuiKey_GamepadBack, SDL_CONTROLLER_BUTTON_BACK},
        {ImGuiKey_GamepadFaceDown, SDL_CONTROLLER_BUTTON_A},
        {ImGuiKey_GamepadFaceRight, SDL_CONTROLLER_BUTTON_B},
        {ImGuiKey_GamepadFaceLeft, SDL_CONTROLLER_BUTTON_X},
        {ImGuiKey_GamepadFaceUp, SDL_CONTROLLER_BUTTON_Y},
        {ImGuiKey_GamepadDpadLeft, SDL_CONTROLLER_BUTTON_DPAD_LEFT},
        {ImGuiKey_GamepadDpadRight, SDL_CONTROLLER_BUTTON_DPAD_RIGHT},
        {ImGuiKey_GamepadDpadUp, SDL_CONTROLLER_BUTTON_DPAD_UP},
        {ImGuiKey_GamepadDpadDown, SDL_CONTROLLER_BUTTON_DPAD_DOWN},
        {ImGuiKey_GamepadL1, SDL_CONTROLLER_BUTTON_LEFTSHOULDER},
        {ImGuiKey_GamepadR1, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER},
    };
    for (const auto& m : kaMap)
        io.AddKeyEvent(m.eKey, SDL_GameControllerGetButton(s_pPad, m.eButton) != 0);
    float fY = SDL_GameControllerGetAxis(s_pPad, SDL_CONTROLLER_AXIS_LEFTY) / 32767.0f;
    io.AddKeyAnalogEvent(ImGuiKey_GamepadLStickUp, fY < -0.5f, fY < -0.5f ? -fY : 0.0f);
    io.AddKeyAnalogEvent(ImGuiKey_GamepadLStickDown, fY > 0.5f, fY > 0.5f ? fY : 0.0f);
}
}  // namespace

bool ImGuiSdlInit(SDL_Window* apWindow, SDL_Renderer* apRenderer)
{
    s_pWindow = apWindow;
    s_pRenderer = apRenderer;
    ImGuiIO& io = ImGui::GetIO();
    io.BackendPlatformName = io.BackendRendererName = "launcher_sdl";
    io.BackendFlags |= ImGuiBackendFlags_RendererHasVtxOffset;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard | ImGuiConfigFlags_NavEnableGamepad;
    io.IniFilename = 0;
    io.LogFilename = 0;
    OpenPad();
    s_uiLast = SDL_GetPerformanceCounter();
    return true;
}

void ImGuiSdlRebuildFonts()
{
    ImGuiIO& io = ImGui::GetIO();
    unsigned char* pPixels;
    int iW, iH;
    io.Fonts->GetTexDataAsRGBA32(&pPixels, &iW, &iH);
    if (s_pFont)
        SDL_DestroyTexture(s_pFont);
    s_pFont = SDL_CreateTexture(s_pRenderer, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STATIC, iW, iH);
    SDL_UpdateTexture(s_pFont, 0, pPixels, iW * 4);
    SDL_SetTextureBlendMode(s_pFont, SDL_BLENDMODE_BLEND);
    SDL_SetTextureScaleMode(s_pFont, SDL_ScaleModeLinear);
    io.Fonts->SetTexID((ImTextureID)(intptr_t)s_pFont);
}

void* ImGuiSdlTexture(const unsigned char* apRGBA, int aiW, int aiH)
{
    SDL_Texture* p = SDL_CreateTexture(s_pRenderer, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STATIC, aiW, aiH);
    SDL_UpdateTexture(p, 0, apRGBA, aiW * 4);
    SDL_SetTextureBlendMode(p, SDL_BLENDMODE_BLEND);
    SDL_SetTextureScaleMode(p, SDL_ScaleModeLinear);
    s_kTextures.push_back(p);
    return p;
}

void ImGuiSdlShutdown()
{
    for (SDL_Texture* p : s_kTextures)
        SDL_DestroyTexture(p);
    s_kTextures.clear();
    if (s_pFont)
        SDL_DestroyTexture(s_pFont);
    s_pFont = 0;
    if (s_pPad)
        SDL_GameControllerClose(s_pPad);
    s_pPad = 0;
}

void ImGuiSdlProcessEvent(const SDL_Event& e)
{
    ImGuiIO& io = ImGui::GetIO();
    switch (e.type)
    {
        case SDL_MOUSEMOTION: io.AddMousePosEvent((float)e.motion.x, (float)e.motion.y); break;
        case SDL_MOUSEBUTTONDOWN:
        case SDL_MOUSEBUTTONUP:
            if (e.button.button >= 1 && e.button.button <= 3)
                io.AddMouseButtonEvent(e.button.button == 1   ? 0
                                       : e.button.button == 3 ? 1
                                                              : 2,
                                       e.type == SDL_MOUSEBUTTONDOWN);
            break;
        case SDL_MOUSEWHEEL: io.AddMouseWheelEvent((float)e.wheel.x, (float)e.wheel.y); break;
        case SDL_TEXTINPUT: io.AddInputCharactersUTF8(e.text.text); break;
        case SDL_KEYDOWN:
        case SDL_KEYUP:
        {
            SDL_Keymod m = (SDL_Keymod)e.key.keysym.mod;
            io.AddKeyEvent(ImGuiMod_Ctrl, (m & KMOD_CTRL) != 0);
            io.AddKeyEvent(ImGuiMod_Shift, (m & KMOD_SHIFT) != 0);
            io.AddKeyEvent(ImGuiMod_Alt, (m & KMOD_ALT) != 0);
            io.AddKeyEvent(ImGuiMod_Super, (m & KMOD_GUI) != 0);
            ImGuiKey k = KeyOf(e.key.keysym.sym);
            if (k != ImGuiKey_None)
                io.AddKeyEvent(k, e.type == SDL_KEYDOWN);
            break;
        }
        case SDL_CONTROLLERDEVICEADDED: OpenPad(); break;
        case SDL_WINDOWEVENT:
            if (e.window.event == SDL_WINDOWEVENT_FOCUS_LOST)
                io.AddFocusEvent(false);
            else if (e.window.event == SDL_WINDOWEVENT_FOCUS_GAINED)
                io.AddFocusEvent(true);
            break;
        default: break;
    }
}

void ImGuiSdlNewFrame()
{
    ImGuiIO& io = ImGui::GetIO();
    int iW, iH, iPW, iPH;
    SDL_GetWindowSize(s_pWindow, &iW, &iH);
    SDL_GetRendererOutputSize(s_pRenderer, &iPW, &iPH);
    io.DisplaySize = ImVec2((float)iW, (float)iH);
    io.DisplayFramebufferScale = ImVec2(iW ? (float)iPW / iW : 1.0f, iH ? (float)iPH / iH : 1.0f);
    Uint64 uiNow = SDL_GetPerformanceCounter();
    io.DeltaTime = (float)((double)(uiNow - s_uiLast) / SDL_GetPerformanceFrequency());
    if (io.DeltaTime <= 0.0f)
        io.DeltaTime = 1.0f / 60.0f;
    s_uiLast = uiNow;
    PollPad(io);
}

void ImGuiSdlRender(ImDrawData* d)
{
    float fSX = d->FramebufferScale.x, fSY = d->FramebufferScale.y;
    SDL_RenderSetScale(s_pRenderer, fSX, fSY);
    for (int n = 0; n < d->CmdListsCount; n++)
    {
        const ImDrawList* l = d->CmdLists[n];
        const ImDrawVert* v = l->VtxBuffer.Data;
        const ImDrawIdx* ix = l->IdxBuffer.Data;
        for (const ImDrawCmd& c : l->CmdBuffer)
        {
            if (c.UserCallback)
            {
                c.UserCallback(l, &c);
                continue;
            }
            SDL_Rect r = {(int)(c.ClipRect.x - d->DisplayPos.x), (int)(c.ClipRect.y - d->DisplayPos.y),
                          (int)(c.ClipRect.z - c.ClipRect.x), (int)(c.ClipRect.w - c.ClipRect.y)};
            if (r.w <= 0 || r.h <= 0)
                continue;
            SDL_RenderSetClipRect(s_pRenderer, &r);
            const ImDrawVert* pV = v + c.VtxOffset;
            SDL_RenderGeometryRaw(s_pRenderer, (SDL_Texture*)(intptr_t)c.GetTexID(), (const float*)&pV->pos,
                                  sizeof(ImDrawVert), (const SDL_Color*)&pV->col, sizeof(ImDrawVert),
                                  (const float*)&pV->uv, sizeof(ImDrawVert), l->VtxBuffer.Size - (int)c.VtxOffset,
                                  ix + c.IdxOffset, (int)c.ElemCount, sizeof(ImDrawIdx));
        }
    }
    SDL_RenderSetClipRect(s_pRenderer, 0);
}
}  // namespace launcher
// NOLINTEND(bugprone-signed-bitwise)
