// Tests of the mod setup (openspec: mod-setup, task 6.1): the OBMM script and wizard.txt interpreters per command
// group, BAIN sub-packages and ini tweaks, and the DarNified UI recipe against the file lists and ini values of DarN's
// own C# script (read off it by hand).
//   launcher-setup-tests [path to "DarNified UI 132 OMOD-10763.zip"] [recipe folder]
#include "Launcher/Setup.h"
#include "Launcher/Unpack.h"
#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <map>
#include <set>

namespace fs = std::filesystem;
using namespace launcher;

static int s_iFailed = 0, s_iPassed = 0;

#define CHECK(cond)                                                         \
    do                                                                      \
    {                                                                       \
        if (cond)                                                           \
            s_iPassed++;                                                    \
        else                                                                \
        {                                                                   \
            s_iFailed++;                                                    \
            fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
        }                                                                   \
    } while (0)

static fs::path s_kTmp;

static Source MakeSource(const std::string& akName, const std::vector<std::string>& akFiles,
                         const std::map<std::string, std::string>& akText = {})
{
    fs::path d = s_kTmp / akName;
    fs::remove_all(d);
    for (const std::string& f : akFiles)
    {
        fs::create_directories((d / f).parent_path());
        std::ofstream(d / f) << (akText.count(f) ? akText.at(f) : f);
    }
    return ReadSource(d.string(), (s_kTmp / "no-recipes").string());
}

static std::set<std::string> Targets(const Plan& p)
{
    std::map<std::string, std::string> k;
    for (const auto& f : p.kFiles)
    {
        std::string t = f.second;
        std::replace(t.begin(), t.end(), '\\', '/');
        std::transform(t.begin(), t.end(), t.begin(), [](unsigned char c) { return (char)tolower(c); });
        k[t] = f.first;
    }
    std::set<std::string> o;
    for (const auto& x : k)
        o.insert(x.first);
    return o;
}

static std::string Ini(const Plan& p, const std::string& akSection, const std::string& akKey)
{
    std::string v = "(none)";
    for (const IniOp& o : p.kIni)
        if (o.kSection == akSection && o.kKey == akKey)
            v = o.kValue;
    return v;
}

static SetupEnv Env(const std::set<std::string>& akActive = {}, const std::set<std::string>& akFiles = {})
{
    SetupEnv e;
    e.fPluginActive = [akActive](const std::string& n) { return akActive.count(n) > 0; };
    e.fDataFileExists = [akFiles](const std::string& n) { return akFiles.count(n) > 0; };
    return e;
}

static SetupResult Obmm(const std::vector<std::string>& akFiles, const std::string& akScript,
                        const std::vector<std::string>& akAnswers, const SetupEnv& e = Env())
{
    Source s = MakeSource("omod", akFiles);
    s.eForm = FORM_OMOD_SCRIPT;
    for (const std::string& f : akFiles)
        if (f.size() > 4 && f.compare(f.size() - 4, 4, ".esp") == 0)
            s.kOmodPlugins.push_back(f);   // an OMOD's plugins stream
    return RunObmmScript(s, akScript, akAnswers, e);
}

