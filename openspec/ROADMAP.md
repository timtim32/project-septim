# Roadmap of the open changes

Status on 2026-12-15. `openspec list` shows the progress of each change.

The aim: Claude finishes every open change and archives it without the user. Every check that needs the user's
own eyes, hands or hardware moves to one last change, **review-with-user**, which the user and Claude go through
together at the end.

## How Claude checks without the user

The old tasks ended with "an in-game check on the ultrawide window by the user". In every change that check is now
split in two:

- **Agent check on the ultrawide window** (in the change itself). Claude does this check alone:
  - It starts one short `vibctl` run from the user's ini. That gives the 3440×1378 window, 60 fps cap and sound off.
  - It reaches each spot with `coc`, `mark`, `cam` and `focus`.
  - It sets the hour and weather with `console "set GameHour to N"` and `console "fw <weather>"`.
  - It holds the world with `freeze world`.
  - It checks with numbers first (see the memory rule "data-first checks"):
    - `ab` for on/off differences and costs;
    - `region`, `line` and `pick` for brightness, shadows and the draw behind a pixel;
    - `state` and `events` for settings, fps and errors.
  - Shots (`vibctl shot`) only where the numbers cannot tell, for example banding or the look of a soft edge. Claude
    looks at the shots itself.
  - Each check is written as a check file in `toolchain/tools/checks/<change>.chk`, so it can run again.
  - The evidence (shots, `ab` composites, numbers) goes to `build/macos/review/<change>/`. It stays outside git, and
    review-with-user shows it to the user.
- **User check**: what Claude cannot judge or do alone. It is listed in review-with-user, with the spot, the hour and
  the evidence Claude already gathered.

A change is archived once its own tasks are done, the agent check included. What the user finds in
review-with-user becomes a fix or a new change. It does not reopen an archived change.

## Order

Each step: finish the open tasks, build (`ninja -C build/macos`), run the check file, archive the change and sync
its specs (`openspec archive`).

| # | Change | Left to do | Why here |
|---|---|---|---|
| 1 | add-live-control-channel | input commands for self-tests (`vibctl key`, `pad`, `click`); a Windows syntax check; the dry run of the status-line walk-through | the other agent checks use these tools; the video menu and the report hotkey need input |
| 2 | add-sky-ambient | agent check: dawn, noon, dusk, night, rain, Oblivion plane, Vilverin | must be archived before reduce-lighting-cost (its capability comes from here) |
| 3 | reduce-lighting-cost | 3.3 fewer PCSS taps on Ultra; agent check of noon and dusk with fps | works on the sky ambient and sun shadow receivers |
| 4 | add-point-light-shadows | 3.4 projected actor shadows off; 5.2 smoke run; agent check: Vilverin, City Isle at night, campfire, torch in a cave | replace-lighting-shader-families builds on it |
| 5 | replace-lighting-shader-families | agent check: Market District at noon, NPCs in shadow, Elven Gardens, Anvil alcove, Vilverin at night | after point-light shadows |
| 6 | add-volumetric-lighting | agent check: forest morning, Lake Rumare dawn, noon, rain, night, Oblivion plane, Vilverin, quality 0 | independent; before sun shafts, which it switches off |
| 7 | add-sun-shafts | agent check: forest morning facing and turning away from the sun, night, interior | after volumetric (the hand-over is checked from both sides) |
| 7b | add-ui-control | `vibctl ui open/list/find/click/close`: menus by tile instead of pixels (added at the user's request after clicks missed) | step 1 |
| 8 | modernize-video-menu | 3.3 tab switching (checked with `vibctl ui`, by text and by mouse); agent check of the menu, also at UI Scale 150 % in 16:9 | needs the input commands of step 1 |
| 9 | add-caster-inspector | done, archived 2026-12-16 (caster-inspector.chk) | uses `pick` and `refs`, which are in; issue reports use its answers |
| 10 | add-issue-report-bundle | done, archived 2026-12-16 (issue-report.chk) | after the caster inspector, so the bundle holds its answers |
| 11 | measure-render-costs | done, archived 2026-12-16 (appendix C, cost-masks.chk) | measures every effect above, so it comes after them |
| 12 | **review-with-user** | the user checks of all changes above, together | the only step that needs the user |

Steps 2–7 touch different files, apart from the shared receiver code in steps 3–5. Run them in this order and do
not run them at the same time. Every run uses the same game folder and My Games folder (see the memory rule
"worktree game build"), so game runs never overlap.

## What stays with the user (review-with-user)

- **The look of each effect** on the ultrawide window, at the spots from the agent checks. Claude shows the
  evidence first, and the user judges the image: sky ambient, the lighting cost changes, point-light shadows, the
  shader families, volumetric lighting, sun shafts.
- **The video menu by hand**: mouse, keyboard and a real gamepad, and the feel of the confirmation strip.
- **Live control with the user watching**: `--attach user` on the user's own running game, `focus` and a live
  shader edit. The user confirms they could follow the status line.
- **The user's own marks**:
  - which Market District mark is the outer wall without a shadow (for the caster inspector);
  - an issue report made by the user's own Shift+F10 press while playing.
- **Hardware Claude cannot switch**: a cost run on battery power (measure-render-costs marks it not representative),
  and a Windows run of live control when a Windows machine is at hand.

## After the roadmap

docs/rendering-research/ is still waiting for the user's review (sections 01–10). The next rendering changes
(probe-based screen-space GI, among others) are proposed after that review, not in this roadmap.
