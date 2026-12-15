# Tasks

Checks are one short smoke run each (City Isle, Save 9, 60 fps cap, sound off, settings switched by harness console
commands within the run; `coc Vilverin` within the same run for the interior). Prerequisite done first in this
branch: reduce-lighting-cost 3.1 and 3.2 (filter skip and gather early out in the sun receivers).

## 1. Receivers that light with point lights

- [x] 1.1 Register SLS2009 (ADTS LIGHTS=2) as an SLS entry with `POINT_LIGHT`; verify its interface (samplers 0x23, 8 constants) is accepted (no "interface differs" log) and comparison mode shows 0.000000 for it in Vilverin
- [x] 1.2 Add a class source for ADTS SPECULAR LIGHTS=2 (SLS2021: sun and one point light, each with specular) that keeps the translation's expression shape; verify comparison mode 0.000000 in Vilverin
- [x] 1.3 Add a class source for AD LIGHTS=3 (SLS2031: sun and two points, no texture); verify comparison mode 0.000000 in Vilverin
- [x] 1.4 Document the new entries in the registry comment and in design.md (survey table, comparison results)

## 2. Atlas and RHI

- [x] 2.1 Atlas image owned by the backend: format pick (D16, D32F fallback, filter-linear check, off with a log line), one allocation per preset size, freed at quality 0; verify the log line on the Mac and that quality 0 creates nothing
- [x] 2.2 `BeginPointShadowFace` / `EndPointShadowFace` (rhi::Device virtuals with no-op defaults, front-end Emit, W_ methods): depth-only rendering into the face rect, viewport and scissor overridden, the engine's clear limited to the face, bound-state caches reset after; verify with the build and the debug view that faces fill
- [x] 2.3 `SetPointShadows(params)` and `SetPointShadowSlot(slot, row)`: the PointShadow block (binding 53, written per frame and viewport), the per-draw rows as a 16-byte fragment push constant (pipeline layout range, re-pushed after custom passes), the atlas in s13 (comparison) and s14 (plain) for receivers flagged `pointShadow`; verify that the push descriptor count stays within the device limit (log) and that receivers compile
- [x] 2.4 Receiver GLSL `kPointShadowPS`: prepare in uniform control flow, `psh_visibility_for(term, slot)` with the skip rule, face pick, normal offset and texel bias, PCF with the gather early out, PCSS on Ultra, strength mix, debug tint; wired into SLS `POINT_LIGHT`, the SLS2021 and SLS2031 sources and landlighting (each light its own slot); verify comparison mode with quality 0 stays 0.000000 for every entry
- [x] 2.5 Receivers for the extra point lights' pass (DiffusePt LIGHTS=2/3, SLS2035/2036, `kDiffusePtPS`); verify in the Anvil castle candle alcove that the hall light no longer reaches through the arch when another light comes into view

## 3. Engine: selection, faces, actor shadows

- [x] 3.1 Light selection per frame: candidates, influence, in-view first, the player's torch first, hysteresis 1.5 (first 1.25), fades of 0.6 s (first 0.3 s), out-of-view lights at half rank, outdoor outshine factor; the set and rows exposed for `SetLight1x2x`; verify with the status line (rows, weights) in the smoke run
- [x] 3.2 Face rendering: six perspective faces per light with the cascades' render state, the player's body hidden for the player's torch, caching (moving lights and actors in range every frame, others every 8 frames staggered), per-face matrices kept for the receivers; verify casters and ms in the status line and the log
- [x] 3.3 Per-draw rows: `SetLight1x2x` and `ResetLightSlots` call `SetPointShadowSlot`; verify in Vilverin with the debug tint that each torch's shadow falls on its own light
- [x] 3.4 Projected actor shadows off while the feature is on (actor shadow count 0, indoors and outdoors); quality 0 restores them; verify in the log and in Vilverin that the player casts one shadow

  Verified (2026-12-15, point-light-shadows.chk): the code was already in (iMax 0 while PointShadowsEnabled, with a
  log line on each change). The log's last line on it reads "the atlas replaces the projected actor shadows" at High
  and "original projected actor shadows" after quality 0. With the frustum shadow count 0 no projected player shadow
  is drawn next to the atlas one.

## 4. Settings and docs

- [x] 4.1 Ini settings, overlay section with status line, Video menu row (Point-Light Shadows: Off, Medium, High, Ultra); verify live switching in the smoke run
- [x] 4.2 README.md setting docs and research/notes as needed; verify the README lists the new settings
- [x] 4.3 Light log (`iLightDebugLog`, F10): point light table, cull flips against an own frustum test, crosshair probe, receiver audit per pixel shader; verify that the log alone shows the alcove's cause

## 5. Verification

- [x] 5.1 Build on the Mac with no warnings in the changed files
- [x] 5.2 Smoke run: City Isle 22:00 with quality High (lanterns, pier), noon (no visible change), quality 0 (original image, actor shadows back); then `coc Vilverin` (first hall: pillars and player shadows, one player shadow); record shots, status lines and a basic cost (scene and other buckets, machine state) in design.md
- [x] 5.3 Comparison mode with quality 0 and all features off: every line max diff 0.000000
- [x] 5.4 Agent check on the ultrawide window, written as `toolchain/tools/checks/point-light-shadows.chk`: Vilverin's
  first hall, City Isle at 22:00, a campfire (a camp found with `refs --all` near a road, or the Imperial City
  sewer-side camp), and the player holding a torch in a cave (`player.equipitem` a torch). Per spot: `ab` with
  quality 0 against High gives a darker region on the side away from the light and none on the lit side; `pick` on a
  shadowed pixel names a receiver with the light's slot; the player casts one shadow (`region` along the floor behind
  the player, one dark band). Shots of each spot in `build/macos/review/add-point-light-shadows/`. The look on the
  ultrawide window by the user moved to review-with-user.

  5.2 and 5.4 verified (2026-12-15) by point-light-shadows.chk in one profiled run: see design.md "Agent check".
  Campfire: no camp cell is reached from Save 9 in a short run, so the campfire light DExteriorCampFire300 (0000855D)
  is placed at the player at City Isle; the cave is Fallen Rock Cave with a torch (0002CF9F) added and equipped.

## Workflow follow-up

- measure-render-costs: the budget and presets on a desktop GPU (cross-platform review X7).
- A later task: shadow the additive point specular (SLS2041) if highlights show in shadow.
- A new change: own GLSL sources per original shader family (parallax, skin, hair, SpeedTree, the remaining SLS
  permutations) so every lit permutation takes the sun cascades and the point-light shadows; the receiver audit
  (Market District, 2026-12-14) lists PAR2000, SLS2037, SKIN2000, SLS2015, PAR2023/2008, STLEAF2000/2001, SLS2002/2016
  and SLS2045 without the sun cascades, and SLS2041, SLS2032, SKIN2002/2006/2008, SLS2010 and PAR2004/2025 without the
  point-light shadows.
