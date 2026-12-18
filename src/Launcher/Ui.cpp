// The launcher's screen (openspec: launcher): direction A "Illuminated Codex" of the mockups (canvas "viblivion
// launcher mockups", artboard Main). Everything is laid out on a 1280x800 design and scaled with the window; the frame
// keeps to the window's corners, the content stays centred. No file of the game is read for the look.
#include "Launcher/AppIcon.h"
#include "Launcher/FolderPicker.h"
#include "Launcher/Fonts.h"
#include "Launcher/ImGuiSdl.h"
#include "Launcher/Launcher.h"
#include "Launcher/Product.h"
#include "Launcher/Setup.h"
#include "Launcher/Ui.h"
#include "imgui.h"
#include "imgui_internal.h"
#include <SDL.h>
#include <algorithm>
#include <cstdio>
#include <cstring>
#ifdef __APPLE__
#include <objc/message.h>
#include <objc/runtime.h>
#endif
#include <cctype>
#include <cmath>
#include <filesystem>
#include <system_error>
#include <utility>
#ifdef _WIN32
#include <windows.h>
#endif

// NOLINTBEGIN(bugprone-signed-bitwise): ImGui's IM_COL32 and its and SDL's flag enums are signed ints by design.

namespace fs = std::filesystem;

namespace launcher
{
namespace
{
// ---- palette (artboard Main) ----
const ImU32 kGold = IM_COL32(0xb8, 0x92, 0x4a, 0xff);
const ImU32 kGoldDim = IM_COL32(0xb8, 0x92, 0x4a, 0x73);
const ImU32 kGoldLine = IM_COL32(0xb8, 0x92, 0x4a, 0x4d);
const ImU32 kGoldBright = IM_COL32(0xd4, 0xaf, 0x64, 0xff);
const ImU32 kHeading = IM_COL32(0xe8, 0xc7, 0x7a, 0xff);
const ImU32 kText = IM_COL32(0xef, 0xe2, 0xc4, 0xff);
const ImU32 kMuted = IM_COL32(0xcd, 0xb6, 0x8a, 0xff);
const ImU32 kFaint = IM_COL32(0xa8, 0x91, 0x6a, 0xff);
const ImU32 kGood = IM_COL32(0x8f, 0xbf, 0x7a, 0xff);
const ImU32 kBad = IM_COL32(0xe0, 0x8a, 0x70, 0xff);
const ImU32 kInk = IM_COL32(0x1c, 0x0f, 0x0c, 0xff);
const ImU32 kNotice = IM_COL32(0xf3, 0xd4, 0x8c, 0xff);

const char* const kapTabs[TAB_COUNT] = {"Play", "Expansions", "Mods", "Profiles", "About"};

// The setup wizard's pages (openspec: game-folder, "Setup wizard"); PAGE_TABS is the launcher itself.
enum Page
{
    PAGE_TABS,
    PAGE_INSTALLS,
    PAGE_FOLDER,
    PAGE_BROWSER,
    PAGE_SETUP   // a mod's options page (openspec: mod-setup)
};

struct Ui
{
    State* s = 0;
    SDL_Window* pWindow = 0;
    SDL_Renderer* pRenderer = 0;
    void* pBackground = 0;
    float fScale = 1.0f, fFontScale = 0.0f;
    ImVec2 kOrigin;        // design (0,0) in window pixels
    ImVec2 kSize;          // window size
    Fonts kFonts;
    int iTab = TAB_PLAY;
    int iPage = PAGE_TABS;
    int iPageFrames = 0;   // frames since the page opened: the first ones set the focus
    int iFocusPlay = 3;    // frames left that give PLAY the focus
    std::string kBrowse;   // the own folder browser's folder
    std::vector<std::string> kBrowseDirs;   // its sub-folders, sorted
    std::vector<std::pair<std::string, std::string>> kRoots;   // label, path
    bool bPlay = false, bQuit = false, bFirst = true;
    int iFrames = 0;
    int iFocusMod = -1;    // keep focus on a moved mod row
    std::string kMessage;  // one line on the footer
    std::string kRenaming; // profile being renamed
    bool bFocusRename = false;   // give the rename field the keyboard on its first frame
    char acRename[64] = {};
    char acPath[1024] = {};
    std::vector<int> kSaves;   // per profile
    std::vector<Row> kRows;    // reported each frame (vibctl)
    // The options page: the mod, its source, the answers so far, the kept ones (presets), the current step.
    std::string kSetupMod;
    Source kSetupSrc;
    std::vector<std::string> kSetupAnswers, kSetupKept;
    SetupResult kSetupNow;
    std::vector<bool> kSetupSel;
    int iSetupHot = 0;

