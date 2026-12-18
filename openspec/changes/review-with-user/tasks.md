# Tasks

Per item the agent first shows the evidence from `build/macos/review/<change>/` and puts the game at the spot. The
user then judges it. Record the user's answer under the item. Each "no" gets a follow-up item at the end.

## 1. Live control (add-live-control-channel)

- [ ] 1.1 With the user watching: their own running game reached with `--attach user`; `focus` on an NPC in the Market
  District; a live skin shader edit through the file watcher; the status line names each step. The user confirms
  they could follow it.
- [ ] 1.2 Windows, when a Windows machine is at hand: `vibctl start` makes a run folder with
  `bUseMyGamesDirectory=0`, the channel answers over Winsock, and `smoke.chk` passes. Otherwise record "no Windows
  machine" and keep the item open as a follow-up.

## 2. Look of the effects on the ultrawide window

- [ ] 2.1 Sky ambient with sun shadows (add-sky-ambient): City Isle dawn, noon, dusk, night, rain, an Oblivion plane,
  Vilverin.
- [ ] 2.2 Lighting cost changes (reduce-lighting-cost): City Isle noon and dusk with sun shadows High and Ultra, sky
  ambient 100; Ultra's soft edges after the PCSS tap cut; fps in the F10 overlay.
- [ ] 2.3 Point-light shadows (add-point-light-shadows): Vilverin, City Isle at night, a campfire, holding a torch in
  a cave.
- [ ] 2.4 Shader families (replace-lighting-shader-families): the Market District street at noon, NPCs in shadow, the
  Elven Gardens trees, the Anvil castle candle alcove, Vilverin at night.
- [ ] 2.5 Volumetric lighting (add-volumetric-lighting): Great Forest morning, Lake Rumare dawn, noon, rain, night, an
  Oblivion plane, Vilverin, quality 0.
- [ ] 2.6 Sun shafts (add-sun-shafts): forest morning facing and turning away from the sun, night and an interior.
- [ ] 2.7 Cost pairs (measure-render-costs): the on/off screenshots and difference masks of each effect.

## 3. By hand

- [ ] 3.1 Video menu (modernize-video-menu): the proposal's "Verify in game" steps with the mouse, the keyboard and a
  real gamepad; the 15-second confirmation strip; the menu at UI Scale 150 % in a 16:9 window (the agent's check
  found it fits with no overlaps, but the frame shows only 5 rows there: is that acceptable?).
- [ ] 3.2 F10 sun shadow section (add-caster-inspector): the casters line for the crosshair reference reads right
  (`shot` leaves the overlay out, so only the user sees it).
- [ ] 3.3 F10 > Debug > Report issue (add-issue-report-bundle): a click saves a bundle as Shift+F10 does.
- [ ] 3.4 Settings menu layout (redesign-settings-menu): the look of the new layout on the ultrawide window, at 4:3 with
  UI Scale 150 % (the stacked form, drawn at about 0.82: is the scaled font soft?) and on a handheld if one is at hand.
  The agent's check passed on 16:10 (100 % and 150 %), 21:9 and 4:3/150 %; shots in
  build/macos/review/redesign-settings-menu/. Also: rows the user tuned in F10 off the menu's steps (Contact Shadows
  52, Scattering 99, Local Lights 97, Vignette) now read Custom: is that the wanted wording?
- [ ] 3.5 Game feel groups (add-player-options): in the Arena (player.PositionCell 314.6 344.2 -14 135 ICArena, a
  restrained Blue Team Combatant), each Game Feel group at 50% and at 100%, and vanilla (Original Oblivion on) against
  the switch off side by side. The agent's numbers are in docs/combat-feel-research.md section 11 (press to Hit
  283-300 ms at 100%, 400-417 ms vanilla, 333 ms at Melee Feel 50% with 23 ms hit-stop); the feel is the user's call.
- [ ] 3.6 Original Oblivion in the menus (add-player-options): greyed rows show the value the game uses now ("Off"),
  not the stored choice, which comes back when the switch is off. Is that the wanted reading? Shots in
  build/macos/review/add-player-options/ (both pages, switch on and off, and the DarNified UI options menu).
- [ ] 3.7 First-start preset on other hardware (add-player-options): on a Steam Deck or a Windows PC, if one is at
  hand, a new ini should log "player options: first-start preset: ... -> Medium" (integrated GPU, Deck) or "-> High"
  (discrete). This Mac logged Apple silicon -> High; a run with SteamDeck=1 logged Medium. The Switch preset (version 9,
  every feature on at Medium values) has no frame rate measured.

## 4. The user's own marks and reports

