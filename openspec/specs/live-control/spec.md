# live-control Specification

## Purpose
Lets the agent (and scripts) talk to a running development build of the game: ask its state, change settings, run
console commands, place the camera and take shots while the game keeps running, in short runs the user can watch.

## Requirements

### Requirement: Set replies once the value is drawn
`vibctl set` SHALL reply only after a frame that uses the new value has been drawn, including any shader, pipeline or
resource the value causes to be built (bounded at 1 s), and the reply SHALL name that frame. A screenshot requested
right after the reply SHALL show the new value's effect.

#### Scenario: Set then shot
- **WHEN** `vibctl set Display:iSunShadowQuality 0` is followed directly by `vibctl shot`
- **THEN** the shot has no sun shadows, and the set reply's applied frame is not later than the shot's frame

### Requirement: Active state of a setting
`vibctl get` and `vibctl set` SHALL report whether the setting currently has an effect and, when it does not, which
dependency is missing (for example `active: false, needs: HDR`). The status line SHALL name the missing dependency
after a `set`.

#### Scenario: Bloom without HDR
- **WHEN** HDR is off and `vibctl set Display:iBloomIntensity 80` is run
- **THEN** the value is stored, the reply says it is inactive and needs HDR, and the status line says so

### Requirement: List of setting rows
`vibctl rows` SHALL list every overlay setting row of the running game with its section, label, `Section:Key` name,
kind, range or choice names, current value and active state.

#### Scenario: Rows after reaching the world
- **WHEN** `vibctl rows` is run in the world
- **THEN** it lists every slider, checkbox and choice row the overlay shows, each with a name `vibctl get` accepts

### Requirement: Console commands on a reference
`vibctl console --ref REF "COMMAND"` SHALL run the command with that reference as its calling reference, so
reference functions such as `moveto`, `setpos` and `getpos` act on it. REF takes the same forms as the world-control
commands. An unknown or unloaded REF SHALL fail without running the command.

#### Scenario: Move an NPC to the player
- **WHEN** `vibctl console --ref <NPC> "moveto player"` is run with the NPC in a loaded cell
- **THEN** the command succeeds, and `vibctl ref <NPC>` reports a position next to the player's

#### Scenario: Unknown reference
- **WHEN** `vibctl console --ref 12345678 "getpos x"` is run and no such reference exists
- **THEN** the command fails saying so, and nothing runs

### Requirement: Selected reference carries over
`vibctl console` without `--ref` SHALL run the command with the console's selected reference, as the game's own
console does, so a reference picked with `prid` in one call is used by the next. The harness's timed console
commands SHALL keep running with no calling reference.

#### Scenario: prid then getpos
- **WHEN** `vibctl console "prid <NPC>"` is followed by `vibctl console "getpos x"`
- **THEN** the second reply prints the NPC's x, the same value `vibctl console --ref <NPC> "getpos x"` prints

### Requirement: Marks in another worldspace
`vibctl mark NAME` and `vibctl start --mark NAME` SHALL reach a world mark in a worldspace the player is not in by
loading the mark's cell in that worldspace as `coc` does, then placing the player and camera as for a mark in the
current worldspace. The mark SHALL be reached within 30 s of the command, or the command SHALL fail with a timeout.

#### Scenario: Market District from City Isle
- **WHEN** `vibctl start --mark ICMarketDistrict-130024` is run with the newest save (Save 9) at City Isle
- **THEN** within 30 s `vibctl state` reports worldspace ICMarketDistrict, the player at the mark's position and
  heading (within 1 unit and 1 degree), and the mark's hour

### Requirement: Development builds only
The command channel SHALL exist only in builds made with the development tools option, which is on by default.
Release packages and Switch builds SHALL be made without it, and SHALL contain no listener.

#### Scenario: Release package
- **WHEN** a release archive is built with the packaging script
- **THEN** the game in it opens no network port and has no command channel

#### Scenario: Local build
- **WHEN** the game is built locally with default options
- **THEN** the command channel is present

### Requirement: Local listener in every development game
A development build SHALL listen for commands on the loopback interface only, whenever it runs, with no setting or
toggle to allow it. It SHALL write the port it listens on to a file in its user folder.

#### Scenario: The user's own game
- **WHEN** the user plays a development build and the agent runs `vibctl --attach user state`
- **THEN** the agent gets the state of the user's game

#### Scenario: Not reachable from the network
- **WHEN** another machine tries to connect to the game's port
- **THEN** no connection is made

### Requirement: Commands run at the frame's safe point
Commands SHALL run on the game's main thread at the start of the next game frame, at the same point as the overlay's
button actions, and never while a frame is being drawn. Every reply SHALL carry the number of the frame it ran in.

#### Scenario: Setting change between frames
- **WHEN** a command changes a setting
- **THEN** the change takes effect from one frame on, never in the middle of drawing a frame, and the reply names that
  frame

### Requirement: Compact replies with optional JSON
`vibctl` SHALL print compact text by default and the full structured reply with `--json`. A failed command SHALL print
the reason and exit with a non-zero status.

