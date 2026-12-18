// Finding the Oblivion install (openspec: game-folder): the working folder, the binary's folder, the remembered one,
// then the known install places (Steam with its install records, the Windows registry, GOG, Bethesda, Wine bottles).
// FindInstalls lists every install for the setup wizard; CheckGameFolder judges a folder the player chose.
#include "Launcher/Launcher.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <system_error>
#ifdef _WIN32
#include <windows.h>
#elif defined(__APPLE__)
#include <mach-o/dyld.h>
#else
#include <unistd.h>
#endif

namespace fs = std::filesystem;

namespace launcher
{
namespace
{
std::string Home()
{
#ifdef _WIN32
    const char* p = getenv("USERPROFILE");
#else
    const char* p = getenv("HOME");
#endif
    return p ? p : "";
}

}  // namespace

std::string ExeDir()
{
    char ac[4096] = {};
#ifdef _WIN32
    GetModuleFileNameA(0, ac, sizeof(ac));
#elif defined(__APPLE__)
    uint32_t n = sizeof(ac);
    if (_NSGetExecutablePath(ac, &n))
        return "";
#else
    ssize_t n = readlink("/proc/self/exe", ac, sizeof(ac) - 1);
    if (n <= 0)
        return "";
#endif
    return fs::path(ac).parent_path().string();
}

namespace
{

// The value of a "key" "value" line in Steam's flat .vdf/.acf text, or "".
std::string VdfValue(const std::string& akLine, const char* apKey)
{
    std::string k = std::string("\"") + apKey + "\"";
    size_t a = akLine.find(k);
    if (a == std::string::npos)
        return "";
    size_t q1 = akLine.find('"', a + k.size()), q2 = q1 == std::string::npos ? q1 : akLine.find('"', q1 + 1);
    if (q2 == std::string::npos)
        return "";
    std::string p = akLine.substr(q1 + 1, q2 - q1 - 1);
    for (size_t i; (i = p.find("\\\\")) != std::string::npos;)
        p.replace(i, 2, "\\");
    return p;
}

// Steam library roots from libraryfolders.vdf ("path" "..."), the Steam root itself included.
std::vector<fs::path> SteamLibraries(const fs::path& akRoot)
{
    std::vector<fs::path> k = {akRoot};
    std::ifstream f(akRoot / "steamapps" / "libraryfolders.vdf");
    for (std::string l; std::getline(f, l);)
    {
        std::string p = VdfValue(l, "path");
        if (!p.empty())
            k.push_back(p);
    }
    return k;
}

void AddSteam(const fs::path& akRoot, std::vector<Install>& akOut)
{
    std::error_code e;
    if (akRoot.empty() || !fs::exists(akRoot, e))
        return;
    for (const fs::path& l : SteamLibraries(akRoot))
    {
        // the folder Steam recorded for GOTY (22330) and GOTY Deluxe (900883), else the usual name
        bool bNamed = false;
        for (const char* pId : {"22330", "900883"})
        {
            std::ifstream f(l / "steamapps" / (std::string("appmanifest_") + pId + ".acf"));
            for (std::string line; std::getline(f, line);)
            {
                std::string d = VdfValue(line, "installdir");
                if (!d.empty())
                {
                    akOut.push_back({"Steam", (l / "steamapps" / "common" / d).string()});
                    bNamed = true;
                    break;
                }
            }
        }
        if (!bNamed)
            akOut.push_back({"Steam", (l / "steamapps" / "common" / "Oblivion").string()});
    }
}

// drive_c of each Wine bottle under akBottles.
void AddBottles(const fs::path& akBottles, const char* apKind, std::vector<Install>& akOut)
{
    std::error_code e;
    for (const auto& b : fs::directory_iterator(akBottles, e))
    {
        fs::path c = b.path() / "drive_c";
        std::string kSource = std::string(apKind) + " (" + b.path().filename().string() + ")";
        std::vector<Install> k;
        AddSteam(c / "Program Files (x86)" / "Steam", k);
        k.push_back({"", (c / "GOG Games" / "Oblivion").string()});
        k.push_back({"", (c / "Program Files (x86)" / "GOG Galaxy" / "Games" / "Oblivion").string()});
        k.push_back({"", (c / "Program Files (x86)" / "Bethesda Softworks" / "Oblivion").string()});
        for (Install& i : k)
            akOut.push_back({kSource, i.kPath});
    }
}

#ifdef _WIN32
// A string value from the registry, the 64-bit and the 32-bit view; "" when missing. RegOpenKeyExA with the WOW64
// flags works with every SDK setting (RegGetValue's RRF_SUBKEY_WOW64* needs Windows 10 headers).
std::string RegString(HKEY ahRoot, const char* apKey, const char* apValue)
{
    const REGSAM akViews[2] = {KEY_WOW64_64KEY, KEY_WOW64_32KEY};
    for (REGSAM uiView : akViews)
    {
        HKEY h;
        if (RegOpenKeyExA(ahRoot, apKey, 0, KEY_QUERY_VALUE | uiView, &h) != ERROR_SUCCESS)
            continue;
        char ac[1024] = {};
        DWORD n = sizeof(ac) - 1, uiType = 0;
        LONG r = RegQueryValueExA(h, apValue, 0, &uiType, (LPBYTE)ac, &n);
        RegCloseKey(h);
        if (r == ERROR_SUCCESS && (uiType == REG_SZ || uiType == REG_EXPAND_SZ) && ac[0])
            return ac;
    }
    return "";
}

// GOG writes one key per game under GOG.com\Games, named by its product id: find Oblivion's by its name.
void AddGogRegistry(std::vector<Install>& akOut)
{
    const REGSAM akViews[2] = {KEY_WOW64_32KEY, KEY_WOW64_64KEY};
    for (REGSAM uiView : akViews)
    {
        HKEY h;
        if (RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\GOG.com\\Games", 0, KEY_READ | uiView, &h) != ERROR_SUCCESS)
            continue;
        char acName[256];
        for (DWORD i = 0;; i++)
        {
            DWORD n = sizeof(acName);
            if (RegEnumKeyExA(h, i, acName, &n, 0, 0, 0, 0) != ERROR_SUCCESS)
                break;
            std::string kSub = std::string("SOFTWARE\\GOG.com\\Games\\") + acName;
            std::string kGame = RegString(HKEY_LOCAL_MACHINE, kSub.c_str(), "gameName");
            std::string kPath = RegString(HKEY_LOCAL_MACHINE, kSub.c_str(), "path");
            if (kGame.find("Oblivion") != std::string::npos && kGame.find("Remastered") == std::string::npos &&
                !kPath.empty())
                akOut.push_back({"GOG", kPath});
        }
        RegCloseKey(h);
    }
}
#endif

std::vector<Install> KnownPlaces()
{
    std::vector<Install> k;
    std::string h = Home();
#ifdef _WIN32
    AddSteam(RegString(HKEY_CURRENT_USER, "Software\\Valve\\Steam", "SteamPath"), k);
    AddSteam(RegString(HKEY_LOCAL_MACHINE, "SOFTWARE\\Valve\\Steam", "InstallPath"),
             k);   // the 32-bit view: WOW6432Node
    AddSteam("C:\\Program Files (x86)\\Steam", k);
    AddSteam("C:\\Program Files\\Steam", k);
    AddGogRegistry(k);
    std::string b = RegString(HKEY_LOCAL_MACHINE, "SOFTWARE\\Bethesda Softworks\\Oblivion", "Installed Path");
    if (!b.empty())
        k.push_back({"Bethesda", b});
    k.push_back({"GOG", "C:\\GOG Games\\Oblivion"});
    k.push_back({"GOG", "C:\\Program Files (x86)\\GOG Galaxy\\Games\\Oblivion"});
    k.push_back({"Bethesda", "C:\\Program Files (x86)\\Bethesda Softworks\\Oblivion"});
#elif defined(__APPLE__)
    AddSteam(fs::path(h) / "Library" / "Application Support" / "Steam", k);
    AddBottles(fs::path(h) / "Library" / "Application Support" / "CrossOver" / "Bottles", "CrossOver", k);
    AddBottles(fs::path(h) / "Library" / "Containers" / "com.isaacmarovitz.Whisky" / "Bottles", "Whisky", k);
#else
    AddSteam(fs::path(h) / ".steam" / "steam", k);
    AddSteam(fs::path(h) / ".local" / "share" / "Steam", k);
    AddSteam(fs::path(h) / ".var" / "app" / "com.valvesoftware.Steam" / ".local" / "share" / "Steam", k);
    k.push_back({"GOG", (fs::path(h) / "GOG Games" / "Oblivion").string()});
    k.push_back({"Folder", (fs::path(h) / "Games" / "oblivion").string()});
#endif
    return k;
}

// One spelling per folder: absolute, normalised, without a trailing separator; case-folded where the file system is.
std::string Normal(const fs::path& p)
{
    std::error_code e;
    std::string k = fs::absolute(p, e).lexically_normal().string();
    while (k.size() > 1 && (k.back() == '/' || k.back() == '\\'))
        k.pop_back();
    return k;
}

std::string Key(const std::string& k)
{
#if defined(_WIN32) || defined(__APPLE__)
    std::string l = k;
    std::transform(l.begin(), l.end(), l.begin(), [](unsigned char c) { return (char)std::tolower(c); });
    return l;
#else
    return k;
#endif
}

bool IsRemastered(const fs::path& p)
{
    std::error_code e;
    std::string n = p.filename().string();
    std::transform(n.begin(), n.end(), n.begin(), [](unsigned char c) { return (char)std::tolower(c); });
    return n == "oblivion remastered" || fs::exists(p / "OblivionRemastered", e) ||
           fs::exists(p / "OblivionRemastered.exe", e) || fs::exists(p / "Content" / "Dev" / "ObvData", e);
}
}  // namespace

FolderCheck CheckGameFolder(const std::string& akFolder)
{
    FolderCheck r;
    std::error_code e;
    if (akFolder.empty())
    {
        r.kMessage = "No folder given.";
        return r;
    }
    fs::path p = akFolder;
    if (fs::exists(p / "Data" / "Oblivion.esm", e))
    {
        r.bOk = true;
        r.kFolder = Normal(p);
        return r;
    }
    std::string n = fs::path(Normal(p)).filename().string();
    std::transform(n.begin(), n.end(), n.begin(), [](unsigned char c) { return (char)std::tolower(c); });
    if (n == "data" && fs::exists(p / "Oblivion.esm", e))
    {
        r.bOk = true;
        r.kFolder = fs::path(Normal(p)).parent_path().string();
        return r;
    }
    if (IsRemastered(p))
        r.kMessage = "This is Oblivion Remastered. Project Septim needs the original 2006 Oblivion.";
    else
        r.kMessage = "No Oblivion here: Data/Oblivion.esm is missing.";
    return r;
}

std::vector<Install> FindInstalls(std::vector<std::string>* apTried)
{
    std::vector<Install> kOrder = {{"This folder", ExeDir()}};
    for (const Install& i : KnownPlaces())
        kOrder.push_back(i);
    std::vector<Install> kFound;
    std::vector<std::string> kSeen;
    for (const Install& i : kOrder)
    {
        if (i.kPath.empty())
            continue;
        std::string k = Normal(i.kPath);
        if (std::find(kSeen.begin(), kSeen.end(), Key(k)) != kSeen.end())
            continue;
        kSeen.push_back(Key(k));
        if (ValidGameFolder(k))
            kFound.push_back({i.kSource, k});
        else if (apTried)
            apTried->push_back(k);
    }
    return kFound;
}

std::string FindGameFolder(const std::string& akRemembered, std::vector<std::string>* apTried)
{
    std::error_code e;
    std::vector<fs::path> kOrder = {fs::current_path(e), ExeDir()};
    if (!akRemembered.empty())
        kOrder.push_back(akRemembered);
    for (const Install& i : KnownPlaces())
        kOrder.push_back(i.kPath);
    for (const fs::path& p : kOrder)
    {
        if (p.empty())
            continue;
        std::string k = Normal(p);
        if (ValidGameFolder(k))
            return k;
        if (apTried && std::find(apTried->begin(), apTried->end(), k) == apTried->end())
            apTried->push_back(k);   // once, when the working folder is the binary's
    }
    return "";
}
}  // namespace launcher