static void TestObmm()
{
    std::vector<std::string> kFiles = {"a.esp",       "b.esp",      "textures/x.dds", "textures/sub/y.dds",
                                       "menus/m.xml", "extra/z.dds"};
    // Without install commands every file installs (OMOD's default).
    SetupResult r = Obmm(kFiles, "; nothing\n", {});
    CHECK(!r.bQuestion && r.kError.empty() && Targets(r.kPlan).size() == 6);
    // Install and DontInstall, folders with and without recursion.
    r = Obmm(kFiles,
             "DontInstallAnyDataFiles\nDontInstallAnyPlugins\nInstallPlugin b.esp\nInstallDataFolder textures\n", {});
    CHECK(Targets(r.kPlan) == std::set<std::string>({"b.esp", "textures/x.dds"}));
    r = Obmm(kFiles, "DontInstallAnyDataFiles\nInstallDataFolder textures True\nDontInstallDataFile textures\\x.dds\n",
             {});
    CHECK(Targets(r.kPlan) == std::set<std::string>({"a.esp", "b.esp", "textures/sub/y.dds"}));
    // Select: the question, then the chosen case.
    std::string kSel = "DontInstallAnyDataFiles\nDontInstallAnyPlugins\nSelect \"Pick\" \"|One\" \"Two\"\nCase One\n"
                       "InstallPlugin a.esp\nBreak\nCase Two\nInstallPlugin b.esp\nBreak\nEndSelect\n";
    r = Obmm(kFiles, kSel, {});
    CHECK(r.bQuestion && r.kQuestion.kTitle == "Pick" && r.kQuestion.kChoices.size() == 2 &&
          r.kQuestion.kChoices[0].bDefault && !r.kQuestion.bMany);
    r = Obmm(kFiles, kSel, {"Two"});
    CHECK(!r.bQuestion && Targets(r.kPlan) == std::set<std::string>({"b.esp"}));
    // SelectMany with descriptions, Default when nothing matched.
    std::string kMany = "DontInstallAnyPlugins\nDontInstallAnyDataFiles\nSelectManyWithDescriptions \"Parts\" \"A\" "
                        "\"desc a\" \"B\" \"desc b\"\nCase A\nInstallPlugin a.esp\nBreak\nCase B\nInstallPlugin "
                        "b.esp\nBreak\nDefault\nInstallDataFile menus\\m.xml\nBreak\nEndSelect\n";
    r = Obmm(kFiles, kMany, {});
    CHECK(r.bQuestion && r.kQuestion.bMany && r.kQuestion.kChoices[1].kDescription == "desc b");
    r = Obmm(kFiles, kMany, {"A|B"});
    CHECK(Targets(r.kPlan) == std::set<std::string>({"a.esp", "b.esp"}));
    r = Obmm(kFiles, kMany, {""});
    CHECK(Targets(r.kPlan) == std::set<std::string>({"menus/m.xml"}));
    // If / IfNot / Else with DialogYesNo, DataFileExists, PluginActive.
    std::string kIf = "DontInstallAnyPlugins\nDontInstallAnyDataFiles\nIf DialogYesNo \"Sure?\"\nInstallPlugin "
                      "a.esp\nElse\nInstallPlugin b.esp\nEndIf\nIf DataFileExists \"Other.esp\"\nInstallDataFile "
                      "menus\\m.xml\nEndIf\nIfNot PluginActive \"Other.esp\"\nInstallDataFile extra\\z.dds\nEndIf\n";
    r = Obmm(kFiles, kIf, {"No"}, Env({}, {"Other.esp"}));
    CHECK(Targets(r.kPlan) == std::set<std::string>({"b.esp", "menus/m.xml", "extra/z.dds"}));
    r = Obmm(kFiles, kIf, {"Yes"}, Env({"Other.esp"}, {}));
    CHECK(Targets(r.kPlan) == std::set<std::string>({"a.esp"}));
    // Copies (renames), folders copied, ini and XML edits, variables.
    r = Obmm(kFiles,
             "DontInstallAnyDataFiles\nDontInstallAnyPlugins\nSetVar n x\nCopyDataFile textures\\%n%.dds "
             "textures\\renamed.dds\nCopyDataFolder textures new True\nEditINI [Fonts] SFontFile_1 "
             "Data\\Fonts\\a.fnt\nEditXMLReplace menus\\m.xml \"<a>\" \"<b>\"\nEditXMLLine menus\\m.xml 2 \"<c/>\"\n",
             {});
    CHECK(Targets(r.kPlan) == std::set<std::string>({"textures/renamed.dds", "new/x.dds", "new/sub/y.dds"}));
    CHECK(Ini(r.kPlan, "Fonts", "SFontFile_1") == "Data\\Fonts\\a.fnt");
    CHECK(r.kPlan.kXml.size() == 2 && r.kPlan.kXml[0].kFind == "<a>" && r.kPlan.kXml[1].bLine &&
          r.kPlan.kXml[1].iLine == 2);
    // For Count, iSet, For Each, Message, not applied, FatalError, unknown command.
    r = Obmm(kFiles, "SetVar s 0\nFor Count i 1 4\niSet s %s% + %i%\nEndFor\nMessage \"sum %s%\"\n", {});
    CHECK(r.kPlan.kNotes.size() == 1 && r.kPlan.kNotes[0] == "sum 10");
    r = Obmm(kFiles, "DontInstallAnyDataFiles\nFor Each DataFile textures f True\nInstallDataFile %f%\nEndFor\n", {});
    CHECK(Targets(r.kPlan).count("textures/sub/y.dds") && !Targets(r.kPlan).count("menus/m.xml"));
    r = Obmm(kFiles, "SetGMST fJumpHeightMin 100\n", {});
    CHECK(r.kError.empty() && r.kPlan.kNotApplied.size() == 1);
    r = Obmm(kFiles, "FatalError\n", {});
    CHECK(!r.kError.empty());
    r = Obmm(kFiles, "SomethingNew a b\n", {});
    CHECK(r.kError.find("somethingnew") != std::string::npos);
}