#### Scenario: Unknown command
- **WHEN** `vibctl frobnicate` is run
- **THEN** it prints that the command is unknown and exits non-zero

#### Scenario: JSON output
- **WHEN** `vibctl --json state` is run
- **THEN** it prints one JSON object with every state field

### Requirement: State query
`vibctl state` SHALL return the cell or worldspace, the player's position, the camera's position, heading, pitch and
field of view, whether the free camera is on, the game hour, the current weather, whether the cell is an interior,
and the frame rate and frame time.

#### Scenario: In the world
- **WHEN** the game is in the world at City Isle and `vibctl state` is run
- **THEN** the reply names the Imperial City Isle worldspace and the player's coordinates there

#### Scenario: Main menu
- **WHEN** no world is loaded
- **THEN** the reply says so and leaves out the world fields

### Requirement: Settings by name
`vibctl get Section:Key` SHALL return an ini setting's value, and `vibctl set Section:Key value` SHALL change it as the
overlay does, also in the ini. A setting that only applies after a restart or the Video menu's Apply SHALL be reported
as such. An unknown name SHALL be an error.

#### Scenario: Set and read back
- **WHEN** `vibctl set Display:iSSAOStrength 0` and then `vibctl get Display:iSSAOStrength` are run
- **THEN** the second reply is 0, and an event of type `setting` records the change from the old value

#### Scenario: Restart-only setting
- **WHEN** a setting that is read only at startup is set
- **THEN** the value is stored and the reply says it needs a restart

### Requirement: Console commands with their output
`vibctl console "<command>"` SHALL run the command as the game's console does, including the harness's own commands,
and SHALL return the lines the console printed while it ran.

#### Scenario: Console output
- **WHEN** `vibctl console "GetPos z"` is run in the world
- **THEN** the reply holds the console's output line with the player's height

### Requirement: Camera placement and marks
`vibctl cam x y z heading pitch` SHALL put the free camera at that spot and direction. `vibctl mark NAME` SHALL go to
the mark of that name in the marks file, as the benchmark runner's mark option does, including its hour.

#### Scenario: Mark
- **WHEN** `vibctl mark Hair-shadow` is run for a mark in the current worldspace
- **THEN** the camera position, heading and pitch from `state` match the mark, and the hour is the mark's

#### Scenario: Unknown mark
- **WHEN** a mark name is not in the marks file
- **THEN** the command fails and lists the marks that exist

### Requirement: Focus on a reference
`vibctl focus REF [--angle front|side|top|45]` SHALL place the free camera so that the reference's bounds fill the
view from that angle, and hold it there. The reference SHALL stay where it is, under its own light, weather and
shadows. The reply SHALL name the reference, its base object, its model and the camera used.

#### Scenario: NPC hair
- **WHEN** `vibctl focus <form ID of an NPC> --angle 45` is run with the NPC in a loaded cell
- **THEN** the NPC fills the view from 45 degrees, nothing in the world is moved or hidden, and the reply gives a
  camera that `vibctl cam` can repeat

#### Scenario: Reference not loaded
- **WHEN** the form ID is unknown or the reference is not in a loaded cell
- **THEN** the command fails with that reason and the camera does not move

### Requirement: Waiting on conditions
`vibctl wait` SHALL return once its condition holds: `in-world`, `frames N`, `seconds S` or `shaders-idle` (no shader
compiled and no pipeline created for a number of frames). It SHALL fail when its time-out passes first.

#### Scenario: Frames
- **WHEN** `vibctl wait frames 30` is run
- **THEN** it returns after 30 more frames, with the frame number reached

#### Scenario: Time-out
- **WHEN** `vibctl wait in-world --timeout 5` is run on the main menu
- **THEN** it fails after 5 seconds

### Requirement: Screenshots on request
`vibctl shot [x0 y0 x1 y1] [--scale S]` SHALL save the next frame's image, cropped and scaled as asked, and return its
path. The image SHALL show the game without the overlay panel or the status line.

#### Scenario: Cropped shot
- **WHEN** `vibctl shot 800 300 1100 500` is run
- **THEN** a 300 by 200 pixel image of that region is written and its path returned

### Requirement: Structured events
The game SHALL record events with a time, a frame number, a type and fields: pipeline created, shader compiled, shader
compile failed, Vulkan validation message, setting changed, cell loaded, load phase and warning. `vibctl events
[--since S] [--type T]` SHALL return the matching ones.

#### Scenario: Filter by type
- **WHEN** a setting was changed and `vibctl events --type setting --since 10` is run
- **THEN** the reply lists that change with its old and new value, and no other types

### Requirement: Status line for the user
While an agent is connected, the game SHALL show a status line on screen with the last command and its result, for
example the focused reference or a shader compile error, so the user can follow the work. It SHALL not show in shots.

#### Scenario: Focus shown
- **WHEN** the agent runs `vibctl focus` on a reference
- **THEN** the status line names that reference and the angle

#### Scenario: No agent
- **WHEN** no agent has sent a command for a minute
- **THEN** the status line is hidden

