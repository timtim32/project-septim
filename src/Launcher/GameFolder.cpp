// Finding the Oblivion install (openspec: game-folder): the working folder, the binary's folder, the remembered one,
// then the known install places.
#include "Launcher/Launcher.h"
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

// Steam library roots from libraryfolders.vdf ("path" "..."), the Steam root itself included.
std::vector<fs::path> SteamLibraries(const fs::path& akRoot)
{
    std::vector<fs::path> k = {akRoot};
    std::ifstream f(akRoot / "steamapps" / "libraryfolders.vdf");
    for (std::string l; std::getline(f, l);)
    {
        size_t a = l.find("\"path\"");
        if (a == std::string::npos)
            continue;
        size_t q1 = l.find('"', a + 6), q2 = q1 == std::string::npos ? q1 : l.find('"', q1 + 1);
        if (q2 == std::string::npos)
            continue;
        std::string p = l.substr(q1 + 1, q2 - q1 - 1);
        for (size_t i; (i = p.find("\\\\")) != std::string::npos;)
            p.replace(i, 2, "\\");
        k.push_back(p);
    }
    return k;
}

void AddSteam(const fs::path& akRoot, std::vector<fs::path>& akOut)
{
    std::error_code e;
    if (!fs::exists(akRoot, e))
        return;
    for (const fs::path& l : SteamLibraries(akRoot))
        akOut.push_back(l / "steamapps" / "common" / "Oblivion");
}

// drive_c of each Wine bottle under akBottles.
void AddBottles(const fs::path& akBottles, std::vector<fs::path>& akOut)
{
    std::error_code e;
    for (const auto& b : fs::directory_iterator(akBottles, e))
    {
        fs::path c = b.path() / "drive_c";
        AddSteam(c / "Program Files (x86)" / "Steam", akOut);
        akOut.push_back(c / "GOG Games" / "Oblivion");
        akOut.push_back(c / "Program Files (x86)" / "GOG Galaxy" / "Games" / "Oblivion");
    }
}

std::vector<fs::path> KnownPlaces()
{
    std::vector<fs::path> k;
    std::string h = Home();
#ifdef _WIN32
    AddSteam("C:\\Program Files (x86)\\Steam", k);
    AddSteam("C:\\Program Files\\Steam", k);
    k.push_back("C:\\GOG Games\\Oblivion");
    k.push_back("C:\\Program Files (x86)\\GOG Galaxy\\Games\\Oblivion");
    k.push_back("C:\\Program Files (x86)\\Bethesda Softworks\\Oblivion");
#elif defined(__APPLE__)
    AddSteam(fs::path(h) / "Library" / "Application Support" / "Steam", k);
    AddBottles(fs::path(h) / "Library" / "Application Support" / "CrossOver" / "Bottles", k);
    AddBottles(fs::path(h) / "Library" / "Containers" / "com.isaacmarovitz.Whisky" / "Bottles", k);
#else
    AddSteam(fs::path(h) / ".steam" / "steam", k);
    AddSteam(fs::path(h) / ".local" / "share" / "Steam", k);
    AddSteam(fs::path(h) / ".var" / "app" / "com.valvesoftware.Steam" / ".local" / "share" / "Steam", k);
    k.push_back(fs::path(h) / "GOG Games" / "Oblivion");
    k.push_back(fs::path(h) / "Games" / "oblivion");
#endif
    return k;
}
}  // namespace

std::string FindGameFolder(const std::string& akRemembered, std::vector<std::string>* apTried)
{
    std::error_code e;
    std::vector<fs::path> kOrder = {fs::current_path(e), ExeDir()};
    if (!akRemembered.empty())
        kOrder.push_back(akRemembered);
    for (const fs::path& p : KnownPlaces())
        kOrder.push_back(p);
    for (const fs::path& p : kOrder)
    {
        if (p.empty())
            continue;
        if (ValidGameFolder(p.string()))
            return fs::absolute(p, e).lexically_normal().string();
        if (apTried)
            apTried->push_back(p.string());
    }
    return "";
}
}  // namespace launcher