    ImVec2 P(float x, float y) const { return ImVec2(kOrigin.x + x * fScale, kOrigin.y + y * fScale); }
    float S(float v) const { return v * fScale; }
};

// The background: an elliptical radial gradient from the top centre, oxblood to near black.
void* MakeBackground()
{
    const int n = 256;
    std::vector<unsigned char> k((size_t)n * n * 4);
    const float c0[3] = {0x3a, 0x1d, 0x17}, c1[3] = {0x1c, 0x0f, 0x0c}, c2[3] = {0x0f, 0x08, 0x07};
    for (int y = 0; y < n; y++)
        for (int x = 0; x < n; x++)
        {
            float dx = (x + 0.5f) / n - 0.5f, dy = (y + 0.5f) / n;
            float d = std::min(1.0f, std::sqrt(dx * dx * 4.0f + dy * dy) / 1.05f);
            float r[3];
            for (int i = 0; i < 3; i++)
                r[i] =
                    d < 0.55f ? c0[i] + (c1[i] - c0[i]) * (d / 0.55f) : c1[i] + (c2[i] - c1[i]) * ((d - 0.55f) / 0.45f);
            // a little grain so the gradient does not band
            float g = ((x * 73 + y * 151) % 7 - 3) * 0.35f;
            unsigned char* p = &k[((size_t)y * n + x) * 4];
            for (int i = 0; i < 3; i++)
                p[i] = (unsigned char)std::clamp(r[i] + g, 0.0f, 255.0f);
            p[3] = 255;
        }
    return ImGuiSdlTexture(k.data(), n, n);
}

// Text with letter spacing (Cinzel headings are set wide), one UTF-8 character at a time.
const char* NextChar(const char* p)
{
    unsigned int c;
    int n = ImTextCharFromUtf8(&c, p, 0);
    return p + (n > 0 ? n : 1);
}

float SpacedWidth(ImFont* f, float size, const char* t, float spacing)
{
    float w = 0;
    for (const char* p = t; *p;)
    {
        const char* q = NextChar(p);
        w += f->CalcTextSizeA(size, FLT_MAX, 0, p, q).x + spacing;
        p = q;
    }
    return w - spacing;
}

void SpacedText(ImDrawList* d, ImFont* f, float size, ImVec2 at, ImU32 col, const char* t, float spacing)
{
    for (const char* p = t; *p;)
    {
        const char* q = NextChar(p);
        d->AddText(f, size, at, col, p, q);
        at.x += f->CalcTextSizeA(size, FLT_MAX, 0, p, q).x + spacing;
        p = q;
    }
}

void Text(Ui& u, ImFont* f, float size, float x, float y, ImU32 col, const std::string& t, float wrap = 0)
{
    ImGui::GetWindowDrawList()->AddText(f, u.S(size), u.P(x, y), col, t.c_str(), 0, wrap > 0 ? u.S(wrap) : 0);
}

float TextW(Ui& u, ImFont* f, float size, const std::string& t)
{
    return f->CalcTextSizeA(u.S(size), FLT_MAX, 0, t.c_str()).x / u.fScale;
}

// The double gold frame with corner arcs and rings, kept to the window's corners.
void DrawFrame(Ui& u)
{
    ImDrawList* d = ImGui::GetBackgroundDrawList();
    d->AddImage((ImTextureID)(intptr_t)u.pBackground, ImVec2(0, 0), u.kSize);
    float s = u.fScale, W = u.kSize.x, H = u.kSize.y;
    float m = 24 * s, m2 = 34 * s;
    d->AddRect(ImVec2(m, m), ImVec2(W - m, H - m), kGold, 0, 0, 1.5f * s);
    d->AddRect(ImVec2(m2, m2), ImVec2(W - m2, H - m2), kGoldDim, 0, 0, 1.0f * s);
    for (int c = 0; c < 4; c++)
    {
        float sx = c & 1 ? -1.0f : 1.0f, sy = c & 2 ? -1.0f : 1.0f;
        float ox = c & 1 ? W : 0, oy = c & 2 ? H : 0;
        auto Q = [&](float x, float y) { return ImVec2(ox + sx * x * s, oy + sy * y * s); };
        d->AddBezierCubic(Q(24, 90), Q(60, 90), Q(90, 60), Q(90, 24), kGoldBright, 1.4f * s);
        d->AddCircle(Q(57, 57), 9 * s, kGoldBright, 24, 1.4f * s);
        d->AddCircleFilled(Q(57, 57), 2.2f * s, kGoldBright, 12);
    }
}

void Rule(Ui& u, float x0, float x1, float y)
{
    ImDrawList* d = ImGui::GetWindowDrawList();
    float mid = (x0 + x1) / 2;
    ImU32 t = IM_COL32(0xb8, 0x92, 0x4a, 0);
    d->AddRectFilledMultiColor(u.P(x0, y), u.P(mid, y + 1), t, kGold, kGold, t);
    d->AddRectFilledMultiColor(u.P(mid, y), u.P(x1, y + 1), kGold, t, t, kGold);
}

void Report(Ui& u, const std::string& akId, const std::string& akLabel, const std::string& akValue)
{
    ImVec2 a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
    bool bFocused = ImGui::GetItemID() == ImGui::GetCurrentContext()->NavId;
    u.kRows.push_back({akId, akLabel, akValue, a.x, a.y, b.x - a.x, b.y - a.y, bFocused});
}

// A row button: invisible, navigable, with the focus drawn as a gold underline.
bool RowButton(Ui& u, const char* id, float x, float y, float w, float h)
{
    ImGui::SetCursorScreenPos(u.P(x, y));
    bool b = ImGui::InvisibleButton(id, ImVec2(u.S(w), u.S(h)));
    if (ImGui::IsItemHovered() || ImGui::IsItemFocused())
        ImGui::GetWindowDrawList()->AddRectFilled(u.P(x - 6, y), u.P(x + w + 6, y + h),
                                                  IM_COL32(0xd4, 0xaf, 0x64, 0x22));
    return b;
}

// A gold check box drawn at the right of a row.
void Check(Ui& u, float x, float y, bool on)
{
    ImDrawList* d = ImGui::GetWindowDrawList();
    d->AddRect(u.P(x, y), u.P(x + 18, y + 18), kGold, 0, 0, u.S(1.2f));
    if (on)
        d->AddRectFilled(u.P(x + 4, y + 4), u.P(x + 14, y + 14), kGoldBright);
}

bool Toggle(Ui& u, const std::string& id, const std::string& label, bool& on, float x, float y, float w,
            const char* note = 0)
{
    bool b = RowButton(u, id.c_str(), x, y, w, 38);
    if (b)
        on = !on;
    Report(u, id, label, on ? "On" : "Off");
    Text(u, u.kFonts.pBody, 19, x, y + 8, kText, label);
    if (note)
        Text(u, u.kFonts.pItalic, 15, x + w - 64 - TextW(u, u.kFonts.pItalic, 15, note), y + 11, kFaint, note);
    Check(u, x + w - 22, y + 10, on);
    ImGui::GetWindowDrawList()->AddLine(u.P(x, y + 38), u.P(x + w, y + 38), kGoldLine, 1.0f);
    return b;
}

bool GoldButton(Ui& u, const char* id, const char* label, float x, float y, float w, float h, bool enabled,
                bool primary)
{
    ImGui::SetCursorScreenPos(u.P(x, y));
    ImGui::BeginDisabled(!enabled);
    bool b = ImGui::InvisibleButton(id, ImVec2(u.S(w), u.S(h)));
    bool hot = ImGui::IsItemHovered() || ImGui::IsItemFocused();
    ImGui::EndDisabled();
    Report(u, id, label, enabled ? "enabled" : "disabled");
    ImDrawList* d = ImGui::GetWindowDrawList();
    ImFont* f = primary ? u.kFonts.pTitle : u.kFonts.pNav;
    float size = primary ? 26 : 17, spacing = primary ? 8 : 2;
    if (primary)
    {
        if (enabled)
            for (int i = 6; i > 0; i--)
                d->AddRectFilled(u.P(x - i * 4, y - i * 4), u.P(x + w + i * 4, y + h + i * 4),
                                 IM_COL32(0xd4, 0xaf, 0x64, hot ? 10 : 6), u.S(i * 4));
        ImU32 top = enabled ? IM_COL32(0xf0, 0xd2, 0x8c, 0xff) : IM_COL32(0x6a, 0x58, 0x3a, 0xff);
        ImU32 bot = enabled ? IM_COL32(0xc3, 0x9a, 0x4e, 0xff) : IM_COL32(0x4a, 0x3c, 0x28, 0xff);
        if (hot && enabled)
            top = IM_COL32(0xfa, 0xe2, 0xa8, 0xff);
        d->AddRectFilledMultiColor(u.P(x, y), u.P(x + w, y + h), top, top, bot, bot);
        d->AddRect(u.P(x, y), u.P(x + w, y + h), IM_COL32(0xf6, 0xe2, 0xad, 0xff), 0, 0, u.S(1));
    }
    else
    {
        if (hot)
            d->AddRectFilled(u.P(x, y), u.P(x + w, y + h), IM_COL32(0xd4, 0xaf, 0x64, 0x30));
        d->AddRect(u.P(x, y), u.P(x + w, y + h), enabled ? kGold : kGoldDim, 0, 0, u.S(1));
    }
    // the label fits with a margin on both sides: a label that would not is drawn smaller (and logged once)
    float pad = primary ? 24 : 14;
    float tw = SpacedWidth(f, u.S(size), label, u.S(spacing)) / u.fScale;
    if (tw > w - 2 * pad)
    {
        float k = (w - 2 * pad) / tw;
        static std::vector<std::string> s_kLogged;
        if (std::find(s_kLogged.begin(), s_kLogged.end(), id) == s_kLogged.end())
        {
            s_kLogged.push_back(id);
            fprintf(stderr, "launcher: label of %s is %.0f wide in a %.0f button, drawn at %.0f%%\n", id, tw, w,
                    k * 100);
        }
        size *= k;
        spacing *= k;
        tw = SpacedWidth(f, u.S(size), label, u.S(spacing)) / u.fScale;
    }
    SpacedText(d, f, u.S(size), u.P(x + (w - tw) / 2, y + (h - size * 1.15f) / 2),
               primary ? kInk : (enabled ? kText : kFaint), label, u.S(spacing));
    return b && enabled;
}

// The width a secondary GoldButton needs for its label, margins included.
float ButtonW(Ui& u, const std::string& akLabel, float aMin)
{
    return std::max(aMin, SpacedWidth(u.kFonts.pNav, u.S(17), akLabel.c_str(), u.S(2)) / u.fScale + 2 * 14 + 8);
}

void Heading(Ui& u, float x, float y, const char* t)
{
    SpacedText(ImGui::GetWindowDrawList(), u.kFonts.pHeading, u.S(22), u.P(x, y), kHeading, t, u.S(3));
}

std::string Roman(int n)
{
    static const char* const kap[] = {"I",  "II",  "III",  "IV",  "V",  "VI",  "VII",  "VIII",  "IX",  "X",
                                      "XI", "XII", "XIII", "XIV", "XV", "XVI", "XVII", "XVIII", "XIX", "XX"};
    return n >= 1 && n <= 20 ? kap[n - 1] : std::to_string(n);
}

int ModsOn(const State& s)
{
    int n = 0;
    for (const Mod& m : s.kMods)
        n += m.bOn;
    return n;
}

void ChangeProfile(Ui& u, const std::string& akName)
{
    u.s->kProfile = akName;
    LoadProfile(*u.s);
}

// ---- the tabs ----
void ExpansionList(Ui& u, float x, float y, float w, int iMax)
{
    Heading(u, x, y, "Expansions");
    float yy = y + 40;
    int n = 0;
    for (Expansion& e : u.s->kExpansions)
    {
        if (iMax && n == iMax)
            break;
        Toggle(u, "exp:" + e.kFile, e.kLabel, e.bOn, x, yy, w);
        yy += 40;
        n++;
    }
    if (iMax && (int)u.s->kExpansions.size() > iMax)
    {
        std::string k = "+ " + std::to_string(u.s->kExpansions.size() - iMax) + " more on the Expansions tab";
        Text(u, u.kFonts.pItalic, 16, x, yy + 6, kFaint, k);
    }
    if (u.s->kExpansions.empty())
        Text(u, u.kFonts.pItalic, 17, x, yy, kFaint, "No expansions found in the game's Data folder.");
}

void OpenSetup(Ui& u, const std::string& akMod);

void MoveMod(Ui& u, int i, int d)
{
    int j = i + d;
    if (j < 0 || j >= (int)u.s->kMods.size())
        return;
    std::swap(u.s->kMods[i], u.s->kMods[j]);
    u.iFocusMod = j;
}

void ModList(Ui& u, float x, float y, float w, bool bFull)
{
    Heading(u, x, y, "Mods \xC2\xB7 load order");
    float yy = y + 40;
    std::vector<Mod>& k = u.s->kMods;
    float fw = w;   // the whole width, for the box and buttons below
    if (bFull)
        w -= 132;   // the rows leave room for Options...
    for (int i = 0; i < (int)k.size(); i++)
    {
        if (!bFull && i == 6)
            break;
        Mod& m = k[i];
        std::string id = "mod:" + m.kName;
        if (u.iFocusMod == i)
            ImGui::SetKeyboardFocusHere();
        bool b = RowButton(u, id.c_str(), x, yy, w, 38);
        if (b && m.bReady)
            m.bOn = !m.bOn;
        else if (b && m.bNeedsSetup)
            OpenSetup(u, m.kName);
        else if (b && m.bBlocked)
            u.kMessage = m.kName + ": " + m.kSetupError;
        bool focused = ImGui::IsItemFocused();
        Report(u, id, m.kName, m.bOn ? "On" : "Off");
        if (!m.kNote.empty())
            u.kRows.push_back({"modnote:" + m.kName, m.kName, m.kNote, 0, 0, 0, 0, false});
        Text(u, u.kFonts.pHeading, 17, x, yy + 9, kGold, Roman(i + 1));
        Text(u, u.kFonts.pBody, 19, x + 46, yy + 8, m.bReady ? kText : kFaint, m.kName);
        // The note when it fits between the name and the box (the narrow Play page), else the kind.
        float fRoom = w - 40 - 46 - TextW(u, u.kFonts.pBody, 19, m.kName) - 24;
        std::string kNote = m.kNote.empty() ? m.kKind : m.kNote;
        if (TextW(u, u.kFonts.pItalic, 15, kNote) > fRoom)
            kNote = m.kKind;
        if (TextW(u, u.kFonts.pItalic, 15, kNote) <= fRoom)
            Text(u, u.kFonts.pItalic, 15, x + w - 40 - TextW(u, u.kFonts.pItalic, 15, kNote), yy + 11, kFaint, kNote);
        Check(u, x + w - 22, yy + 10, m.bOn);
        ImGui::GetWindowDrawList()->AddLine(u.P(x, yy + 38), u.P(x + w, yy + 38), kGoldLine, 1.0f);
        // Options...: the setup again, with the kept answers preset (openspec: mod-setup, "Options page")
        if (bFull && (m.bOptions || m.bNeedsSetup))
        {
            std::string kOpt = "options:" + m.kName;
            float bw = ButtonW(u, "Options\xE2\x80\xA6", 110);
            ImGui::PushID(kOpt.c_str());
            if (GoldButton(u, kOpt.c_str(), "Options\xE2\x80\xA6", x + fw - bw, yy + 2, bw, 34, true, false))
                OpenSetup(u, m.kName);
            ImGui::PopID();
        }
        if (focused && bFull)
        {
            if (ImGui::IsKeyPressed(ImGuiKey_GamepadFaceLeft, false) ||
                (ImGui::GetIO().KeyAlt && ImGui::IsKeyPressed(ImGuiKey_UpArrow, false)))
                MoveMod(u, i, -1);
            else if (ImGui::IsKeyPressed(ImGuiKey_GamepadFaceUp, false) ||
                     (ImGui::GetIO().KeyAlt && ImGui::IsKeyPressed(ImGuiKey_DownArrow, false)))
                MoveMod(u, i, +1);
        }
        yy += 40;
    }
    if (u.iFocusMod >= 0 && ImGui::GetFrameCount() % 2 == 0)
        u.iFocusMod = -1;
    w = fw;
    if (!bFull && k.size() > 6)
        Text(u, u.kFonts.pItalic, 16, x, yy + 6, kFaint, "+ more on the Mods tab");
    std::string kLine;
    if (UnpackBusy(&kLine), !kLine.empty())
    {
        Text(u, u.kFonts.pItalic, 16, x, yy + 6, kNotice, kLine);
        yy += 30;
    }
    float boxY = yy + 12;
    ImGui::GetWindowDrawList()->AddRect(u.P(x, boxY), u.P(x + w, boxY + 74), IM_COL32(0xb8, 0x92, 0x4a, 0x99), 0, 0,
                                        u.S(1));
    std::string kHint = "Place a zip, folder or OMOD in the Mods folder. The game's own Data stays untouched.";
    if (bFull)
        kHint += "  Move: X / Y on a pad, Alt+Up / Alt+Down on a keyboard.";
    Text(u, u.kFonts.pItalic, 16, x + 14, boxY + 10, kMuted, kHint, w - 28);
    // The Mods folder in Finder, Explorer or the file manager; what is put there shows up while the launcher is open.
    if (GoldButton(u, "open-mods", "Open Mods folder", x, boxY + 90, 220, 40, true, false))
    {
        std::error_code e;
        fs::path kDir = fs::path(u.s->kLauncherDir) / "Mods";
        fs::create_directories(kDir, e);
        std::string kUrl = "file://" + kDir.generic_string();
#ifdef _WIN32
        kUrl = "file:///" + kDir.generic_string();
#endif
        if (SDL_OpenURL(kUrl.c_str()) != 0)
            u.kMessage = std::string("Could not open ") + kDir.string() + ": " + SDL_GetError();
    }
}

void TabPlay(Ui& u, float x, float y, float w)
{
    float col = (w - 28) / 2;
    ExpansionList(u, x, y, col, 6);
    ModList(u, x + col + 28, y, col, false);
}

void TabExpansions(Ui& u, float x, float y, float w)
{
    float col = (w - 28) / 2;
    Heading(u, x, y, "Expansions");
    Text(u, u.kFonts.pItalic, 16, x + 200, y + 4, kFaint, "Official plugins found in the game's Data folder");
    std::vector<Expansion>& k = u.s->kExpansions;
    int half = ((int)k.size() + 1) / 2;
    for (int i = 0; i < (int)k.size(); i++)
        Toggle(u, "exp:" + k[i].kFile, k[i].kLabel, k[i].bOn, i < half ? x : x + col + 28, y + 40 + (i % half) * 40,
               col);
    if (k.empty())
        Text(u, u.kFonts.pItalic, 17, x, y + 40, kFaint, "No expansions found in the game's Data folder.");
}

void TabMods(Ui& u, float x, float y, float w) { ModList(u, x, y, w, true); }

void TabProfiles(Ui& u, float x, float y, float w)
{
    Heading(u, x, y, "Profiles");
    Text(u, u.kFonts.pItalic, 16, x + 160, y + 4, kFaint, "Each has its own saves, settings, expansions and mods");
    State& s = *u.s;
    float yy = y + 40;
    for (size_t i = 0; i < s.kProfiles.size(); i++)
    {
        const std::string& p = s.kProfiles[i];
        std::string id = "profile:" + p;
        bool active = p == s.kProfile;
        if (!u.kRenaming.empty() && u.kRenaming == p)
        {
            ImGui::SetCursorScreenPos(u.P(x, yy + 4));
            ImGui::PushItemWidth(u.S(w * 0.5f));
            ImGui::PushFont(u.kFonts.pBody);
            ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(u.S(10), u.S(6)));
            if (u.bFocusRename)
            {
                ImGui::SetKeyboardFocusHere();
                u.bFocusRename = false;
            }
            bool done = ImGui::InputText("##rename", u.acRename, sizeof(u.acRename),
                                         ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_AutoSelectAll);
            Report(u, "profile-rename-field", p, u.acRename);
            if (ImGui::IsItemDeactivated() && !done && ImGui::IsKeyPressed(ImGuiKey_Escape))
                u.kRenaming.clear();   // Escape (B on a pad) keeps the old name
            ImGui::PopStyleVar();
            ImGui::PopFont();
            ImGui::PopItemWidth();
            if (done)
            {
                if (!RenameProfile(s, p, u.acRename))
                    u.kMessage = "That name is taken or not allowed.";
                u.kRenaming.clear();
                break;
            }
            yy += 40;
            continue;
        }
        if (RowButton(u, id.c_str(), x, yy, w * 0.5f, 38))
            ChangeProfile(u, p);
        int iN = i < u.kSaves.size() ? u.kSaves[i] : 0;
        std::string kSaves = std::to_string(iN) + (iN == 1 ? " save" : " saves");
        Report(u, id, p, (active ? "active, " : "") + kSaves);
        if (active)
        {
            ImVec2 c = u.P(x + 6, yy + 20);
            float r = u.S(5);
            ImGui::GetWindowDrawList()->AddQuadFilled(ImVec2(c.x, c.y - r), ImVec2(c.x + r, c.y), ImVec2(c.x, c.y + r),
                                                      ImVec2(c.x - r, c.y), kHeading);
        }
        Text(u, u.kFonts.pBody, 19, x + 20, yy + 8, active ? kHeading : kText, p);
        const std::string& k = kSaves;
        Text(u, u.kFonts.pItalic, 15, x + w * 0.5f - TextW(u, u.kFonts.pItalic, 15, k), yy + 11, kFaint, k);
        ImGui::GetWindowDrawList()->AddLine(u.P(x, yy + 38), u.P(x + w * 0.5f, yy + 38), kGoldLine, 1.0f);
        yy += 40;
    }
    float bx = x + w * 0.5f + 40, by = y + 40;
    if (GoldButton(u, "profile-add", "Add profile", bx, by, 220, 44, true, false))
    {
        std::string k = AddProfile(s);
        u.kSaves.push_back(0);
        ChangeProfile(u, k);
        u.kMessage = "Added " + k + ".";
    }
    bool named = s.kProfile != "Default";
    if (GoldButton(u, "profile-rename", "Rename", bx, by + 56, 220, 44, named, false))
    {
        u.kRenaming = s.kProfile;
        u.bFocusRename = true;
        snprintf(u.acRename, sizeof(u.acRename), "%s", s.kProfile.c_str());
    }
    if (GoldButton(u, "profile-remove", "Remove", bx, by + 112, 220, 44, named, false))
    {
        std::string kWhere, kName = s.kProfile;
        if (RemoveProfile(s, kName, &kWhere))
        {
            LoadProfile(s);
            u.kMessage = "Moved " + kName + " to " + kWhere;
        }
    }
    if (!named)
        Text(u, u.kFonts.pItalic, 16, bx, by + 170, kFaint,
             "Default is the folder the game has always used; it cannot be renamed or removed.", 300);
}

void OpenWizard(Ui& u);

void TabAbout(Ui& u, float x, float y, float w)
{
    State& s = *u.s;
    Heading(u, x, y, product::kProductName);
    float yy = y + 40;
    auto Line = [&](const std::string& a, const std::string& b) {
        Text(u, u.kFonts.pBody, 18, x, yy, kMuted, a);
        Text(u, u.kFonts.pBody, 18, x + 170, yy, kText, b, w - 170);
        yy += 30;
    };
    Line("Version", product::kVersion);
    Line("Game folder", s.kGameFolder.empty() ? "(not found)" : s.kGameFolder);
    Line("Launcher folder", s.kLauncherDir);
    float bwFolder = ButtonW(u, "Game folder\xE2\x80\xA6", 200);
    if (GoldButton(u, "about-game-folder", "Game folder\xE2\x80\xA6", x + w - bwFolder, y + 34, bwFolder, 40, true,
                   false))
        OpenWizard(u);
    Text(u, u.kFonts.pItalic, 17, x, yy + 4, kMuted, product::kOrigin, w);
    yy += 40;
    Toggle(u, "opt:skip", "Skip the launcher at start (hold Shift to see it)", s.bSkip, x, yy, w * 0.62f);
    yy += 40;
    Toggle(u, "opt:update", "Check for a new release once a day", s.bUpdateCheck, x, yy, w * 0.62f);
    yy += 52;
    Text(u, u.kFonts.pItalic, 15, x, yy, kFaint,
         "Fonts: Cinzel and EB Garamond, under the SIL Open Font License 1.1 "
         "(viblivion-licenses/Launcher-fonts-OFL.txt next to the game). "
         "All launcher art is drawn by the program itself.",
         w);
}

// ---- a mod's options page (openspec: mod-setup) ----
void OpenPage(Ui& u, int iPage);
void FocusFirst(Ui& u);

SetupEnv EnvFor(const State& s)
{
    std::vector<std::string> kActive;
    for (const Expansion& x : s.kExpansions)
        if (x.bOn)
            kActive.push_back(x.kFile);
    kActive.insert(kActive.end(), s.kOtherPlugins.begin(), s.kOtherPlugins.end());
    for (const Mod& m : s.kMods)
        if (m.bOn)
            kActive.insert(kActive.end(), m.kPlugins.begin(), m.kPlugins.end());
    for (std::string& k : kActive)
        std::transform(k.begin(), k.end(), k.begin(), [](unsigned char c) { return (char)std::tolower(c); });
    std::string kData = (fs::path(s.kGameFolder) / "Data").string(),
                kMods = (fs::path(s.kLauncherDir) / "Mods").string();
    SetupEnv e;
    e.fPluginActive = [kActive](const std::string& n) {
        std::string l = n;
        std::transform(l.begin(), l.end(), l.begin(), [](unsigned char c) { return (char)std::tolower(c); });
        return std::find(kActive.begin(), kActive.end(), l) != kActive.end();
    };
    e.fDataFileExists = [kData, kMods](const std::string& n) {
        std::string p = n;
        std::replace(p.begin(), p.end(), '\\', '/');
        std::error_code x;
        return fs::exists(fs::path(kData) / p, x) || fs::exists(fs::path(kMods) / p, x);
    };
    return e;
}

// Runs the setup with the answers so far and presets the next question's choices (kept answer, else its defaults).
void SetupStep(Ui& u)
{
    u.kSetupNow = RunSetup(u.kSetupSrc, u.kSetupAnswers, EnvFor(*u.s));
    u.kSetupSel.clear();
    u.iSetupHot = 0;
    u.iPageFrames = 0;
    if (!u.kSetupNow.bQuestion)
        return;
    const Question& q = u.kSetupNow.kQuestion;
    size_t i = u.kSetupAnswers.size();
    std::vector<std::string> kKept =
        i < u.kSetupKept.size() ? SplitAnswer(u.kSetupKept[i]) : std::vector<std::string>();
    bool bUseKept = i < u.kSetupKept.size() &&
                    (q.bMany || std::any_of(
                                    q.kChoices.begin(), q.kChoices.end(),
                                    [&](const Choice& c) {
                                        return std::find(kKept.begin(), kKept.end(), c.kLabel) != kKept.end();
                                    }));
    for (const Choice& c : q.kChoices)
        u.kSetupSel.push_back(bUseKept ? std::find(kKept.begin(), kKept.end(), c.kLabel) != kKept.end() : c.bDefault);
}

void OpenSetup(Ui& u, const std::string& akMod)
{
    State& s = *u.s;
    std::error_code e;
    std::string kSrc = SourceDir(s, akMod);
    if (!fs::is_directory(kSrc, e))
    {
        u.kMessage = akMod + ": its source is gone; put its archive in the Mods folder again.";
        return;
    }
    u.kSetupMod = akMod;
    u.kSetupSrc = ReadSource(kSrc, RecipeDir());
    u.kSetupAnswers.clear();
    u.kSetupKept = ReadModRecord((fs::path(s.kLauncherDir) / "Mods" / akMod).string()).kAnswers;
    OpenPage(u, PAGE_SETUP);
    SetupStep(u);
    fprintf(stderr, "launcher: options for %s (%s, %zu kept answers)\n", akMod.c_str(), FormName(u.kSetupSrc.eForm),
            u.kSetupKept.size());
}

void CloseSetup(Ui& u)
{
    OpenPage(u, PAGE_TABS);
    u.iTab = TAB_MODS;
}

void InstallSetup(Ui& u)
{
    State& s = *u.s;
    std::string kErr;
    std::string kDest = (fs::path(s.kLauncherDir) / "Mods" / u.kSetupMod).string();
    std::string kData = (fs::path(s.kGameFolder) / "Data").string();
    bool b = InstallPlan(u.kSetupSrc, u.kSetupNow.kPlan, u.kSetupAnswers, kDest, kData, &kErr);
    fprintf(stderr, "launcher: install %s: %s\n", u.kSetupMod.c_str(), b ? "ok" : kErr.c_str());
    std::string kMod = u.kSetupMod;
    CloseSetup(u);
    if (!b)
    {
        u.kMessage = "Could not install " + kMod + ": " + kErr;
        return;
    }
    ScanMods(s);
    for (Mod& m : s.kMods)
        if (m.kName == kMod)
            m.bOn = m.bReady;   // set up to be used: on
    u.kMessage = kMod + " is installed with your choices and turned on.";
}

void PageSetup(Ui& u, float x, float y, float w)
{
    ImDrawList* d = ImGui::GetWindowDrawList();
    Heading(u, x, y, u.kSetupMod.c_str());
    Report(u, "setup-mod", "Mod", u.kSetupMod);
    const SetupResult& r = u.kSetupNow;
    float by = 620;   // the buttons
    if (!r.kError.empty())
    {
        Text(u, u.kFonts.pBody, 19, x, y + 48, kBad, "This mod's setup cannot run here.", w);
        Text(u, u.kFonts.pBody, 18, x, y + 84, kText, r.kError, w);
        Report(u, "setup-error", "Error", r.kError);
        if (GoldButton(u, "setup-close", "Close", x, by, 160, 44, true, false))
            CloseSetup(u);
        FocusFirst(u);
        return;
    }
    if (!r.bQuestion)
    {
        // Ready: what will be installed.
        const Plan& p = r.kPlan;
        Text(u, u.kFonts.pBody, 19, x, y + 48, kText, "Ready to install with your choices.", w);
        std::string kFiles = std::to_string(p.kFiles.size()) + (p.kFiles.size() == 1 ? " file" : " files");
        Text(u, u.kFonts.pBody, 18, x, y + 86, kMuted, kFiles);
        Report(u, "setup-files", "Files", std::to_string(p.kFiles.size()));
        float yy = y + 120;
        if (!p.kIni.empty())
        {
            Text(u, u.kFonts.pItalic, 17, x, yy, kFaint,
                 "Settings for Oblivion.ini, applied only while the mod is on (Oblivion.ini itself stays as it is):");
            yy += 28;
            for (size_t i = 0; i < p.kIni.size() && i < 8; i++)
            {
                std::string k = "[" + p.kIni[i].kSection + "] " + p.kIni[i].kKey + " = " + p.kIni[i].kValue;
                Text(u, u.kFonts.pBody, 17, x + 16, yy, kText, k, w - 16);
                Report(u, "setup-ini:" + std::to_string(i), p.kIni[i].kSection + ":" + p.kIni[i].kKey,
                       p.kIni[i].kValue);
                yy += 26;
            }
        }
        for (const std::string& n : p.kNotApplied)
        {
            Text(u, u.kFonts.pItalic, 17, x, yy + 6, kBad, "Not applied: " + n, w);
            yy += 28;
        }
        for (const std::string& n : p.kNotes)
        {
            Text(u, u.kFonts.pItalic, 17, x, yy + 6, kMuted, n, w);
            yy += 28;
        }
        if (GoldButton(u, "setup-install", "Install", x, by, 180, 44, true, false))
            InstallSetup(u);
        FocusFirst(u);
        if (!u.kSetupAnswers.empty() && GoldButton(u, "setup-back", "Back", x + 196, by, 140, 44, true, false))
        {
            u.kSetupAnswers.pop_back();
            SetupStep(u);
        }
        if (GoldButton(u, "setup-cancel", "Cancel", x + 352, by, 140, 44, true, false))
            CloseSetup(u);
        return;
    }
    const Question& q = r.kQuestion;
    std::string kStep = "Step " + std::to_string(u.kSetupAnswers.size() + 1) +
                        (q.bMany ? " \xC2\xB7 choose any" : " \xC2\xB7 choose one");
    Text(u, u.kFonts.pItalic, 16, x + w - TextW(u, u.kFonts.pItalic, 16, kStep), y + 4, kFaint, kStep);
    Text(u, u.kFonts.pBody, 20, x, y + 44, kText, q.kTitle, w);
    Report(u, "setup-question", q.kTitle, q.bMany ? "many" : "one");
    // Choices in up to three columns of twelve rows.
    size_t n = std::min<size_t>(q.kChoices.size(), 36);
    int iCols = n <= 12 ? 1 : n <= 24 ? 2 : 3;
    float cw = (w - (iCols - 1) * 24) / iCols, rowY = y + 86;
    size_t uiRows = (n + iCols - 1) / iCols;
    for (size_t i = 0; i < n; i++)
    {
        const Choice& c = q.kChoices[i];
        size_t uiCol = i / uiRows, uiRow = i % uiRows;   // column-major
        float cx = x + (float)uiCol * (cw + 24), cy = rowY + (float)uiRow * 36;
        std::string id = "setup-choice:" + c.kLabel;
        ImGui::PushID((int)i);
        bool b = RowButton(u, id.c_str(), cx, cy, cw, 34);
        ImGui::PopID();
        if (ImGui::IsItemHovered() || ImGui::IsItemFocused())
            u.iSetupHot = (int)i;
        if (i == 0)
            FocusFirst(u);
        if (b)
        {
            if (q.bMany)
                u.kSetupSel[i] = !u.kSetupSel[i];
            else
                for (size_t j = 0; j < u.kSetupSel.size(); j++)
                    u.kSetupSel[j] = j == i;
        }
        Report(u, id, c.kLabel, u.kSetupSel[i] ? "On" : "Off");
        if (q.bMany)
            Check(u, cx + 2, cy + 8, u.kSetupSel[i]);
        else
        {
            ImVec2 m = u.P(cx + 11, cy + 17);
            float r1 = u.S(8);
            ImVec2 pts[4] = {{m.x, m.y - r1}, {m.x + r1, m.y}, {m.x, m.y + r1}, {m.x - r1, m.y}};
            d->AddPolyline(pts, 4, kGold, ImDrawFlags_Closed, u.S(1.2f));
            if (u.kSetupSel[i])
            {
                float r2 = u.S(4.5f);
                ImVec2 in[4] = {{m.x, m.y - r2}, {m.x + r2, m.y}, {m.x, m.y + r2}, {m.x - r2, m.y}};
                d->AddConvexPolyFilled(in, 4, kGoldBright);
            }
        }
        Text(u, u.kFonts.pBody, 18, cx + 32, cy + 6, kText, c.kLabel, cw - 36);
    }
    if (q.kChoices.size() > n)
        Text(u, u.kFonts.pItalic, 16, x, rowY + uiRows * 36 + 4, kFaint,
             std::to_string(q.kChoices.size() - n) + " more choices are not shown.");
    // The description of the choice under the pointer or focus.
    float descY = rowY + (float)uiRows * 36 + 14;
    if (u.iSetupHot >= 0 && u.iSetupHot < (int)q.kChoices.size() && !q.kChoices[u.iSetupHot].kDescription.empty())
        Text(u, u.kFonts.pItalic, 17, x, std::min(descY, by - 60), kMuted, q.kChoices[u.iSetupHot].kDescription, w);
    int iSel = (int)std::count(u.kSetupSel.begin(), u.kSetupSel.end(), true);
    bool bOk = q.bMany || iSel == 1;
    if (GoldButton(u, "setup-next", "Next", x, by, 160, 44, bOk, false))
    {
        std::vector<std::string> k;
        for (size_t i = 0; i < q.kChoices.size(); i++)
            if (u.kSetupSel[i])
                k.push_back(q.kChoices[i].kLabel);
        u.kSetupAnswers.push_back(JoinAnswer(k));
        SetupStep(u);
        return;
    }
    if (!u.kSetupAnswers.empty() && GoldButton(u, "setup-back", "Back", x + 176, by, 140, 44, true, false))
    {
        u.kSetupAnswers.pop_back();
        SetupStep(u);
        return;
    }
    if (GoldButton(u, "setup-cancel", "Cancel", x + 332, by, 140, 44, true, false))
        CloseSetup(u);
}

// ---- the setup wizard ----
void OpenPage(Ui& u, int iPage)
{
    u.iPage = iPage;
    u.iPageFrames = 0;
    u.kMessage.clear();
}

void OpenWizard(Ui& u)
{
    State& s = *u.s;
    s.kTried.clear();
    s.kInstalls = FindInstalls(&s.kTried);
    OpenPage(u, s.kInstalls.empty() ? PAGE_FOLDER : PAGE_INSTALLS);
}

// The folder becomes the game folder: remembered, its profile loaded, the tabs open with PLAY focused.
void FinishWizard(Ui& u, const std::string& akFolder)
{
    State& s = *u.s;
    s.kGameFolder = akFolder;
    s.kGone.clear();
    s.bSetupDone = true;
    s.bWizard = false;
    SaveIni(s);
    LoadProfile(s);
    u.kSaves.clear();
    for (const std::string& p : s.kProfiles)
        u.kSaves.push_back(SaveCount(s, p));
    fprintf(stderr, "launcher: game folder %s\n", akFolder.c_str());
    OpenPage(u, PAGE_TABS);
    u.iTab = TAB_PLAY;
    u.iFocusPlay = 3;
    u.kMessage = "Game folder chosen. Press Play to start.";
}

// A folder the player chose (typed, picked or browsed): used when it is Oblivion, otherwise the reason on the footer.
void TryFolder(Ui& u, const std::string& akFolder)
{
    FolderCheck c = CheckGameFolder(akFolder);
    if (c.bOk)
        FinishWizard(u, c.kFolder);
    else
        u.kMessage = c.kMessage;
}

std::string HomeDir()
{
#ifdef _WIN32
    const char* p = getenv("USERPROFILE");
#else
    const char* p = getenv("HOME");
#endif
    return p ? p : "";
}

void BrowseTo(Ui& u, const std::string& akFolder)
{
    std::error_code e;
    fs::path p = fs::absolute(akFolder, e).lexically_normal();
    std::string k = p.string();
    while (k.size() > 1 && (k.back() == '/' || k.back() == '\\') && !(k.size() == 3 && k[1] == ':'))
        k.pop_back();
    std::vector<std::string> kDirs;
    fs::directory_iterator it(k, fs::directory_options::skip_permission_denied, e);
    if (e)
    {
        u.kMessage = "Cannot open " + k + ": " + e.message();
        return;
    }
    for (; it != fs::directory_iterator(); it.increment(e))
    {
        if (e)
            break;
        std::string n = it->path().filename().string();
        std::error_code e2;
        if (!n.empty() && n[0] != '.' && n[0] != '$' && it->is_directory(e2))
            kDirs.push_back(n);
        if (kDirs.size() >= 2000)
            break;
    }
    std::sort(kDirs.begin(), kDirs.end(), [](const std::string& a, const std::string& b) {
        std::string x = a, y = b;
        std::transform(x.begin(), x.end(), x.begin(), [](unsigned char c) { return (char)std::tolower(c); });
        std::transform(y.begin(), y.end(), y.begin(), [](unsigned char c) { return (char)std::tolower(c); });
        return x < y;
    });
    u.kBrowse = k;
    u.kBrowseDirs = std::move(kDirs);
    u.iPageFrames = 0;
    u.kMessage.clear();
}

// Drives on Windows; the root, home and mounted disks elsewhere (the Deck's SD card is under /run/media).
void FindRoots(Ui& u)
{
    u.kRoots.clear();
    std::error_code e;
#ifdef _WIN32
    DWORD uiDrives = GetLogicalDrives();
    for (int i = 0; i < 26; i++)
        if (uiDrives & (1u << i))
        {
            std::string d = std::string(1, (char)('A' + i)) + ":\\";
            u.kRoots.push_back({d, d});
        }
    u.kRoots.push_back({"Home", HomeDir()});
#else
    u.kRoots.push_back({"Home", HomeDir()});
    u.kRoots.push_back({"/", "/"});
    std::vector<std::string> kMounts = {"/Volumes", "/media", "/run/media"};
    const char* pUser = getenv("USER");
    if (pUser)
    {
        kMounts.push_back(std::string("/media/") + pUser);
        kMounts.push_back(std::string("/run/media/") + pUser);
    }
    for (const std::string& m : kMounts)
        for (const auto& d : fs::directory_iterator(m, e))
        {
            std::error_code e2;
            std::string n = d.path().filename().string();
            if (d.is_directory(e2) && !n.empty() && n[0] != '.' && (pUser == 0 || n != pUser))
                u.kRoots.push_back({n, d.path().string()});
        }
#endif
}

void OpenBrowser(Ui& u)
{
    std::error_code e;
    std::string k = u.acPath;
    FindRoots(u);
    OpenPage(u, PAGE_BROWSER);
    BrowseTo(u, !k.empty() && fs::is_directory(k, e) ? k : HomeDir());
}

// Focus the row just drawn during a page's first frames, so one confirm (Enter, A) takes it.
void FocusFirst(Ui& u)
{
    if (u.iPageFrames >= 3)
        return;
    ImGui::FocusWindow(ImGui::GetCurrentWindow());
    ImGui::SetFocusID(ImGui::GetItemID(), ImGui::GetCurrentWindow());
    ImGui::SetNavCursorVisible(true);
    if (!u.kRows.empty())
        u.kRows.back().bFocused = true;
}

void PageInstalls(Ui& u, float x, float y, float w)
{
    State& s = *u.s;
    bool bChange = s.bSetupDone && s.kGone.empty() && ValidGameFolder(s.kGameFolder);
    Heading(u, x, y, s.kGone.empty() ? (bChange ? "Game folder" : "Welcome") : "The game folder is gone");
    std::string kIntro =
        s.kGone.empty()
            ? std::string(product::kProductName) +
                  " plays your own copy of the 2006 Oblivion. Choose the install to use; you can change it later "
                  "on About."
            : s.kGone + " no longer holds Oblivion. Choose another install.";
    Text(u, u.kFonts.pBody, 18, x, y + 40, kText, kIntro, w);
    Report(u, "setup-gone", "Gone", s.kGone);
    Text(u, u.kFonts.pItalic, 16, x, y + 100, kFaint, "Found on this computer:");
    float yy = y + 128;
    for (size_t i = 0; i < s.kInstalls.size() && i < 6; i++)
    {
        const Install& k = s.kInstalls[i];
        std::string id = "install:" + std::to_string(i);
        bool b = RowButton(u, id.c_str(), x, yy, w, 52);
        Report(u, id, k.kSource, k.kPath);
        if (i == 0)
            FocusFirst(u);
        SpacedText(ImGui::GetWindowDrawList(), u.kFonts.pNav, u.S(17), u.P(x + 8, yy + 6), kHeading, k.kSource.c_str(),
                   u.S(1));
        Text(u, u.kFonts.pBody, 16, x + 8, yy + 28, kMuted, k.kPath, w - 16);
        ImGui::GetWindowDrawList()->AddLine(u.P(x, yy + 52), u.P(x + w, yy + 52), kGoldLine, 1.0f);
        if (b)
            TryFolder(u, k.kPath);
        yy += 58;
    }
    yy += 16;
    float bwOther = ButtonW(u, "Choose another folder", 240), bwKeep = ButtonW(u, "Keep the current folder", 240);
    if (GoldButton(u, "setup-other", "Choose another folder", x, yy, bwOther, 44, true, false))
        OpenPage(u, PAGE_FOLDER);
    if (bChange &&
        GoldButton(u, "setup-cancel", "Keep the current folder", x + bwOther + 16, yy, bwKeep, 44, true, false))
        OpenPage(u, PAGE_TABS);
}

void PageFolder(Ui& u, float x, float y, float w)
{
    State& s = *u.s;
    Heading(u, x, y, "Where is Oblivion?");
    Text(u, u.kFonts.pBody, 18, x, y + 40, kText,
         s.kInstalls.empty()
             ? "Oblivion was not found on this computer. Choose the folder that holds Data/Oblivion.esm "
               "(the 2006 game from Steam, GOG or the disc, not Oblivion Remastered)."
             : "Choose the folder that holds Data/Oblivion.esm.",
         w);
    ImGui::SetCursorScreenPos(u.P(x, y + 100));
    ImGui::PushItemWidth(u.S(w));
    ImGui::PushFont(u.kFonts.pBody);
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(u.S(12), u.S(10)));
    if (u.iPageFrames == 0)
        ImGui::SetKeyboardFocusHere();
    bool go = ImGui::InputText("##path", u.acPath, sizeof(u.acPath), ImGuiInputTextFlags_EnterReturnsTrue);
    Report(u, "folder-path", "Folder", u.acPath);
    float by = (ImGui::GetItemRectMax().y - u.kOrigin.y) / u.fScale + 18;   // below the field, never over it
    ImGui::PopStyleVar();
    ImGui::PopFont();
    ImGui::PopItemWidth();
    float bx = x;
    float bwBrowse = ButtonW(u, "Browse\xE2\x80\xA6", 150), bwOwn = ButtonW(u, "Folder browser", 150);
    float bwBack = ButtonW(u, "Back", 110), bwUse = ButtonW(u, "Use this folder", 200);
    if (GoldButton(u, "folder-browse", "Browse\xE2\x80\xA6", bx, by, bwBrowse, 44, true, false))
    {
        std::string k;
        switch (PickFolder(u.acPath[0] ? std::string(u.acPath) : HomeDir(), k))
        {
            case PICK_OK:
                snprintf(u.acPath, sizeof(u.acPath), "%s", k.c_str());
                TryFolder(u, k);
                break;
            case PICK_NONE: OpenBrowser(u); break;
            default: break;
        }
        if (u.pWindow)
            SDL_RaiseWindow(u.pWindow);
    }
    bx += bwBrowse + 16;
    if (GoldButton(u, "folder-own-browser", "Folder browser", bx, by, bwOwn, 44, true, false))
        OpenBrowser(u);
    bx += bwOwn + 16;
    go |= GoldButton(u, "folder-use", "Use this folder", x + w - bwUse, by, bwUse, 44, true, false);
    if (go)
        TryFolder(u, u.acPath);
    if (!s.kInstalls.empty() || (s.bSetupDone && ValidGameFolder(s.kGameFolder)))
        if (GoldButton(u, "setup-back", "Back", bx, by, bwBack, 44, true, false))
            OpenPage(u, s.kInstalls.empty() ? PAGE_TABS : PAGE_INSTALLS);
    Text(u, u.kFonts.pItalic, 16, x, by + 66, kFaint, "Looked in:");
    float yy = by + 92;
    for (size_t i = 0; i < s.kTried.size() && i < 7; i++)
    {
        std::string id = "tried:" + std::to_string(i);
        if (RowButton(u, id.c_str(), x, yy, w, 28))
            snprintf(u.acPath, sizeof(u.acPath), "%s", s.kTried[i].c_str());
        Report(u, id, s.kTried[i], "");
        Text(u, u.kFonts.pBody, 16, x + 8, yy + 4, kMuted, s.kTried[i]);
        yy += 30;
    }
}

