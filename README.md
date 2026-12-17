# viblivion

[![Download](https://img.shields.io/github/v/release/new-coke/viblivion?style=for-the-badge&label=Download&color=6E6E73)](https://github.com/new-coke/viblivion/releases/latest/)  [![Discord](https://img.shields.io/badge/Discord-Join-5865F2?style=for-the-badge&logo=discord&logoColor=white)](https://discord.gg/Uevs4psh8g)

A native 64-bit port of The Elder Scrolls IV: Oblivion (1.2.0416) for Windows, Linux, macOS and Nintendo Switch,
built from a source reconstruction of the original game.

Built on [tes4decomp-public](https://github.com/SurDno/tes4decomp-public) by [SurDno](https://github.com/SurDno). All
decompilation credit goes to that project.

Needs the original 2006 Oblivion (Game of the Year Deluxe, Steam or GOG), not Oblivion Remastered. No game data
included.

## Highlights

- Native on Windows, Linux, Mac and Switch, on Vulkan.
- 64-bit: big mod lists no longer run out of memory.
- Fewer open-world stutters.
- No frame cap, stable physics at any frame rate.
- Video settings apply live, with resolution scale, adaptive resolution and UI scale.
- HDR and anti-aliasing together.
- Screen-space ambient occlusion, FXAA/SMAA, color grading with LUTs, CAS sharpening and lens effects (vignette,
  film grain, chromatic aberration), with an F10 overlay to tune render effects live.
- Controller support in every menu, with an on-screen keyboard and Xbox, PlayStation, Switch or Steam Deck button prompts.
- OBSE script mods work without OBSE. OBSE plugins (.dll) won't load because they patch the original 32-bit exe.
  I'll look to port over the most popular plugins' features.
- 45 to 60 fps handheld on Switch.

## Building

Build steps for every platform, plus debugging and lint, are in the wiki's
[Building the project](https://github.com/new-coke/viblivion/wiki/Building-the-project). Code conventions are in the
[Developer Style Guide](https://github.com/new-coke/viblivion/wiki/Developer-Style-Guide).

The CMake option VIBLIVION_DEV_TOOLS (default ON) builds the development tools: the live control channel (vibctl) and
shader reload. Release packages are built with -DVIBLIVION_DEV_TOOLS=OFF; package_release.py refuses a Linux or macOS
build that has them, and the Switch and the Windows build (build_x64.py) never do.

### Shader sources

The renderer's hand-written GLSL is in src/RHI/Vulkan/shaders/, one file per source, in folders by pass
(post/fxaa.glsl, replacement/adts_ps.glsl, ...); the code reads them with shaders::Source("post/fxaa"). Every build
embeds the files (toolchain/tools/embed_shaders.py, run by CMake), so a release reads none. A development build reads
them from the source tree it was built from first, so a shader edit needs no rebuild. The shaders the renderer
generates (the D3D9 translation, fixed function) stay in C++.

A branch that still holds shaders as C++ strings: rebase it, then run

    python3 -I toolchain/tools/extract_shaders.py

which moves every remaining shader constant into a file and replaces it with a lookup (--check lists them first). A
constant whose initialiser is more than string literals stays in C++. A moved constant returns a std::string, so a
table that kept it as const char* no longer compiles: hold a std::string there, or (as VkReplacement's entries do) the
source's name, read with shaders::Source when it is compiled, so a reload picks up an edit. With VIBLIVION_LOG_SHADER_HASHES=1 the RHI log
lists every compiled source's name, hash and size; two builds that compile the same text give the same list.

## Running

Download your platform's archive from [Releases](https://github.com/new-coke/viblivion/releases). Each has a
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

### Launcher (Project Septim)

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

## Settings

Most settings change in-game, in the Video, Game Feel and Controls menus. Everything the port adds is optional and on
by default: at the first start the game picks a quality preset for the hardware (High on a discrete GPU or Apple
silicon, Medium on an integrated GPU or a Steam Deck; the Switch has its own), and Original Oblivion, a row at the top
of the Video menu and the Game Feel page, plays the game as the original until it is turned off again, when your own
choices come back. The Video menu has six tabs:

- Display: Resolution, Window Mode, VSync, Frame Limit, Resolution Scale > Adaptive Resolution, Field of View,
  Brightness
- Graphics: Anti-Aliasing, Sharpening, Anisotropy, Texture Size, Lighting Mode > Tonemapping, Bloom Style, Color
  Grading
- Lighting: Enhanced Lighting, Sun Shadows > Range, Softness, Contact Shadows, Shadow Map Resolution, Interior
  Shadows, Exterior Shadows, Self Shadows, Grass Shadows, Canopy Shadows, Shadow Filter, Ambient Occlusion > Radius,
  Sky Ambient > Ground Bounce, Contrast, Specular Distance
- Effects: Volumetric Lighting > Density, Scattering, Local Lights, Sun Shafts, Height Fog, Water Detail, Water
  Reflections, Water Displacement, Screen-Space Reflections, Window Reflections, Vignette, Film Grain, Chromatic
  Aberration, Blood
- Detail: View Distance, Distant Land > Distant Buildings, Distant Trees, LOD Range, Tree Fade, Actor Fade, Item Fade,
  Object Fade, Grass Distance, Grass Density
- Interface: UI Scale, Show FPS

Q and E, LB and RB, or a click switch tabs. A row that cannot take effect now is greyed, and the description panel
says why (for example "Requires Sun Shadows."). The panel always describes a row: the one with the focus, else the
tab's first. One row is highlighted at a time: the mouse takes the focus when it moves onto a row, and the pad and keys
move it from there. Every row shows its value in the same column between its arrows; a slider row has a bar under its
value that a click or a drag between the arrows sets, and the arrows step it. A value that is none of a row's steps (set
in the ini or in F10, for example a sun shadow range of 13474) reads Custom and stays as it is until an arrow moves it
to the next step. Sun Shadow Range reads Short, Medium, Long, Very Long or Extreme (4000 to 16000 world units). The
footer keeps Defaults and Revert on the left and Apply (Keep while it asks) and Return on the right.

The menu lays itself out for the window's shape and the UI Scale (SettingsPage::ComputeLayout): side by side with the
panel on wide windows, the panel under the list where that does not fit, and only then the whole menu scaled down, never
below 80% of the UI Scale's size; on 16:9 at UI Scale 150% it still shows nine rows. At its first open the menu checks
that layout for 20 window shapes and UI Scales and logs `settings layout: 20 canvases ok`. Changes are live. The Quality Preset at the top (Low, Medium, High,
Ultra) sets the Graphics, Lighting, Effects and Detail rows at once; it never touches Display or Interface, so
Resolution Scale stays yours. It shows Custom when the rows match no level, worked out from the values, not stored.
Revert puts back every value from when the menu opened, and Defaults sets the shown tab's rows to the preset this
hardware gets at the first start, so every feature is on again. Original Oblivion sits above the preset row on every
tab; while it is on, the preset row and the rows of the port's features are greyed ("Original Oblivion is on."), the
game runs every registered feature (src/Oblivion/Misc/PlayerOptions.cpp) at its original value, and your values stay
stored: in the ini, in `vibctl get` (with the live value next to it), and in F10, whose rows of those features are
greyed "(Original Oblivion on)" and still take edits that apply once it is off. The port's bug fixes stay on.

Options > Game Feel has the combat and movement feel in six groups: Melee Feel, Hit Reactions, Weapon Sweep, Magic
Feel, Movement Feel and Camera Punch, each on or off, and all but Weapon Sweep with a Strength from 0% (the original)
through 100% (as tuned) to 150%. A group that is off plays as the original for that group only. Changes are live,
Return saves them, Revert puts back the values from when the page opened, and Defaults turns every group on at 100%
(Original Oblivion stays as it is). The fine values stay in F10 > Feel and are scaled by the Strength
(docs/combat-feel-research.md section 11). A mod's options menu of the retail shape (DarNified UI) gets the button too.

In the Video menu, Resolution, Window Mode
and the MSAA levels of Anti-Aliasing wait for Apply (marked `*`), then ask "Keep these settings?" and go back on their
own after 15 seconds without an answer. A mod's own video_menu.xml replaces this menu as before. F10 (or Cmd/Ctrl+D) opens a debug overlay with live
sliders for the render effects; Esc or F10 closes it, and changes are kept like menu changes. The panel stays inside the
window and groups its sections in tabs (Image, Lighting, Water & sky, Feel, Debug, Cheats); a section's name picks its tab
with a `Tab/` prefix (`"Lighting/Sun shadows"`), and sections without one show under Other. The Cheats tab has buttons
that teleport to test viewpoints (Lake Rumare from City Isle and the benchmark scenes), set the hour or the time scale,
force a weather, and checkboxes for the console's player, camera and render toggles that show whether each is on (god mode,
collision, free camera, HUD, AI, grass, trees, sky, water, wireframe, ...); the viewpoints are a table (`kaTeleports`) in src/Oblivion/Misc/Main.cpp. Ambient
occlusion needs MSAA off (iMultiSample=0): with MSAA the overlay shows why it is skipped. Oblivion.ini keys added by
the port:

- [Display] iMaxFPS=0: frame cap, 0 for none (Video menu: Display > Frame Limit)
- [Display] bShowFPS=0: show rolling FPS and average frame time in the top-right corner (Video menu: Interface >
  Show FPS)
- [Display] iRefreshRate=0: fullscreen refresh rate in Hz, 0 for the driver default
- [Display] bNativeResolution=1: render at the display's own resolution (Video menu: Display > Resolution, Native)
- [Display] iSceneScale=100: resolution scale in percent (Video menu: Display > Resolution Scale)
- [Display] bAdaptiveResolution=0: lower the resolution scale to hold the frame rate (Video menu: Display > Adaptive
  Resolution)
- [Display] fAdaptiveTargetFPS=0: frame rate adaptive resolution holds, 0 for iMaxFPS or else 60
- [Display] iAdaptiveMinScale=60: lowest resolution scale adaptive resolution drops to
- [Display] iUIScale=100: interface size in percent, 75 to 150 (Video menu: Interface > UI Scale)
- [Display] bShowStats=0: performance overlay, toggled with L + R + Minus on a pad
- [Display] iSSAOStrength=200: screen-space ambient occlusion (GTAO at half resolution) strength in percent, 0 turns
  it off (Video menu: Lighting > Ambient Occlusion)
- [Display] iSSAORadius=28: ambient occlusion radius in world units (Video menu: Lighting > Radius)
- [Display] iSSAOFadeDistance=14000: ambient occlusion fades out toward this distance in world units
- [Display] iSSAOQuality=2: ambient occlusion quality, 0 low, 1 medium, 2 high (2, 3 or 4 slice directions per pixel;
  set by the Quality Preset, otherwise F10 overlay only)
- [Display] bSSAODebug=0: show the occlusion term only
- [Display] iContactShadowStrength=0: contact shadows toward the sun (Bend Studio's screen-space shadows) in percent,
  0 = off; scaled by the sun's share of the light, daytime exteriors only (Video menu: Lighting > Contact Shadows)
- [Display] iContactShadowLength=60: contact shadow length in pixels (16-124)
- [Display] iContactShadowThickness=5: assumed thickness of each depth sample, in 0.1% of the depth left to the far
  plane (1-50)
- [Display] bContactShadowDebug=0: show the contact shadow term only
- [Display] iHeightFogDensity=0: height fog in percent, 0 = off (Video menu: Effects > Height Fog); fog that thickens toward the
  water level in the weather's fog colour, strongest around dawn, exteriors only; it never adds fog beyond the game's
  own fog wall
- [Display] iHeightFogFalloff=600: height in world units over which the height fog thins by a factor e (100-10000)
- [Display] iHeightFogBase=0: height of the densest fog relative to the cell's water level, in world units
- [Display] iHeightFogSky=100: how much of the fog layer reaches the sky behind the terrain, in percent (0-100;
  overlay: Height fog > Sky). Each sky pixel is fogged by the layer along its own view ray, so a layer that reaches
  above the hill tops has no hard edge along their tree line; the sky higher up, above the layer, gets little. Also
  used by volumetric lighting. 0 leaves the sky exactly as before
- [Display] iVolumetricQuality=0: volumetric lighting, 0 off, 1 medium, 2 high, 3 ultra (Video menu: Effects >
  Volumetric Lighting). A froxel volume of the air in front of the camera (96, 128 or 160 cells wide, 32, 48 or 64
  slices deep) lit by the sun through the sun shadow cascades, so shafts of light run between trees and through windows from any
  viewing direction, plus the sky's ambient light; at ultra also up to eight point lights near the camera (torches,
  braziers; unshadowed). The air converges to the weather's fog colour, so the game's own fog wall and palette stay;
  the sky behind the volume takes the volume's far end and the full height layer beyond it up to the fog
  distance, scaled by iHeightFogSky. Exteriors and interiors; off under
  water. While it runs, the height fog pass is off (the volume carries the height layer). Shafts need the sun shadows
  (iSunShadowQuality 1 or more)
- [Display] iVolumetricDensity=100: how thick the air is, in percent (Video menu: Effects > Density)
- [Display] iVolumetricScattering=100: how much light the air scatters toward the camera, in percent (Video menu:
  Effects > Scattering)
- [Display] iVolumetricAnisotropy=40: forward scattering (Henyey-Greenstein g x 100, 0-95): higher makes the air
  brighter toward the sun and darker away from it (F10 overlay only)
- [Display] iVolumetricLocalLights=100: strength of the point lights in the air at ultra, in percent, 0 = off (Video
  menu: Effects > Local Lights)
- [Display] bVolumetricTemporal=1: jitter the volume and blend it with the last frames, which hides the slice steps;
  0 shows the raw volume (F10 overlay only)
- [Display] iVolumetricDebug=0: 1 shows the volume's light alone, 2 one slice of it (iVolumetricDebugSlice, F10
  overlay only)
- [Display] iSunShafts=0: screen-space sun shafts in percent, 0 = off (Video menu: Effects > Sun Shafts). Beams radiate from
  the sun through gaps in trees, buildings and clouds, in the sun's colour; they fade as the sun leaves the screen or
  nears the horizon and are off at night, in interiors and while volumetric lighting runs (the cheaper option for
  lower settings; it only works with the sun on or near the screen)
- [Display] iSunShaftLength=60: how far the beams reach toward the sun, in percent of the distance to it (10-100)
- [Display] iSunShaftSamples=16: taps per blur pass (4-32; two passes, so 16 gives 256)
- [Display] iSunShaftDebug=0: 1 shows the shafts alone over black, with a ring at the sun's position (F10 overlay only)
- [Display] iSSR=0: screen-space reflections on water in percent, 0 = off (Video menu: Effects > Screen-Space Reflections; F10 overlay:
  Reflections (water)). What is
  on screen (docks, ships, rocks, walls, people) is written into the game's own water reflection where it is found,
  so the water's waves, Fresnel term, tint and fog apply to it as before; it replaces the game's softer reflection
  there instead of adding a second image. Where the reflected object is off screen or hidden (or behind the weapon
  in hand), the game's reflection stays, with a soft fade toward the screen's edges. Interior water (whose own
  reflection is a fixed map) gets the found reflections blended over it by the game's Fresnel term instead. Nothing
  under water; off with multisampling (iMultiSample)
- [Display] iSSRQuality=2: how far the reflection search reaches, 1 low, 2 medium, 3 high (32, 64 or 128 steps
  through a depth pyramid at half resolution)
- [Display] iSSRDebug=0: 1 tints the water the reflections apply to in cyan (indoors also, red to yellow, what lies
  in front of the water's height), 2 shows the found reflections alone
  (black where the search missed), 3 shows the search (red: steps used, green: how far it got, blue: found) (F10
  overlay only)
- [Display] bReplaceSLS=1: light objects (every lit ShadowLightShader permutation, SLS2xxx: one light, two and three
  lights, specular, glow, canopy shadow; and Lighting30Shader's SM3/SM3LL, which draws hair, alpha-blended and morphing
  objects with 3.0 shaders) with replacement shaders instead of the translated originals: one source per original
  shader family that takes the original's macros, or for the generated loop and selection code the translation with
  the lights' visibility patched in. They reproduce the originals exactly and carry the sun shadows, point-light
  shadows and sky ambient. 0 draws the originals. Unlisted permutations and changed shader packages keep the originals
  (Video menu: Lighting > Enhanced Lighting, with bReplaceLand; debug overlay: Replacement shaders)
- [Display] bReplaceParallax=1, bReplaceSkin=1, bReplaceVegetation=1: the same for the parallax permutations
  (PAR2xxx), the FaceGen skin, the eyes' reflection and the hair (SKIN2xxx, HAIR2xxx), and the tall grass
  (GRASS2002-2005, DISTLOD2001) and the SpeedTree leaves, whose replaced vertex shader hands the sun's share of the
  per-vertex light to the pixel shader so only that part is shadowed. 0 draws those originals (debug overlay:
  Replacement shaders)
- [Display] bReplaceLand=1: the same for the terrain (land.p first pass and texture layers, landlighting.p point-light
  passes); exact like bReplaceSLS, and the base for sun shadows on the ground. 0 draws the originals
- [Display] bReplaceWater=1: the same for the water surface (water.p with the wave normal map: open water, water
- [Display] iWaterStyle=2: the water surface style, drawn by the replaced water shaders (needs bReplaceWater=1): 0 the original, 1 multi-scale (three rotated octaves of the wave map and a large-scale variation of the wave strength, so the pattern stops repeating), 2 hex tiling (the wave map in randomly offset hex cells). Styles 1 and 2 add a GGX sun glint and shore foam. Also in the F10 overlay under Water & sky / Water, with the tuning rows (iWaterOctave2, iWaterOctave3, iWaterOctaveAngle, iWaterVariationScale/Low/High, iWaterRoughness, iWaterRoughnessWind, iWaterGlint, iWaterFoamBand, iWaterFoam, iWaterHexCell); their defaults are the values approved in game.
- [Display] iWaterFoamStyle=4: the shore foam's look in styles 1 and 2: 0 off, 1 soft line, 2 edge (a rim and a detached line), 3 lace (a foam mass whose holes grow away from the shore), 4 lapping (lace with crests rolling in and a swash running up and back). Styles 2-4 keep water under their thinning edge. The shore foam follows the terrain depth map; objects that cut the water (rocks, posts, piers) get foam too when the screen-space reflections are on (iSSR above 0, exterior water), from the depth those build. Also in the overlay as Foam style
  over the shore depth map, wading); exact like bReplaceSLS. 0 draws the originals. LOD and interior water keep the
  originals
- [Display] iReplaceCompare=0: 1 runs every replaced shader next to its original on the same pixels and shows the
  original; the overlay and the log (every 300 frames, per permutation) report how many pixels differ and by how
  much, and per class how many pixels it shaded per screen pixel. 2 is the negative control: every replacement is
  offset by 1/512 before the comparison, so the counters must report 0.001953. Needs fragment atomics; a debugging
  aid that costs GPU time
- [Display] bShaderUsageLog=0: 1 counts draws per original pixel shader over the run and writes them to RHI.log at
  quit ("Shader usage" lines); `toolchain/tools/shader_names.py <Data/Shaders> RHI.log` names them (SLS2xxx.pso)
- [Display] iSunShadowQuality=0: cascaded sun shadows in daytime exteriors, 0 off, 1 medium (2 cascades, 1024),
  2 high (3 cascades, 2048), 3 ultra (4 cascades, 2048, contact-hardening soft shadows near the camera) (Video menu:
  Lighting > Sun Shadows). They darken only the sun's light on replaced objects and the terrain, so they need bReplaceSLS and
  bReplaceLand; while they are drawn, the original actor shadows and the trees' canopy mask are off in exteriors
  (actors cast into the cascades). 0, interiors and night keep the original shadows
- [Display] iSunShadowDistance=8000: how far the sun shadows reach, in world units (2000-30000; Video menu: Lighting >
  Range, as Short 4000, Medium 6000, Long 8000, Very Long 12000 or Extreme 16000; another value reads Custom)
- [Display] iSunShadowSoftness=100: the shadow filter's width in percent of a cascade texel (0-400; Video menu: Lighting >
  Softness)
- [Display] iSunShadowDebug=0: 1 tints the receivers by cascade, 2 shows cascade 0's depth map (F10 overlay only)
- [Display] bShadowTwoSided=1: shadow casters draw both faces in the sun cascades and the point-light faces, so a
  single-sided mesh casts from either side (the Imperial City's outer wall has no outside: seen from the sun only its
  back shows, and with back faces culled the sun shone through it). 0 culls as the engine does. F10 overlay: Lighting
  > Sun shadows > Two-sided casters. Measured cost: within the noise (±0.1 ms of GPU time with every cascade redrawn
  each frame)
- [Display] iPointShadowQuality=0: shadows from point lights (torches, lanterns, fires), indoors and outdoors, 0 off,
  1 medium (4 lights, 256 texel faces), 2 high (8 lights, 512), 3 ultra (12 lights, 512, contact-hardening soft
  shadows) (Video menu: Lighting > Point-Light Shadows). The nearest, brightest lights (the player's torch first) render
  cube depth maps into one depth-only atlas; a light's shadow darkens only that light's term on replaced objects and
  the terrain, so it needs bReplaceSLS and bReplaceLand. Lights change places with a 0.6 s fade; outdoors a light's
  shadow fades as the sun outshines it, so by day nothing is drawn. While it is on, the projected actor shadows are
  off indoors and outdoors (actors cast into the atlas). Needs a depth format with filtered comparison (D16 or D32F);
  without one it stays off with a log line
- [Display] iPointShadowSoftness=100: the point shadows' filter width in percent (0-400; on ultra the light's size)
  (F10 overlay only)
- [Display] iPointShadowDebug=0: 1 tints each shadowed light's lit area by its atlas row (F10 overlay only)
- [Display] iLightDebugLog=0: 1 writes light diagnostics to the RHI log (F10 "Light log"): a table of the point
  lights, the engine's view-culling flips checked against an own frustum test, a probe of the mesh under the
  crosshair (its lights, passes and what blocks each light), and a receiver audit per pixel shader (by package name:
  draws with the sun cascades or a shadowed point light on, how many of them looked the shadows up, whether it is
  replaced, "per-vertex lights" for the shaders that sum their lights in the vertex shader, and "GAP" for a lit
  shader that takes no shadows)
- [Display] iSkyAmbientStrength=50: sky ambient in percent, 0 = the weather's flat ambient exactly (Video menu: Lighting >
  Sky Ambient). Replaced objects and the terrain take their ambient from the sky's colours by direction (sky above,
  horizon, ground below, a glow toward the sun) instead of one flat colour; with iSkyAmbientContrast 0 it never goes
  below the flat ambient, so night and overcast keep their look. With ambient occlusion and the sun shadows on, the occlusion darkens only
  their ambient, not the sun, so sunlit ground beside rocks keeps its light (the sun shadows ground them instead);
  with the sun shadows off the occlusion darkens all of the light as before. Needs bReplaceSLS and bReplaceLand
- [Display] iSkyAmbientBounce=50: how much of the ground colour below is sunlit bounce rather than the sky's lower
  colour, in percent (Video menu: Lighting > Ground Bounce)
- [Display] iSkyAmbientContrast=50: how much the sky ambient shapes objects, in percent (Video menu: Lighting >
  Contrast). 0 keeps the flat ambient as the minimum; higher values strengthen the difference between faces toward
  and away from the sky (up to three times) and let faces turned from the sky go darker, down to half the flat
  ambient at 100
- [Display] iSkyAmbientInterior=50: the share of the strength used in interiors, in percent; inside, the cell's
  ambient gets only a mild, neutral lift on upward faces (F10 overlay only)
- [Display] iSkyAmbientDebug=0: 1 draws two spheres in the top right corner, flat ambient left and sky
  ambient right; 2 exaggerates the difference (F10 overlay only)
- [Display] iPostAA=0: post-process anti-aliasing, 0 off, 1 FXAA, 2 SMAA; works with MSAA off, so ambient occlusion
  keeps running (Video menu: Graphics > Anti-Aliasing, whose MSAA levels set iMultiSample)
- [Display] iSharpen=0: contrast-adaptive sharpening (AMD CAS) strength 0-100, 0 off; runs after post AA
  (Video menu: Graphics > Sharpening)
- [Display] bColorGrading=0: color grading on/off (Video menu: Graphics > Color Grading); the controls below are live in the F10
  overlay and the pass is skipped while they are neutral
  - iGradeContrast=100, iGradeSaturation=100, iGradeGamma=100, iGradeGain=100: percent, 100 neutral
  - iGradeVibrance=0, iGradeTemperature=0, iGradeTint=0, iGradeLift=0: -100..100, 0 neutral
  - sColorLUT=: a LUT strip PNG under Data (e.g. `LUTs\Warm.png`): 8-bit RGB(A), n*n x n pixels with n 16..64
    (1024x32 or 4096x64, the ReShade LUT layout: blue picks the tile, red runs across it, green down). Make one by
    grading a screenshot with a neutral strip pasted in, then cutting the strip out. A missing or malformed file is
    reported in the log and the overlay and ignored. Releases ship `LUTs\Cyrodiil.png` (a subtle look: less green,
    livelier foliage, warm highlights) and `LUTs\Neutral.png` (the starting strip); both come from
    toolchain/tools/make_luts.py into toolchain/luts, so for a source build copy that folder to Data\LUTs
  - iColorLUTAmount=100: percent of the LUT look blended in
- [Display] lens effects, last in the post stage (after sharpening, so grain is not sharpened; Video menu: Effects >
  Vignette, Film Grain, Chromatic Aberration; the radius in the F10 overlay); all 0 skips the pass
  - iVignette=0: corner darkening 0-100; on screens wider than 16:9 the corners match a 16:9 screen
  - iVignetteRadius=50: 0-100, how far from the centre the vignette starts
  - iFilmGrain=0: animated luma grain 0-100, strongest in the midtones
  - iChromaticAberration=0: red/blue colour fringes toward the screen edges 0-100
- [Display] iDOF=1: depth of field in the post stage, right after anti-aliasing: auto focus like an eye (0 off,
  anything else on; the older modes 1-4 all read as on). What you look at is sharp at any distance and the rest blurs
  by its difference in 1/distance, as a real eye does: looking into the distance only the ground within a few metres
  softens, looking at something near the distance softens, and on the sky the focus is far away. The focus goes to
  the thing under the crosshair you can activate when the centre of the screen shows it, else to a centre-weighted
  area; it ignores small depth changes such as grass and edges, moves only after a new depth has held for 0.2 s and
  then settles in about half a second. While the camera turns fast the focus is held, and turning fast or running
  fades the blur out until the camera settles. While a dialogue or barter menu is open the focus goes to the speaker's
  head and only the background behind them blurs; the speaker stays sharp. The first person weapon and hands are
  never blurred. Reads the depth pyramid, which it turns on; does not work with MSAA. Video menu: Effects > Depth of
  Field (Off, Subtle: eye aperture 300%, Strong: 600%; an aperture of 450% or more shows as Strong); the rest in the
  F10 overlay ("Image/Depth of field"). Off, or at strength 0, it records nothing
  - iDOFStrength=50: percent of the largest blur radius (at 100: 8 half-resolution pixels at 1440 lines, scaled with
    the height)
  - iDOFAperture=300: the eye aperture, percent of a 4 mm pupil (25-1000; 100 is a real eye and barely noticed, 300
    noticeable, higher more cinematic). Strength still caps the largest blur
  - iDOFDialogueRange=300: during a dialogue the background is fully blurred at the speaker's distance x (1 + this /
    100); lower blurs sooner behind the speaker
  - iDOFDebug=0: 1 the linear depth as the post stage reads it, 2 the first person mask in red, 3 the blur amount
    (behind the focus blue, in front orange), 4 focus trace: RHI.log gets the focus, its candidate and source, the
    hold, the motion fade and the camera's turn and move speed ten times a second