static SetupResult Wizard(const std::string& akScript, const std::vector<std::string>& akAnswers,
                          const SetupEnv& e = Env())
{
    std::vector<std::string> kFiles = {"00 Core/meshes/a.nif",    "00 Core/Core.esp",   "10 Small/textures/t.dds",
                                       "20 Large/textures/t.dds", "20 Large/Large.esp", "wizard.txt"};
    Source s = MakeSource("wizard", kFiles, {{"wizard.txt", akScript}});
    CHECK(s.eForm == FORM_BAIN_WIZARD);
    return RunSetup(s, akAnswers, e);
}

static void TestWizard()
{
    std::string w = "SelectSubPackage \"00 Core\"\n"
                    "SelectOne \"Texture size\", \"|Small\", \"512px\", \"\", \"Large\", \"2048px\", \"\"\n"
                    "Case \"Small\"\n SelectSubPackage \"10 Small\"\n Break\n"
                    "Case \"Large\"\n SelectSubPackage \"20 Large\"\n Break\nEndSelect\n";
    SetupResult r = Wizard(w, {});
    CHECK(r.bQuestion && r.kQuestion.kTitle == "Texture size" && r.kQuestion.kChoices.size() == 2 &&
          r.kQuestion.kChoices[0].bDefault && r.kQuestion.kChoices[1].kDescription == "2048px");
    r = Wizard(w, {"Large"});
    CHECK(r.kError.empty() &&
          Targets(r.kPlan) == std::set<std::string>({"meshes/a.nif", "core.esp", "textures/t.dds", "large.esp"}));
    CHECK(r.kPlan.kFiles.size() >= 3);
    // Expressions, variables, If/Elif/Else, While, For, functions, plugins and renames, ini edits, notes.
    w = "SelectAll\n"
        "x = 2 + 3 * 4\n"
        "s = \"abc\" + str(x)\n"
        "If x == 14 and len(s) == 5 and s[1:3] == \"bc\"\n Note \"math\"\nElif x > 0\n Note \"wrong\"\nElse\n Note "
        "\"wrong\"\nEndIf\n"
        "n = 0\nWhile n < 3\n n += 1\nEndWhile\n"
        "t = 0\nFor i from 1 to 4\n t += i\nEndFor\n"
        "c = 0\nFor p in SubPackages\n c += 1\nEndFor\n"
        "If n == 3 and t == 10 and c == 3 and \"20 Large\" in SubPackages\n Note \"loops\"\nEndIf\n"
        "If CompareObVersion(\"1.2\") >= 0 and DataFileExists(\"Other.esp\") and GetPluginStatus(\"Other.esp\") == 2\n "
        "Note \"env\"\nEndIf\n"
        "If \"Large\".lower().startswith(\"la\") and find(\"hello\", \"l\") == 2\n Note \"strings\"\nEndIf\n"
        "DeSelectEspm \"Core.esp\"\nRenameEspm \"Large.esp\", \"Big.esp\"\n"
        "EditINI \"Oblivion.ini\", \"Display\", \"bFull Screen\", \"0\"\n"
        "EditINI \"OBSE\\Plugins\\x.ini\", \"General\", \"k\", \"1\"\n";
    r = Wizard(w, {}, Env({"Other.esp"}, {"Other.esp"}));
    CHECK(r.kError.empty());
    CHECK(r.kPlan.kNotes == std::vector<std::string>({"math", "loops", "env", "strings"}));
    std::set<std::string> t = Targets(r.kPlan);
    CHECK(!t.count("core.esp") && t.count("big.esp") && !t.count("large.esp"));
    CHECK(Ini(r.kPlan, "Display", "bFull Screen") == "0" && r.kPlan.kNotApplied.size() == 1);
    // A command continued over three lines.
    r = Wizard(
        "SelectOne \"Size\", \\\n  \"|A\", \"a\", \"\", \\\n  \"B\", \"b\", \"\"\nCase \"A\"\nBreak\nEndSelect\n", {});
    CHECK(r.bQuestion && r.kQuestion.kChoices.size() == 2 && r.kQuestion.kChoices[1].kLabel == "B");
    // Cancel and unknown commands stop with a reason.
    r = Wizard("Cancel \"not for you\"\n", {});
    CHECK(r.kError.find("not for you") != std::string::npos);
    r = Wizard("FrobnicateAll\n", {});
    CHECK(r.kError.find("FrobnicateAll") != std::string::npos);
    r = Wizard("x = 0\nWhile True\n x += 1\nEndWhile\n", {});
    CHECK(r.kError.find("too long") != std::string::npos);
}

