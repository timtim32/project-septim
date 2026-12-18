// See ModOverlay.h. Every enabled mod is walked once at start; later mods overwrite earlier ones in the map.
#include "Launcher/ModOverlay.h"
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace fs = std::filesystem;

namespace modoverlay
{
namespace
{
std::unordered_map<std::string, std::string>* s_pFiles;
struct Plugin
{
    std::string kDir, kName;
};
std::vector<Plugin> s_kPlugins;
std::vector<std::string> s_kArchives;
std::unordered_map<std::string, std::pair<std::string, std::string>>* s_pIni;   // "sfontfile_1:fonts" -> value, mod
std::atomic<int> s_iHits{0};

std::string Key(const char* p)
{
    std::string k(p);
    for (char& c : k)
        c = c == '/' ? '\\' : (char)tolower((unsigned char)c);
    while (!k.empty() && k[0] == '\\')
        k.erase(0, 1);
    if (k.compare(0, 2, ".\\") == 0)
        k.erase(0, 2);
    if (k.compare(0, 5, "data\\") == 0)
        k.erase(0, 5);
    return k;
}

std::string Lower(std::string s)
{
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return (char)tolower(c); });
    return s;
}
}  // namespace

void Init(const char* apLocalAppDataPath)
{
    std::string kTxt = std::string(apLocalAppDataPath ? apLocalAppDataPath : "") + "Mods.txt";
    for (char& c : kTxt)
        if (c == '\\')
            c = '/';
#ifdef _WIN32
    for (char& c : kTxt)
        if (c == '/')
            c = '\\';
#endif
    std::ifstream f(kTxt);
    if (!f)
        return;
    std::vector<std::string> kMods;
    for (std::string l; std::getline(f, l);)
    {
        while (!l.empty() && (l.back() == '\r' || l.back() == ' '))
            l.pop_back();
        if (!l.empty() && l[0] != '#')
            kMods.push_back(l);
    }
    s_pFiles = new std::unordered_map<std::string, std::string>;
    size_t uiMods = 0;
    for (const std::string& m : kMods)
    {
        std::error_code e;
        fs::path kRoot(m);
        if (!fs::is_directory(kRoot, e))
        {
            fprintf(stderr, "mod overlay: %s is missing, skipped\n", m.c_str());
            continue;
        }
        uiMods++;
        std::vector<std::string> kEsm, kEsp, kBsa;
        for (auto it = fs::recursive_directory_iterator(kRoot, fs::directory_options::skip_permission_denied, e);
             it != fs::recursive_directory_iterator(); it.increment(e))
        {
            if (e)
                break;
            if (!it->is_regular_file(e))
                continue;
            std::string kRel = fs::relative(it->path(), kRoot, e).string();
            if (kRel.empty() || kRel[0] == '.' || Lower(kRel) == "septim-mod.ini")
                continue;
            (*s_pFiles)[Key(kRel.c_str())] = it->path().string();
            if (it.depth() == 0)
            {
                std::string x = Lower(it->path().extension().string()), n = it->path().filename().string();
                if (x == ".esm")
                    kEsm.push_back(n);
                else if (x == ".esp")
                    kEsp.push_back(n);
                else if (x == ".bsa")
                    kBsa.push_back(n);
            }
        }
        // Its ini settings for Oblivion.ini: "[ini]" lines "Oblivion.ini|Section|Key=value" of septim-mod.ini.
        std::ifstream kRec(kRoot / "septim-mod.ini");
        bool bIni = false;
        for (std::string l; std::getline(kRec, l);)
        {
            while (!l.empty() && (l.back() == '\r' || l.back() == ' '))
                l.pop_back();
            if (!l.empty() && l[0] == '[')
            {
                bIni = Lower(l) == "[ini]";
                continue;
            }
            size_t a = l.find('|'), b = a == std::string::npos ? a : l.find('|', a + 1), c = l.find('=');
            if (!bIni || b == std::string::npos || c == std::string::npos || c < b ||
                Lower(l.substr(0, a)) != "oblivion.ini")
                continue;
            if (!s_pIni)
                s_pIni = new std::unordered_map<std::string, std::pair<std::string, std::string>>;
            std::string kKey = Lower(l.substr(b + 1, c - b - 1) + ":" + l.substr(a + 1, b - a - 1));
            (*s_pIni)[kKey] = {l.substr(c + 1), kRoot.filename().string()};
        }
        std::sort(kEsm.begin(), kEsm.end());
        std::sort(kEsp.begin(), kEsp.end());
        std::sort(kBsa.begin(), kBsa.end());
        std::string kDir = kRoot.string();
        if (!kDir.empty() && kDir.back() != '/' && kDir.back() != '\\')
            kDir += '\\';
        for (const std::string& n : kEsm)
            s_kPlugins.push_back({kDir, n});
        for (const std::string& n : kEsp)
            s_kPlugins.push_back({kDir, n});
        s_kArchives.insert(s_kArchives.end(), kBsa.begin(), kBsa.end());
    }
    fprintf(stderr, "mod overlay: %zu files from %zu mods, %zu plugins, %zu archives\n", s_pFiles->size(), uiMods,
            s_kPlugins.size(), s_kArchives.size());
    if (s_pIni)
        for (const auto& k : *s_pIni)
            fprintf(stderr, "mod overlay: ini %s = %s (from %s)\n", k.first.c_str(), k.second.first.c_str(),
                    k.second.second.c_str());
}

bool Active() { return s_pFiles && !s_pFiles->empty(); }

const char* Find(const char* apDataPath)
{
    if (!s_pFiles || s_pFiles->empty() || !apDataPath)
        return 0;
    auto it = s_pFiles->find(Key(apDataPath));   // called from loader threads: nothing shared is written
    if (it == s_pFiles->end())
        return 0;
    int n = ++s_iHits;
    if (n <= 8)
        fprintf(stderr, "mod overlay: hit %s -> %s\n", apDataPath, it->second.c_str());
    return it->second.c_str();
}

unsigned PluginCount() { return (unsigned)s_kPlugins.size(); }
const char* PluginDir(unsigned i) { return i < s_kPlugins.size() ? s_kPlugins[i].kDir.c_str() : ""; }
const char* PluginName(unsigned i) { return i < s_kPlugins.size() ? s_kPlugins[i].kName.c_str() : ""; }
unsigned ArchiveCount() { return (unsigned)s_kArchives.size(); }

const char* IniOverride(const char* apSettingKey)
{
    if (!s_pIni || !apSettingKey)
        return 0;
    auto it = s_pIni->find(Lower(apSettingKey));
    return it == s_pIni->end() ? 0 : it->second.first.c_str();
}
const char* ArchiveName(unsigned i) { return i < s_kArchives.size() ? s_kArchives[i].c_str() : ""; }
}  // namespace modoverlay
