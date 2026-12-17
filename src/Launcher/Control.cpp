// vibctl and the launcher (openspec: live-control). In development builds a check can drive the launcher through a
// small command file: VIBLIVION_LAUNCHER_CONTROL=<dir> makes the launcher write <dir>/launcher-state.json every few
// frames (its rows) and run the commands vibctl appends to <dir>/launcher-commands.txt (click ID, key NAME, play,
// quit). The game's own vibctl listener takes over once the game starts.
#include "Launcher/Launcher.h"
#include "Launcher/Ui.h"
#include "imgui.h"
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>

namespace fs = std::filesystem;

namespace launcher
{
namespace
{
std::string Escape(const std::string& s)
{
    std::string o;
    for (char c : s)
    {
        if (c == '"' || c == '\\')
            o += '\\';
        if ((unsigned char)c >= 0x20)
            o += c;
    }
    return o;
}

size_t s_uiRead;          // bytes of the command file already run
std::string s_kShot;      // a screenshot to save after the next frame
int s_iAction;            // 1 play, 2 quit
int s_iSizeW, s_iSizeH;   // a window size vibctl asked for
int s_iFrame;
int s_iClickFrames;
}  // namespace

bool TakeSizeRequest(int* apW, int* apH)
{
    if (!s_iSizeW)
        return false;
    *apW = s_iSizeW;
    *apH = s_iSizeH;
    s_iSizeW = s_iSizeH = 0;
    return true;
}

int TakeAction()
{
    int i = s_iAction;
    s_iAction = 0;
    return i;
}

std::string TakeShotRequest()
{
    std::string k = s_kShot;
    s_kShot.clear();
    return k;
}

void UiHook(std::vector<Row>& akRows)
{
    const char* pDir = getenv("VIBLIVION_LAUNCHER_CONTROL");
    if (!pDir || !*pDir)
        return;
    s_iFrame++;
    // commands
    std::ifstream f(fs::path(pDir) / "launcher-commands.txt", std::ios::binary);
    if (f)
    {
        f.seekg(0, std::ios::end);
        size_t n = (size_t)f.tellg();
        if (s_iFrame == 1)   // a restart (execv) keeps the file: run only what is appended from now on
            s_uiRead = n;
        if (n > s_uiRead)
        {
            f.seekg((std::streamoff)s_uiRead);
            std::string kNew(n - s_uiRead, '\0');
            f.read(&kNew[0], (std::streamsize)kNew.size());
            size_t uiEnd = kNew.rfind('\n');
            if (uiEnd != std::string::npos)
            {
                s_uiRead += uiEnd + 1;
                size_t p = 0;
                while (p <= uiEnd)
                {
                    size_t q = kNew.find('\n', p);
                    std::string l = kNew.substr(p, q - p);
                    p = q + 1;
                    if (l.rfind("click ", 0) == 0)
                    {
                        std::string id = l.substr(6);
                        for (const Row& r : akRows)
                            if (r.kId == id || r.kLabel == id)
                            {
                                ImGuiIO& io = ImGui::GetIO();
                                float x = r.fX + r.fW / 2, y = r.fY + r.fH / 2;
                                io.AddMousePosEvent(x, y);
                                s_iClickFrames = 2;
                                break;
                            }
                    }
                    else if (l.rfind("shot ", 0) == 0)
                        s_kShot = l.substr(5);
                    else if (l.rfind("size ", 0) == 0)
                    {
                        char* pEnd = 0;
                        s_iSizeW = (int)strtol(l.c_str() + 5, &pEnd, 10);
                        s_iSizeH = (int)strtol(pEnd, 0, 10);
                    }
                    else if (l == "play")
                        s_iAction = 1;
                    else if (l == "quit")
                        s_iAction = 2;
                    else if (l == "key enter")
                    {
                        ImGui::GetIO().AddKeyEvent(ImGuiKey_Enter, true);
                        ImGui::GetIO().AddKeyEvent(ImGuiKey_Enter, false);
                    }
                    else if (l == "key escape")
                    {
                        ImGui::GetIO().AddKeyEvent(ImGuiKey_Escape, true);
                        ImGui::GetIO().AddKeyEvent(ImGuiKey_Escape, false);
                    }
                    else if (l == "key selectall")   // Ctrl+A (Cmd+A on macOS) in the focused text field
                    {
                        ImGuiKey kMod = ImGui::GetIO().ConfigMacOSXBehaviors ? ImGuiMod_Super : ImGuiMod_Ctrl;
                        ImGui::GetIO().AddKeyEvent(kMod, true);
                        ImGui::GetIO().AddKeyEvent(ImGuiKey_A, true);
                        ImGui::GetIO().AddKeyEvent(ImGuiKey_A, false);
                        ImGui::GetIO().AddKeyEvent(kMod, false);
                    }
                    else if (l.rfind("type ", 0) == 0)   // text into the focused text field
                        ImGui::GetIO().AddInputCharactersUTF8(l.c_str() + 5);
                }
            }
        }
    }
    // a click as two frames: down, then up, at the row's centre
    if (s_iClickFrames > 0)
    {
        ImGui::GetIO().AddMouseButtonEvent(0, s_iClickFrames == 2);
        s_iClickFrames--;
    }
    if (s_iFrame % 5 && s_iFrame > 2)
        return;
    fs::path kOut = fs::path(pDir) / "launcher-state.json";
    fs::path kTmp = kOut;
    kTmp += ".tmp";
    {
        std::ofstream o(kTmp, std::ios::trunc);
        o << "{\"launcher\":true,\"busy\":" << (UnpackBusy(0) ? "true" : "false") << ",\"profile\":\""
          << Escape(Get().kProfile) << "\",\"rows\":[";
        for (size_t i = 0; i < akRows.size(); i++)
        {
            const Row& r = akRows[i];
            char ac[160];
            snprintf(ac, sizeof(ac), "\"x\":%.0f,\"y\":%.0f,\"w\":%.0f,\"h\":%.0f,\"focused\":%s", r.fX, r.fY, r.fW,
                     r.fH, r.bFocused ? "true" : "false");
            o << (i ? "," : "") << "{\"id\":\"" << Escape(r.kId) << "\",\"label\":\"" << Escape(r.kLabel)
              << "\",\"value\":\"" << Escape(r.kValue) << "\"," << ac << "}";
        }
        o << "]}\n";
    }
    std::error_code e;
    fs::rename(kTmp, kOut, e);
}
}  // namespace launcher
