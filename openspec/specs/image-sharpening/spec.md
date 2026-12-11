# image-sharpening Specification

## Purpose
Sharpens the rendered world image adaptively so detail lost to low texture resolution and anti-aliasing returns.

## Requirements

### Requirement: Adaptive sharpening
With strength above 0 the renderer SHALL sharpen the world image more in low-contrast areas than at existing high-contrast edges, so edges do not ring.

#### Scenario: Stone wall
- **WHEN** strength is 100 and the camera looks at a stone wall
- **THEN** the texture shows more local contrast and no halo appears along the wall's silhouette against the sky

### Requirement: Off by strength
Strength 0 SHALL disable the pass with no GPU work; the setting SHALL be live in the overlay and the Video menu and persist in the ini.

#### Scenario: Turning it off
- **WHEN** strength is set to 0
- **THEN** the image equals the image without the sharpening pass

### Requirement: After anti-aliasing
Sharpening SHALL run after post AA so it does not sharpen aliasing back in.

#### Scenario: Both on
- **WHEN** post AA and sharpening are on
- **THEN** edges stay smooth while textures look sharper
