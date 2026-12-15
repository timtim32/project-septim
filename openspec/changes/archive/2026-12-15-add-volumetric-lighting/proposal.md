# Proposal

## Why

Light shafts through forest canopies, sunlit morning haze and torch-lit dungeon air are among the most wanted
Oblivion effects, but the screen-space sun shafts (add-sun-shafts) only work when the sun is on screen and cannot tell
which air is in shadow. The research (docs/rendering-research/04-technique-research.md, A3) finds froxel volumetric
lighting feasible on this Mac: it is compute only, needs none of the features MoltenVK or KosmicKrisp lack, and costs an
estimated 0.5–1.5 ms. With the sun cascades of add-sun-shadows, the volume knows where sunlight is blocked, which
gives real shafts from any viewing direction.

## What Changes

- A camera-aligned froxel volume (High 128×72×48, Ultra 160×90×64, scaled by a quality setting) filled in compute
  each frame: participating media density from the height fog model and the weather, sunlight in-scattering sampled
  through the sun cascades with a phase function, ambient in-scattering from the sky ambient, and at Ultra the nearest
  point lights (unshadowed until point-light shadows exist).
- Temporal reprojection with jittered slices against banding, front-to-back integration into an in-scattering and
  transmittance volume, and application to world pixels at the height fog's point (before HDR, so bloom and
  tonemapping treat it as light).
- Palette lock as in add-height-fog: the medium's colour comes from the weather's fog colour, scattered sunlight takes
  the sun colour, and the weather's fog-far distance stays the point where everything is fogged.
- Height fog's analytic pass is replaced by the volume when volumetric lighting is on; sun shafts stay the option for
  lower presets and switch off when the volume is on.
- Settings: quality (0 = off), density, scattering strength, sun anisotropy, local light strength, and a debug view.

Verify in game: in the Great Forest on a clear morning, shafts of light run between the trees also when the sun is
behind or beside the camera; at Lake Rumare at dawn the mist over the water glows on the sun side; in Vilverin a
torch has a faint halo in the air (Ultra); with quality 0 the image equals the image without this change; the
benchmark suite shows the pass within 1.5 ms on Ultra at native.

## Capabilities

### New Capabilities

- `volumetric-lighting`: light scattered in the air, shadowed by the world, coloured by the weather.

### Modified Capabilities

(none)

## Impact

- src/RHI (froxel volume passes, compute, 3D images in dedicated allocations), Main.cpp settings, overlay and Video menu.
- Depends on add-frame-params-and-depth-pyramid, add-sun-shadows (cascades), add-height-fog (density model and palette
  lock) and add-sky-ambient (ambient in-scattering); measured with add-benchmark-suite.
