# Project Septim

[![Download](https://img.shields.io/github/v/release/timtim32/project-septim?style=for-the-badge&label=Download&color=6E6E73)](https://github.com/timtim32/project-septim/releases/latest/)

How I wish Oblivion had been.

Project Septim is a native 64-bit source port of The Elder Scrolls IV: Oblivion (2006) for Windows, Linux and macOS
(the Steam Deck too), on Vulkan. It is based on [viblivion](https://github.com/new-coke/viblivion), which is built on
[tes4decomp-public](https://github.com/SurDno/tes4decomp-public) by [SurDno](https://github.com/SurDno). All
decompilation credit goes to that project.

## The idea

viblivion keeps close to the original game. Septim goes a step further: it adds the modern features I missed when I
went back to Oblivion, like a launcher with mods and profiles, better combat feel and new rendering.

Every feature is optional. One switch, Original Oblivion, plays everything at its vanilla value, and each feature also
has its own switch. If you want the game as it was in 2006, you can still have it.

## What Septim adds

- A launcher before the game: expansions, mods with load order, profiles, the game folder and an update notice.
- Mods without touching the game: drop a zip, folder or OMOD in the Mods folder. Your Data folder stays clean.
- Original Oblivion, plus a switch per feature.
- Options > Game Feel: melee, magic, movement and camera feel, and hit reactions, each with a strength.
- A redesigned settings page, and a quality preset that fits your hardware at the first start.
- New rendering: depth of field, sun shafts, sky ambient, point-light shadows, screen-space water reflections and new
  water.

On top of what viblivion already brings: 64-bit (big mod lists no longer run out of memory), no frame cap, live video
settings, HDR with anti-aliasing, controller support in every menu, and OBSE script mods without OBSE.

<!-- Short feature videos go here later. -->

## Install

You need the original 2006 Oblivion (Game of the Year Deluxe, Steam or GOG), not Oblivion Remastered, and Vulkan 1.2.
No game data is included.

Download your platform's archive from [Releases](https://github.com/timtim32/project-septim/releases), unpack it into
any folder and start Oblivion64. The launcher finds your Oblivion (Steam, GOG, CrossOver) or helps you choose its
folder. The steps per platform are in [docs/running.md](docs/running.md).

## Contributing

Pull requests are welcome. Keep new features optional, with their own switch, and off under Original Oblivion. Build
steps are in [docs/building.md](docs/building.md), and the rest of the documentation is in [docs/](docs/README.md).

## Credits

- [viblivion](https://github.com/new-coke/viblivion) by new-coke: the port Septim is based on.
- [tes4decomp-public](https://github.com/SurDno/tes4decomp-public) by [SurDno](https://github.com/SurDno): the source
  reconstruction under both.

Not affiliated with Bethesda. The Elder Scrolls and Oblivion are trademarks of ZeniMax Media.