- [ ] 4.1 Caster inspector (add-caster-inspector): the user names the mark of the outer wall without a shadow (or
  makes a new one with F10 > Mark spot); the agent runs `casters` on the wall there and the answer is recorded. The
  agent's check found the outer wall ICOuterWall01 (00165F70) drawn in all three cascades at ICMarketDistrict-130024
  and -145432, so if those are the spots, the missing shadow is not a caster-set question (receiver side, bias or
  cascade range next).
- [ ] 4.2 Issue report (add-issue-report-bundle): the user presses Shift+F10 at a spot of their choice while playing;
  the agent reproduces it with `vibctl start --report` and `repro.chk`, and the user confirms it is the same view.
  Also one report with the world held (`freeze world`): the save is taken without releasing frozen actors.

## 5. Hardware

- [ ] 5.1 Battery (measure-render-costs): with the Mac on battery, one short `bench.py cost` run is marked not
  representative, `--require-mains` refuses to start, and on mains power again a run is not marked.

## 5a. Launcher (add-launcher)

- [ ] 5a.1 The look against mockup A (Illuminated Codex): build/macos/review/add-launcher/launcher-*.png, with Cinzel Bold
  (titles, headings and menu: Cinzel has no static SemiBold) and EB Garamond embedded.
- [ ] 5a.2 A real gamepad and the Steam Deck: bumpers switch tabs, A toggles, X/Y move a mod, B goes back, A on PLAY.
- [ ] 5a.3 A Windows run: the launcher opens, its folder is %APPDATA%\Project Septim, and the Launcher button
  restarts into it.
- [ ] 5a.4 The name "Project Septim" with the credit to viblivion on About, and whether the repository is renamed.

## 5b. Setup wizard (add-install-wizard)

Evidence of the agent check: build/macos/review/add-install-wizard/ (wizard-installs, wizard-folder, wizard-browser,
wizard-gone, launcher-after-wizard).

- [ ] 5b.1 The look of the wizard pages against the launcher (fonts, field, buttons on 1280×800 and a large window).
- [ ] 5b.2 Windows with a real Steam install, unpacked outside the game folder: the wizard lists Steam through the
  registry, and a second Steam library on another drive is found too.
- [ ] 5b.3 The system folder pickers: Browse on Windows (the common dialog), macOS (the open panel comes to the front)
  and Linux desktop (zenity or kdialog).
- [ ] 5b.4 The Steam Deck in Game Mode: Browse opens the own folder browser, and the pad walks to the game on the SD
  card and uses it.

## 5c. Loading screen (add-loading-feedback)

- [ ] 5c.1 A real first start of the release on this Mac (a fresh folder, no VkShaderCache): the loading screen's look
  (shots in build/macos/review/add-loading-feedback/), that it never looks stuck, and how long it takes.
- [ ] 5c.2 The same on Windows and on the Steam Deck (Game Mode, fullscreen): the screen fills the window, the text is
  readable, and the intro or main menu follows without a black wait.
- [ ] 5c.3 The "Preparing shaders…" notice: noticeable but not in the way, and whether 250 ms is the right threshold.

## 5d. World stutters (fix-world-stutters)

- [ ] 5d.1 A release's first start on a cold driver cache (a fresh folder, no VkShaderCache, ideally after a reboot or
  on another Mac): after loading a save outside City Isle, no long frames; whether objects popping in during the first
  seconds are noticeable; the map is complete.

## 5e. Mod setups (add-mod-setup)

Evidence of the agent check: build/macos/review/add-mod-setup/ (mods-before, bain-ready, darn-options, darn-ready,
mods-after, race-menu-darn).

- [ ] 5e.1 DarNified UI through its options page in the launcher, then its look in character setup and the inventory
  (the garbled text is gone), with the Normal and the Large font size.
- [ ] 5e.2 A BAIN mod with a wizard the user uses (Better Cities or Unique Landscapes) through the options page; the
  options page's look and the pad (A ticks, B goes back).
- [ ] 5e.3 Turning DarN off in the launcher gives the game's own menus and fonts back, and the user's Oblivion.ini
  never holds DarN's font lines.

## 6. Follow-ups

- [ ] 6.0 Found by the agent, to decide with the user: in the free camera left on by a mark, the point-light slots in
  Vilverin were drawn with no casters collected and the player's torch had no slot (normal with the camera on the
  player). Is that the free camera's light set, or a bug?

- [ ] 6.0a Cost follow-ups from measure-render-costs (appendix C), to plan with the user: contact shadows 1.37 ms
  against 0.6 ms, sky ambient 0.65 ms against 0.5 ms, and the contact shadow blocks under distant tree billboards.
- [ ] 6.1 List each rejected item with what the user saw, and propose a fix or a new change for each. Then archive
  this change.
