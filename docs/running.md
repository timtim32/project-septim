# Running

Download your platform's archive from [Releases](https://github.com/timtim32/project-septim/releases). Each has a
VIBLIVION-README.txt with the steps. Every platform needs Vulkan 1.2.

Unpack the archive into any folder (the Oblivion folder itself works too):

- Windows: run Oblivion64.exe.
- macOS 13.3 or newer: run xattr -dr com.apple.quarantine on the unpacked folder once, then double-click Oblivion64.
- Linux and the Steam Deck: run ./Oblivion64. Needs glibc 2.35 or newer (Ubuntu 22.04, Debian 12, Fedora 36).

Saves, Oblivion.ini and Plugins.txt are the original game's: My Games\Oblivion on Windows, and on Linux the Steam Proton
prefix of a Steam install. Elsewhere they go in the game folder, also when the release sits in another folder (the
launcher hands the game folder to the game as VIBLIVION_GAME_FOLDER). A folder an earlier build made
(~/.local/share/viblivion, macOS ~/Library/Application Support/viblivion) is still used, and VIBLIVION_USER_DIR
overrides all of these.

## Launcher (Project Septim)

The game opens with a launcher first: Project Septim, based on viblivion. It works before any game data is found, with
its own art and fonts. Play is focused, so Enter or A starts the game. It has these tabs:

- Play: the expansions and mods in use, the profile, the save count, and PLAY.
- Expansions: the official plugins found in the game's Data, on or off.
- Mods: zips, folders and OMODs placed in the launcher's Mods folder, unpacked there when the launcher opens. They are
  turned on or off and put in load order (X/Y on a pad, Alt+Up/Down on a keyboard); later mods win. Mods are an overlay:
  the game's Data stays untouched. A mod with a setup asks its questions on an options page first (below).
- Profiles: Default (the user folder above) and named profiles, each with its own saves, Oblivion.ini, Plugins.txt and
  mods. Remove moves a profile to Removed/.
- About: the version, the folders, the origin, "skip the launcher at start", and the update check (once a day, it only
  reports a newer release; nothing is downloaded).

### Mod setups

An archive is unpacked once as the mod's source, in Mods/.source/<name>; the mod itself, Mods/<name>, is installed from
it. A mod without questions (a plain zip or folder, an OMOD without a script) is installed at once. A mod with a setup
shows "needs setup" and stays off until its options page has run; Play works without it. The options page asks one
question at a time (Back, Next, Install; B goes back on a pad) and shows what will be installed. "Options…" on the
mod's row runs it again later, with the earlier answers preset. These setups run, for any mod:

- BAIN packages: numbered sub-packages ("00 Core", "10 Option", ...), ini tweaks (ini tweaks/Oblivion*.ini) and a
  wizard.txt (SelectOne, SelectMany, If, For, EditINI, Note and the rest of the wizard language). A BAIN folder dropped in
  Mods/ is moved to Mods/.source/ and set up the same way.
- OMODs with an OBMM script: Select, If, DataFileExists, PluginActive, CopyDataFile, EditINI, EditXMLLine and
  EditXMLReplace (also on a menu file that only the game's archives hold: the edited copy goes in the mod) and the rest
  of the script language. Steps that cannot apply here (SetGMST, OBSE-only edits) are listed as "not applied" on the
  options page and the mod's row.
- OMODs with a C# script: these scripts cannot run in the launcher, on any platform. A recipe, a file in Recipes/
  beside the binary, replays such a script in OBMM's language; DarNified UI 1.3.2 has one. Without a recipe the row says
  "setup cannot run here" and nothing is installed.

Each installed mod holds septim-mod.ini: its form, recipe, answers, ini settings, steps not applied and notes. A mod's
ini settings for Oblivion.ini (DarN's fonts, for example) apply only while the mod is on, read over Oblivion.ini at
start; Oblivion.ini keeps its own lines, also when the game writes its settings back. The start-up log lists them
("mod overlay: ini ..."). Mods with OBSE/Plugins/*.dll are installed and marked "needs OBSE plugins": those plugins do
not load here. Mods installed by an earlier launcher without their OMOD script are set up again from their source.

At the first start a setup wizard comes before the tabs. It lists every Oblivion it found, with where it came from:
the release's own folder, Steam (every library in libraryfolders.vdf, in the folder its appmanifest names), on Windows
the registry (Steam, Bethesda, GOG), GOG and Bethesda's default folders, and CrossOver and Whisky bottles on macOS. One
confirm takes the first. "Choose another folder" opens a page with a path field, Browse (the system folder picker:
the common dialog on Windows, the open panel on macOS, zenity or kdialog on Linux) and the launcher's own folder browser
(drives, home, mounted disks; also what Browse opens where there is no picker, such as Steam's Game Mode). A chosen
folder is checked: a Data folder gives its parent, Oblivion Remastered and folders without Data/Oblivion.esm are
refused with a message. The wizard opens again when the remembered folder is gone, and from About > Game folder.
VIBLIVION_NO_FOLDER_PICKER=1 makes Browse use the own browser (checks use it). With skip on, hold Shift at start to see
the launcher anyway. The main menu's Launcher button restarts into it.

After Play the game window shows a loading screen in the launcher's style until the intro or the main menu: the
current step, "Preparing shaders: X of Y" with a bar while the game's shaders compile, and a turning ornament, so a
long first start never looks like a hang. The first start of a release takes longer (about 5 s more on an M-series
Mac): a release cannot ship the game's compiled shaders, so it builds them once and keeps them in its VkShaderCache
folder; later starts read them back. If a frame in the world still has to wait for new shaders, "Preparing shaders…"
shows in the corner for a moment ([Display] iShaderNoticeMs, docs/settings.md).

The launcher's folder (launcher.ini, Mods, Profiles, Removed) is ~/Library/Application Support/Project Septim on
macOS, $XDG_DATA_HOME/project-septim (~/.local/share/project-septim) on Linux and the Deck, and %APPDATA%\Project
Septim on Windows. It is never inside a "viblivion" folder: on macOS and Linux that folder becomes the user folder as
soon as it exists.

For development, a run with VIBLIVION_USER_DIR set (every vibctl run) never shows the launcher. These variables
change that:

- VIBLIVION_LAUNCHER=0 turns the launcher off in any run, VIBLIVION_LAUNCHER=1 shows it in a development run (its
  folder is then <run>/Launcher, and Default is the run folder).
- VIBLIVION_LAUNCHER_SHOW=1 shows it even with skip on.
- VIBLIVION_LAUNCHER_DIR uses a prepared launcher folder in a development run.
- `vibctl start --launcher [--launcher-dir DIR]` and `vibctl launcher state|wait|click ID|play|quit|shot PATH|files`
  drive it from a check (toolchain/tools/checks/add-launcher.chk). A development run skips the setup wizard unless it
  finds no game; toolchain/tools/checks/add-install-wizard.chk drives the wizard on a fake computer.
