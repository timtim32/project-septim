// The system folder picker for the setup wizard's Browse (openspec: game-folder, "Choosing a folder"): the common
// dialog on Windows, NSOpenPanel on macOS (through the Objective-C runtime, as Ui.cpp does), zenity or kdialog on
// Linux. Where there is none (Steam's Game Mode, no desktop, VIBLIVION_NO_FOLDER_PICKER=1 for checks), the wizard
// uses its own folder browser instead.
#include "Launcher/FolderPicker.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#ifdef _WIN32
#include <windows.h>
#include <shobjidl.h>
#elif defined(__APPLE__)
#include <objc/message.h>
#include <objc/runtime.h>
#endif

namespace launcher
{
namespace
{
bool EnvSet(const char* apName)
{
    const char* p = getenv(apName);
    return p && *p && strcmp(p, "0") != 0;
}

#if !defined(_WIN32) && !defined(__APPLE__)
// A path for a shell command line, in single quotes.
std::string Quote(const std::string& k)
{
    std::string r = "'";
    for (char c : k)
        r += c == '\'' ? std::string("'\\''") : std::string(1, c);
    return r + "'";
}

bool Have(const char* apTool)
{
    std::string k = std::string("command -v ") + apTool + " >/dev/null 2>&1";
    return system(k.c_str()) == 0;
}
#endif
}  // namespace

PickResult PickFolder(const std::string& akStart, std::string& akOut)
{
    if (EnvSet("VIBLIVION_NO_FOLDER_PICKER") || EnvSet("SteamGamepadUI") || EnvSet("SteamDeck"))
        return PICK_NONE;
#ifdef _WIN32
    HRESULT hInit = CoInitializeEx(0, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    PickResult r = PICK_NONE;
    IFileOpenDialog* pDlg = 0;
    if (SUCCEEDED(CoCreateInstance(CLSID_FileOpenDialog, 0, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&pDlg))))
    {
        DWORD uiOpt = 0;
        pDlg->GetOptions(&uiOpt);
        pDlg->SetOptions(uiOpt | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM | FOS_PATHMUSTEXIST);
        pDlg->SetTitle(L"Where is Oblivion?");
        if (!akStart.empty())
        {
            wchar_t awStart[MAX_PATH] = {};
            MultiByteToWideChar(CP_UTF8, 0, akStart.c_str(), -1, awStart, MAX_PATH);
            IShellItem* pStart = 0;
            if (SUCCEEDED(SHCreateItemFromParsingName(awStart, 0, IID_PPV_ARGS(&pStart))))
            {
                pDlg->SetFolder(pStart);
                pStart->Release();
            }
        }
        r = PICK_CANCELLED;
        IShellItem* pItem = 0;
        if (SUCCEEDED(pDlg->Show(0)) && SUCCEEDED(pDlg->GetResult(&pItem)))
        {
            PWSTR pw = 0;
            if (SUCCEEDED(pItem->GetDisplayName(SIGDN_FILESYSPATH, &pw)))
            {
                char ac[4096] = {};
                WideCharToMultiByte(CP_UTF8, 0, pw, -1, ac, sizeof(ac), 0, 0);
                akOut = ac;
                r = PICK_OK;
                CoTaskMemFree(pw);
            }
            pItem->Release();
        }
        pDlg->Release();
    }
    if (SUCCEEDED(hInit))
        CoUninitialize();
    return r;
#elif defined(__APPLE__)
    typedef void* (*Msg)(void*, SEL);
    typedef void* (*MsgP)(void*, SEL, void*);
    typedef void (*MsgB)(void*, SEL, signed char);
    typedef long (*MsgL)(void*, SEL);
    Class cPanel = objc_getClass("NSOpenPanel");
    if (!cPanel)
        return PICK_NONE;
    void* pApp = ((Msg)objc_msgSend)((void*)objc_getClass("NSApplication"), sel_registerName("sharedApplication"));
    ((MsgB)objc_msgSend)(pApp, sel_registerName("activateIgnoringOtherApps:"), 1);
    void* pPanel = ((Msg)objc_msgSend)((void*)cPanel, sel_registerName("openPanel"));
    ((MsgB)objc_msgSend)(pPanel, sel_registerName("setCanChooseDirectories:"), 1);
    ((MsgB)objc_msgSend)(pPanel, sel_registerName("setCanChooseFiles:"), 0);
    ((MsgB)objc_msgSend)(pPanel, sel_registerName("setAllowsMultipleSelection:"), 0);
    void* pStr = (void*)objc_getClass("NSString");
    typedef void* (*MsgS)(void*, SEL, const char*);
    void* pTitle = ((MsgS)objc_msgSend)(pStr, sel_registerName("stringWithUTF8String:"), "Where is Oblivion?");
    ((MsgP)objc_msgSend)(pPanel, sel_registerName("setMessage:"), pTitle);
    if (!akStart.empty())
    {
        void* pPath = ((MsgS)objc_msgSend)(pStr, sel_registerName("stringWithUTF8String:"), akStart.c_str());
        void* pUrl = ((MsgP)objc_msgSend)((void*)objc_getClass("NSURL"), sel_registerName("fileURLWithPath:"), pPath);
        ((MsgP)objc_msgSend)(pPanel, sel_registerName("setDirectoryURL:"), pUrl);
    }
    long iResult = ((MsgL)objc_msgSend)(pPanel, sel_registerName("runModal"));
    if (iResult != 1)   // NSModalResponseOK
        return PICK_CANCELLED;
    void* pUrl = ((Msg)objc_msgSend)(pPanel, sel_registerName("URL"));
    void* pPath = pUrl ? ((Msg)objc_msgSend)(pUrl, sel_registerName("path")) : 0;
    typedef const char* (*MsgC)(void*, SEL);
    const char* p = pPath ? ((MsgC)objc_msgSend)(pPath, sel_registerName("UTF8String")) : 0;
    if (!p)
        return PICK_CANCELLED;
    akOut = p;
    return PICK_OK;
#else
    if (!getenv("DISPLAY") && !getenv("WAYLAND_DISPLAY"))
        return PICK_NONE;
    std::string k;
    std::string kStart = akStart.empty() ? std::string(getenv("HOME") ? getenv("HOME") : "/") : akStart;
    if (Have("zenity"))
        k = "zenity --file-selection --directory --title='Where is Oblivion?' --filename=" + Quote(kStart + "/") +
            " 2>/dev/null";
    else if (Have("kdialog"))
        k = "kdialog --getexistingdirectory " + Quote(kStart) + " --title 'Where is Oblivion?' 2>/dev/null";
    else
        return PICK_NONE;
    FILE* f = popen(k.c_str(), "r");
    if (!f)
        return PICK_NONE;
    char ac[4096] = {};
    std::string kOut;
    while (fgets(ac, sizeof(ac), f))
        kOut += ac;
    int iStatus = pclose(f);
    while (!kOut.empty() && (kOut.back() == '\n' || kOut.back() == '\r'))
        kOut.pop_back();
    if (iStatus != 0 || kOut.empty())
        return PICK_CANCELLED;
    akOut = kOut;
    return PICK_OK;
#endif
}
}  // namespace launcher
