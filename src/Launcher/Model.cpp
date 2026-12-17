// The launcher's model: launcher.ini, profiles, expansions and the files the engine reads (Plugins.txt, Mods.txt).
#include "Launcher/Launcher.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <sstream>
#ifdef _WIN32
#include <shlobj.h>
#include <windows.h>
#endif

namespace fs = std::filesystem;

#ifndef _WIN32
namespace port
{
bool ShellFolder(int aiCsidl, char* apOut, unsigned auiSize);   // FilesPosix.cpp: the engine's SHGetFolderPathA
}
#endif

namespace launcher
{
namespace
{
const int kCsidlPersonal = 0x0005, kCsidlLocalAppData = 0x001c;

struct Official
{
    const char* pFile;
    const char* pLabel;
};
// The official plugins in their usual load order.
const Official kaOfficial[] = {
    {"DLCShiveringIsles.esp", "Shivering Isles"}, {"Knights.esp", "Knights of the Nine"},
    {"DLCFrostcrag.esp", "Frostcrag Spire"},      {"DLCBattlehornCastle.esp", "Battlehorn Castle"},
    {"DLCMehrunesRazor.esp", "Mehrunes' Razor"},  {"DLCOrrery.esp", "Orrery"},
    {"DLCThievesDen.esp", "Thieves Den"},         {"DLCVileLair.esp", "Vile Lair"},
    {"DLCSpellTomes.esp", "Spell Tomes"},         {"DLCHorseArmor.esp", "Horse Armor"},
};

std::string Lower(std::string s)
{
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return (char)tolower(c); });
    return s;
}

std::string Trim(const std::string& s)
{
    size_t a = s.find_first_not_of(" \t\r\n"), b = s.find_last_not_of(" \t\r\n");
    return a == std::string::npos ? std::string() : s.substr(a, b - a + 1);
}

std::vector<std::string> ReadLines(const fs::path& p)
{
    std::vector<std::string> k;
    std::ifstream f(p);
    for (std::string l; std::getline(f, l);)
    {
        l = Trim(l);
        if (!l.empty() && l[0] != '#' && l[0] != ';')
            k.push_back(l);
    }
    return k;
}

bool WriteLines(const fs::path& p, const std::vector<std::string>& k, const char* apHeader)
{
    std::error_code e;
    fs::create_directories(p.parent_path(), e);
    fs::path t = p;
    t += ".tmp";
    {
        std::ofstream f(t, std::ios::trunc);
        if (!f)
            return false;
        if (apHeader)
            f << apHeader << "\n";
        for (const std::string& l : k)
            f << l << "\n";
    }
    fs::rename(t, p, e);
    return !e;
}

std::string ShellFolderPath(int aiCsidl)
{
    char ac[1024] = {};
#ifdef _WIN32
    const char* p = getenv("VIBLIVION_USER_DIR");
    if (p && *p)
    {
        std::string k = std::string(p) + (aiCsidl == kCsidlPersonal ? "\\Documents" : "\\Local");
        std::error_code e;
        fs::create_directories(k, e);
        return k;
    }
    if (SHGetFolderPathA(0, aiCsidl, 0, 0, ac) != S_OK)
        return "";
#else
    if (!port::ShellFolder(aiCsidl, ac, sizeof(ac)))
        return "";
#endif
    return ac;
}
}  // namespace

std::string DefaultLauncherDir()
{
    // The product's own folder. Never inside "viblivion": on macOS and Linux the engine takes that folder as the user
    // folder as soon as it exists (FilesPosix.cpp, for older builds), so creating it would move Default's saves.
#ifdef _WIN32
    const char* p = getenv("APPDATA");
    return p ? std::string(p) + "\\Project Septim" : std::string();
#elif defined(__APPLE__)
    const char* p = getenv("HOME");
    return p ? std::string(p) + "/Library/Application Support/Project Septim" : std::string();
#else
    const char* x = getenv("XDG_DATA_HOME");
    if (x && *x)
        return std::string(x) + "/project-septim";
    const char* p = getenv("HOME");
    return p ? std::string(p) + "/.local/share/project-septim" : std::string();
#endif
}

void LoadIni(State& s)
{
    s.kProfile = "Default";
    std::ifstream f(fs::path(s.kLauncherDir) / "launcher.ini");
    for (std::string l; std::getline(f, l);)
    {
        size_t e = l.find('=');
        if (e == std::string::npos)
            continue;
        std::string k = Trim(l.substr(0, e)), v = Trim(l.substr(e + 1));
        if (k == "sGameFolder")
            s.kGameFolder = v;
        else if (k == "sProfile" && !v.empty())
            s.kProfile = v;
        else if (k == "bSkip")
            s.bSkip = v == "1";
        else if (k == "bSetupDone")
            s.bSetupDone = v == "1";
        else if (k == "bUpdateCheck")
            s.bUpdateCheck = v != "0";
        else if (k == "iLastUpdateCheck")
            s.iLastUpdateCheck = strtoll(v.c_str(), 0, 10);
        else if (k == "sLatestVersion")
            s.kLatestVersion = v;
        else if (k == "sLatestUrl")
            s.kLatestUrl = v;
    }
}

