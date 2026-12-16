# Proposal

## Why

Torches, braziers, candles, lanterns and campfires light the world but cast no shadows: in a dungeon a pillar next
to a wall torch leaves the wall behind it fully lit, and at night in a city a lantern lights both sides of a cart the
same. Only actors get a shadow from a light, and only indoors (the engine's projected actor shadows). The research
(docs/rendering-research/04-technique-research.md, S4) calls local light shadows very atmospheric. Now that the
replacement shaders light SLS surfaces and terrain themselves, and the sun cascades show how receivers can take a
shadow term per light, point-light shadows can be added the same way, indoors and outdoors.

## What Changes

- Shadows from the nearby point lights, indoors and in exteriors, onto the surfaces lit by the replacement shaders.
  Each shadowed light shadows only its own contribution; the ambient, the sun and the other lights stay as they are,
  so a shadow never goes darker than the light that is left.
- A shadow budget per quality preset: 4 lights on Medium, 8 on High, 12 on Ultra (0 = off). The player's own torch
  always gets a place; the other places go to the lights with the most influence (brightness times radius over the
  distance to the camera), lights in view first.
- Lights move in and out of the budget with a fade of about 0.6 s and a margin, so a light at the edge of the budget
  does not flicker between shadowed and unshadowed.
- All shadowed lights share one shadow atlas (the six faces of each light's cube), depth only, read through one
  comparison sampler, with the lights' matrices and atlas places in a lights block. 16 samplers per pixel stage is
  the Vulkan minimum on every device, and in the lit surfaces only s13 is still free (the sun cascades take s8 to
  s12, the water depth chain s14 and the sky ambient's occlusion s15; research section 14.3), so one atlas in s13 is
  the design on every platform.
- Static lights in a static neighbourhood are cached and redrawn only when something moves in their range; the
  player's torch and moving lights are redrawn every frame.
- Each draw tells its shader which atlas place belongs to each light of its pass (an atlas index per light, or none),
  set by the front end from the lights the engine gave the pass.
- Outdoors the atlas stays on at all times, but each light's shadow fades out as the sun outshines it, so during the
  day it costs little and the change to night is smooth.
- Actors cast into the atlas. With point-light shadows on, the engine's projected actor shadows from point lights are
  switched off, so an actor casts one shadow per light, as the sun cascades already do outdoors.
- Filtering: PCF on every preset, and on Ultra a softer edge that widens with the distance to the caster (PCSS), reusing
  the sun shadows' filter code.
- Settings: quality / budget (0 = off), softness and an atlas debug view, live in the overlay and persisted; the main
  setting as a row in the Video menu. Off renders the original image and records no atlas passes.

Verify in game (ultrawide window):
- **Vilverin**, first hall with wall torches: pillars and the player cast shadows on the walls and floor away from
  each torch; walking past a torch, the shadow of the player turns with it and there is only one.
- **City Isle at 22:00** (Save 9): lanterns cast shadows of posts, crates and NPCs on the pier; the moonlit side is
  unchanged.
- **A campfire at night** (a bandit camp): the logs and the bandits cast shadows around the fire.
- **Holding a torch** in a dark cave: the shadows move with the player's torch without crawling or acne.
- **Noon at City Isle**: no visible change from the build before.
- With the setting at 0 the image matches a build without this change, including the original actor shadows.
- Cost in one smoke run at City Isle (22:00, High): within about 1–3 ms [estimate from the research]; measured properly
  in measure-render-costs.

## Capabilities

### New Capabilities

- `point-light-shadows`: shadows cast by point lights (torches, lanterns, fires, the player's torch) onto lit surfaces,
  with a budget per preset, caching and fading.

### Modified Capabilities

- `sun-shadows`: the "No double shadows" requirement keeps the original actor shadows in interiors; with point-light
  shadows on, actors cast into the point-light atlas instead and the original projected actor shadows are off.

## Impact

- Engine: light selection and priority per frame (ShadowSceneNode, ShadowSceneLight), cube shadow cameras per light
  (BSCubeMapCamera, the disabled cube shadow map code in ShadowSceneLight.cpp), the per-pass light slots
  (BSShaderLightingProperty light constants), and switching off the projected actor shadows while the atlas is on.
- RHI: the shadow atlas, its depth passes and cache, a comparison sampler slot, the per-draw atlas indices, and the
  receivers in the replacement shaders (SLS exterior and interior lighting, the terrain's point-light pass
  `landlighting.p`) in VkReplacement.cpp.
- Settings in Main.cpp, the overlay and the Video menu.
- Depends on add-replacement-shaders, extend-replacement-shaders and add-sun-shadows (all archived); tuned together
  with add-sky-ambient and add-volumetric-lighting, whose froxel volume could later take the point-light shadows too.
- Cross-platform (`docs/rendering-research/14-cross-platform-review.md`, sections 14.3 to 14.5, on branch
  `claude/gifted-joliot-854174` until merged): the atlas is depth only with no colour target, in an explicit `D16_UNORM`
  or `D32_SFLOAT` format without stencil, checked at startup for filtered comparison, in one allocation; receivers
  skip the lookup where the light adds nothing (outside its radius, N·L ≤ 0); the budget and presets are measured on
  at least one desktop GPU as well as the Mac. The review recommends doing reduce-lighting-cost tasks 3.1 and 3.2 first.
