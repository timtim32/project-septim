Project Septim is a source port of the 2006 Oblivion for Windows, Linux and macOS (the Steam Deck too), on Vulkan. It is based on [viblivion](https://github.com/new-coke/viblivion), which is built on [tes4decomp-public](https://github.com/SurDno/tes4decomp-public) by SurDno. All decompilation credit goes to that project.

This first release adds, on top of viblivion:

- A launcher before the game: expansions on or off, mods with load order, profiles, the game folder and an update notice. It works before the game is set up, with a gamepad on the Steam Deck too.
- Mods without touching the game: put a zip, folder or OMOD in the launcher's Mods folder. Mods are loaded over Data, and Data stays clean. OMOD scripts are not run.
- Profiles, each with its own saves, settings, plugins and mods.
- Original Oblivion: one switch that plays every added feature at its vanilla value. Each feature also has its own switch.
- Options > Game Feel: melee, magic, movement and camera feel, hit reactions and weapon sweep, each with a strength.
- A new settings page, and a first-start quality preset that fits your hardware.
- New rendering: depth of field, sun shafts, sky ambient, point-light shadows, screen-space water reflections and new water.

Needs the original 2006 Oblivion (Game of the Year Deluxe, Steam or GOG), not Oblivion Remastered, and Vulkan 1.2.

Unpack the archive into any folder and start Oblivion64. The launcher finds your Oblivion by itself (Steam with its
other libraries, GOG, CrossOver and Whisky on the Mac) and asks you to confirm it once. If it cannot find it, it
helps you choose the folder: Browse opens the system's folder picker, or its own folder browser on the Steam Deck. It
tells you when a folder is Oblivion Remastered or has no Oblivion in it. About > Game folder changes it later.
Unpacking into the Oblivion folder itself still works.

### Windows

Unpack anywhere and run Oblivion64.exe. Windows may warn that the app is unrecognised (it is not signed): choose
"More info", then "Run anyway".

### macOS (Apple silicon)

Needs macOS 13.3 or newer. Unpack anywhere, run this once in Terminal with that folder, then double-click Oblivion64.

```
xattr -dr com.apple.quarantine /path/to/that/folder
```

### Linux and the Steam Deck

Unpack anywhere and run ./Oblivion64. Needs glibc 2.35 or newer: Ubuntu 22.04, Debian 12, Fedora 36 or later.
