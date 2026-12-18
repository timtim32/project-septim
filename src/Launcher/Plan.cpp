// Install plans (openspec: mod-setup): a mod's source, the setup that turns answers into a plan, and the installer
// that writes Mods/<name> from it. See Setup.h.
#include "Launcher/Setup.h"
#include "Launcher/Unpack.h"
#include "SDK/zlib/zlib121/zlib.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <sstream>

// NOLINTBEGIN(bugprone-signed-bitwise): BSA header fields are read from unsigned bytes.

namespace fs = std::filesystem;

namespace launcher
{
namespace
{
std::string Lower(std::string s)
{
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return (char)tolower(c); });
    return s;
}

std::string Slash(std::string s)
{
    std::replace(s.begin(), s.end(), '\\', '/');
    while (!s.empty() && s[0] == '/')
        s.erase(0, 1);
    return s;
}

std::string ReadText(const fs::path& p)
{
    std::ifstream f(p, std::ios::binary);
    std::stringstream k;
    k << f.rdbuf();
    return k.str();
}

bool WriteText(const fs::path& p, const std::string& k)
{
    std::error_code e;
    fs::create_directories(p.parent_path(), e);
    std::ofstream f(p, std::ios::binary | std::ios::trunc);
    f.write(k.data(), (std::streamsize)k.size());
    return (bool)f;
}

// Every file under akDir, relative and '/'-separated; the source's own notes (.septim-source.ini, .omod/) left out.
std::vector<std::string> ListFiles(const fs::path& akDir)
{
    std::vector<std::string> k;
    std::error_code e;
    for (auto it = fs::recursive_directory_iterator(akDir, fs::directory_options::skip_permission_denied, e);
         it != fs::recursive_directory_iterator(); it.increment(e))
    {
        if (e)
            break;
        if (!it->is_regular_file(e))
            continue;
        std::string r = fs::relative(it->path(), akDir, e).generic_string();
        if (r.empty() || r[0] == '.' || Lower(r) == "septim-mod.ini")
            continue;
        k.push_back(r);
    }
    std::sort(k.begin(), k.end());
    return k;
}

// key=value lines by section, in order (septim-mod.ini, .septim-source.ini, recipes' headers).
std::vector<std::pair<std::string, std::pair<std::string, std::string>>> ReadIniLines(const std::string& akText)
{
    std::vector<std::pair<std::string, std::pair<std::string, std::string>>> k;
    std::istringstream f(akText);
    std::string kSection;
    for (std::string l; std::getline(f, l);)
    {
        while (!l.empty() && (l.back() == '\r' || l.back() == ' '))
            l.pop_back();
        if (l.empty() || l[0] == ';' || l[0] == '#')
            continue;
        if (l[0] == '[' && l.back() == ']')
        {
            kSection = Lower(l.substr(1, l.size() - 2));
            continue;
        }
        size_t i = l.find('=');
        if (i != std::string::npos)
            k.push_back({kSection, {l.substr(0, i), l.substr(i + 1)}});
    }
    return k;
}

// A recipe's header: "; recipe: <OMOD title> | <data CRC, 8 hex digits>".
bool RecipeMatches(const std::string& akText, const std::string& akTitle, unsigned auiCrc)
{
    std::istringstream f(akText);
    for (std::string l; std::getline(f, l);)
    {
        size_t i = Lower(l).find("; recipe:");
        if (i == std::string::npos)
            continue;
        std::string k = l.substr(i + 9);
        size_t bar = k.rfind('|');
        if (bar == std::string::npos)
            return false;
        auto Trim = [](std::string s) {
            while (!s.empty() && (s.back() == ' ' || s.back() == '\r'))
                s.pop_back();
            while (!s.empty() && s[0] == ' ')
                s.erase(0, 1);
            return s;
        };
        return Lower(Trim(k.substr(0, bar))) == Lower(akTitle) &&
               strtoul(Trim(k.substr(bar + 1)).c_str(), nullptr, 16) == auiCrc;
    }
    return false;
}