static void TestBain()
{
    Source s = MakeSource("bain",
                          {"Pack/00 Core/meshes/a.nif", "Pack/10 Darker Nights/textures/n.dds",
                           "Pack/ini tweaks/Oblivion - Brighter.ini", "Pack/readme.txt"},
                          {{"Pack/ini tweaks/Oblivion - Brighter.ini", "[Display]\nfGamma=1.2 ; brighter\n"}});
    CHECK(s.eForm == FORM_BAIN && s.kRoot == "Pack");
    SetupResult r = RunSetup(s, {}, Env());
    CHECK(r.bQuestion && r.kQuestion.bMany && r.kQuestion.kChoices.size() == 2 && r.kQuestion.kChoices[0].bDefault &&
          !r.kQuestion.kChoices[1].bDefault);
    r = RunSetup(s, {"00 Core"}, Env());
    CHECK(r.bQuestion && r.kQuestion.kTitle == "Ini tweaks");
    r = RunSetup(s, {"00 Core", ""}, Env());
    CHECK(!r.bQuestion && Targets(r.kPlan) == std::set<std::string>({"meshes/a.nif"}) && r.kPlan.kIni.empty());
    r = RunSetup(s, {"00 Core|10 Darker Nights", "Oblivion - Brighter"}, Env());
    CHECK(Targets(r.kPlan).size() == 2 && Ini(r.kPlan, "Display", "fGamma") == "1.2");
    // A plain zip layout stays plain, with its data root found.
    Source p = MakeSource("plain", {"MyMod/Data/MyMod.esp", "MyMod/Data/textures/a.dds", "MyMod/readme.txt"});
    CHECK(p.eForm == FORM_PLAIN);
    r = RunSetup(p, {}, Env());
    CHECK(!r.bQuestion && Targets(r.kPlan) == std::set<std::string>({"mymod.esp", "textures/a.dds"}));
    // Install: hard links or copies, an XML edit on its own copy, the record.
    Source o = MakeSource("omodx", {"menus/m.xml", "textures/x.dds"}, {{"menus/m.xml", "<a>one</a>\n<b/>\n"}});
    o.eForm = FORM_OMOD_SCRIPT;
    r = RunObmmScript(
        o, "EditXMLReplace menus\\m.xml \"one\" \"two\"\nEditINI [Fonts] SFontFile_2 f.fnt\nSetGMST x 1\n", {}, Env());
    std::string kErr;
    fs::path kDest = s_kTmp / "Mods" / "omodx";
    fs::create_directories(kDest.parent_path());
    CHECK(InstallPlan(o, r.kPlan, {"a", "b"}, kDest.string(), (s_kTmp / "nogame").string(), &kErr));
    std::ifstream f(kDest / "menus" / "m.xml");
    std::string kXml((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
    CHECK(kXml.find("two") != std::string::npos);
    std::ifstream g(fs::path(o.kDir) / "menus" / "m.xml");
    std::string kSrc((std::istreambuf_iterator<char>(g)), std::istreambuf_iterator<char>());
    CHECK(kSrc.find("one") != std::string::npos);   // the source is untouched
    ModRecord m = ReadModRecord(kDest.string());
    CHECK(m.bFound && m.kAnswers == std::vector<std::string>({"a", "b"}) && m.kIni.size() == 1 &&
          m.kIni[0].kValue == "f.fnt" && m.kNotApplied.size() == 1);
}

// DarNified UI 1.3.2 through its recipe; expected lists read off DarN's C# script by hand.
static void TestDarn(const std::string& akZip, const std::string& akRecipes)
{
    if (akZip.empty() || !fs::exists(akZip))
    {
        fprintf(stderr, "darn: skipped (no archive given)\n");
        return;
    }
    fs::path d = s_kTmp / "darn-source";
    fs::remove_all(d);
    UnpackInfo kInfo;
    CHECK(UnpackSource(akZip, d.string(), &kInfo));
    Source s = ReadSource(d.string(), akRecipes);
    CHECK(s.eForm == FORM_OMOD_RECIPE && s.kTitle == "DarNified UI" && s.uiDataCrc == 0x4C61A8A9);
    auto Under = [&](const std::string& p) {
        std::set<std::string> k;
        for (const std::string& f : s.kFiles)
        {
            std::string l = f;
            std::transform(l.begin(), l.end(), l.begin(), [](unsigned char c) { return (char)tolower(c); });
            if (l.compare(0, p.size(), p) == 0)
                k.insert(l);
        }
        return k;
    };
    // The questions in order with their defaults: everything, custom options (none), font size Normal.
    SetupResult r = RunSetup(s, {}, Env());
    CHECK(r.bQuestion && r.kQuestion.kChoices.size() == 2 && r.kQuestion.kChoices[0].kLabel == "Install everything" &&
          r.kQuestion.kChoices[0].bDefault);
    r = RunSetup(s, {"Install everything"}, Env());
    CHECK(r.bQuestion && r.kQuestion.kTitle == "Custom options" && r.kQuestion.bMany);
    std::vector<std::string> kOpts;
    kOpts.reserve(r.kQuestion.kChoices.size());
    for (const Choice& c : r.kQuestion.kChoices)
        kOpts.push_back(c.kLabel);
    // No KCAS, no Trollf (not installed); Classic Inventory, as everything installs the inventory.
    CHECK(kOpts == std::vector<std::string>({"Custom Font 1", "Classic Inventory", "Documentation", "Colored Local Map",
                                             "No Quest Added popup"}));
    r = RunSetup(s, {"Install everything", ""}, Env());
    CHECK(r.bQuestion && r.kQuestion.kTitle == "Font size" && r.kQuestion.kChoices[0].kLabel == "Normal");
    r = RunSetup(s, {"Install everything", "", "Normal"}, Env());
    CHECK(!r.bQuestion && r.kError.empty());
    // InstallEverything: textures, menus, meshes; InstallFonts: fonts. Nothing of installfiles, custom_files, Docs.
    std::set<std::string> kWant;
    for (const char* p : {"textures/", "menus/", "meshes/", "fonts/"})
    {
        std::set<std::string> u = Under(p);
        kWant.insert(u.begin(), u.end());
    }
    CHECK(Targets(r.kPlan) == kWant);
    CHECK(kWant.size() == 29 + 115 + 1 + 10);
    CHECK(Ini(r.kPlan, "Fonts", "SFontFile_2") == "Data\\Fonts\\DarN_Kingthings_Petrock_14.fnt");
    CHECK(Ini(r.kPlan, "Fonts", "SFontFile_3") == "Data\\Fonts\\DarN_Kingthings_Petrock_16.fnt");
    CHECK(Ini(r.kPlan, "Fonts", "SFontFile_4") == "Data\\Fonts\\DarN_Oblivion_28.fnt");
    CHECK(Ini(r.kPlan, "Fonts", "SFontFile_5") == "Data\\Fonts\\Handwritten.fnt");
    CHECK(Ini(r.kPlan, "Fonts", "SFontFile_1") == "(none)");
    // The other route: two menus, a custom font 1, the colored map, large fonts.
    r = RunSetup(s, {"Choose the menus", "Inventory|Map Menu", "Custom Font 1|Colored Local Map", "LaBrit_28", "Large"},
                 Env());
    CHECK(!r.bQuestion && r.kError.empty());
    std::set<std::string> t = Targets(r.kPlan);
    CHECK(t.count("menus/main/inventory_menu.xml") && t.count("menus/main/magic_popup_menu.xml") &&
          t.count("menus/main/map_menu.xml") && t.count("menus/main/stats_menu.xml") &&
          t.count("menus/book_menu.xml") && !t.count("menus/dialog/dialog_menu.xml"));
    CHECK(t.count("fonts/darn_labrit_28.fnt") && t.count("fonts/darn_labrit_28.tex"));
    CHECK(Ini(r.kPlan, "Fonts", "SFontFile_1") == "Data\\Fonts\\DarN_LaBrit_28.fnt");
    CHECK(Ini(r.kPlan, "Fonts", "SFontFile_3") == "Data\\Fonts\\DarN_LG_Kingthings_Petrock_18.fnt");
    CHECK(Ini(r.kPlan, "Display", "bLocalMapShader") == "0");
    // Oblivion XP active: no stats menus and no LevelUp choice.
    r = RunSetup(s, {"Choose the menus"}, Env({"Oblivion XP.esp"}));
    bool bLevel = false;
    for (const Choice& c : r.kQuestion.kChoices)
        bLevel = bLevel || c.kLabel == "LevelUp Menu";
    CHECK(r.bQuestion && r.kQuestion.kChoices.size() == 28 && !bLevel);
    fprintf(stderr, "darn: %zu files for the default answers\n",
            Targets(RunSetup(s, {"Install everything", "", "Normal"}, Env()).kPlan).size());
}

int main(int argc, char** argv)
{
    s_kTmp = fs::temp_directory_path() / "septim-setup-tests";
    fs::remove_all(s_kTmp);
    fs::create_directories(s_kTmp / "no-recipes");
    TestObmm();
    TestWizard();
    TestBain();
    TestDarn(argc > 1 ? argv[1] : "", argc > 2 ? argv[2] : "src/Launcher/Recipes");
    fs::remove_all(s_kTmp);
    printf("%d passed, %d failed\n", s_iPassed, s_iFailed);
    return s_iFailed ? 1 : 0;
}
