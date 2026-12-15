# Proposal

## Why

Auto focus (depth of field mode 3, from add-depth-of-field) works as designed but does not feel human or playable in
normal play. Its blur depends only on distance divided by the focus distance, so it looks the same at 2 m and at 300 m
(a miniature, tilt-shift look): with the user's tested values, looking at a hill blurs everything nearer than about
58% of the hill's distance. A real eye blurs by pupil size times the difference in 1/distance, so at most distances
almost nothing blurs. The focus also follows a tiny centre area with no tolerance, so grass and edges make it pump, and
DoF that does not follow the player's actual gaze is not preferred over no DoF at all (Hillaire et al. 2008). Decisions
come from the explore session of 2026-12-15 (notes: side-session note dof-human-auto-focus-explore.md).

## What Changes

- **Eye blur model for mode 3**: the blur follows aperture x |1/z - 1/focus| (diopters), like a real eye. A new
  setting, eye aperture, sets it relative to a 4 mm pupil (default x3); strength stays the cap on the largest blur.
  Looking far, only things within a few metres soften; looking at something near, the distance softens.
- **Focus target priority**: dialogue or barter partner (unchanged), then what the crosshair can activate (the
  game's activation pick point), then a wider centre-weighted area of the screen, robust in diopters.
- **Eye-like focus movement**: depth changes inside a deadband (the eye's depth of focus, narrowed by the aperture
  factor) are ignored; a new depth must hold for a short dwell before the focus moves; it then eases, a little faster
  from near to far than from far to near.
- **Motion**: while the camera turns fast the focus is held, and while turning fast or moving at running speed the
  blur fades toward none; it returns once the camera settles.
- **BREAKING (look)**: this replaces today's mode 3 look; no separate mode keeps it. The dialogue focus keeps mode
  2's look (only the background behind the speaker blurs).
- **BREAKING (modes)**, after the user's test of the eye model (2026-12-15): auto focus becomes the only mode. Modes
  1 (distant blur), 2 (distant + dialogue) and 4 (dialogue only, the former default) are removed; iDOF is 0 off,
  anything else on, and on by default. The focus distance setting goes (the sky is far away, as an eye relaxes);
  the transition setting becomes the dialogue blur range. The Video menu row offers Off, Subtle and Strong (eye
  aperture 300% and 600%).

Verify in game (Save 9, City Isle, mode 3): look at the distant hills: the bridge and ruins stay sharp (today they
blur), only the ground within a few metres softens. Walk up to a wall or door within about 1.5 m and look at it: the
distance behind softens. Sweep the crosshair slowly across grass and the bridge's edges: the focus does not pump
(logged focus value). Turn quickly: the blur fades and returns when the camera settles. Talk to a merchant in the
Market District: the scene looks as in mode 2. The weapon stays sharp throughout.

## Capabilities

### New Capabilities

(none)

### Modified Capabilities

- `depth-of-field`: the auto focus, dialogue focus and settings requirements change (eye blur model, focus target
  priority, deadband and dwell, motion hold and fade, one mode); distant blur and dialogue-only-by-default are
  removed. This capability is introduced by
  add-depth-of-field, which must be archived before this change.

## Impact

- Shaders: `src/RHI/Vulkan/shaders/post/dof_common.glsl` (mode 3 CoC), `dof_focus.glsl` (wider area, deadband, dwell,
  asymmetric ease, hold; focus state grows from R32F to RGBA32F), `dof_composite.glsl` (debug view).
- `src/RHI/Vulkan/VkPost.cpp` (DofPass push constants and the focus state image), `src/RHI/RHI.h`
  (PostProcessParams fields).
- `src/Oblivion/Misc/Main.cpp`: UpdateDofFocus (crosshair target depth from InterfaceManager's activation pick,
  camera turn and move speed, fade), new settings iDOFAperture and iDOFDialogueRange, overlay rows, modes 1, 2 and 4
  removed; `src/Oblivion/Interface/Menus/VideoMenu.cpp` (Off / Subtle / Strong); README and the settings comment
  block.
- Depends on add-depth-of-field (branch claude/add-depth-of-field-3b50a2, not archived yet).
- Cost: expected near zero (estimate); measured once in the smoke run.
