# Live control (development builds)

A development build (CMake option VIBLIVION_DEV_TOOLS, on by default) listens on 127.0.0.1, never on the network, on
a port the OS picks, and writes `{"pid","port","started"}` to vibctl.port in its user folder. There is no setting to
turn it on: every development game can be reached, release builds have none of it. Requests and replies are one JSON
object per line (`{"id","cmd","args"}`, `{"id","ok","frame","result"|"error","code"}`); commands run on the main
thread at the frame's safe point, after the F10 overlay's buttons, and the reply carries that frame's number.

toolchain/tools/vibctl/vibctl is the client (Python 3, standard library). Without options it talks to the current
run (below); `--attach user` talks to your own game, `--port N` to any. It prints one compact line per reply,
`--json` the reply itself. Exit codes: 0 ok, 1 the command failed, 2 no game, 3 a time-out.

    vibctl start --save "Save 9" [--mark NAME] [--set Display:iMaxFPS=30] [--label NAME] [--no-wait] [--menu]
    vibctl state                        # place, player, camera (position, heading, pitch, fov, free), hour, weather, fps
    vibctl get Display:iSSAOStrength    # value and how it applies: live, apply (Video menu) or restart
    vibctl set Display:iSSAOStrength 0  # replies once a frame with the new value has been drawn
    vibctl rows                         # every F10 setting row: section, label, Section:Key, kind, range, value
    vibctl sweep-settings [--only TEXT] # every row to its extremes and back; see "Settings sweep" below
    vibctl console "player.GetPos z"    # as the console, harness commands too (FlyCam, RunScriptFile ...); returns its lines
    vibctl console --ref 0001C4BC "getpos x"   # on that reference; without --ref the console's selected one (prid carries over)
    vibctl cam 47448 82900 400 90 10    # free camera at x y z heading pitch (degrees, pitch positive looks down); cam off
    vibctl mark Hair-shadow             # a spot from Viblivion-marks.txt (F10 Cheats > Teleport > Mark spot), its hour too
    vibctl focus 14 --angle 45          # a reference fills the view: front, side, top or 45
    vibctl refs [--radius 2000] [--all] [--model wall]   # actors (--all: every reference) near the camera, nearest first
    vibctl ref 0001C4BC | crosshair | pick X Y   # position, place, frozen, head bone; model, bound, vwd, scene root
    vibctl casters REF | crosshair | pick X Y | --root sky [--dump FILE]   # in each shadow map or why not; see below
    vibctl move 0001C4BC X Y Z [HEADING] | --to player | --to mark NAME | --to crosshair   # see "A still scene"
    vibctl freeze 0001C4BC              # one actor's AI, movement and animation stop in its pose; unfreeze REF|all
    vibctl freeze world                 # the whole world held while it keeps drawing; unfreeze world (see "Frozen frames and A/B")
    vibctl ab Display:iContactShadowStrength 0 100 [--region R] [--buffers world,final,depth] [--eps E]   # setting A against B
    vibctl wait in-world | frames 30 | seconds 2 | shaders-idle | fade [--timeout 60]   # fade: see "Loads and fades"
    vibctl events --type setting --since 60    # load setting shader pipeline cell validation warning command combat
    vibctl shot [800 300 1100 500] [--scale 0.5] [--out FILE]   # the next frame, cropped and scaled, without overlay
    vibctl overlay on|off               # the F10 panel
    vibctl key Escape [--mod shift] [--hold 60]   # a key press as real input (the F10 panel sees it too); see "Input"
    vibctl pad B [--hold 100]           # a button of a virtual pad: A B X Y BACK START LS RS LB RB UP DOWN LEFT RIGHT LT RT
    vibctl click 1516 1082 [--right]    # a click at a pixel of a full-size shot; menus put their cursor there first
    vibctl ui open video | list | find TEXT | click TEXT|#ID [--mouse] | hover TEXT | close   # menus by tile; "Input"
    vibctl reload-shaders               # see "Shader reload" below
    vibctl probe | region | line | temporal | pick | draws | coverage | view   # see "Render probes" below
    vibctl quit                         # the current run: quits, waits for the game to end, frees the lock
    vibctl runs | ping
    vibctl reports                      # issue report bundles (Shift+F10), the user's and every run's
    vibctl start --report NAME          # a run from a bundle: its save, settings, free camera and hour
    vibctl check toolchain/tools/checks/smoke.chk