void SaveIni(const State& s)
{
    std::vector<std::string> k = {
        "[Launcher]",
        "sGameFolder=" + s.kGameFolder,
        "sProfile=" + s.kProfile,
        std::string("bSkip=") + (s.bSkip ? "1" : "0"),
        std::string("bSetupDone=") + (s.bSetupDone ? "1" : "0"),
        std::string("bUpdateCheck=") + (s.bUpdateCheck ? "1" : "0"),
        "iLastUpdateCheck=" + std::to_string(s.iLastUpdateCheck),
        "sLatestVersion=" + s.kLatestVersion,
        "sLatestUrl=" + s.kLatestUrl,
    };
    WriteLines(fs::path(s.kLauncherDir) / "launcher.ini", k, "; The launcher's settings (openspec: game-folder).");
}

std::string ProfileUserDir(const State& s, const std::string& akProfile)
{
    if (akProfile.empty() || akProfile == "Default")
        return "";
    return (fs::path(s.kLauncherDir) / "Profiles" / akProfile).string();
}

void ScanProfiles(State& s)
{
    s.kProfiles = {"Default"};
    std::error_code e;
    std::vector<std::string> k;
    for (const auto& d : fs::directory_iterator(fs::path(s.kLauncherDir) / "Profiles", e))
        if (d.is_directory())
            k.push_back(d.path().filename().string());
    std::sort(k.begin(), k.end());
    s.kProfiles.insert(s.kProfiles.end(), k.begin(), k.end());
    if (std::find(s.kProfiles.begin(), s.kProfiles.end(), s.kProfile) == s.kProfiles.end())
    {
        fprintf(stderr, "launcher: profile '%s' is missing, using Default\n", s.kProfile.c_str());
        s.kProfile = "Default";
    }
}

bool ApplyProfile(const State& s)
{
    std::string k = ProfileUserDir(s, s.kProfile);
    // The engine's user-folder fallback on macOS and Linux and its Proton-prefix search start from the game folder,
    // not the binary's (FilesPosix.cpp): a release unpacked elsewhere keeps Default's saves beside the game. Set here,
    // so the launcher's own save counts resolve the same folders.
#ifdef _WIN32
    _putenv_s("VIBLIVION_GAME_FOLDER", s.kGameFolder.c_str());
#else
    if (s.kGameFolder.empty())
        unsetenv("VIBLIVION_GAME_FOLDER");
    else
        setenv("VIBLIVION_GAME_FOLDER", s.kGameFolder.c_str(), 1);
#endif
#ifdef _WIN32
    if (k.empty())
    {
        _putenv_s("VIBLIVION_USER_DIR", s.kDefaultUserDir.c_str());
        _putenv_s("VIBLIVION_PROFILE", "");
    }
    else
    {
        _putenv_s("VIBLIVION_USER_DIR", k.c_str());
        _putenv_s("VIBLIVION_PROFILE", s.kProfile.c_str());
    }
#else
    if (k.empty())
    {
        if (s.kDefaultUserDir.empty())
            unsetenv("VIBLIVION_USER_DIR");
        else
            setenv("VIBLIVION_USER_DIR", s.kDefaultUserDir.c_str(), 1);
        unsetenv("VIBLIVION_PROFILE");
    }
    else
    {
        std::error_code e;
        fs::create_directories(k, e);
        setenv("VIBLIVION_USER_DIR", k.c_str(), 1);
        setenv("VIBLIVION_PROFILE", s.kProfile.c_str(), 1);
    }
#endif
    return true;
}

std::string PluginsTxtPath()
{
    std::string k = ShellFolderPath(kCsidlLocalAppData);
    return k.empty() ? k : (fs::path(k) / "Oblivion" / "Plugins.txt").string();
}

std::string SavesDir()
{
    std::string k = ShellFolderPath(kCsidlPersonal);
    return k.empty() ? k : (fs::path(k) / "My Games" / "Oblivion" / "Saves").string();
}

int SaveCount(const State& s, const std::string& akProfile)
{
    State t = s;
    t.kProfile = akProfile;
    ApplyProfile(t);
    int n = 0;
    std::error_code e;
    for (const auto& d : fs::directory_iterator(SavesDir(), e))
        if (Lower(d.path().extension().string()) == ".ess")
            n++;
    ApplyProfile(s);
    return n;
}

