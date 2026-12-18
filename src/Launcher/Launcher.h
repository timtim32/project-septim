// The launcher (openspec: launcher, profiles, game-folder): a screen at the very start of the binary, before any ini,
// profile or game data, with its own art and fonts. Development runs (VIBLIVION_USER_DIR set) never see it.
#pragma once
#include <string>
#include <vector>

namespace launcher
{
enum Tab
{
    TAB_PLAY,
    TAB_EXPANSIONS,
    TAB_MODS,
    TAB_PROFILES,
    TAB_ABOUT,
    TAB_COUNT
};

struct Expansion
{
    std::string kFile;    // DLCShiveringIsles.esp
    std::string kLabel;   // Shivering Isles
    bool bOn;
};

struct Mod
{
    std::string kName;    // its folder under Mods/
    std::string kKind;    // folder, zip, OMOD
    std::string kNote;    // "needs setup", "setup cannot run here", "not unpacked yet"
    std::vector<std::string> kPlugins;   // its .esm/.esp files
    bool bOn = false;
    bool bReady = false;  // installed: can be turned on
    // Mod setup (openspec: mod-setup).
    bool bNeedsSetup = false;   // its source waits for the options page
    bool bBlocked = false;      // its setup cannot run here (kSetupError says why)
    bool bOptions = false;      // installed from a setup: Options... runs it again
    bool bObse = false;         // holds OBSE/Plugins/*.dll, which cannot load
    int iNotApplied = 0;        // setup steps that could not be applied
    std::string kSetupError;
};

struct Install
{
    std::string kSource;   // Steam, GOG, Bethesda, "CrossOver (bottle)", "This folder"
    std::string kPath;
};

struct FolderCheck
{
    bool bOk = false;
    std::string kFolder;    // the game folder to use (a Data folder's parent)
    std::string kMessage;   // why not, for the wizard
};

struct State
{
    std::string kLauncherDir;   // the per-machine launcher folder
    std::string kDefaultUserDir;   // VIBLIVION_USER_DIR the Default profile keeps (a check's run folder), or ""
    std::string kGameFolder;    // holds Data/Oblivion.esm; empty when none found
    std::vector<std::string> kTried;   // places looked in
    std::vector<Install> kInstalls;    // every install found, for the setup wizard
    std::string kGone;                 // the remembered game folder, when it no longer holds the game
    bool bSetupDone = false;           // the setup wizard was finished once (launcher.ini)
    bool bWizard = false;              // open the setup wizard first
    std::string kProfile;       // "Default" or a folder under Profiles/
    std::vector<std::string> kProfiles;
    std::vector<Expansion> kExpansions;
    std::vector<Mod> kMods;     // in load order
    std::vector<std::string> kOtherPlugins;   // Plugins.txt lines that are neither official nor a mod's: kept
    bool bSkip = false;
    bool bUpdateCheck = true;
    long long iLastUpdateCheck = 0;
    std::string kLatestVersion;   // from the update check, "" when unknown
    std::string kLatestUrl;
    std::string kStatus;          // one line for the footer
};

// Called first in WinMain. True: start the game (folders and environment set up); false: quit.
bool Run();
// The main menu's Launcher button: start the binary again with the launcher shown (Restart.cpp).
bool Restart();
// "Project Septim <version>", for the main menu's version line.
std::string ProductLine();
// The version of a release build (the tag build sets VIBLIVION_VERSION), empty for development builds.
std::string ReleaseVersion();
// Whether this run shows the launcher at all (false in development runs).
bool Enabled();
State& Get();

// Model (Model.cpp).
std::string DefaultLauncherDir();
void LoadIni(State& s);
void SaveIni(const State& s);
void LoadProfile(State& s);    // expansions and mods of s.kProfile
void ScanProfiles(State& s);
bool ApplyProfile(const State& s);   // environment for the engine's user folder
bool WriteProfile(const State& s);   // Plugins.txt and Mods.txt
std::string ProfileUserDir(const State& s, const std::string& akProfile);   // "" for Default
std::string AddProfile(State& s);
bool RenameProfile(State& s, const std::string& akFrom, const std::string& akTo);
bool RemoveProfile(State& s, const std::string& akName, std::string* apWhere);
bool ValidGameFolder(const std::string& akFolder);   // holds Data/Oblivion.esm
// Engine paths as the engine will resolve them (CSIDL_LOCAL_APPDATA, CSIDL_PERSONAL), after ApplyProfile.
std::string PluginsTxtPath();
std::string SavesDir();
int SaveCount(const State& s, const std::string& akProfile);

// Game folder (GameFolder.cpp): the folder that holds Data/Oblivion.esm, "" with apTried filled.
std::string FindGameFolder(const std::string& akRemembered, std::vector<std::string>* apTried);
// Every install found, each folder once, the release's own folder first.
std::vector<Install> FindInstalls(std::vector<std::string>* apTried);
// Whether a chosen folder is the 2006 Oblivion (a Data folder gives its parent), with the wizard's message if not.
FolderCheck CheckGameFolder(const std::string& akFolder);

// The folder of the binary (GameFolder.cpp); the shipped recipes are its Recipes/ folder.
std::string ExeDir();
std::string RecipeDir();

// Mods (Mods.cpp).
void ScanMods(State& s);     // Mods/ folder against the profile's Mods.txt
void StartUnpacking(State& s);
bool UnpackBusy(std::string* apLine);
void FinishUnpacking();
int UnpackGeneration();
// Mods/.source/<name>: a mod's source (an unpacked archive, a BAIN folder moved out of Mods/).
std::string SourceDir(const State& s, const std::string& akName);

// Update notice (Update.cpp).
void StartUpdateCheck(State& s);
void PollUpdateCheck(State& s);
void DetachUpdateCheck();
bool NewerVersion(const std::string& akLatest, const std::string& akRunning);

// The screen (Ui.cpp): true when the player pressed Play.
bool RunScreen(State& s);
}  // namespace launcher