- [Display] iTonemap=0: filmic tonemapping of the HDR image (0 the game's own curve, 1 ACES, 2 AgX; Video menu:
  Graphics > Tonemapping, and the F10 overlay). The game's final combine is drawn into a float target first, so brights that used
  to clip to white roll off instead. Shadows and dark midtones keep the original values (the curves' toes would crush
  interiors); only the highlights change. Only with HDR on; Bloom and no-HDR are unchanged
  - iTonemapExposure=0: tenths of a stop, -30..30, for the whole image
  - iTonemapWhite=4: the HDR brightness (1 = the old clip point) that becomes white, 2-6
- [Display] iBloom=0: HDR bloom (0 the game's blur passes, 1 a mip-chain bloom: 13-tap downsamples and tent upsamples
  over six levels, wide and smooth with the same energy; Video menu: Graphics > Bloom Style, and the F10 overlay). The game's bright pass and its per-interior
  settings stay in charge of what glows. Only with HDR on; the game's Bloom mode is unchanged
  - iBloomIntensity=100: percent of the glow, 0-300
  - iBloomThreshold=0: an extra soft threshold on top of the game's bright pass, 0-100; raise it for a less hazy day
  - iBloomRadius=50: 0-100, how wide the glow spreads
- [Display] debug views of the frame data and the depth pyramid that later effects read (F10 overlay, sections
  "Frame data" and "Depth pyramid"); off by default and free when off
  - bFrameDataDebug=0: the frame's weather colour swatches in the top-right corner (sky upper, sky lower, horizon,
    ambient, fog, sunlight), a yellow ring where the sun light comes from and a cyan ring on the sun disc, and a
    line per second of the frame data in RHI.log. The overlay shows the values as text (sun direction and height,
    colours, fog distances, game hour, interior or exterior, water height, camera)
  - iDepthPyramidDebug=0: shows the depth pyramid instead of the image: 0 off, 1 linear depth (half resolution),
    2 minimum, 3 maximum (log scale, near black, far white). The pyramid is built only while something uses it,
    so this also turns it on; it is the world's depth before the first person view, so the weapon is not in it
  - iDepthPyramidLevel=0: the min/max level shown, 0 (half resolution) up to the 1x1 level
