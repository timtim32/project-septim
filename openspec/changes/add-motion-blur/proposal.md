# Proposal

## Why

Fast camera turns at low frame rates look choppy. Subtle camera motion blur smooths them, as many modern games do; it must be optional because many players dislike it.

## What Changes

- Camera motion blur in the post stage: per-pixel screen velocity from the depth pyramid and the previous frame's view-projection in FrameParams, blurred along that velocity; first-person pixels excluded.
- `iMotionBlur:Display` strength (0 = off, the default) and sample count in the overlay.

Verify in game: turn the camera quickly while standing still in the Imperial City: the scene blurs along the turn proportional to the speed; the weapon and HUD stay sharp; standing still gives no blur; with 0 nothing changes.

## Capabilities

### New Capabilities

- `motion-blur`: blur along the screen motion caused by camera movement.

### Modified Capabilities

(none)

## Impact

- src/RHI (velocity and blur passes), Main.cpp settings.
- Depends on add-post-antialiasing (post stage) and add-frame-params-and-depth-pyramid (world depth, current and previous view-projection); the first-person mask as in add-depth-of-field.
- Low priority after the research (docs/rendering-research/13-prioritised-recommendations.md): conventional post-processing, off by default.
