// Mod setup (openspec: mod-setup): every mod is installed from an install plan. A setup (a BAIN package, a BAIN
// wizard.txt, an OMOD's OBMM script or a recipe for a C# OMOD) is run as a pure function of the player's answers: it
// returns either the plan or the first question that has no answer yet (Plan.cpp, Bain.cpp, ObmmScript.cpp).
#pragma once
#include <cstdlib>
#include <functional>
#include <string>
#include <vector>

namespace launcher
{
// What a mod's source is, from Mods/.source/<name>/ (and its .septim-source.ini, written when it was unpacked).
enum SetupForm
{
    FORM_PLAIN,         // every file at its data path
    FORM_BAIN,          // sub-packages (and ini tweaks), no wizard
    FORM_BAIN_WIZARD,   // wizard.txt
    FORM_OMOD,          // an OMOD without a script: every file
    FORM_OMOD_SCRIPT,   // an OMOD with an OBMM script
    FORM_OMOD_RECIPE,   // an OMOD with a C# (Python, VB) script that a shipped recipe replaces
    FORM_OMOD_CSHARP    // an OMOD with a C# (Python, VB) script and no recipe: nothing is installed
};
const char* FormName(SetupForm e);   // "plain", "bain", ... (septim-mod.ini)

struct Source
{
    std::string kDir;          // Mods/.source/<name> (or the mod's own folder for a dropped plain folder)
    std::string kRoot;         // the data root inside kDir ("" = kDir itself), for plain and BAIN
    SetupForm eForm = FORM_PLAIN;
    std::string kTitle;        // an OMOD's own name
    unsigned uiDataCrc = 0;    // CRC-32 of an OMOD's data stream (recipe match)
    std::string kScript;       // the OBMM script, wizard.txt or recipe text
    std::string kRecipe;       // the recipe's file name
    std::vector<std::string> kOmodPlugins;   // an OMOD's plugin files (its plugins stream)
    std::vector<std::string> kFiles;         // every file under kDir/kRoot, '/'-separated, relative
    bool bObsePlugins = false; // holds OBSE/Plugins/*.dll
};

struct IniOp
{
    std::string kFile;      // "Oblivion.ini"
    std::string kSection;   // "Fonts"
    std::string kKey;       // "SFontFile_1"
    std::string kValue;
};

struct XmlOp
{
    std::string kFile;      // data path, '/'-separated
    bool bLine = false;     // EditXMLLine: replace line iLine (1-based) with kWith
    int iLine = 0;
    std::string kFind, kWith;
};

struct Plan
{
    std::vector<std::pair<std::string, std::string>> kFiles;   // source path (in kDir) -> data path, later wins
    std::vector<IniOp> kIni;
    std::vector<XmlOp> kXml;
    std::vector<std::string> kNotApplied;   // "SetGMST fJumpHeightMin (not supported)"
    std::vector<std::string> kNotes;        // wizard Note, OMOD Message
};

struct Choice
{
    std::string kLabel;
    std::string kDescription;
    bool bDefault = false;
};

struct Question
{
    std::string kTitle;
    bool bMany = false;     // SelectMany: any number; otherwise exactly one
    std::vector<Choice> kChoices;
};

// The world a setup looks at: the profile's active plugins and the files a mod could test for.
struct SetupEnv
{
    std::function<bool(const std::string&)> fPluginActive;   // "Oblivion XP.esp"
    std::function<bool(const std::string&)> fDataFileExists; // data path, game Data and the installed mods
    std::string kGameVersion = "1.2.0.416";
};

// An answer: the chosen labels, '|'-separated ("Inventory|Map Menu"); "" for none of a SelectMany.
struct SetupResult
{
    bool bQuestion = false;   // kQuestion is the next one; kPlan is not done
    Question kQuestion;
    Plan kPlan;
    std::string kError;       // stopped: an unknown command, a FatalError, a script that cannot run here
};

// Splits and joins an answer.
// Numbers in script text as the script languages read them: leading digits, else 0.
inline double ScriptNumber(const std::string& k) { return std::strtod(k.c_str(), nullptr); }
inline int ScriptInt(const std::string& k) { return (int)std::strtol(k.c_str(), nullptr, 10); }

std::vector<std::string> SplitAnswer(const std::string& k);
std::string JoinAnswer(const std::vector<std::string>& k);

// The source of a mod: form, files, script and recipe. akRecipeDir holds the shipped recipes.
Source ReadSource(const std::string& akDir, const std::string& akRecipeDir);
// Runs the setup with the answers given so far.
SetupResult RunSetup(const Source& akSource, const std::vector<std::string>& akAnswers, const SetupEnv& akEnv);
// Writes Mods/<name> from the plan (hard links where possible, copies otherwise; XML edits on copies; an XML file the
// mod does not hold is taken from the game's Data or archives) and its septim-mod.ini. Replaces an existing folder.
bool InstallPlan(const Source& akSource, const Plan& akPlan, const std::vector<std::string>& akAnswers,
                 const std::string& akDest, const std::string& akGameData, std::string* apError);

// septim-mod.ini of an installed mod.
struct ModRecord
{
    bool bFound = false;
    std::string kForm;
    std::vector<std::string> kAnswers;
    std::vector<IniOp> kIni;
    std::vector<std::string> kNotApplied, kNotes;
};
ModRecord ReadModRecord(const std::string& akModDir);

// The individual forms (Bain.cpp, ObmmScript.cpp).
bool LooksLikeBain(const std::vector<std::string>& akFiles, std::string* apRoot, bool* apWizard);
SetupResult RunBain(const Source& akSource, const std::vector<std::string>& akAnswers, const SetupEnv& akEnv);
SetupResult RunBainWizard(const Source& akSource, const std::vector<std::string>& akAnswers, const SetupEnv& akEnv);
SetupResult RunObmmScript(const Source& akSource, const std::string& akScript,
                          const std::vector<std::string>& akAnswers, const SetupEnv& akEnv);
// A game file from Data or the game's BSAs (Plan.cpp), for XML edits of files the mod does not hold.
bool ReadGameFile(const std::string& akGameData, const std::string& akDataPath, std::string& akOut);
}  // namespace launcher
