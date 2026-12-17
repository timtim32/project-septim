## ADDED Requirements

### Requirement: Install plans
Every mod SHALL be installed from an install plan: the files to install (source path to data path, so a file can be
renamed), the ini settings, the XML edits, and the steps that could not be applied with the reason. A mod without a
setup SHALL get the plan "every file at its data path", which installs what the launcher installs today. The plan
and the player's choices SHALL be kept with the mod, so the same choices give the same installed files.

#### Scenario: Plain mod
- **WHEN** a zip without a setup is added
- **THEN** it is installed as before, without an options page

#### Scenario: Step not supported
- **WHEN** a setup asks for a step the launcher cannot apply (a GMST, a plugin patch)
- **THEN** the rest is installed, and the mod's page lists that step as not applied

### Requirement: BAIN packages
A mod whose root holds two or more folders named with a leading number ("00 Core", "10 Option") SHALL be read as a
BAIN package. Its options page SHALL list the sub-packages to tick, the ones starting with "00" ticked by default;
ticked sub-packages SHALL be installed in name order, later ones winning. Files in `ini tweaks/` aimed at
Oblivion.ini SHALL be offered as options and, when chosen, become the mod's ini settings.

#### Scenario: Two options
- **WHEN** a BAIN package with "00 Core" and "10 Darker Nights" is added and only "00 Core" stays ticked
- **THEN** only the core files are installed

### Requirement: BAIN wizard
A BAIN package with a `wizard.txt` SHALL be set up by running it. The launcher SHALL support its questions
(SelectOne, SelectMany, with their descriptions), sub-package, plugin and ini-tweak selection, plugin renames, ini
edits, notes, variables, If/Elif/Else, While, For, and the conditions on installed plugins, data files and game
version. A wizard that uses a command the launcher does not know SHALL stop with that command named on the mod's
page, and nothing SHALL be installed from it.

#### Scenario: Wizard with a choice
- **WHEN** a wizard asks to pick one of two texture sizes
- **THEN** the options page shows the question, and only the chosen sub-package is installed

### Requirement: OMOD scripts
An OMOD whose script is in OBMM's script language SHALL be set up by running the script: its questions (Select,
SelectMany, SelectWithPreview), file and folder installs and their removal, CopyDataFile and CopyDataFolder,
EditINI, EditXMLLine and EditXMLReplace, Message, FatalError, variables and conditions on active plugins and data
files. A command the launcher does not know SHALL stop the setup with that command named, and nothing SHALL be
installed from it.

#### Scenario: XML edit of a game file
- **WHEN** an OMOD's script edits a menu XML file that only the game's archives hold
- **THEN** an edited copy is installed in the mod, and the game's files stay untouched

#### Scenario: OMOD with a choice
- **WHEN** an OMOD's script asks for a menu style and copies the chosen font file under a new name
- **THEN** the options page asks it, and the mod installs the chosen file under the new name only

### Requirement: Recipes for C# OMOD scripts
An OMOD whose script is not in OBMM's script language (C#, Python, VB) SHALL NOT be run. Project Septim SHALL ship
recipes, the setup of known mods rewritten in OBMM's script language and matched by the OMOD's name and the CRC of its
data, and SHALL run a matching recipe instead of the script. Without a recipe the mod SHALL install nothing, and its
page SHALL say that its setup cannot run and suggest a BAIN or manual version. The first recipe SHALL be DarNified UI
1.3.2.

#### Scenario: DarNified UI
- **WHEN** `DarNified UI 132 OMOD-10763.zip` is added
- **THEN** the options page asks DarN's own questions (menus, custom options, font 1, font size), and after installing, the mod holds the files and ini settings its
  own script gives for those answers

#### Scenario: Unknown C# OMOD
- **WHEN** an OMOD with a C# script and no recipe is added
- **THEN** no file is installed, and the mod's row says its setup cannot run here

### Requirement: Options page
When a mod with a setup is added, the launcher SHALL open its options page before the mod can be turned on. The page
SHALL show one question at a time with its choices and descriptions, Back and Next, and Install at the end, and SHALL
be usable with a gamepad. The mod's row SHALL have "Options…", which opens the page with the kept answers and
installs the mod again when finished. While a setup waits for answers, Play SHALL stay possible with the mod off.

#### Scenario: Change a choice later
- **WHEN** the player opens DarN's Options… and picks the large font size
- **THEN** DarN is installed again with the large fonts, and its other choices stay as they were

### Requirement: OBSE plugins flagged
A mod that holds `OBSE/Plugins/*.dll` SHALL show on its row that it needs OBSE plugins, which Project Septim cannot
load. Its other files SHALL still be installable.

#### Scenario: OBSE plugin mod
- **WHEN** a mod with `OBSE/Plugins/Blockhead.dll` is added
- **THEN** its row says it needs an OBSE plugin that Project Septim cannot load
