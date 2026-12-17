// See Launcher.h. Run decides whether this run shows the launcher, sets up the game folder and profile, and returns.
#include "Launcher/Launcher.h"
#include "Launcher/Product.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#ifdef _WIN32
#include <windows.h>
#elif defined(__APPLE__)
#include <CoreGraphics/CoreGraphics.h>
#endif

namespace fs = std::filesystem;

namespace launcher
{
namespace
{
State s_kState;
bool s_bEnabled;

const char* Env(const char* apName)
{
    const char* p = getenv(apName);
    return p && *p ? p : 0;
}

void SetEnv(const char* apName, const char* apValue)
{
#ifdef _WIN32
    _putenv_s(apName, apValue ? apValue : "");
#else
    if (apValue)
        setenv(apName, apValue, 1);
    else
        unsetenv(apName);
#endif
}

// Shift held while the binary starts shows the launcher although skip is set.
bool ShiftHeld()
{
#ifdef _WIN32
    return (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
#elif defined(__APPLE__)
    return (CGEventSourceFlagsState(kCGEventSourceStateCombinedSessionState) & kCGEventFlagMaskShift) != 0;
#else
    return false;   // Linux and the Deck: the main menu's Launcher button
#endif
}
}  // namespace

State& Get() { return s_kState; }
bool Enabled() { return s_bEnabled; }

bool Run()
{
    const char* pForce = Env("VIBLIVION_LAUNCHER");
    bool bDevRun = Env("VIBLIVION_USER_DIR") && !Env("VIBLIVION_PROFILE");
    if ((pForce && !strcmp(pForce, "0")) || (bDevRun && !(pForce && !strcmp(pForce, "1"))))
    {
        fprintf(stderr, "launcher: off (%s)\n", bDevRun ? "development run" : "VIBLIVION_LAUNCHER=0");
        return true;
    }
    s_bEnabled = true;
    State& s = s_kState;
    // A check of the launcher (VIBLIVION_LAUNCHER=1 in a run): the launcher folder inside the run folder (or one the
    // check prepared), and Default stays the run folder, whose Local vibctl copies rather than links.
    s.kLauncherDir = bDevRun ? (fs::path(Env("VIBLIVION_USER_DIR")) / "Launcher").string() : DefaultLauncherDir();
    if (bDevRun && Env("VIBLIVION_LAUNCHER_DIR"))
        s.kLauncherDir = Env("VIBLIVION_LAUNCHER_DIR");
    s.kDefaultUserDir = bDevRun ? Env("VIBLIVION_USER_DIR") : "";
    std::error_code e;
    fs::create_directories(s.kLauncherDir, e);
    LoadIni(s);
    ScanProfiles(s);
    if (!s.kGameFolder.empty() && !ValidGameFolder(s.kGameFolder))
        s.kGone = s.kGameFolder;   // moved or deleted since the last run
    std::string kFound = FindGameFolder(s.kGone.empty() ? s.kGameFolder : std::string(), &s.kTried);
    s.kGameFolder = kFound;
    // The setup wizard (openspec: game-folder): every install, the one in use first when no known place lists it.
    s.kInstalls = FindInstalls(0);
    if (!kFound.empty() &&
        std::none_of(s.kInstalls.begin(), s.kInstalls.end(), [&](const Install& i) { return i.kPath == kFound; }))
        s.kInstalls.insert(s.kInstalls.begin(), {"In use", kFound});
    // A development run (a check) has its game folder from the run: the wizard only when there is none.
    s.bWizard = (!s.bSetupDone && !bDevRun) || kFound.empty() || !s.kGone.empty();
    bool bShow = !s.bSkip || s.bWizard || Env("VIBLIVION_LAUNCHER_SHOW") || ShiftHeld();
    SetEnv("VIBLIVION_LAUNCHER_SHOW", 0);
    fprintf(stderr, "launcher: on, folder %s, game %s, profile %s%s\n", s.kLauncherDir.c_str(),
            kFound.empty() ? "(not found)" : kFound.c_str(), s.kProfile.c_str(), bShow ? "" : ", skipped");
    if (bShow)
    {
        if (!RunScreen(s))
        {
            DetachUpdateCheck();
            FinishUnpacking();
            fprintf(stderr, "launcher: quit\n");
            return false;
        }
        DetachUpdateCheck();
        FinishUnpacking();
        WriteProfile(s);
    }
    ApplyProfile(s);
    SaveIni(s);
    fs::current_path(s.kGameFolder, e);
    if (e)
    {
        fprintf(stderr, "launcher: cannot enter %s: %s\n", s.kGameFolder.c_str(), e.message().c_str());
        return false;
    }
    fprintf(stderr, "launcher: play, game %s, profile %s\n", s.kGameFolder.c_str(), s.kProfile.c_str());
    return true;
}
}  // namespace launcher
