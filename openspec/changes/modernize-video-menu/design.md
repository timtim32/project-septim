# Design

## Context

See proposal.md (Why) and specs/video-settings-menu/spec.md (requirements). Facts about today's menu that shape the
approach:

- `VideoMenu::Create` reads the retail `Data\Menus\Options\video_menu.xml`. `ReadWithPortRows` checks that the file
  has the retail shape: 27 rows, the footnote tile, and no port rows yet. It then rewrites each retail row's list
  index, splices the port rows in as XML text (`PortRowXML`), rewires pad navigation (`xup`/`xdown`), compresses the
  text and loads it. Any other file loads unchanged.
- The retail rows reach the class through 48 tile ids (`AttachTileByID`, `pTiles[id - 1]`). `IsWellFormedMenu`
  requires all 48. Each retail row has its own `DoClick` case, and some also act in `DoIdle` (gamma, the LOD fades,
  grass) or on Return (resolution, MSAA, shadow filter, water detail, blood).
- The port rows use ids `49 + 3 * row` (left arrow, right arrow, rect). Each shows its value through the menu trait
  `user10 + row`, set in `SetPortRowText`, and changes it in `DoPortClick`. They are live from the next frame.
- Pad focus is the `mouseover` trait of the focused tile, so one test finds "the row under focus or under the mouse".
- `Menu` has `DoGamepad` and `DoKey` virtuals. `InventoryMenu` already uses LB and RB for its tabs.
- `Main::SnapshotVideoSettings` saves a few values and a hash of the ini. It is not a full snapshot.
- The settings code is spread out: `Renderer::*`, `SetMultiSamples`, `SetShadowFilter`,
  `TESWaterSystem::ToggleWaterResolution`, `rhi::SetAnisotropy`, `FpsUnlock::FreeSceneTarget`, the LOD setters and
  `Main::ApplyVideoSettings`. This change calls that code; it does not rewrite it.

## Goals / Non-Goals

**Goals:**

- One data table drives everything: layout, values, dependencies, presets and revert.
- Adding a row later (DOF, motion blur) means adding one table entry, with no XML or handler code.
- Tab switching is instant: no reload and no lost focus.
- The menu machinery is reusable: another settings screen is a row table plus a few lines of wiring (decision 8).

**Non-Goals:**

- Localisation. Labels and descriptions are English, like today's port rows.
- Restyling the other option menus.
- New render settings. Every row maps to an ini setting that already exists.
- Final preset numbers. measure-render-costs tunes them.

## Decisions

### 1. Generate the whole menu, and keep the retail check only as the mod fallback

`Create` still looks at the retail file to recognise a mod's menu. If the file has the retail shape, the port builds
its own XML from scratch: frame, background, tab bar, list, description panel, footer and confirmation strip. It uses
the retail art paths (parchment background, `shared_arrow_left/right.dds`, `dialog_selection_full/cut.dds`, the
scroll prefab and buttons). If the file is not retail, it loads unchanged and the retail handlers run, as today.

- *Rejected: keep patching the retail list.* The retail positions, sliders and tile ids fix the layout to one list.
  Tabs, a side panel and section headings would mean rewriting most of the file anyway, with no gain.
- *Consequence:* the class runs in two modes. `Create` makes a `SettingsPage` (decision 8) only for the retail file;
  with a page the class never touches `pTiles`, and `IsWellFormedMenu` is checked only without one.

### 2. One generated menu holds every tab; code places the rows

The menu text is generated (`SettingsPage::XML`) and read with `ReadXMLText`, as `PadKeyboardMenu` does. It holds
the frame, the tab bar, an empty list with its scroll bar, the description panel, the confirmation line, the footer
and two templates (`sp_row`, `sp_heading`). Every row of every tab is instanced once from the template
(`Menu::RenderTemplate`) when the menu opens:

- A row's list slot is its index within its tab (a section heading takes a slot). Its `y` is the slot minus the
  scroll offset, written from code; rows outside the shown tab or the scroll window are hidden and not targetable.
- Pad navigation is code, not `xup`/`xdown`: `DoGamepad` walks the shown tab's rows, with the preset row above the
  first and the footer below the last.
- Switching tabs resets the scroll and, under the pad, focuses the tab's first row.

- *Rejected: rebuild the menu per tab, as `Create` can.* That loses focus and scroll, reloads and recompresses the
  XML, and needs the snapshot and pending display values to survive a menu delete. One XML of about 70 rows is close
  to the retail file's tile count.