void PageBrowser(Ui& u, float x, float y, float w)
{
    Heading(u, x, y, "Choose a folder");
    Text(u, u.kFonts.pBody, 17, x, y + 38, kText, u.kBrowse, w);
    Report(u, "browse-folder", "Folder", u.kBrowse);
    float by = y + 70;
    float bwUse = ButtonW(u, "Use this folder", 200), bwUp = ButtonW(u, "Up", 90), bwBack = ButtonW(u, "Back", 110);
    bool bUse = GoldButton(u, "browse-use", "Use this folder", x, by, bwUse, 40, true, false);
    FocusFirst(u);
    if (GoldButton(u, "browse-up", "Up", x + bwUse + 16, by, bwUp, 40, true, false))
    {
        fs::path p = fs::path(u.kBrowse).parent_path();
        if (!p.empty() && p.string() != u.kBrowse)
            BrowseTo(u, p.string());
    }
    if (GoldButton(u, "setup-back", "Back", x + bwUse + bwUp + 32, by, bwBack, 40, true, false))
        OpenPage(u, PAGE_FOLDER);
    float rx = x;
    float ry = by + 54;
    for (size_t i = 0; i < u.kRoots.size() && i < 10; i++)
    {
        std::string id = "browse-root:" + std::to_string(i);
        float rw = ButtonW(u, u.kRoots[i].first, 70);
        if (rx + rw > x + w)
            break;
        bool b = GoldButton(u, id.c_str(), u.kRoots[i].first.c_str(), rx, ry, rw, 32, true, false);
        u.kRows.back().kValue = u.kRoots[i].second;
        if (b)
        {
            BrowseTo(u, u.kRoots[i].second);
            break;
        }
        rx += rw + 10;
    }
    // the sub-folders, in a scrolling list
    float ly = ry + 48, lh = 676 - ly;
    ImGui::SetCursorScreenPos(u.P(x - 6, ly));
    ImGui::BeginChild("browse-list", ImVec2(u.S(w + 12), u.S(lh)), ImGuiChildFlags_NavFlattened,
                      ImGuiWindowFlags_NoBackground);
    std::string kTo;
    for (size_t i = 0; i < u.kBrowseDirs.size(); i++)
    {
        const std::string& n = u.kBrowseDirs[i];
        ImGui::SetCursorPos(ImVec2(u.S(6), u.S(i * 32.0f)));
        std::string id = "browse:" + n;
        bool b = ImGui::InvisibleButton(id.c_str(), ImVec2(u.S(w), u.S(30)));
        ImVec2 a = ImGui::GetItemRectMin(), z = ImGui::GetItemRectMax();
        if (ImGui::IsItemHovered() || ImGui::IsItemFocused())
            ImGui::GetWindowDrawList()->AddRectFilled(a, z, IM_COL32(0xd4, 0xaf, 0x64, 0x22));
        if (ImGui::IsItemVisible())
            Report(u, id, n, "");
        ImGui::GetWindowDrawList()->AddText(u.kFonts.pBody, u.S(17), ImVec2(a.x + u.S(8), a.y + u.S(5)), kText,
                                            n.c_str());
        if (b)
            kTo = (fs::path(u.kBrowse) / n).string();
    }
    if (u.kBrowseDirs.empty())
        ImGui::GetWindowDrawList()->AddText(u.kFonts.pItalic, u.S(16), u.P(x + 4, ly + 6), kFaint, "No folders here.");
    ImGui::EndChild();
    if (!kTo.empty())
        BrowseTo(u, kTo);
    if (bUse)
    {
        snprintf(u.acPath, sizeof(u.acPath), "%s", u.kBrowse.c_str());
        TryFolder(u, u.kBrowse);
    }
    if (ImGui::IsKeyPressed(ImGuiKey_GamepadFaceLeft))   // X: up one folder
    {
        fs::path p = fs::path(u.kBrowse).parent_path();
        if (!p.empty() && p.string() != u.kBrowse)
            BrowseTo(u, p.string());
    }
}

