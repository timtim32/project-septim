# Design

## Context

See proposal.md for why. What exists:

- `src/Launcher/Mods.cpp`: `StartUnpacking` unpacks each archive in `Mods/` into `Mods/<stem>/` on a worker thread
  (via `.<name>.part`, then a rename); an OMOD with a script gets a `.omod-script` note and every data file.
  `ScanMods` lists `Mods/` folders as mods; `Mods.txt` per profile holds the enabled ones in load order.
- `src/Launcher/Unpack.cpp`: zips (data-root detection with `DataRoot`), OMODs (the `data` and `plugins` streams;
  the `script` entry is read only to know whether one exists), and a zip that holds one `.omod` or `.zip`.
- `src/Launcher/ModOverlay.cpp`: at engine start, reads the profile's `Mods.txt`, indexes every file of every
  enabled mod folder, and answers file lookups before the game's archives (C++14-safe, used by FileFinder, Archive and
  TESDataHandler). So loose mod files always beat BSAs: no archive invalidation is needed.
- `src/TESShared/Settings/XINISetting.cpp`: `INISettingCollection::ReadSetting` and `WriteSetting` read and write
  each setting through the port's ini API, keyed by section and name (`SFontFile_1:Fonts`).
- DarN's OMOD script is C# (32 KB): it builds four pages of choices (menus, custom options, font 1, font size), calls
  `DontInstallAnyDataFiles` and then `InstallDataFile`/`InstallDataFolder` per choice (45 calls), `CopyDataFile` to
  rename the chosen custom font, `EditXMLReplace` twice and `EditINI` for `[Fonts] SFontFile_1..5` and
  `[Display] bLocalMapShader`.
- Reference documents: the Wrye Bash Technical Readme (BAIN and `wizard.txt`, full command list) and the OBMM script
  reference. Both tools are GPL; the interpreters here are written from those documents, not from their code.

## Goals / Non-Goals

**Goals:**
- One install route for every form, so the overlay, the ini layer and the UI do not care where a plan came from.
- The setup's questions in the launcher, gamepad included, answerable and changeable later.
- No mod ever changes Oblivion.ini or the game folder.

**Non-Goals:**
- Running C#, Python or VB scripts, or shipping a .NET runtime.
- FOMOD (uncommon for Oblivion; the plan design leaves room for it later).
- GMST and global edits, plugin patching, BSA registration commands: reported as not applied.
- Images in the options page (descriptions only; previews can follow).

## Decisions

### 1. Source and installed folders
An archive unpacks into `Mods/.source/<name>/` (the BAIN layout, the OMOD's data and plugins, the OMOD script and
config kept as files). The installer writes `Mods/<name>/` from the plan: hard links where the file system allows
(APFS, ext4, NTFS), copies otherwise, and the files an XML edit changes as copies. `Mods/<name>/septim-mod.ini` keeps
the form, the answers, the ini settings, and the steps not applied. A folder a player drops into `Mods/` directly is
its own source when it has no setup (as today); with a BAIN layout it is moved to `.source/` first.