- [Controls] fJoystickLookSensitivity=0.002: stick look sensitivity, apart from the mouse's
- [Controls] bAnalogMovement=1: move at the stick's angle, 0 for the original 8 directions
- [Controls] fJoystickLookAccelStart=0.5, fJoystickLookAccelTime=0.4: stick look starts at half speed and reaches
  full speed after 0.4 seconds; a time of 0 turns it off
- [Controls] iConsoleKey=41: the console's key as a DirectInput code (41 is the key left of 1)
- [HAVOK] bPhysicsInterpolation=1: fixed-step physics drawn with interpolation, when iUpdateType=0
- [General] bAlwaysActive=0: keep playing while the window is inactive; keyboard and mouse still go to the focused app
- [General] bOriginalOblivion=0: Original Oblivion, every registered feature at its original value while on; the ini
  keeps your own values (Video menu and Game Feel page: Original Oblivion)
- [Display] iPresetTier=0: the quality preset the first start chose, 1-4 Low to Ultra, 5 Custom (an ini from before),
  0 not chosen yet; iPresetVersion=0: the preset table that last wrote the values ([PlayerPreset] records them)
- [GameFeel] iGFMelee=1, iGFMagic=1, iGFMovement=1, iGFCamera=1: the Game Feel groups on or off; iGFHREnabled=1 and
  iGFSweep=1 are Hit Reactions and Weapon Sweep; iGFEnabled=1 is the whole pack (F10 A/B)
