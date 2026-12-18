// The Mods folder (openspec: mod-overlay, mod-setup): folders are mods; zips and OMODs are unpacked once as the mod's
// source (Mods/.source/<name>, through a ".part" folder and a rename) on a worker thread while the launcher shows, and
// installed into Mods/<name> from their install plan: at once when the setup asks nothing, else from the options page.
#include "Launcher/Launcher.h"
#include "Launcher/Setup.h"
#include "Launcher/Unpack.h"
#include <algorithm>
#include <atomic>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <set>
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

bool HasObsePlugins(const fs::path& akDir)
{
    std::error_code e;
    for (const auto& d : fs::directory_iterator(akDir, e))
        if (d.is_directory() && Lower(d.path().filename().string()) == "obse")
            for (const auto& p : fs::directory_iterator(d.path(), e))
                if (p.is_directory() && Lower(p.path().filename().string()) == "plugins")
                    for (const auto& f : fs::directory_iterator(p.path(), e))
                        if (Lower(f.path().extension().string()) == ".dll")
                            return true;
    return false;
}

void AddNote(Mod& m, const std::string& k) { m.kNote = m.kNote.empty() ? k : m.kNote + ", " + k; }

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
            m.bReady = true;
            m.kPlugins = Plugins(d.path());
            ModRecord r = ReadModRecord(d.path().string());
            m.bOptions = r.bFound && r.kForm != "plain" && r.kForm != "omod";
            m.iNotApplied = (int)r.kNotApplied.size();
            // Installed by an earlier launcher without its OMOD script: set up again from its source.
            if (!r.bFound && fs::exists(d.path() / ".omod-script", e) && fs::exists(kDir / ".source" / n, e))
            {
                m.bReady = false;
                m.bNeedsSetup = true;
            }
            m.bObse = HasObsePlugins(d.path());
            kFound.push_back(m);
        }
    }
    // Sources without an installed folder wait for their options page (or cannot be set up here).
    for (const auto& d : fs::directory_iterator(kDir / ".source", e))
    {
        std::string n = d.path().filename().string();
        if (!d.is_directory() || n.empty() || n[0] == '.')
            continue;
        if (std::find_if(kFound.begin(), kFound.end(), [&](const Mod& m) { return m.kName == n; }) != kFound.end())
            continue;
        Mod m;
        m.kName = n;
        m.kKind = "folder";
        m.bNeedsSetup = true;
        Source src = ReadSource(d.path().string(), RecipeDir());
        m.bObse = src.bObsePlugins;
        if (src.eForm == FORM_OMOD_CSHARP)
        {
            m.bNeedsSetup = false;
            m.bBlocked = true;
            m.kSetupError = RunSetup(src, {}, SetupEnv()).kError;
        }
        kFound.push_back(m);
    }
    for (Mod& m : kFound)
    {
        if (m.bBlocked)
            AddNote(m, "setup cannot run here");
        else if (m.bNeedsSetup)
            AddNote(m, "needs setup");
        if (m.bObse)
            AddNote(m, "needs OBSE plugins");
        if (m.iNotApplied)
            AddNote(m,
                    std::to_string(m.iNotApplied) + (m.iNotApplied == 1 ? " step not applied" : " steps not applied"));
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

std::string SourceDir(const State& s, const std::string& akName)
{
    return (fs::path(s.kLauncherDir) / "Mods" / ".source" / akName).string();
}

std::string RecipeDir() { return (fs::path(ExeDir()) / "Recipes").string(); }

void StartUnpacking(State& s)
{
    if (s_bBusy)
        return;
    struct Job
    {
        fs::path kArchive;   // empty: a folder to move into .source
        fs::path kFrom;      // that folder
        std::string kName;
    };
    std::vector<Job> kJobs;
    fs::path kDir = fs::path(s.kLauncherDir) / "Mods", kSrc = kDir / ".source";
    std::error_code e;
    for (const auto& d : fs::directory_iterator(kDir, e))
    {
        std::string n = d.path().stem().string();
        if (d.is_regular_file() && IsArchive(d.path()) && !fs::exists(kSrc / n, e) &&
            (!fs::exists(kDir / n, e) || fs::exists(kDir / n / ".omod-script", e)))
            kJobs.push_back({d.path(), {}, n});
        // A BAIN package dropped as a folder: it becomes its own source, installed from its options page.
        std::string f = d.path().filename().string();
        if (d.is_directory() && !f.empty() && f[0] != '.' && !fs::exists(d.path() / "septim-mod.ini", e) &&
            !fs::exists(d.path() / ".omod-script", e) && !fs::exists(kSrc / f, e))
        {
            std::vector<std::string> kFiles;
            for (auto it = fs::recursive_directory_iterator(d.path(), e); it != fs::recursive_directory_iterator();
                 it.increment(e))
            {
                if (e || kFiles.size() > 20000)
                    break;
                if (it->is_regular_file(e))
                    kFiles.push_back(fs::relative(it->path(), d.path(), e).generic_string());
            }
            std::string kRoot;
            bool bWizard = false;
            if (LooksLikeBain(kFiles, &kRoot, &bWizard))
                kJobs.push_back({{}, d.path(), f});
        }
    }
    if (kJobs.empty())
        return;
    if (s_kWorker.joinable())
        s_kWorker.join();
    // What the setups see when they run without questions here: the profile's plugins and the game's Data.
    std::set<std::string> kActive;
    for (const Expansion& x : s.kExpansions)
        if (x.bOn)
            kActive.insert(Lower(x.kFile));
    for (const std::string& l : s.kOtherPlugins)
        kActive.insert(Lower(l));
    for (const Mod& m : s.kMods)
        if (m.bOn)
            for (const std::string& p : m.kPlugins)
                kActive.insert(Lower(p));
    std::string kData = (fs::path(s.kGameFolder) / "Data").string(), kRecipes = RecipeDir();
    s_bBusy = true;
    s_kWorker = std::thread([kJobs, kDir, kSrc, kActive, kData, kRecipes] {
        SetupEnv kEnv;
        kEnv.fPluginActive = [kActive](const std::string& n) { return kActive.count(Lower(n)) > 0; };
        kEnv.fDataFileExists = [kData, kDir](const std::string& n) {
            std::error_code x;
            std::string p = n;
            std::replace(p.begin(), p.end(), '\\', '/');
            return fs::exists(fs::path(kData) / p, x) || fs::exists(kDir / p, x);
        };
        for (const Job& j : kJobs)
        {
            std::string kLabel = j.kArchive.empty() ? j.kName : j.kArchive.filename().string();
            {
                std::lock_guard<std::mutex> l(s_kLock);
                s_kLine = (j.kArchive.empty() ? "Reading " : "Unpacking ") + kLabel + "...";
            }
            std::error_code e;
            fs::create_directories(kSrc, e);
            fs::path kPart = kSrc / ("." + j.kName + ".part"), kSource = kSrc / j.kName;
            bool b = true;
            UnpackInfo kInfo;
            if (j.kArchive.empty())
            {
                fs::rename(j.kFrom, kSource, e);
                b = !e;
                kInfo.kError = e.message();
            }
            else
            {
                fs::remove_all(kPart, e);
                b = UnpackSource(j.kArchive.string(), kPart.string(), &kInfo);
                if (b)
                    fs::rename(kPart, kSource, e);
                b = b && !e;
                if (!b)
                    fs::remove_all(kPart, e);
            }
            std::string kResult = b ? "ok" : kInfo.kError;
            if (b)
            {
                // A setup that asks nothing (a plain mod, an OMOD without a script) is installed now.
                Source src = ReadSource(kSource.string(), kRecipes);
                SetupResult r = RunSetup(src, {}, kEnv);
                std::string kErr;
                if (!r.bQuestion && r.kError.empty())
                    kResult = InstallPlan(src, r.kPlan, {}, (kDir / j.kName).string(), kData, &kErr)
                                  ? "installed, " + std::to_string(r.kPlan.kFiles.size()) + " files"
                                  : "install failed: " + kErr;
                else
                    kResult = r.bQuestion ? std::string("waits for its options") : "setup cannot run: " + r.kError;
            }
            fprintf(stderr, "launcher: %s: %s\n", kLabel.c_str(), kResult.c_str());
            std::lock_guard<std::mutex> l(s_kLock);
            if (!b)
                s_kLine = "Could not unpack " + kLabel + ": " + kInfo.kError;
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