void Frame(Ui& u)
{
    State& s = *u.s;
    u.kRows.clear();
    ImGuiIO& io = ImGui::GetIO();
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(io.DisplaySize);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::Begin("launcher", 0,
                 ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoMove |
                     ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBringToFrontOnFocus |
                     ImGuiWindowFlags_NoScrollWithMouse);
    ImGui::PopStyleVar();
    ImDrawList* d = ImGui::GetWindowDrawList();
    bool bGame = !s.kGameFolder.empty() && ValidGameFolder(s.kGameFolder);

    // header (design coords: content box 72..1208 x 56..744)
    std::string kName = product::kProductName;
    std::transform(kName.begin(), kName.end(), kName.begin(), ::toupper);
    SpacedText(d, u.kFonts.pTitle, u.S(50), u.P(72, 52), kHeading, kName.c_str(), u.S(8));
    Text(u, u.kFonts.pItalic, 20, 74, 112, kMuted, product::kTagline);
    std::string kFolder = bGame ? s.kGameFolder : std::string("not found");
    std::string kShort = kFolder;
    const char* pHome = getenv("HOME");
    if (pHome && kShort.rfind(pHome, 0) == 0)
        kShort = "~" + kShort.substr(strlen(pHome));
    // at most ~420 design px, shortened in the middle
    while (kShort.size() > 12 && TextW(u, u.kFonts.pBody, 17, kShort) > 420)
    {
        size_t m = kShort.find("\xE2\x80\xA6");
        if (m == std::string::npos)
            m = kShort.size() / 2;
        else
            kShort.erase(m, 3);
        kShort.replace(m - 1, 2, "\xE2\x80\xA6");
    }
    float fw = TextW(u, u.kFonts.pBody, 17, "Game folder  " + kShort + "  \xC2\xB7 found");
    Text(u, u.kFonts.pBody, 17, 1208 - fw, 62, kMuted, "Game folder");
    Text(u, u.kFonts.pBody, 17, 1208 - fw + TextW(u, u.kFonts.pBody, 17, "Game folder  "), 62, kText, kShort);
    Text(u, u.kFonts.pBody, 17, 1208 - TextW(u, u.kFonts.pBody, 17, "\xC2\xB7 found"), 62, bGame ? kGood : kBad,
         bGame ? "\xC2\xB7 found" : "\xC2\xB7 missing");
    if (NewerVersion(s.kLatestVersion, product::kVersion))
    {
        std::string k = "A new release is out \xC2\xB7 " + s.kLatestVersion;
        float nw = TextW(u, u.kFonts.pBody, 17, k) + 28;
        d->AddRect(u.P(1208 - nw, 94), u.P(1208, 126), kGold, 0, 0, u.S(1));
        Text(u, u.kFonts.pBody, 17, 1208 - nw + 14, 99, kNotice, k);
    }
    Rule(u, 72, 1208, 152);

    // the setup wizard: its page instead of the tabs, the footer only for messages
    if (u.iPage != PAGE_TABS)
    {
        int iPage = u.iPage;
        float wx = 160, wy = 178, ww = 960;
        if (iPage == PAGE_INSTALLS)
            PageInstalls(u, wx, wy, ww);
        else if (iPage == PAGE_FOLDER)
            PageFolder(u, wx, wy, ww);
        else if (iPage == PAGE_SETUP)
            PageSetup(u, wx, wy, ww);
        else
            PageBrowser(u, wx, wy, ww);
        if (u.iPage == iPage && ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight))   // B: back one page
        {
            if (iPage == PAGE_BROWSER)
                OpenPage(u, PAGE_FOLDER);
            else if (iPage == PAGE_FOLDER && !s.kInstalls.empty())
                OpenPage(u, PAGE_INSTALLS);
            else if (iPage == PAGE_SETUP && !u.kSetupAnswers.empty())
            {
                u.kSetupAnswers.pop_back();
                SetupStep(u);
            }
            else if (iPage == PAGE_SETUP)
                CloseSetup(u);
        }
        if (u.iPage != PAGE_TABS)
            Text(u, u.kFonts.pItalic, 17, 160, 696, u.kMessage.empty() ? kFaint : kBad,
                 u.kMessage.empty()
                     ? std::string(iPage == PAGE_SETUP
                                       ? "The mod stays off until it is installed. Play is possible without it."
                                       : "Choose your Oblivion to continue. Close the window to quit.")
                     : u.kMessage,
                 960);
        Report(u, "setup-message", "Message", u.kMessage);
        u.iPageFrames++;
        ImGui::End();
        return;
    }

    // side menu
    for (int t = 0; t < TAB_COUNT; t++)
    {
        float y = 176 + t * 52;
        ImGui::SetCursorScreenPos(u.P(72, y));
        std::string id = std::string("tab:") + kapTabs[t];
        ImGui::BeginDisabled(!bGame && t != TAB_ABOUT);
        if (ImGui::InvisibleButton(id.c_str(), ImVec2(u.S(200), u.S(46))))
            u.iTab = t;
        bool hot = ImGui::IsItemHovered() || ImGui::IsItemFocused();
        ImGui::EndDisabled();
        Report(u, id, kapTabs[t], u.iTab == t ? "open" : "");
        if (u.iTab == t)
            d->AddRectFilled(u.P(72, y), u.P(272, y + 46), kGoldBright);
        else if (hot)
            d->AddRectFilled(u.P(72, y), u.P(272, y + 46), IM_COL32(0xd4, 0xaf, 0x64, 0x30));
        SpacedText(d, u.kFonts.pNav, u.S(19), u.P(88, y + 12), u.iTab == t ? kInk : kHeading, kapTabs[t], u.S(2));
    }
    if (ImGui::IsKeyPressed(ImGuiKey_GamepadL1) && bGame)
        u.iTab = (u.iTab + TAB_COUNT - 1) % TAB_COUNT;
    if (ImGui::IsKeyPressed(ImGuiKey_GamepadR1) && bGame)
        u.iTab = (u.iTab + 1) % TAB_COUNT;
    if (ImGui::IsKeyPressed(ImGuiKey_GamepadFaceRight) && u.kRenaming.empty())
        u.iTab = TAB_PLAY;

    // content
    float cx = 308, cy = 178, cw = 900;
    if (!bGame)
    {
        if (u.iTab == TAB_ABOUT)
            TabAbout(u, cx, cy, cw);
        else
            PageFolder(u, cx, cy, cw);   // not reached: the wizard opens first without a game
    }
    else
        switch (u.iTab)
        {
            case TAB_PLAY: TabPlay(u, cx, cy, cw); break;
            case TAB_EXPANSIONS: TabExpansions(u, cx, cy, cw); break;
            case TAB_MODS: TabMods(u, cx, cy, cw); break;
            case TAB_PROFILES: TabProfiles(u, cx, cy, cw); break;
            default: TabAbout(u, cx, cy, cw); break;
        }

    // footer
    Text(u, u.kFonts.pBody, 19, 72, 695, kMuted, "Profile");
    bool bNext = GoldButton(u, "profile-next", (s.kProfile + "   ").c_str(), 150, 684, 200, 44, bGame, false);
    {
        float tx = 150 + 100 + TextW(u, u.kFonts.pNav, 17, s.kProfile) / 2 + 8;
        ImGui::GetWindowDrawList()->AddTriangleFilled(u.P(tx, 701), u.P(tx + 10, 701), u.P(tx + 5, 707),
                                                      bGame ? kText : kFaint);
    }
    if (bNext)
    {
        auto it = std::find(s.kProfiles.begin(), s.kProfiles.end(), s.kProfile);
        size_t i = it == s.kProfiles.end() ? 0 : (size_t)(it - s.kProfiles.begin() + 1) % s.kProfiles.size();
        ChangeProfile(u, s.kProfiles[i]);
    }
    size_t ip = std::find(s.kProfiles.begin(), s.kProfiles.end(), s.kProfile) - s.kProfiles.begin();
    int iSaves = ip < u.kSaves.size() ? u.kSaves[ip] : 0;
    int iMods = ModsOn(s);
    std::string kSum = std::to_string(iSaves) + (iSaves == 1 ? " save \xC2\xB7 " : " saves \xC2\xB7 ") +
                       std::to_string(iMods) + (iMods == 1 ? " mod" : " mods");
    Text(u, u.kFonts.pItalic, 17, 368, 696, kFaint, u.kMessage.empty() ? kSum : u.kMessage, 560);
    bool busy = UnpackBusy(0);
    if (GoldButton(u, "play", "PLAY", 968, 676, 240, 60, bGame && !busy, true))
        u.bPlay = true;
    if (u.iFocusPlay > 0 && bGame)   // PLAY has the focus at start and after the wizard: Enter or A plays
    {
        ImGui::FocusWindow(ImGui::GetCurrentWindow());
        ImGui::SetFocusID(ImGui::GetItemID(), ImGui::GetCurrentWindow());
        ImGui::SetNavCursorVisible(true);
        if (!u.kRows.empty())
            u.kRows.back().bFocused = true;
        u.iFocusPlay--;
    }
    ImGui::End();
}

