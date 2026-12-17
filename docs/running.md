# Running

Download your platform's archive from [Releases](https://github.com/timtim32/project-septim/releases). Each has a
VIBLIVION-README.txt with the steps. Every platform needs Vulkan 1.2.

- Windows: extract into your Oblivion folder and run Oblivion64.exe.
- macOS 13.3 or newer: extract into a folder holding the game's Data, run xattr -dr com.apple.quarantine on that folder
  once, then double-click Oblivion64.
- Linux: extract into your Oblivion folder and run ./Oblivion64. Needs glibc 2.35 or newer (Ubuntu 22.04, Debian 12,
  Fedora 36).
- Switch: extract to the SD card root and copy your Data folder to /switch/oblivion/Data. Launch from the Homebrew
  Menu, opened by holding R while starting a game.

Saves, Oblivion.ini and Plugins.txt are the original game's: My Games\Oblivion on Windows, and on Linux the Steam Proton
prefix of a Steam install. Elsewhere they go in the game folder. A folder an earlier build made
(~/.local/share/viblivion, macOS ~/Library/Application Support/viblivion) is still used, and VIBLIVION_USER_DIR
overrides all of these.

## Launcher (Project Septim)

The game opens with a launcher first: Project Septim, based on viblivion. It works before any game data is found, with
its own art and fonts. Play is focused, so Enter or A starts the game. It has these tabs:

- Play: the expansions and mods in use, the profile, the save count, and PLAY.
- Expansions: the official plugins found in the game's Data, on or off.
- Mods: zips, folders and OMODs placed in the launcher's Mods folder, unpacked there when the launcher opens. They are
  turned on or off and put in load order (X/Y on a pad, Alt+Up/Down on a keyboard); later mods win. Mods are an overlay:
  the game's Data stays untouched. OMOD scripts are not run (every file is installed, and the row says so).
- Profiles: Default (the user folder above) and named profiles, each with its own saves, Oblivion.ini, Plugins.txt and
  mods. Remove moves a profile to Removed/.
- About: the version, the folders, the origin, "skip the launcher at start", and the update check (once a day, it only
  reports a newer release; nothing is downloaded).

When the game folder is not found (the working folder, the binary's folder, the remembered folder, Steam libraries,
GOG, CrossOver and Whisky bottles), the launcher asks for it and lists what it tried. With skip on, hold Shift at start
to see the launcher anyway. The main menu's Launcher button restarts into it.

The launcher's folder (launcher.ini, Mods, Profiles, Removed) is ~/Library/Application Support/viblivion/Launcher on
macOS, $XDG_DATA_HOME/viblivion/Launcher on Linux and the Deck, and %APPDATA%\viblivion\Launcher on Windows.

For development, a run with VIBLIVION_USER_DIR set (every vibctl run) never shows the launcher. These variables
change that:

- VIBLIVION_LAUNCHER=0 turns the launcher off in any run, VIBLIVION_LAUNCHER=1 shows it in a development run (its
  folder is then <run>/Launcher, and Default is the run folder).
- VIBLIVION_LAUNCHER_SHOW=1 shows it even with skip on.
- VIBLIVION_LAUNCHER_DIR uses a prepared launcher folder in a development run.
- `vibctl start --launcher [--launcher-dir DIR]` and `vibctl launcher state|wait|click ID|play|quit|shot PATH|files`
  drive it from a check (toolchain/tools/checks/add-launcher.chk).