- [GameFeel] iGFMeleeStrength=100, iGFHRStrength=100, iGFMagicStrength=100, iGFMovementStrength=100,
  iGFCameraStrength=100: each group's Strength in percent, 0-150

On Switch, bNativeResolution is 0 and bAdaptiveResolution 1, plus:

- [Switch] bAutoResolution=1: 720p handheld, 1080p docked
- [Switch] iRenderScale=100: percent of that resolution
- [Switch] iHandheldGpuMHz=460: handheld GPU clock

## Live control (development builds)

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

### Input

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

### Issue reports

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

### Shadow casters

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

### A still scene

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

### Check files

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

### Loads and fades

A load (a save, `coc`, `cow`, a door, `vibctl mark` to another place) ends in a fade from black: its first visible
frame closes the loading menu, its tenth lets the fader go, a few frames after `start` and `wait in-world` return.
A second load in between used to open a loading menu nothing closed, so the game stayed in menu mode behind a full
bar (`menu: true`, the hour standing still); the fade now counts again from its first frame, with the load event
"fade counted again". `vibctl wait fade` returns inside that window (loading menu closed, fader not let go), so a
check can time a move into it; toolchain/tools/checks/loading-race.chk does, and pins the fix. The fade runs on
the game timer, so `freeze world` sent while a loading menu or its fade is up waits for them (at most 30 s) and
then holds.