void ApplyStyle()
{
    ImGuiStyle& st = ImGui::GetStyle();
    st.Colors[ImGuiCol_NavHighlight] = ImVec4(0.83f, 0.69f, 0.39f, 1.0f);
    st.Colors[ImGuiCol_FrameBg] = ImVec4(0.11f, 0.06f, 0.05f, 1.0f);
    st.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.16f, 0.09f, 0.07f, 1.0f);
    st.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.18f, 0.10f, 0.08f, 1.0f);
    st.Colors[ImGuiCol_Text] = ImVec4(0.94f, 0.89f, 0.77f, 1.0f);
    st.Colors[ImGuiCol_TextSelectedBg] = ImVec4(0.72f, 0.57f, 0.29f, 0.5f);
    st.Colors[ImGuiCol_Border] = ImVec4(0.72f, 0.57f, 0.29f, 1.0f);
    st.FrameBorderSize = 1.0f;
    st.FramePadding = ImVec2(10, 8);
}
}  // namespace

const std::vector<Row>* s_pRows;

const std::vector<Row>& Rows()
{
    static const std::vector<Row> kNone;
    return s_pRows ? *s_pRows : kNone;
}

bool RunScreen(State& s)
{
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) < 0)
    {
        fprintf(stderr, "launcher: SDL_Init failed (%s), starting the game\n", SDL_GetError());
        return true;
    }
    SDL_DisplayMode kMode;
    int iW = 1280, iH = 800;
    if (SDL_GetDesktopDisplayMode(0, &kMode) == 0)
    {
        iW = std::min(iW, (int)(kMode.w * 0.85f));
        iH = std::min(iH, (int)(kMode.h * 0.85f));
        if (kMode.w == 1280 && kMode.h == 800)   // the Steam Deck: fill the screen
            iW = 1280, iH = 800;
    }
    Uint32 uiFlags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI;
    const char* pDeck = getenv("SteamDeck");
    if (pDeck && !strcmp(pDeck, "1"))
        uiFlags |= SDL_WINDOW_FULLSCREEN_DESKTOP;
    std::string kTitle = std::string(product::kProductName) + " \xE2\x80\x94 Launcher";
    const char* pBackground = getenv("VIBLIVION_BACKGROUND");
    bool bBackground = pBackground && !strcmp(pBackground, "1");
    if (bBackground)
        SDL_SetHint(SDL_HINT_WINDOW_NO_ACTIVATION_WHEN_SHOWN, "1");
