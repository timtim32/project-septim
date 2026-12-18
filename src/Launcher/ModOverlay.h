// The mod overlay (openspec: mod-overlay): the enabled mods of the user folder's Mods.txt, looked up before the game's
// archives and Data. C++14-safe, for the engine's FileFinder, Archive and TESDataHandler.
#pragma once

namespace modoverlay
{
// Reads <apLocalAppDataPath>Mods.txt (one mod folder per line, first loads first) and indexes every file.
void Init(const char* apLocalAppDataPath);
bool Active();
// A data path ("textures\\x.dds", also with a leading "Data\\") to the winning mod's absolute file, or 0.
const char* Find(const char* apDataPath);
// The mods' plugins in load order: their folder (with a trailing separator) and file name.
unsigned PluginCount();
const char* PluginDir(unsigned aiIndex);
const char* PluginName(unsigned aiIndex);
// The mods' BSA file names in load order (Find resolves them).
unsigned ArchiveCount();
const char* ArchiveName(unsigned aiIndex);
// The ini layer (openspec: mod-ini-layer): an enabled mod's setting for a key of Oblivion.ini ("SFontFile_1:Fonts",
// any case), the later mod winning; 0 when no mod sets it. Read from each mod's septim-mod.ini at Init.
const char* IniOverride(const char* apSettingKey);
}  // namespace modoverlay