// ---- the game's archives (Oblivion's BSA version 103), for XML edits of files a mod does not hold ----
bool ReadBsaFile(const fs::path& akBsa, const std::string& akDataPath, std::string& akOut)
{
    std::ifstream f(akBsa, std::ios::binary);
    unsigned char h[36];
    if (!f.read((char*)h, 36) || memcmp(h, "BSA\0", 4) != 0)
        return false;
    auto U32 = [](const unsigned char* p) {
        return (uint32_t)(p[0] | (p[1] << 8) | (p[2] << 16) | ((uint32_t)p[3] << 24));
    };
    uint32_t uiVersion = U32(h + 4), uiFlags = U32(h + 12), uiFolders = U32(h + 16), uiFiles = U32(h + 20);
    if (uiVersion != 103 || !(uiFlags & 1) || !(uiFlags & 2))
        return false;   // folder and file names are needed to find a file without its hash
    std::vector<uint32_t> kCounts(uiFolders);
    for (uint32_t i = 0; i < uiFolders; i++)
    {
        unsigned char r[16];
        if (!f.read((char*)r, 16))
            return false;
        kCounts[i] = U32(r + 8);
    }
    struct Rec
    {
        std::string kFolder;
        uint32_t uiSize, uiOffset;
    };
    std::vector<Rec> kRecs;
    kRecs.reserve(uiFiles);
    for (uint32_t i = 0; i < uiFolders; i++)
    {
        unsigned char n = 0;
        if (!f.read((char*)&n, 1))
            return false;
        std::string kName(n, '\0');
        if (!f.read(&kName[0], n))
            return false;
        if (!kName.empty() && kName.back() == '\0')
            kName.pop_back();
        for (uint32_t j = 0; j < kCounts[i]; j++)
        {
            unsigned char r[16];
            if (!f.read((char*)r, 16))
                return false;
            kRecs.push_back({Lower(Slash(kName)), U32(r + 8), U32(r + 12)});
        }
    }
    std::string kWant = Lower(Slash(akDataPath));
    for (Rec& r : kRecs)
    {
        std::string kFile;
        std::getline(f, kFile, '\0');
        if (!f)
            return false;
        if (r.kFolder + "/" + Lower(kFile) != kWant)
            continue;
        bool bCompressed = ((uiFlags & 4) != 0) != ((r.uiSize & 0x40000000) != 0);
        uint32_t uiSize = r.uiSize & 0x3FFFFFFF;
        std::vector<unsigned char> b(uiSize);
        f.clear();
        f.seekg(r.uiOffset);
        if (!f.read((char*)b.data(), uiSize))
            return false;
        if (!bCompressed)
        {
            akOut.assign((const char*)b.data(), b.size());
            return true;
        }
        if (uiSize < 4)
            return false;
        std::vector<unsigned char> o(U32(b.data()));
        z_stream z = {};
        if (inflateInit(&z) != Z_OK)
            return false;
        z.next_in = b.data() + 4;
        z.avail_in = uiSize - 4;
        z.next_out = o.data();
        z.avail_out = (uInt)o.size();
        int iResult = inflate(&z, Z_FINISH);
        inflateEnd(&z);
        if (iResult != Z_STREAM_END)
            return false;
        akOut.assign((const char*)o.data(), o.size());
        return true;
    }
    return false;
}

std::string MatchPath(const std::vector<std::pair<std::string, std::string>>& akFiles, const std::string& akData)
{
    std::string k = Lower(Slash(akData));
    for (auto it = akFiles.rbegin(); it != akFiles.rend(); ++it)
        if (Lower(Slash(it->second)) == k)
            return it->second;
    return "";
}
}  // namespace

const char* FormName(SetupForm e)
{
    static const char* const kap[] = {"plain",       "bain",        "bain-wizard", "omod",
                                      "omod-script", "omod-recipe", "omod-csharp"};
    return kap[e];
}

std::vector<std::string> SplitAnswer(const std::string& k)
{
    std::vector<std::string> o;
    if (k.empty())
        return o;
    size_t i = 0;
    while (true)
    {
        size_t j = k.find('|', i);
        o.push_back(k.substr(i, j == std::string::npos ? std::string::npos : j - i));
        if (j == std::string::npos)
            break;
        i = j + 1;
    }
    return o;
}

std::string JoinAnswer(const std::vector<std::string>& k)
{
    std::string o;
    for (size_t i = 0; i < k.size(); i++)
        o += (i ? "|" : "") + k[i];
    return o;
}

bool ReadGameFile(const std::string& akGameData, const std::string& akDataPath, std::string& akOut)
{
    std::error_code e;
    fs::path kLoose = fs::path(akGameData) / Slash(akDataPath);
    if (fs::is_regular_file(kLoose, e))
    {
        akOut = ReadText(kLoose);
        return true;
    }
    std::vector<fs::path> kBsas;
    for (const auto& d : fs::directory_iterator(akGameData, e))
        if (Lower(d.path().extension().string()) == ".bsa")
            kBsas.push_back(d.path());
    std::sort(kBsas.begin(), kBsas.end());
    for (const fs::path& p : kBsas)
        if (ReadBsaFile(p, akDataPath, akOut))
            return true;
    return false;
}

