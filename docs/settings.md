# Settings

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
- [Display] iShaderNoticeMs=250: a frame in the world that waits longer than this many ms for shaders shows
  "Preparing shaders…" in the bottom-right corner for 2 s; 0 turns the notice off
- [Display] bAsyncPipelines=1: in the world (and behind a loading screen) a new pipeline that needs a full build is
  built in the background and the object it draws is left out until it is ready, usually a few frames, instead of
  the frame waiting for it; menus and the local map picture always wait. 0 waits for every pipeline, as before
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