- *Rejected: one XML element per row in the text.* Templates keep the text short and the row markup in one place.

### 3. A row is data plus small functions

```
struct SettingRow {                        // SettingsPage.h
  UInt8 eTab; const char* pSection;        // tab, heading this row starts
  const char* pLabel; const char* pHelp;   // list label (and harness name), description panel text
  UInt8 eKind;                             // Choice (arrows over steps) or Slider (min, max, step)
  SInt32 iParent;                          // row it is indented under, -1 for none
  SettingT<INISettingCollection>* pSetting; bool bBool;   // a plain ini value ...
  SInt32 (*Get)(const SettingRow&); void (*Set)(const SettingRow&, SInt32);   // ... or code
  const char* (*Disabled)(const SettingsPage&);           // null when enabled, else the reason shown
  bool (*NeedsApply)(SInt32 from, SInt32 to);             // pending rows: which changes wait for Apply
  const SInt32* piSteps; SInt32 iSteps; SInt32 (*Count)(); const char* const* ppNames;   // the steps
  SInt32 aiPreset[4]; SInt32 iDefault; UInt8 uiFlags;     // Pending, DesktopOnly, NeedsParent, Invert
};
```

Rows are built with a fluent builder, one statement per row:
`p.Add(R(TAB_LIGHTING, "Sun Shadows", "...").Int(&iSunShadowQuality).Steps(kaiFour, 4).Names(kapQuality4)
.Rule(NeedsEnhanced).Preset(0, 1, 2, 3));` and `p.Child(...)` for a row indented under the last `Add`.