Source ReadSource(const std::string& akDir, const std::string& akRecipeDir)
{
    Source s;
    s.kDir = akDir;
    s.kFiles = ListFiles(akDir);
    for (const std::string& f : s.kFiles)
    {
        std::string l = Lower(f);
        if (l.find("obse/plugins/") != std::string::npos && l.size() > 4 && l.compare(l.size() - 4, 4, ".dll") == 0)
            s.bObsePlugins = true;
    }
    std::error_code e;
    fs::path kIni = fs::path(akDir) / ".septim-source.ini";
    if (fs::exists(kIni, e))
    {
        std::string kType = "none";
        for (const auto& l : ReadIniLines(ReadText(kIni)))
        {
            const std::string &k = l.second.first, &v = l.second.second;
            if (k == "title")
                s.kTitle = v;
            else if (k == "script")
                kType = v;
            else if (k == "datacrc")
                s.uiDataCrc = (unsigned)strtoul(v.c_str(), nullptr, 16);
            else if (k == "plugin")
                s.kOmodPlugins.push_back(Slash(v));
        }
        s.eForm = FORM_OMOD;
        if (kType == "obmm")
        {
            s.eForm = FORM_OMOD_SCRIPT;
            s.kScript = ReadText(fs::path(akDir) / ".omod" / "script.txt");
        }
        else if (kType != "none")
        {
            s.eForm = FORM_OMOD_CSHARP;
            for (const auto& d : fs::directory_iterator(akRecipeDir, e))
            {
                if (Lower(d.path().extension().string()) != ".txt")
                    continue;
                std::string t = ReadText(d.path());
                if (RecipeMatches(t, s.kTitle, s.uiDataCrc))
                {
                    s.eForm = FORM_OMOD_RECIPE;
                    s.kScript = t;
                    s.kRecipe = d.path().filename().string();
                    break;
                }
            }
        }
        return s;
    }
    bool bWizard = false;
    if (LooksLikeBain(s.kFiles, &s.kRoot, &bWizard))
    {
        s.eForm = bWizard ? FORM_BAIN_WIZARD : FORM_BAIN;
        if (bWizard)
            s.kScript = ReadText(fs::path(akDir) / (s.kRoot.empty() ? "" : s.kRoot + "/") / "wizard.txt");
        return s;
    }
    s.kRoot = DataRootOf(s.kFiles);
    return s;
}

SetupResult RunSetup(const Source& akSource, const std::vector<std::string>& akAnswers, const SetupEnv& akEnv)
{
    SetupResult r;
    switch (akSource.eForm)
    {
        case FORM_PLAIN:
        case FORM_OMOD:
        {
            std::string kPre = akSource.kRoot.empty() ? "" : Lower(akSource.kRoot) + "/";
            for (const std::string& f : akSource.kFiles)
                if (Lower(f).compare(0, kPre.size(), kPre) == 0)
                    r.kPlan.kFiles.push_back({f, f.substr(kPre.size())});
            return r;
        }
        case FORM_BAIN: return RunBain(akSource, akAnswers, akEnv);
        case FORM_BAIN_WIZARD: return RunBainWizard(akSource, akAnswers, akEnv);
        case FORM_OMOD_SCRIPT:
        case FORM_OMOD_RECIPE: return RunObmmScript(akSource, akSource.kScript, akAnswers, akEnv);
        case FORM_OMOD_CSHARP:
            r.kError = "Its setup is a C# script, which cannot run here, and Project Septim has no recipe for it. Look "
                       "for a BAIN or manual version of the mod.";
            return r;
    }
    return r;
}

