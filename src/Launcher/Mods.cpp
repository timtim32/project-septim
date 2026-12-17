// The Mods folder (openspec: mod-overlay): folders are mods; zips and OMODs are unpacked once into a folder of their
// own (through a ".part" folder and a rename), on a worker thread while the launcher shows.
#include "Launcher/Launcher.h"
#include "Launcher/Unpack.h"
#include <algorithm>
#include <atomic>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <thread>

namespace fs = std::filesystem;

namespace launcher
{
namespace
{
std::mutex s_kLock;
std::string s_kLine;
std::atomic<bool> s_bBusy{false};
std::atomic<int> s_iGeneration{0};   // bumped when a job finishes, so the screen rescans
std::thread s_kWorker;

std::string Lower(std::string s)
{
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return (char)tolower(c); });
    return s;
}

bool IsArchive(const fs::path& p)
{
    std::string e = Lower(p.extension().string());
    return e == ".zip" || e == ".omod";
}

std::vector<std::string> Plugins(const fs::path& akDir)
{
    std::vector<std::string> k;
    std::error_code e;
    for (const auto& d : fs::directory_iterator(akDir, e))
    {
        std::string x = Lower(d.path().extension().string());
        if (d.is_regular_file() && (x == ".esm" || x == ".esp"))
            k.push_back(d.path().filename().string());
    }
    // .esm before .esp, then by name, as the original loads masters first
    std::sort(k.begin(), k.end(), [](const std::string& a, const std::string& b) {
        bool am = Lower(a).back() == 'm', bm = Lower(b).back() == 'm';
        return am != bm ? am : Lower(a) < Lower(b);
    });
    return k;
}

std::vector<std::string> EnabledFromTxt()
{
    std::vector<std::string> k;
    fs::path t = fs::path(PluginsTxtPath()).parent_path() / "Mods.txt";
    std::ifstream f(t);
    for (std::string l; std::getline(f, l);)
    {
        while (!l.empty() && (l.back() == '\r' || l.back() == ' '))
            l.pop_back();
        if (!l.empty() && l[0] != '#')
            k.push_back(fs::path(l).filename().string());
    }
    return k;
}
}  // namespace

void ScanMods(State& s)
{
    fs::path kDir = fs::path(s.kLauncherDir) / "Mods";
    std::error_code e;
    fs::create_directories(kDir, e);
    std::vector<Mod> kFound;
    for (const auto& d : fs::directory_iterator(kDir, e))
    {
        std::string n = d.path().filename().string();
        if (n.empty() || n[0] == '.')
            continue;
        if (d.is_directory())
        {
            Mod m;
            m.kName = n;
            m.kKind = "folder";
            m.bOn = false;
            m.bReady = true;
            m.kPlugins = Plugins(d.path());
            if (fs::exists(d.path() / ".omod-script", e))
                m.kNote = "OMOD script not run: every file was installed";
            kFound.push_back(m);
        }
    }
    for (const auto& d : fs::directory_iterator(kDir, e))
    {
        if (!d.is_regular_file() || !IsArchive(d.path()))
            continue;
        std::string n = d.path().stem().string();
        auto it = std::find_if(kFound.begin(), kFound.end(), [&](const Mod& m) { return m.kName == n; });
        std::string kKind = Lower(d.path().extension().string()) == ".omod" ? "OMOD" : "zip";
        if (it != kFound.end())
            it->kKind = kKind;
        else
        {
            Mod m;
            m.kName = n;
            m.kKind = kKind;
            m.bOn = false;
            m.bReady = false;
            m.kNote = "not unpacked yet";
            kFound.push_back(m);
        }
    }
    // Load order: Mods.txt's order first (those are on), then the rest by name.
    std::vector<std::string> kOn = EnabledFromTxt();
    std::vector<Mod> kOrdered;
    for (const std::string& n : kOn)
    {
        auto it = std::find_if(kFound.begin(), kFound.end(), [&](const Mod& m) { return m.kName == n; });
        if (it == kFound.end())
        {
            fprintf(stderr, "launcher: mod '%s' in Mods.txt is missing\n", n.c_str());
            continue;
        }
        it->bOn = true;
        kOrdered.push_back(*it);
        kFound.erase(it);
    }
    std::sort(kFound.begin(), kFound.end(), [](const Mod& a, const Mod& b) { return Lower(a.kName) < Lower(b.kName); });
    kOrdered.insert(kOrdered.end(), kFound.begin(), kFound.end());
    // Keep the order and state the player set this session for mods already listed.
    std::vector<Mod> kNew;
    for (const Mod& m : s.kMods)
    {
        auto it = std::find_if(kOrdered.begin(), kOrdered.end(), [&](const Mod& o) { return o.kName == m.kName; });
        if (it == kOrdered.end())
            continue;
        Mod k = *it;
        k.bOn = m.bOn && k.bReady;
        kNew.push_back(k);
        kOrdered.erase(it);
    }
    kNew.insert(kNew.end(), kOrdered.begin(), kOrdered.end());
    s.kMods = std::move(kNew);
}

void StartUnpacking(State& s)
{
    if (s_bBusy)
        return;
    std::vector<std::pair<fs::path, fs::path>> kJobs;
    fs::path kDir = fs::path(s.kLauncherDir) / "Mods";
    std::error_code e;
    for (const auto& d : fs::directory_iterator(kDir, e))
        if (d.is_regular_file() && IsArchive(d.path()) && !fs::exists(kDir / d.path().stem(), e))
            kJobs.push_back({d.path(), kDir / d.path().stem()});
    if (kJobs.empty())
        return;
    if (s_kWorker.joinable())
        s_kWorker.join();
    s_bBusy = true;
    s_kWorker = std::thread([kJobs] {
        for (const auto& j : kJobs)
        {
            {
                std::lock_guard<std::mutex> l(s_kLock);
                s_kLine = "Unpacking " + j.first.filename().string() + "...";
            }
            fs::path kPart = j.second.parent_path() / ("." + j.second.filename().string() + ".part");
            std::error_code e;
            fs::remove_all(kPart, e);
            UnpackInfo kInfo;
            bool b = UnpackArchive(j.first.string(), kPart.string(), &kInfo);
            if (b && kInfo.bScript)
                std::ofstream(kPart / ".omod-script") << "This OMOD has an install script, which was not run.\n";
            if (b)
                fs::rename(kPart, j.second, e);
            fprintf(stderr, "launcher: unpack %s: %s\n", j.first.filename().string().c_str(),
                    b && !e ? "ok" : kInfo.kError.c_str());
            std::lock_guard<std::mutex> l(s_kLock);
            if (!b || e)
            {
                fs::remove_all(kPart, e);
                s_kLine = "Could not unpack " + j.first.filename().string() + ": " + kInfo.kError;
            }
            else
                s_kLine.clear();
            s_iGeneration++;
        }
        s_bBusy = false;
    });
}

bool UnpackBusy(std::string* apLine)
{
    std::lock_guard<std::mutex> l(s_kLock);
    if (apLine)
        *apLine = s_kLine;
    return s_bBusy;
}

int UnpackGeneration() { return s_iGeneration; }

void FinishUnpacking()
{
    if (s_kWorker.joinable())
        s_kWorker.join();
}
}  // namespace launcher