- A row's value is the setting's raw value (a slider's 0-100, or the ini value itself for a choice), not a step
  index. An off-grid value from a hand-edited ini is shown as it is and steps to its neighbour; nothing rounds it.
  Rows over a dynamic list (resolutions, anti-aliasing modes) use an index through `Count` and `Text`.
- `Get` and `Set` wrap the existing settings and their setters. A merged row combines two settings:
  - Anti-Aliasing over `iMultiSamples` and `iPostAA`.
  - Lighting Mode over `bHighDynamicRange` and `bUseBlurShader`, restricted by `CanUseHDR`.
  - Enhanced Lighting over `bReplaceSLS` and `bReplaceLand`.

  The retail side effects that ran on Return or in `DoIdle` move into their `Set`, so they are live (done):
  - the gamma live preview (`SetGamma`);
  - the item/object fade cross-clamp (`SetItemFade`, `SetObjectFade`);
  - distant land off below the full view distance (`SetViewDistance`, with the `DistantLandRule` greying);
  - the shadow filter, water detail, blood decals, window reflections and canopy shadows.
- `Disabled` returns the reason string. One function holds both the rule and its explanation, so they cannot drift
  apart. Rules read other rows through the page (`Value`, `IsOn`), so merged rows and pending values count.
- Renderer's protected settings are reached through `VideoMenu::Access`, a nested struct of references that gets the
  class's friendship; the free row functions use it as `RA::`.
- Two widgets: **Choice** (the port row's arrows) and **Slider** (the retail slider prefab and marker), used for gamma,
  view distance, the four LOD fades, grass distance, specular distance and the shadow counts, as the retail menu.
- *Rejected: a row type per widget or per setting kind.* One struct with optional functions keeps the table readable.

### 4. Display state comes from traits set in code

Each row tile carries its state in its own traits: `user0` greyed, `user1` indent, `user2` label, `user3` value text,
`user4` slider row, `user5` focused. The template colours the label and value from `user0` and hides or disables the
arrows. The engine's tile booleans are 2 for `&true;` and 1 for `&false;` (0 counts as shown), so code writes 2 and 1
for `visible`, `target`, a button's `user1`/`user3` and a slider's `user13`.

- Each frame, the page recomputes `Disabled` and the value texts for the shown rows and writes only what changed.
- The description panel shows the help text, plus the reason when disabled, of the row under the pad focus or the
  mouse (one test: the focused tile is the mouse-over target).
- Clicks and steps on a disabled row return before `Set`.
- A slider's value is taken from its tile only while the player works it (the pointer on the slider, or a drag of its
  marker); any other change of the tile (a push arriving a frame late, the track resized with the window) is not a
  choice, and the row's value is pushed back. Reading every change as a choice set Brightness to 1 % after a
  resolution change in smoke run 4.

### 5. The preset is derived

- `CurrentPreset()` returns the first level whose `aiPreset` matches `Get()` on every preset-covered row that is
  enabled and not desktop-only. Otherwise it returns Custom.
- Disabled rows are skipped in the comparison. For example, Sun Shafts under Volumetric Lighting at High does not
  turn the preset into Custom just because its stored value differs.
- Choosing a level calls `Set` on every covered row, in table order. The order puts parents before children, so the
  rules see the new parents.
- Nothing new goes into the ini.
- *Rejected: an `iPreset` ini key.* It goes stale after a hand edit to the ini or a change made through F10, which
  the spec rules out.

Initial values, mapping research section 8.3 onto today's keys. These are estimates, to be tuned by
measure-render-costs:

| Row | Low | Medium | High | Ultra |
|---|---|---|---|---|
| Anti-Aliasing | FXAA | SMAA | SMAA | SMAA |
| Lighting Mode | HDR | HDR | HDR | HDR |
| Sharpening | 50 % | 25 % | 25 % | 25 % |
| Enhanced Lighting | off | on | on | on |
| Sun Shadows | Off | Medium | High | Ultra |
| Contact Shadows | 0 | 50 | 100 | 100 |
| Ambient Occlusion (quality, strength) | low, 200 % | medium, 200 % | high, 200 % | high, 200 % |
| Sky Ambient | 0 | 50 % | 50 % | 50 % |
| Height Fog | 100 % | 100 % | 100 % | 100 % |
| Volumetric Lighting | Off | Off | High | Ultra |
| Sun Shafts | 0 | 100 % | 0 | 0 |
| Screen-Space Reflections | 0 | 0 | 0 | 100 % |
| Water Detail, Reflections, Displacement | low, on, off | high, on, on | high, on, on | high, on, on |
| View Distance | 70 % | 100 % | 100 % | 100 % |
| Distant Land | off | on | on | on |
| LOD Range | 10 | 15 | 20 | 25 |
| Tree, Actor, Item, Object Fade | 25 % | 50 % | 75 % | 100 % |
| Grass Distance, Density | 25 %, Medium | 40 %, Normal | 60 %, High | 80 %, High |
| Anisotropy, Texture Size | 4x, Medium | 8x, High | 16x, High | 16x, High |
| Shadow Map, Interior, Exterior | 512, 2, 1 | 1024, 4, 2 | 2048, 6, 4 | 2048, 10, 10 |
| Self, Grass, Canopy Shadows, Filter | off, off, on, Low | off, off, on, High | on, off, on, High | on, on, on, High |
| Specular Distance | 30 % | 50 % | 75 % | 100 % |

The look rows (Tonemapping, Bloom Style, Color Grading, Vignette, Film Grain, Chromatic Aberration) take their
defaults at every level and Blood stays High, so a preset always reads back; the child rows of Sun Shadows,
Ambient Occlusion, Sky Ambient, Volumetric Lighting and Distant Land keep their defaults too.

AO quality and strength are two settings. The menu shows one row (strength), and the preset also sets
`iSSAOQuality`, which is an F10-only setting. That is the only preset write to a non-row setting, and it is listed in
the table entry.

### 6. Live changes, a snapshot for Revert, and a confirmation for display changes

- **Live.** A row's `Set` writes the setting at once. The page marks a change, and at most every 250 ms hands it to
  the engine through `OnCommit` (`Renderer::bApplyDisplay`, which runs `Main::ApplyVideoSettings` after the frame and
  saves the ini when its hash changed).
- **Snapshot.** When the menu opens, every row's value is stored in the page. `SnapshotVideoSettings` keeps its
  ini-hash role in `ApplyVideoSettings`.
- **Revert.** Revert sets every row back to its snapshot in table order, then applies the pending rows without a
  confirmation.
- **Pending rows.** Resolution, Window Mode and the MSAA steps of Anti-Aliasing are pending rows. The page holds the
  chosen value (the row's `Set` is not called), the rules see it, and the value text shows `*` until Apply. For
  Anti-Aliasing, `NeedsApply` makes only a step to or from MSAA wait; Off, FXAA and SMAA switch live.
- **Confirmation.** Apply writes the pending values through their `Set` and shows "Keep these settings? Reverting in
  N s" with Keep in Apply's place and Revert. At 15 s, or on Revert, the previous values go back through `Set`.
- **Return.** Return with an open confirmation counts as Revert; unapplied pending values are dropped.
- Water detail and texture size behave when changed live (presets switch them in smoke runs 2 to 5 without errors),
  so they stay live rows.
- *Rejected: `Interface::CreateMessageMenu` for the confirmation.* It cannot update its text every second, and a
  second menu on top would take focus from the Video menu while the countdown runs.

### 7. Controls

- LB and RB (`DoGamepad`), Q and E (`DoKey`, which reaches the top menu) and clicks switch tabs, with wrap-around.
- Rows keep the port row controls: left/right arrows, A or a click on the row to step up, up/down to move the focus.
- Defaults (Y), Revert (X), Apply or Keep, and Return (B) are footer buttons; the pad reaches them below the last row
  and moves between them with left and right. Apply shows only while a row is pending.

### 8. SettingsPage: the menu is a reusable component

Everything above except the rows lives in `SettingsPage` (`src/Oblivion/Interface/SettingsPage.h/.cpp`), so the next
settings screen (Gameplay, Audio, Controls, or a mod-free options page) is a table and a few lines of wiring:

```
SettingsPage* p = new SettingsPage(kConfig);     // menu name and class, tabs, presets, timings
p->Add(R(0, "Label", "Help").Int(&iSetting).Steps(kaiSteps, N(kaiSteps)));
p->OnReturn = [] { MyMenu::Close(); };            // optional: OnCommit, OnApplied, OnPreset, self-check hooks
Tile* t = root->ReadXMLText("...", p->XML().c_str());
p->Attach(menu, menuTile);                        // then forward DoIdle, DoClick, DoKey, DoGamepad,
                                                  // DoStillDown, DoWheelMove to the page
```

- The page owns tile ids from 900 up; the host keeps the lower ones. Tile names start with `sp_`.
- One tab hides the tab bar; no presets hides the preset row and moves the list up.
- The harness drives any page by row label (`Tab`, `Preset`, `Step`, `Set`, `Focus`, `Apply`, `Keep`, `Revert`,
  `Defaults`, `Return`, `Log`); VideoMenu exposes it as the `VideoMenu <command>` harness console command.
- At its first open per menu name, the page checks its table (logged as "<menu> self-check: N rows, ok"): every row
  has a value, steps and a parent before it, `Set(Get())` keeps the value, and each preset reads back as itself.
  Settings are restored afterwards; side effects outside settings are skipped while `SettingsPage::Quiet()`.
- VideoMenu keeps only the video rows, the display-mode lists, the preset's extra AO quality write and its Return
  (shadow mask, camera, back to the options menu).

## Risks / Trade-offs

- [Retail rows lose their bespoke handling] → each rule moved into the row's `Set` or `Disabled` (decision 3 lists
  them).
- [The world may not be drawn behind the options menu] → the menu background is a still taken when the menus open
  (bStaticMenuBackground). Live changes are drawn into it again for 20 frames after each apply, except changes that
  reload world data (distant LOD, grass, textures, water resolution): those finish in world updates that menu mode
  skips, and drawing before then read half-replaced distant cells (a crash in the water stencil pass). They show once
  the menu closes (found by the agent check, task 5.2).
- [About 70 rows and a few hundred tiles in one menu] → the retail file is similar. Hidden rows are not drawn.
- [Some engine settings may not survive a live change] → MSAA is a pending row by design; water detail and texture
  size were switched live by presets without trouble (decision 6).
- [Preset values are estimates] → stated in the table. measure-render-costs owns the numbers, and changing them is a
  table edit.
- [Two modes in one class (the page and the retail fallback)] → the retail code stays as it is when `pPage` is null,
  so the fallback is today's tested behaviour. A mod's `video_menu.xml` (anything not of the retail shape) takes it.

## Migration Plan

- No ini migration. Every row uses an existing key, and the preset is derived.
- `ReadWithPortRows`, `PortRowXML`, `SetPortRowText`, `DoPortClick` and their tables are removed. Volumetric Debug and
  Volumetric Anisotropy are F10 only.
- Rollback: revert the change. The retail fallback path is untouched.

## Open Questions

- None left. Headings per tab: Display (Screen, Performance, View), Graphics (Image, Lighting), Lighting (Shadows,
  Ambient), Effects (Atmosphere, Water, Lens, Other), Detail (Distance, Fade, Grass), Interface (Interface). Show FPS
  stays on Interface.