Why two folders: the overlay keeps reading plain folders (no change to ModOverlay's file index or the engine), and a
reinstall with other answers starts from the untouched source.

### 2. The plan
```
struct Plan {
  std::vector<std::pair<std::string,std::string>> kFiles;   // source path (in .source) -> data path
  std::vector<IniOp> kIni;        // file ("Oblivion.ini"), section, key, value
  std::vector<XmlOp> kXml;        // data path, kind (line / replace), arguments
  std::vector<std::string> kNotApplied;   // "SetGMST fJumpHeightMin (not supported)"
  std::vector<std::string> kNotes;        // wizard Note / OMOD Message, shown after install
};
```
Ini settings for other files (an OBSE plugin's ini, a mod's own ini in Data) are files, not ops: they install as files.

### 3. Questions by replay
A setup runs as a pure function of its answers: `Run(source, answers) -> Plan | Question`. The interpreter runs
from the start; at the first question without an answer it returns that question (title, choices, descriptions,
single or multiple, the default). The options page shows it, appends the answer and runs again. Back drops the last
answer. This needs no coroutines and gives "change later" for free: the kept answers are replayed and the page opens
on the first question, with every choice preset. Conditions on active plugins read the active profile's Plugins.txt
and the installed mods, at the time of the run.

### 4. BAIN
Detection: two or more root folders matching `^\d+ ` (case-insensitive), or one with `wizard.txt` at the root. A
"Data" wrapper or a single top folder is unwrapped first with the existing `DataRoot`. Sub-packages are the numbered
folders; `00*` are preselected. `ini tweaks/*.ini` whose name starts with "Oblivion" (BAIN's naming: target ini name
plus a description) are options; their lines become `IniOp`s.

Without `wizard.txt` the options page has two questions: sub-packages (SelectMany) and ini tweaks (SelectMany, when
there are any).

### 5. The wizard.txt interpreter (`Bain.cpp`)
A line-based interpreter over the Technical Readme: variables (int, float, string, bool), expressions with
`+ - * / % == != < > <= >= and or not in`, string functions (`len`, `str`, `int`, `float`, `lower`, `find`, slicing),
`If/Elif/Else/EndIf`, `While/Continue/Break/EndWhile`, `For ... from/to/by` and `For ... in`, `SelectOne`/`SelectMany`
with their `|`-marked defaults and descriptions (`EndSelect`, `Case`, `Default`, `Break`), `SelectSubPackage`,
`DeSelectSubPackage`, `SelectAll`/`DeSelectAll`, `SelectPlugin`/`DeSelectPlugin`/`SelectAllPlugins`,
`RenamePlugin`/`ResetPluginName`, `SelectEspm`-style aliases, `RequireVersions` (game version only; the others are
notes), `Note`, `Cancel`, `EditINI` and `DisableINILine`, `DataFileExists`, `GetPluginStatus`, `GetEspmStatus`,
`CompareGameVersion`/`CompareObseVersion` (OBSE: the port's built-in command set counts as the newest OBSE). Anything
else stops with the command named.

### 6. The OBMM script interpreter (`ObmmScript.cpp`)
Line-based too: `If`/`IfNot` with `DialogYesNo`, `DataFileExists`, `ScriptExtenderPresent` (true),
`GraphicsExtenderPresent` (false), `OblivionVersion`, `ScriptExtenderNewerThan`; `Else`, `EndIf`; `Select`,
`SelectMany`, `SelectWithPreview`, `SelectVar`, `Case`, `Default`, `Break`, `EndSelect`; `For Each`
`DataFolder/PlugIn/DataFile` and `Count`, `Continue`, `Exit`, `EndFor`; `Return`; `SetVar`, `StringLength`,
`StringSubstring`, `iSet`/`fSet` with expressions, `ExecLines`; `Message`, `DisplayImage` (ignored), `DisplayText`;
`InstallPlugin`, `DontInstallPlugin`, `InstallDataFile`, `DontInstallDataFile`, `InstallDataFolder`,
`DontInstallDataFolder`, `InstallAllPlugins`, `DontInstallAnyPlugins`, `InstallAllDataFiles`,
`DontInstallAnyDataFiles`, `CopyPlugin`, `CopyDataFile`, `CopyDataFolder`, `EditINI`, `EditShader` (not applied),
`EditXMLLine`, `EditXMLReplace`, `SetGMST`/`SetGlobal`/`SetPluginByte`... (not applied), `FatalError`,
`Conflicts`/`Depends` (notes). OMOD's own default is "install everything", so a script without install commands keeps
that.

### 7. Recipes
`Recipes/<name>-<crc>.txt` beside the binary (shipped by package_release.py and build_x64.py from
`src/Launcher/Recipes/`), OBMM script with a header line naming the OMOD title and the CRC32 of its `data` stream. The
DarN recipe is written by hand from its C# script: the same four pages (as Select/SelectMany with the same choices and
defaults), the same file lists per choice, the CopyDataFile for the custom font, the two XML replacements and the
EditINI calls (font size Normal or Large decides SFontFile_2/3). A test compares the recipe's plan for the default
answers with the file list and ini values the C# script gives for them (read off the script by hand and written into
the test).

### 8. The ini layer
`septim-mod.ini` holds the plan's `IniOp`s for Oblivion.ini. ModOverlay already reads each enabled mod's folder at
engine start; it also reads those ops into a map `section:key -> value` (later mods win) and exposes
`modoverlay::IniOverride(section, key)`. `INISettingCollection::ReadSetting` asks it first (only for the main
Oblivion.ini collection, not the renderer or prefs files) and uses the mod's value. `WriteSetting` for an overridden
key writes the value Oblivion.ini had, unless the setting's value differs from the mod's value (the player changed it
in game), then the player's value. A log line at start lists the overridden keys and which mod set them.

### 9. The options page and rows
A page of its own in Ui.cpp like the wizard's: title (mod name), the question, choices as rows (a check for
SelectMany, a diamond for SelectOne) with the focused choice's description below, Back / Next / Install. The Mods tab
row gets the note "needs setup" until installed, "Options…" afterwards, and the flags "setup cannot run here" (C#
without recipe) and "needs OBSE plugins". A mod waiting for setup cannot be turned on.

## Risks / Trade-offs

- [`wizard.txt` and OBMM scripts in the wild use commands or quirks the readmes do not show] → stop with the command
  named rather than guess; the check runs the wizards of real mods the user has (Better Cities, Unique Landscapes
  when available) and the gaps become follow-ups.
- [The DarN recipe drifts from the real script] → the test against the C# script's own file lists; only 1.3.2 is
  matched (CRC).
- [Hard links on file systems without them, or across volumes] → copies; the launcher folder and `.source` are on the
  same volume.
- [An in-game change of a mod-set key is indistinguishable from "same as the mod's value"] → then nothing is written
  for it, which is the safe side (Oblivion.ini keeps the player's own value).
- [Disk use doubles for copied files] → hard links on the common file systems; `.source` can be removed by the
  player and is unpacked again from the archive when needed.