### Requirement: Short interactive runs
`vibctl start [--save NAME] [--mark NAME] [--set Section:Key=Value ...]` SHALL start the game, load the save (the
newest one by default) and return once it is in the world. Commands then go to that game until `vibctl quit`.

#### Scenario: Newest save
- **WHEN** `vibctl start` is run
- **THEN** the newest save in the saves folder loads and the command returns with the game in the world

### Requirement: Run folder per run
Each run SHALL use its own folder for its ini and logs, starting from a copy of the user's ini. The user's ini SHALL
stay unchanged, and the run SHALL not write to the user's saves. The folder SHALL be kept after the run.

#### Scenario: Ini untouched
- **WHEN** a run sets settings and ends, by quitting, crashing or being killed
- **THEN** the user's ini is byte for byte as before, and the run's own ini and logs are in its run folder

### Requirement: Test defaults
A run SHALL have the game's sound and music off and the frame rate capped at 60, unless the start command sets those
settings otherwise.

#### Scenario: Default run
- **WHEN** `vibctl start` is run without `--set`
- **THEN** `get Audio:bSoundEnabled` returns 0 and `get Display:iMaxFPS` returns 60

### Requirement: One game at a time
Only one game started by `vibctl` or the benchmark runner SHALL run at a time. A start while another runs SHALL wait
for it, saying which run it is waiting for, or fail with `--no-wait`.

#### Scenario: Parallel sessions
- **WHEN** two sessions run `vibctl start` at the same time
- **THEN** one game starts and the other start waits until that game has quit

### Requirement: Time limit
A run SHALL quit by itself at most 10 minutes after it started. If the game does not quit, `vibctl` SHALL end its
process.

#### Scenario: Forgotten run
- **WHEN** a run is started and never quit
- **THEN** the game has stopped 10 minutes later and the lock is free

### Requirement: Fast to the world
A run SHALL skip the intro, the missing-content dialog and the fixed delay on the main menu, and load the save as soon
as the main menu can take it. Each load phase SHALL be recorded as an event with its time.

#### Scenario: Load phases
- **WHEN** a run has reached the world
- **THEN** `vibctl events --type load` lists the phases from process start to in-world with their times

### Requirement: Quit
`vibctl quit` SHALL end the game normally and return once the process has exited, naming the run folder with its
logs.

#### Scenario: Normal quit
- **WHEN** `vibctl quit` is run
- **THEN** the game exits, the lock is free and the reply gives the run folder

### Requirement: Input for self-tests
`vibctl key KEY`, `vibctl pad BUTTON` and `vibctl click X Y` SHALL deliver a key press, a gamepad button press and a
mouse click at window pixels to the game as real input, at the next frame's safe point, with optional modifiers and
hold time. `state` SHALL name the open menus, top first, and the focused tile where the menu has one.

#### Scenario: Open a menu without the user
- **WHEN** the agent sends `key Escape` in the world and then `click` on the Options button
- **THEN** `state` names the options menu as the top menu

#### Scenario: Unknown key
- **WHEN** `vibctl key NoSuchKey` is run
- **THEN** it fails with exit code 1 (the command failed) and lists the known key names

### Requirement: Menus by tile
`vibctl ui` SHALL open a menu by the route a player takes, list the clickable tiles of the top menu with id, name, text
and centre in back buffer pixels, find and activate a tile by id, name or text the way the pad's activate button does
(or with the mouse at its centre), and close every menu back to the game. A click SHALL wait until the menu has faded
in.

#### Scenario: Open the Video menu and switch a tab
- **WHEN** the agent runs `ui open video` and then `ui click Lighting`
- **THEN** the reply names VideoMenu as the top menu and `ui find "Canopy Shadows"` finds that tab's row

#### Scenario: A mouse click on a menu that just opened
- **WHEN** the agent runs `ui open pause` and at once `ui click Options --mouse`
- **THEN** the options menu opens, not the tile that had the focus

#### Scenario: Nothing matches
- **WHEN** `ui click NoSuchButton` is run
- **THEN** it fails with exit code 1 and points at `ui list`

### Requirement: Launcher in a run
In a run with `VIBLIVION_LAUNCHER=1`, vibctl SHALL be able to read the launcher's state (the open tab, the focused
row, the rows and their values) and to click, key and pad into it. `vibctl wait launcher` SHALL wait until it shows.

#### Scenario: Driving the launcher
- **WHEN** a check starts a run with `VIBLIVION_LAUNCHER=1`, turns Knights off and presses Play
- **THEN** `vibctl state` names the launcher, then the main menu, and Knights.esp is not loaded

### Requirement: Runs survive a restart into the launcher
When the main menu's Launcher button restarts the game, the run SHALL go on with the same run folder, lock and time
limit, and vibctl SHALL connect to the restarted process.

#### Scenario: Restart in a run
- **WHEN** a check clicks Launcher in the main menu and confirms
- **THEN** `vibctl wait launcher` returns once the launcher shows in the restarted process