bool InstallPlan(const Source& akSource, const Plan& akPlan, const std::vector<std::string>& akAnswers,
                 const std::string& akDest, const std::string& akGameData, std::string* apError)
{
    std::error_code e;
    fs::path kDest(akDest);
    if (fs::exists(kDest, e) && !fs::exists(kDest / "septim-mod.ini", e) && !fs::exists(kDest / ".omod-script", e))
    {
        *apError = kDest.filename().string() + " in Mods is a folder of its own, not one the launcher installed";
        return false;
    }
    fs::path kPart = kDest.parent_path() / ("." + kDest.filename().string() + ".install");
    fs::remove_all(kPart, e);
    fs::create_directories(kPart, e);
    // Later entries win: the last source for each data path (case-insensitive, as the game looks files up).
    std::map<std::string, std::pair<std::string, std::string>> kWinner;
    for (const auto& f : akPlan.kFiles)
        kWinner[Lower(Slash(f.second))] = {Slash(f.first), Slash(f.second)};
    for (const auto& w : kWinner)
    {
        fs::path kFrom = fs::path(akSource.kDir) / w.second.first, kTo = kPart / w.second.second;
        fs::create_directories(kTo.parent_path(), e);
        std::error_code eLink;
        fs::create_hard_link(kFrom, kTo, eLink);
        if (eLink && !fs::copy_file(kFrom, kTo, fs::copy_options::overwrite_existing, e))
        {
            *apError = "cannot install " + w.second.first + ": " + e.message();
            fs::remove_all(kPart, e);
            return false;
        }
    }
    std::vector<std::string> kNotApplied = akPlan.kNotApplied;
    for (const XmlOp& x : akPlan.kXml)
    {
        std::string kHave = MatchPath(akPlan.kFiles, x.kFile), kText;
        fs::path kTo = kPart / (kHave.empty() ? Slash(x.kFile) : Slash(kHave));
        if (!kHave.empty())
            kText = ReadText(kTo);
        else if (!ReadGameFile(akGameData, x.kFile, kText))
        {
            kNotApplied.push_back("XML edit of " + x.kFile + " (the file is neither in the mod nor in the game)");
            continue;
        }
        if (x.bLine)
        {
            std::vector<std::string> kLines;
            std::istringstream f(kText);
            for (std::string l; std::getline(f, l);)
                kLines.push_back(l);
            if (x.iLine >= 1 && x.iLine <= (int)kLines.size())
                kLines[x.iLine - 1] =
                    x.kWith + (kLines[x.iLine - 1].size() && kLines[x.iLine - 1].back() == '\r' ? "\r" : "");
            kText.clear();
            for (const std::string& l : kLines)
                kText += l + "\n";
        }
        else
            for (size_t i = 0; !x.kFind.empty() && (i = kText.find(x.kFind, i)) != std::string::npos;
                 i += x.kWith.size())
                kText.replace(i, x.kFind.size(), x.kWith);
        fs::remove(kTo, e);   // a hard link to the source: the edit goes into a copy of its own
        if (!WriteText(kTo, kText))
        {
            *apError = "cannot write " + x.kFile;
            fs::remove_all(kPart, e);
            return false;
        }
    }
    std::string kRec = "[mod]\nform=" + std::string(FormName(akSource.eForm)) + "\n";
    if (!akSource.kRecipe.empty())
        kRec += "recipe=" + akSource.kRecipe + "\n";
    kRec += "[answers]\n";
    for (size_t i = 0; i < akAnswers.size(); i++)
        kRec += "a" + std::to_string(i + 1) + "=" + akAnswers[i] + "\n";
    kRec += "[ini]\n";
    for (const IniOp& o : akPlan.kIni)
        kRec += o.kFile + "|" + o.kSection + "|" + o.kKey + "=" + o.kValue + "\n";
    kRec += "[not applied]\n";
    for (size_t i = 0; i < kNotApplied.size(); i++)
        kRec += "n" + std::to_string(i + 1) + "=" + kNotApplied[i] + "\n";
    kRec += "[notes]\n";
    for (size_t i = 0; i < akPlan.kNotes.size(); i++)
    {
        std::string n = akPlan.kNotes[i];
        std::replace(n.begin(), n.end(), '\n', ' ');
        kRec += "n" + std::to_string(i + 1) + "=" + n + "\n";
    }
    if (!WriteText(kPart / "septim-mod.ini", kRec))
    {
        *apError = "cannot write septim-mod.ini";
        fs::remove_all(kPart, e);
        return false;
    }
    fs::remove_all(kDest, e);
    fs::rename(kPart, kDest, e);
    if (e)
    {
        *apError = "cannot replace " + kDest.filename().string() + ": " + e.message();
        return false;
    }
    return true;
}

ModRecord ReadModRecord(const std::string& akModDir)
{
    ModRecord r;
    std::error_code e;
    fs::path p = fs::path(akModDir) / "septim-mod.ini";
    if (!fs::exists(p, e))
        return r;
    r.bFound = true;
    for (const auto& l : ReadIniLines(ReadText(p)))
    {
        const std::string &s = l.first, &k = l.second.first, &v = l.second.second;
        if (s == "mod" && k == "form")
            r.kForm = v;
        else if (s == "answers")
            r.kAnswers.push_back(v);
        else if (s == "not applied")
            r.kNotApplied.push_back(v);
        else if (s == "notes")
            r.kNotes.push_back(v);
        else if (s == "ini")
        {
            std::vector<std::string> kParts = SplitAnswer(k);
            if (kParts.size() == 3)
                r.kIni.push_back({kParts[0], kParts[1], kParts[2], v});
        }
    }
    return r;
}
}  // namespace launcher
// NOLINTEND(bugprone-signed-bitwise)