`set` replies once the value has been drawn: the frame it ran in has been presented, and, for a value that builds a
shader, pipeline or resource on its next draw, no shader or pipeline event came for 2 frames (at most 1 s; then
`still_building`). The reply names that frame, so a `shot` sent after it shows the change:

    $ vibctl --json set Display:iSunShadowQuality 0
    {"id": "1", "ok": true, "frame": 408, "result": {"name": "Display:iSunShadowQuality", "old": "2", "value": "0",
     "applies": "live", "active": true, "applied_frame": 406}}

Some rows have an effect only while another setting is on: Tonemapping and Bloom need HDR (Video menu), Point-light
shadows need Enhanced Lighting (the SLS exterior lighting and Terrain replacement shaders). While that is off, F10
draws the row greyed out with "(needs HDR)", the row still takes edits, and `get`, `set` and `rows` say so; the
status line ends with "(inactive: needs HDR)":

    $ vibctl get Display:iTonemap
    Display:iTonemap = 0 (live) (inactive: needs HDR)
    $ vibctl rows
    Image/Tonemapping (HDR) / Curve: Display:iTonemap choice Original|ACES|AgX = 0 (inactive: needs HDR)
    ...
    88 setting rows

`vibctl start` makes a run of its own in build/<platform>/runs/<time>-<label>/: links to the game folder's entries,
a copy of your Oblivion.ini with the run keys and a copy of the one save. The game runs there with that folder as
working and user folder, so its logs, ini and saves stay in the run and your own are never written, also when the
game is killed. Without --save it loads your newest save (not the quick or auto save). Runs mute the sound, cap at
60 fps, stay active in the background, skip the intro and logo movies, load the save as soon as the menu's loader
tasks are done (fHarnessLoadDelay=0; about 1.5 s to the world) and quit after 600 s (fHarnessMaxRunTime, also a
--set); a watchdog kills a hung game 30 s later. A run opens behind the app you work in (VIBLIVION_BACKGROUND=1):
it takes neither the focus nor the mouse until you click into its window. `start` returns once the game is in the world (--menu: once it
listens) and lists the load phases.

One run at a time per game folder: the watchdog holds viblivion-run.lock there, and bench.py takes the same lock, so a
second start or benchmark waits and names the run it waits for (--no-wait: fails at once). The OS frees the lock when
its holder dies. Your own game takes no lock.

## Input

`key`, `pad` and `click` drive menus and hotkeys without anyone at the keyboard, also while the run's window is in
the background. Each presses, holds (at least two frames), releases and replies a frame after the release, so the
next command sees the result. `state` names the open menus (top first; none outside menu mode) and the focused tile
with its text, and says whether the F10 panel is open. `key` takes SDL's key names ("F10", "Q", "Escape", "Left
Shift"); an unknown name fails (exit code 1) and lists them. Opening the Options menu from the world:

    $ vibctl key Escape
    $ vibctl click 1516 1082            # "Options" in a 3024x1834 window: find it in a shot first
    $ vibctl state
    Tamriel 11,20 | ... | menus OptionsMenu,QuickKeysMenu focus options_audio_button "Audio"
    $ vibctl pad B                      # back to the pause menu; the first pad command attaches the pad (1 s)