#ifdef __APPLE__
    if (bBackground)
    {
        // as PlatformSDL: a regular app the user can click into, not brought to the front
        void* pApp = ((void* (*)(void*, void*))objc_msgSend)(objc_getClass("NSApplication"),
                                                             sel_registerName("sharedApplication"));
        ((signed char (*)(void*, void*, long))objc_msgSend)(pApp, sel_registerName("setActivationPolicy:"), 0);
    }
#endif
    SDL_Window* w = SDL_CreateWindow(kTitle.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, iW, iH, uiFlags);
    SDL_Renderer* r = w ? SDL_CreateRenderer(w, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC) : 0;
    if (!r)
    {
        fprintf(stderr, "launcher: no window (%s), starting the game\n", SDL_GetError());
        if (w)
            SDL_DestroyWindow(w);
        SDL_QuitSubSystem(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER);
        return true;
    }
    SetAppIcon(w);
    SDL_SetWindowMinimumSize(w, 960, 600);
    ImGuiContext* pCtx = ImGui::CreateContext();
    ImGuiSdlInit(w, r);
    ApplyStyle();
    Ui u;
    u.s = &s;
    u.pWindow = w;
    u.pRenderer = r;
    u.pBackground = MakeBackground();
    s_pRows = &u.kRows;
    if (!s.kGameFolder.empty())
        LoadProfile(s);
    if (s.bWizard)
        OpenPage(u, s.kInstalls.empty() ? PAGE_FOLDER : PAGE_INSTALLS);
    for (const std::string& p : s.kProfiles)
        u.kSaves.push_back(SaveCount(s, p));
    StartUnpacking(s);
    StartUpdateCheck(s);
    int iGeneration = UnpackGeneration();
    std::error_code eMods;
    fs::file_time_type tModsSeen = fs::last_write_time(fs::path(s.kLauncherDir) / "Mods", eMods);
    // Choices are kept as they change (Plugins.txt, Mods.txt, launcher.ini), not only at Play.
    auto Signature = [&s]() {
        std::string k = s.kProfile + "|" + (s.bSkip ? "1" : "0") + (s.bUpdateCheck ? "1" : "0") + "|";
        for (const Expansion& e : s.kExpansions)
            k += e.bOn ? '1' : '0';
        for (const Mod& m : s.kMods)
            k += "|" + m.kName + (m.bOn ? "+" : "-");
        return k;
    };
    std::string kSaved = Signature();
    while (!u.bPlay && !u.bQuit)
    {
        SDL_Event e;
        while (SDL_PollEvent(&e))
        {
            ImGuiSdlProcessEvent(e);
            if (e.type == SDL_QUIT)
                u.bQuit = true;
        }
        int ww, wh;
        SDL_GetWindowSize(w, &ww, &wh);
        u.kSize = ImVec2((float)ww, (float)wh);
        u.fScale = std::min(ww / 1280.0f, wh / 800.0f);
        u.kOrigin = ImVec2((ww - 1280 * u.fScale) / 2, (wh - 800 * u.fScale) / 2);
        int pw, ph;
        SDL_GetRendererOutputSize(r, &pw, &ph);
        float fFont = u.fScale * (ww ? (float)pw / ww : 1.0f);
        if (std::fabs(fFont - u.fFontScale) > 0.05f * u.fFontScale || !u.fFontScale)
        {
            u.fFontScale = fFont;
            u.kFonts.Load(u.fScale, ww ? (float)pw / ww : 1.0f);   // Load applies the pixel density itself
            ImGuiSdlRebuildFonts();
        }
        if (UnpackGeneration() != iGeneration)
        {
            iGeneration = UnpackGeneration();
            ScanMods(s);
        }
        if (ImGui::GetFrameCount() % 30 == 0 && !UnpackBusy(0))   // mods added or removed while open
        {
            std::error_code e;
            auto tMods = fs::last_write_time(fs::path(s.kLauncherDir) / "Mods", e);
            if (!e && tMods != tModsSeen)
            {
                tModsSeen = tMods;
                ScanMods(s);
                StartUnpacking(s);
            }
        }
        int iReqW, iReqH;
        if (TakeSizeRequest(&iReqW, &iReqH))
            SDL_SetWindowSize(w, iReqW, iReqH);
        switch (TakeAction())
        {
            case 1: u.bPlay = u.iPage == PAGE_TABS && ValidGameFolder(s.kGameFolder) && !UnpackBusy(0); break;
            case 2: u.bQuit = true; break;
            default: break;
        }
        PollUpdateCheck(s);
        ImGuiSdlNewFrame();
        ImGui::NewFrame();
        DrawFrame(u);
        Frame(u);
        ImGui::Render();
        SDL_SetRenderDrawColor(r, 0x0f, 0x08, 0x07, 0xff);
        SDL_RenderClear(r);
        ImGuiSdlRender(ImGui::GetDrawData());
        std::string kShot = TakeShotRequest();
        if (!kShot.empty())
        {
            int sw, sh;
            SDL_GetRendererOutputSize(r, &sw, &sh);
            SDL_Surface* pS = SDL_CreateRGBSurfaceWithFormat(0, sw, sh, 32, SDL_PIXELFORMAT_ARGB8888);
            if (!pS || SDL_RenderReadPixels(r, 0, SDL_PIXELFORMAT_ARGB8888, pS->pixels, pS->pitch) != 0 ||
                SDL_SaveBMP(pS, kShot.c_str()) != 0)
                fprintf(stderr, "launcher: shot %s failed: %s\n", kShot.c_str(), SDL_GetError());
            if (pS)
                SDL_FreeSurface(pS);
        }
        SDL_RenderPresent(r);
        u.bFirst = false;
        u.iFrames++;
        std::string kNow = Signature();
        if (kNow != kSaved && !s.kGameFolder.empty())
        {
            kSaved = kNow;
            WriteProfile(s);
            SaveIni(s);
        }
        UiHook(u.kRows);
    }
    s_pRows = 0;
    ImGuiSdlShutdown();
    ImGui::DestroyContext(pCtx);
    SDL_DestroyRenderer(r);
    SDL_DestroyWindow(w);
    SDL_QuitSubSystem(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER);
    return u.bPlay;
}
}  // namespace launcher
// NOLINTEND(bugprone-signed-bitwise)