### Menus after a window resize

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

### Settings sweep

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

### Shader reload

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

### Render probes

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

### Frozen frames and A/B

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

## Render benchmarks (macOS)

`toolchain/tools/bench/` measures rendering changes in fixed scenes (method in
docs/rendering-research/09-benchmarking-methodology.md). Each scene in `scenes/` loads a save (by name prefix, default
"Save 9"), sets the hour and weather and moves to a cell with the harness keys, then records `Measure` seconds after
`Start`. Settings sets in `settings/` are `off` (port effects off) and `user` (the ini as it is); `--set` adds overrides.

```
python3 -I toolchain/tools/bench/bench.py run --game-dir ~/games/oblivion --scenes B1,B6 --configs off,user --runs 3
python3 -I toolchain/tools/bench/bench.py compare build/macos/bench/<run> --a off --b user
python3 -I toolchain/tools/bench/imagediff.py a.png b.png --rows 0.85
```

- Results go to `build/macos/bench/<date>-<label>/`: per run the VkProfile.csv, harness log and a screenshot, and
  `summary.md` / `results.json` with GPU and CPU mean, p50, p95 and p99, the per-effect GPU columns, run-to-run
  spread and an image diff between configurations. Frames that create pipelines or compile shaders, and load spikes,
  are counted apart and left out of the statistics; `--warmup` adds one discarded run per scene.