void LoadProfile(State& s)
{
    ApplyProfile(s);
    s.kExpansions.clear();
    s.kOtherPlugins.clear();
    fs::path kData = fs::path(s.kGameFolder) / "Data";
    std::error_code e;
    std::vector<std::string> kInData;
    for (const auto& d : fs::directory_iterator(kData, e))
        kInData.push_back(Lower(d.path().filename().string()));
    fs::path kTxt = PluginsTxtPath();
    bool bHaveTxt = fs::exists(kTxt, e);
    std::vector<std::string> kLines = bHaveTxt ? ReadLines(kTxt) : std::vector<std::string>();
    auto Listed = [&](const char* p) {
        for (const std::string& l : kLines)
            if (Lower(l) == Lower(p))
                return true;
        return false;
    };
    for (const Official& o : kaOfficial)
        if (std::find(kInData.begin(), kInData.end(), Lower(o.pFile)) != kInData.end())
            s.kExpansions.push_back({o.pFile, o.pLabel, bHaveTxt ? Listed(o.pFile) : true});
    s.kMods.clear();   // this profile's own mods and order (Mods.txt), not the profile shown before
    ScanMods(s);
    for (const std::string& l : kLines)
    {
        std::string w = Lower(l);
        if (w == "oblivion.esm")
            continue;
        bool bKnown = false;
        for (const Official& o : kaOfficial)
            bKnown |= w == Lower(o.pFile);
        for (const Mod& m : s.kMods)
            for (const std::string& p : m.kPlugins)
                bKnown |= w == Lower(p);
        if (!bKnown)
            s.kOtherPlugins.push_back(l);
    }
}

bool WriteProfile(const State& s)
{
    ApplyProfile(s);
    std::vector<std::string> k = {"Oblivion.esm"};
    for (const Expansion& x : s.kExpansions)
        if (x.bOn)
            k.push_back(x.kFile);
    for (const std::string& l : s.kOtherPlugins)
        k.push_back(l);
    std::vector<std::string> kMods;
    for (const Mod& m : s.kMods)
        if (m.bOn && m.bReady)
        {
            kMods.push_back((fs::path(s.kLauncherDir) / "Mods" / m.kName).string());
            for (const std::string& p : m.kPlugins)
                k.push_back(p);
        }
    bool b = WriteLines(PluginsTxtPath(), k, "# Written by the launcher: expansions, other plugins, then mods.");
    fs::path kModsTxt = fs::path(PluginsTxtPath()).parent_path() / "Mods.txt";
    b &= WriteLines(kModsTxt, kMods,
                    "# Enabled mods, one folder per line, first loads first; later mods win (openspec: mod-overlay).");
    return b;
}

std::string AddProfile(State& s)
{
    for (int i = 2;; i++)
    {
        std::string k = "Profile " + std::to_string(i);
        if (std::find(s.kProfiles.begin(), s.kProfiles.end(), k) == s.kProfiles.end())
        {
            std::error_code e;
            fs::create_directories(fs::path(s.kLauncherDir) / "Profiles" / k, e);
            ScanProfiles(s);
            return k;
        }
    }
}

bool RenameProfile(State& s, const std::string& akFrom, const std::string& akTo)
{
    if (akFrom == "Default" || akTo.empty() || akTo == "Default" || akTo.find_first_of("/\\:") != std::string::npos)
        return false;
    std::error_code e;
    fs::path p = fs::path(s.kLauncherDir) / "Profiles";
    if (fs::exists(p / akTo, e))
        return false;
    fs::rename(p / akFrom, p / akTo, e);
    if (e)
        return false;
    if (s.kProfile == akFrom)
        s.kProfile = akTo;
    ScanProfiles(s);
    return true;
}

bool RemoveProfile(State& s, const std::string& akName, std::string* apWhere)
{
    if (akName == "Default")
        return false;
    char ac[32];
    time_t t = time(0);
    strftime(ac, sizeof(ac), "%Y%m%d-%H%M%S", localtime(&t));
    std::error_code e;
    fs::path kTo = fs::path(s.kLauncherDir) / "Removed" / (akName + "-" + ac);
    fs::create_directories(kTo.parent_path(), e);
    fs::rename(fs::path(s.kLauncherDir) / "Profiles" / akName, kTo, e);
    if (e)
        return false;
    if (apWhere)
        *apWhere = kTo.string();
    if (s.kProfile == akName)
        s.kProfile = "Default";
    ScanProfiles(s);
    return true;
}

bool ValidGameFolder(const std::string& akFolder)
{
    std::error_code e;
    return !akFolder.empty() && fs::exists(fs::path(akFolder) / "Data" / "Oblivion.esm", e);
}
}  // namespace launcher