`ui` works with the menus as tiles, so no pixel has to be found in a shot. `ui open MENU` takes the player's route
(pause, then Options, then Video ...: pause options save load gameplay video audio controls), waiting at each menu
until it has faded in; `ui close` leaves every menu by its Return button (Escape where a menu has none). `ui list`
names what can be clicked in the top menu (`--menu NAME` for another, `--all` for every visible tile): its id, tile
name, text (a row gives its value and label, "85 | Field of View") and its centre in back buffer pixels. `ui click`
takes `#ID`, a tile name, a text or one of its " | " parts, or a part of the text; of several matches the most
specific (shortest text) wins, and `ui find` says which without clicking. It activates the tile as the pad's A does
(sound, click traits, the menu's own click); `--mouse` clicks the tile's centre with the mouse instead, to test that
path. `ui hover` puts the cursor and the focus on a tile without clicking (a settings row's description shows in the
panel). A click waits until the menu has faded in: a press during the fade lands on the tile that had the focus. Each
tile also gives its alpha and user0 traits, which menus use for state (a selected tab's highlight `sp_tabN_sel` has
alpha 255, a greyed settings row user0 1), and `state` names the tile under the mouse (`over`) and whether the menus
follow the pad (`pad_ui`). The reply names the menus after the click:

    $ vibctl ui open video
    opened video | now VideoMenu,QuickKeysMenu
    $ vibctl ui click Lighting                 # a tab
    $ vibctl ui click "#1062"                  # Field of View's right arrow (ids from ui list)
    $ vibctl ui click Revert && vibctl ui close

## Issue reports

Shift+F10, or F10 > Debug > Report issue, saves what the agent needs to rebuild a problem seen while playing, in
`Viblivion-reports/<yyyymmdd-hhmmss>-<place>/` in the game folder (a run's in its run folder). Only in a loaded world;
the status line names the folder. The bundle holds:
- `report.json`: `state` (place, player, camera, hour, weather), the crosshair's `pick` and the `casters` answer for
  the reference there;
- `shot.png` (half size, no overlay), `events.txt` (the last 200 events), `rhi-tail.log` (the last 200 RHI.log lines);
- `Oblivion.ini` as it was, and `vibreport-<time>.ess`, a save moved out of the Saves folder (the save list stays);
- `repro.chk`, a check that starts a run from the bundle, holds the world and expects the same draw at the crosshair,
  with commented lines for the fix's own expectations.

    $ vibctl key F10 --mod shift         # in a run: as the user's press
    $ vibctl reports
    20261216-003956-ICMarketDistrict             run  ICMarketDistrict 15.02h cam 29141 70819 3738 free | crosshair 0003846F
        .../runs/20261216-003944-report/Viblivion-reports/20261216-003956-ICMarketDistrict
    $ vibctl start --report 20261216-003956  # the save, its Oblivion.ini, then the free camera and the hour
    $ vibctl check .../20261216-003956-ICMarketDistrict/repro.chk

`--report` takes a bundle's folder or the start of its name.

## Shadow casters

`casters` records one frame of the shadow passes and answers, per sun cascade and per shadowed point-light slot,
whether the reference was drawn into that map and how many of its shapes (a large model can be collected in part). If
not, it gives the first reason, in the passes' order:
- `excluded root` (sky, weather, water, grass, first person, the body in first person view, distant land);
- `not redrawn this frame` (a cached cascade or slot, with the frame it was drawn);
- `outside the cascade`, `beyond fBack` or `past the cascade's far side` (from the cascade's box);
- `light out of range` (with the distance and the range);
- `hidden` (app-culled, and where);
- `culled before collection` (inside the map but never collected: the engine's cull, a fade or an alpha test).

`pick X Y` takes the reference behind a pixel; a pixel of the sky or the water answers for that root (`--root`
names one directly). `--dump FILE` writes every map's references, and the geometry without one by its scene path.
`ref` and `refs` give each reference's model, world bound, its "visible when distant" flag and where its 3D hangs
(`shadow scene node / ObjectLODRoot`); `refs --model TEXT` keeps the models whose path contains TEXT. The F10 sun
shadow section shows the answer for the crosshair reference. An unarmed frame pays one branch per call site.

    $ vibctl refs --all --radius 6000 --model icouterwall
       1886  00165F70 ... Architecture\ImperialCity\ICOuterWall01.NIF r 5313 | under shadow scene node / ObjectLODRoot
    $ vibctl casters 00165F70            # at ICMarketDistrict-130024, 13:15
    casters frame 311 00165F70 00165F70
      cascade 0  drawn (19 of 21 shapes)  [190 casters]
      cascade 1  drawn (19 of 21 shapes)  [484 casters]
      cascade 2  drawn (21 of 21 shapes)  [659 casters]
    $ vibctl casters 0006EED5            # in Vilverin with a torch
      slot 0     light out of range: 1612 from the light, range 768, bound 45  [13 casters, light 00000014 Tim range 768]

## A still scene

A REF is a form ID in hex (from `refs`, `pick` or the console), `player`, or `crosshair` (what the HUD names under
the crosshair; empty in the free camera). `move` puts a reference at x y z (and heading) in the player's worldspace
or interior, at the player, at a mark in the same place, or on the first surface the camera's centre ray hits,
facing the camera; it moves the reference into the cell there. `freeze` turns off the actor's own processing (what
`tai` does for one actor): AI, movement and animation stop, so `pick` on it gives the same values frame after frame.
The game keeps a list of what vibctl froze: a save writes those actors unfrozen (they stay frozen in the running game),
and `unfreeze all`, `vibctl quit` and the run's time limit release them. A mark in another worldspace is reached with
`cow` (the path `coc` takes), within 30 s:

    vibctl start --mark ICMarketDistrict-130024
    vibctl refs                                  # 0001C4BC Elisa Pierrane ... 184 units away
    vibctl move 0001C4BC --to crosshair && vibctl freeze 0001C4BC
    vibctl focus 0001C4BC --angle 45
    vibctl pick 1512 280                         # her hair: the same draw, depth and colour on every call
    vibctl unfreeze all

toolchain/tools/checks/world-control.chk checks these commands in one run.

## Check files

A check file is a list of vibctl commands with expectations, run by `vibctl check FILE...`
(toolchain/tools/checks/smoke.chk is the example):

    start --save "Save 9" --label smoke    # optional: a run of its own, quit at the end, also after a failure
    wait shaders-idle
    state
    expect state.worldspace == Tamriel     # a path into the last reply's result; its command name may lead
    expect camera.fov ~= 97 +- 5            # == != < <= > >= contains, and ~= value +- tolerance
    focus 14 --angle front
    expect focus.camera.free == true

Two more lines compare and act outside the game:

    keep before                            # the last reply's result, kept as "before"
    expect region.mean < ${before.mean*0.7}   # ${NAME.path} is replaced by a kept value (*F: times F), in any line
    sh python3 toolchain/tools/checks/live_tint.py replacement/skin_ps 1440 360 1560 470
    expect sh.drop > 0.1                   # sh: a shell command; a JSON object it prints is its result

`live_tint.py` tints a replacement shader magenta through the file watcher, measures a region before, tinted and after
the revert (`drop`, `restored`), and always puts the file back. toolchain/tools/checks/live-walkthrough.chk uses it
on an NPC's face in the Market District.

toolchain/tools/checks/settings-live.chk runs the settings sweep at City Isle and expects no failures; run it after
adding or changing an F10 row.

## Loads and fades

A load (a save, `coc`, `cow`, a door, `vibctl mark` to another place) ends in a fade from black: its first visible
frame closes the loading menu, its tenth lets the fader go, a few frames after `start` and `wait in-world` return.
A second load in between used to open a loading menu nothing closed, so the game stayed in menu mode behind a full
bar (`menu: true`, the hour standing still); the fade now counts again from its first frame, with the load event
"fade counted again". `vibctl wait fade` returns inside that window (loading menu closed, fader not let go), so a
check can time a move into it; toolchain/tools/checks/loading-race.chk does, and pins the fix. The fade runs on
the game timer, so `freeze world` sent while a loading menu or its fade is up waits for them (at most 30 s) and
then holds.

## Menus after a window resize

A window resize or a Video menu change gives the open menus a new canvas size, which their XML values follow live.
Values that react to a changed one used to update in XML order, so one that also reads a sibling saw that sibling's
old value. DarNified UI's HUD offsets clamp a value that keeps its last result between two such bounds, and a window
made taller left its status bars on the compass for good. During a canvas change (InterfaceManager::UpdateScreenShape)
a reader now waits for the others it reads (Tile::bOrderedReactions); other changes keep the game's order.
OBSE's `PrintTileInfo "path/to/tile" <menu type>` prints a tile's values to obse.log, before and after
`vibctl set "Display:iSize H" N` and `vibctl console "WindowMode 0"` (which applies the size). The menu XML loop
detector, which drops every reference to a value it finds in a loop, says so in RHI.log ("Tile loop: ...").

`#` starts a comment. Each command prints ok, each expectation PASS or FAIL with the value it found (`<missing>` for
a path the reply does not have). A failed expectation does not stop the check; a failed command does. The exit code
is 1 when anything failed. Without a start line the check talks to the game vibctl would pick (--attach user: yours).

Events (`vibctl events`) are recorded in a ring of 4096: load phases (main menu, load started, in world, shaders
idle), setting changes, shader compiles and failures, pipelines created, cells attached, renderer warnings, and with
VK_RHI_VALIDATION Vulkan validation messages. While commands come in, a status line at the bottom left names the
last one for whoever watches the game; it hides a minute after the last command and is never in a shot.

## Settings sweep

`vibctl sweep-settings` proves that every F10 setting row applies while the game runs. It reads the rows from the game
(`rows`), so a new row is swept without changing anything, and sets each in turn: a checkbox to its other value and
back, a slider to its minimum, maximum and original value, a choice list through every choice and back. Each step is
a `set` (which waits for the drawn frame) and a `get` that must read the value back. A step fails on a validation or
warning event, or a shader event that starts with "failed", in the events since it started; the row then goes back to
its original value before the next row. Inactive rows are swept too (their value must still be kept) and listed.

    $ vibctl sweep-settings
    swept 88 rows in 255 steps, 21.4 s: 0 failures
    $ vibctl sweep-settings --only "Post processing"     # with a syntax error in post/fxaa.glsl
    FAIL Image/Post processing / Anti-aliasing = 1: shader failed post/fxaa.glsl:83: 'this' : Reserved word. (post_ps); the previous version is kept
    ...

`--json` gives `rows`, `steps`, `failures[]`, `inactive[]` and `seconds`; the exit code is 1 when a step failed.

## Shader reload

In a development build the hand-written shaders (src/RHI/Vulkan/shaders/) reload while the game runs. Saving a file
there reloads it within a second or two: the game checks the files every 500 ms. `vibctl reload-shaders` does the
same at once and reports the changed files, the passes and replacement shaders rebuilt, the modules compiled and any
compile error; it exits 1 when one failed. A pass gives up its pipelines and shader modules and builds them again
from the new text on its next draw (post processing, SSAO, contact shadows, height fog, sun shafts, SSR, volumetrics,
the depth pyramid, the overlay); a change under replacement/ rebuilds every replacement shader at once (about 0.4 s).
A file that does not compile keeps its previous text: the image does not change, and a shader event and the status
line name the file and line (`failed post/cas.glsl:18: syntax error ...`). Not reloaded: the C++ code, the shaders
the renderer generates from the game's own (the D3D9 translation, fixed function), and the draw/ sources that go into
every one of those: a change there needs a restart, and the reply says so.

## Render probes

The renderer's intermediate values as numbers, per pixel, region, line and over frames, and the draw and object behind
a pixel. Coordinates are back-buffer pixels (`probe` replies give `screen_w`/`screen_h`); the default pixel is the
centre (the crosshair).

    vibctl probe [X Y]                  # every buffer's value at a pixel; `probe off` ends probe mode
    vibctl region NAME|X0 Y0 X1 Y1 BUFFER   # mean min max p5 p50 p95, a 16-bin histogram, clipped % for colours
    vibctl line X0 Y0 X1 Y1 BUFFER      # the value at every pixel along the line
    vibctl temporal NAME|X0 Y0 X1 Y1 BUFFER [--frames 30]   # per-pixel variance and changed pixels over consecutive frames
    vibctl pick [X Y]                   # the draw that last wrote colour there, its shader, row, object (with its name) and terms
    vibctl draws [--max N]              # one frame's draws as data
    vibctl coverage [NAME|X0 Y0 X1 Y1]  # share of pixels per replacement class and family, and per original shader
    vibctl view BUFFER|off              # one buffer full screen (F10 Debug > Render probes > Buffer view)

Region names: `full`, `center` (the middle 10% of each side), `crosshair` (9x9 around the centre). A region partly
off screen fails. For `world` and `final` a region also gives the mean colour (`mean_rgb`) and its blue-to-red ratio
(`blue_red`, above 1 bluer). `--where sunVis<0.3` (any buffer, `<` or `>`) counts only the pixels that pass, here the
shaded ones; the reply says how many it left out. The buffers:

| Buffer | What | Where from |
|---|---|---|
| `world` | the world target after the AO, contact-shadow and fog composites, before the first-person pass: rgba, display-encoded as the game shades (FP16 with HDR on) | a copy at that point |
| `final` | the image before the debug views and the UI, as the shot sees it | a copy of the back buffer |
| `depth`, `distance` | view depth and distance to the camera, world units | the world depth with the frame's projection |
| `ao`, `contact` | the GTAO term (half size) and the contact-shadow term, 1 unoccluded | their images, when they ran this frame |
| `sunVis`, `cascade` | the sun visibility and cascade of the pixel's own draw | that draw's light terms |
| `sunRecord`, `sunShare` | the sun visibility and the sun's share of the light of the last sun receiver at the pixel (also under a blended layer, such as terrain) | the receivers' sun record |
| `sky` | the sky ambient over the flat ambient (0..2) | that draw's light terms |
| `point` | the visibility of each shadowed point-light slot, `value` the darkest | that draw's light terms |
| `fog`, `heightFog` | engine fog and height fog, 0..1 | computed from depth and the frame's fog |
| `draw` | the ID of the last draw that wrote colour there | the probe tag |

A buffer without a value says why (`absent`): "no sun term" for a draw whose shader has none (an original shader, a
blended layer), "contact shadows did not run this frame", "sky", and so on. The light terms come from every
replacement shader, the hand-written ones and the patched translations (hair, grass, leaves) alike.

The first query turns probe mode on (`turned_on` in the reply) and waits until no draw still lacks its probe shader
(about 3 s the first time in a run); it stays on until `vibctl probe off`, and the status line shows `[probe mode on]`.
In probe mode the receiver tag of the world passes has four channels: the draw ID and the light terms join the sun
record, written as colour outputs (hidden surface removal stays on). Every pipeline that writes colour there draws a
probe variant of its pixel shader; the variants are kept for the run, their pipelines are freed at `probe off`.
Probe mode on costs about 0.2 ms of GPU time at City Isle (measured: 8.825 against 8.600 ms median); off, the GPU time
is that of a run without it. Probes need MSAA off.

    $ vibctl pick 1850 1350
    pick 1850,1350 frame 3100
      draw 118 scene: SLS2000.pso ADTS | replacement (SLS row, replacement/adts_ps) | ref 000665BC base 0002214C  Architecture\Docks\Anvil\AnvilDockStart01.NIF | AnvilDockStart01:14
      sunVis 0 | cascade 0 | sunRecord 0 | sunShare 0 | sky 0.6032 | point - (no shadowed point light) | ao 0.6021 | contact 1 | depth 392.5 | world 0.0444 0.0667 0.0625 0 (luminance 0.0617)
    $ vibctl region 1800 1300 1900 1400 sunVis
    region 1800 1300 1900 1400 sunVis: mean 0.0485 min 0 max 1 p5 0 p50 0 p95 0.5714 | 5600/10000 px | 4400 absent: no sun term | frame 4111
    $ vibctl coverage
    coverage 0 0 3024 1834: replacement 56.59%, original lit 0%, no draw 0% | frame 564
      replacement SLS/ADTS: 24.46%
      ...

The buffer view shows `draw` (a colour per draw), `family` (replacement classes in their colours, original lit
shaders red, other originals grey), `sunVis`, `sunRecord`, `sunShare`, `cascade` (red, green, blue, yellow for 0-3),
`sky`, `point`, `ao` and `contact` (grey ramps; dark violet where the pixel has no value). F10 Debug > Render probes
has the probe mode checkbox, the view (the `Display:iProbeView` setting) and the crosshair's draw and terms, refreshed
twice a second while probe mode is on. A view turns probe mode on and, when it did, off again with the view.
toolchain/tools/checks/probes.chk checks probe mode, the sun visibility over the dock's shadow and over sunlit grass,
coverage and a pick at City Isle.

`temporal` takes any region up to the full screen (the frames are summed as they arrive): it gives the changed pixels'
count, bounding box and a few of them as samples, and for a one-pixel region the value of every frame (`series`).

## Frozen frames and A/B

`vibctl freeze world` holds the world while the game keeps drawing: the frame delta is 0, so game time and the sun,
weather transitions, AI and the player, physics, animation, particles, wind, SpeedTree and the shader time stand
still, and so do the water's own clock, FaceGen (blinks, lips), the film-grain seed and the volumetric fog's jitter.
Eye adaptation follows the frame delta, so the exposure holds too. While held, the sun's cascades and the point-light
shadow faces are redrawn every frame (a frame with a cached cascade and one with a redrawn one differ a little), which
costs about 0.3 ms more GPU time ("other" in VkProfile.csv). The camera stays free (`cam`, `focus`, `mark`) and
console commands still act: `console "set gamehour to 15"` moves the sun while held. `unfreeze world` continues
where it stood: no jump in game time (0.0004 h after a 60 s hold), and NPCs walk again. Sent during a load's loading menu or fade
from black, it waits for them first (see "Loads and fades"). A load, or a move to another
worldspace or interior, releases the hold with an event; nothing of it is saved. The world hold and the actor
freezes are independent: `unfreeze all` releases the actors and leaves the world held. `state` gives
`world_frozen`, and the status line shows `[world frozen]`.

    $ vibctl freeze world
    world frozen (frame 331)
    $ vibctl temporal full world --frames 60
    temporal 0 0 3024 1834 world over 60 frames: variance mean 2.77e-10 p95 0 max 4.69e-05 | changed 0.02% (1046) of 5546016 px ...

A held frame is the same frame after frame in every buffer but one: contact shadows flip a few hundred pixels at
random (about 450 of `contact`, which shows in about 1000 pixels of `world` and 900 of `final` by up to 5e-5). With
contact shadows off, 3 pixels on an alpha-blended fern remain.

`vibctl ab Section:Key A B` measures what a live setting changes, and only that: it holds the world, sets the setting
to A, waits until the value is drawn (as `set`) and the frame has settled, captures the requested probe buffers over
the region (default `full`, buffers `world,final,depth`) and takes a shot; then the same for B. Afterwards the setting,
the hold and probe mode are as before, also when it fails. It refuses a setting that is not live, a value the setting
cannot take, MSAA and a menu or load.

- Settle: captures one after the other until two in a row are the same and at least 16 frames have been drawn since
  the value, at most 300 (`settle.a.settle_frames`, `settled`). A pixel that goes back to a value it had before is
  unstable (it flickers on its own): it is left out of the settle test and of every statistic, and counted.
- Per buffer: `mean_abs` and `max_abs` (colours by their largest channel difference; `draw` and `cascade` changed or
  not), `changed_pct` and `changed` (above `--eps`, default 0), `bbox` of the changed pixels (or null), `unstable`,
  and `absent_a`/`absent_b` with their reasons (contact with the effect off: "contact shadows did not run").
- GPU: in a run started with `--set Display:bVkProfile=1` the GPU ms per bucket, the median of two 60-frame windows of
  each side taken A B A B with probe mode off; otherwise `gpu: "not profiled"`.
- vibctl writes `Shots/ab-<frame>.png`: the final image of A, of B and their difference times 8, side by side, cropped
  to the region (`composite`). The FPS counter differs between the shots; everything else of `ab X X` is black.

The exposure is held, so a setting that brightens the image shows in `final` as brighter and is not adapted back;
`world` (before the tonemap) shows the change either way.

    $ vibctl ab Display:iContactShadowStrength 0 100
    ab Display:iContactShadowStrength 0 -> 100 over 0 0 3024 1834: settled A 39 frames, B 30 frames
      world      changed 8.3586% (462674 of 5535310 px) mean 0.00195 max 0.429 in 0 0 3024 1667 | 10706 unstable
      final      changed 9.619% (532894 of 5540028 px) mean 0.00233 max 0.38 in 0 0 3024 1834 | 5988 unstable
      depth      changed 0% (0 of 4489952 px) mean 0 max 0 | absent A 1056064 (sky) B 1056064 (sky)
      gpu ms (median of 120 and 120 frames, A -> B):
        gpu_total        7.507 -> 8.883 (+1.376)
        gpu_scene        3.074 -> 3.079 (+0.005)
        gpu_fx_cs        0.000 -> 1.365 (+1.365)
        ...
      composite .../Shots/ab-000470.png

A check file pins a fix with `expect` on any field: `expect ab.buffers.contact.changed_pct < 10`.
toolchain/tools/checks/ab.chk checks the hold, `ab` of a value against itself (every `max_abs` 0) and contact shadows
off against on at City Isle.
