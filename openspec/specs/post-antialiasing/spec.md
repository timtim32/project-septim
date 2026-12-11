# post-antialiasing Specification

## Purpose
Smooths aliased geometry edges of the rendered world without multisampling, before the interface is drawn.

## Requirements

### Requirement: Edges are smoothed
With post AA on, the renderer SHALL reduce stair-stepping on high-contrast geometry edges of the world image.

#### Scenario: Fence against the sky
- **WHEN** post AA is FXAA or SMAA and the camera looks at thin geometry against the sky
- **THEN** the edges show intermediate shades instead of hard steps

### Requirement: Interface stays sharp
Post AA SHALL run before the interface is drawn, so menu and HUD text are not filtered.

#### Scenario: HUD text
- **WHEN** post AA is on
- **THEN** the compass, health bars and subtitles are pixel-identical to post AA off

### Requirement: Compatible with depth effects
Post AA SHALL work with MSAA off, so depth-based effects such as ambient occlusion keep running.

#### Scenario: AO and AA together
- **WHEN** iMultiSample is 0, post AA is SMAA and ambient occlusion is on
- **THEN** both effects are visible and the AO status reads running

### Requirement: Selectable mode
`iPostAA:Display` SHALL select off, FXAA or SMAA, changeable live from the Video menu and the overlay, with no GPU work when off.

#### Scenario: Switching live
- **WHEN** the mode is changed in the overlay
- **THEN** the next frame uses the new mode