- Configurations alternate per run (A B A B) to spread thermal drift. Leave the game window alone during a run.
- The ini is backed up to `Oblivion.ini.bench-backup` and written back after every run, also on a crash or Ctrl+C,
  and checked byte for byte at the end. If the runner itself is killed, `bench.py restore` puts it back.
- Second driver (KosmicKrisp, Mesa's Vulkan-on-Metal driver, macOS 26 or newer): `brew install mesa`, then
  `brew unlink mesa` so the loader does not pick it (or the CPU driver lavapipe) by default. Run the suite with
  `VK_DRIVER_FILES=$(brew --prefix mesa)/share/vulkan/icd.d/kosmickrisp_mesa_icd.aarch64.json` in front; the driver
  file is recorded in the summary and `RHI.log` names the GPU and driver version (Mesa 26.3.2 is 0x06803002).
- `--set Section:Key=Value` is applied after the scene, so it can also replace a scene's console commands or hour;
  `--shots 20,30` takes extra screenshots at those times (s after the harness starts), kept as `shot_<t>.png` beside
  the default `shot.png`. The depth pyramid has its own GPU column (`gpu_fx_depth`, "depth pyramid" in the summary), as have the contact
  shadows (`gpu_fx_cs`, "contact shadows"), the height fog (`gpu_fx_fog`, "height fog"), the volumetric lighting (`gpu_fx_vol`, "volumetric lighting"), the sun shafts (`gpu_fx_shafts`, "sun shafts"), the water reflections (`gpu_fx_ssr`, "reflections") and the depth of field (`gpu_fx_dof`, "depth of field").
- Scenes: B1 City Isle 13:00, B2 Market District, B3 Great Forest 07:00, B4 Jerall Mountains 18:00, B5 Lake Rumare in
  rain, B6 Vilverin, B7 Anvil Castle hall, B8 an Oblivion plane, B9 60 s of travel from Weye.

Measurement conditions: before every run the runner reads the power source, low power mode and thermal warning
(`pmset`), the CPU use of other processes (`ps`, in cores, the game left out) and the 1-minute load average
(`sysctl vm.loadavg`), stores them in `results.json` and lists every run that is not representative in `summary.md`:
on battery, in low power mode, with a thermal warning, or with other processes above 3 cores (the 18-core target Mac
reads 1-2 with the user's apps open). The load average is recorded but not judged: it still holds the previous game
run. Such runs still run and record; `--require-mains` stops the runner instead, after waiting up to `--idle-wait`
seconds (default 600) for the other processes to settle. `VIB_BENCH_CONDITIONS=battery|lowpower|hot|busy` fakes a reading, to test the marks. Old results without
conditions read as "conditions unknown".

Cost mode: `bench.py cost` measures every effect in `toolchain/tools/bench/limits.ini` against its GPU cost limit.
Per effect and scene it runs a warm-up run, then `--runs` (default 3) pairs of runs with the effect off and on,
alternated, everything else as the ini has it. The cost is the mean over the pairs of the effect's own column on minus
off (an effect drawn inside other passes, such as the sky ambient, uses `gpu_ms`: the total difference); the spread
is the max - min of the pair differences, and the total GPU difference sits next to it as a check that the column
holds the whole cost. The summary ends with a limits table: cost, spread, limit and pass or FAIL, no verdict for a run
that is not representative or on `--ultrawide` (3440x1378; the limits are for native 3024x1834). The exit code is 1
when an effect fails. Each limits.ini section names the column, shared columns, scenes, the On and Off settings,
the limit in ms and its source; a later effect adds a section.

```bash
python3 -I toolchain/tools/bench/bench.py cost --game-dir ~/games/oblivion --effects "Contact shadows" --require-mains --set Audio:bSoundEnabled=0
python3 -I toolchain/tools/bench/bench.py cost --game-dir ~/games/oblivion --ultrawide --set Audio:bSoundEnabled=0
```

To look at one spot: in game, F10 > Cheats > Teleport > Mark spot appends the spot to Viblivion-marks.txt in the game
folder (the free camera's when tfc is on, else the player's; with the cell or worldspace and the game hour). Rename a
mark in that file, list them with `bench.py marks`, and run one with `--mark NAME` instead of `--scenes`: the save
(`--save`, default quicksave) loads, the camera goes to the mark at its hour (`--hour` overrides), and `--console
"30:command;31:command"` adds timed console commands (seconds after the harness starts). The harness's own `FlyCam x y z
heading pitch` line puts the free camera anywhere.

```bash
python3 -I toolchain/tools/bench/bench.py run --game-dir ~/games/oblivion --mark Hair-shadow --configs known-good --shots 14
```
