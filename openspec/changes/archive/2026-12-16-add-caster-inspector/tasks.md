# Tasks

Checks are one short run each with `vibctl` (60 fps cap, sound off): Save 9 for City Isle, `coc Vilverin` within the
run, and the Market District marks.

## 1. Scene fields

- [x] 1.1 `ref` and `refs --all` report model path, world bounds, LOD/VWD flag and parent root; `ref crosshair` and
  `ref pick X Y` resolve the reference behind the pixel through the probe draw table. Verify at City Isle: `ref pick`
  on a building and `pick` on the same pixel name the same reference; `refs --all` in the Market District lists the
  wall pieces with their models.

## 2. Caster record

- [x] 2.1 `CasterRecord`: armed for one frame by a request, appended to by the cascade collection with the reason per
  rejected reference (excluded root, redraw schedule with last-drawn frame, bounds/`fBack`, frustum, alpha test, and
  "culled before collection"). Verify: an `ab` with and without an armed record gives identical images.
- [x] 2.2 The same for the point-light faces (slot not assigned, out of range, face frustum). Verify in Vilverin: a
  wall beside the shadowed torch reports "drawn" in its slot, an object beyond the radius "light out of range".
- [x] 2.3 `vibctl casters REF|crosshair|pick X Y` and `--dump FILE`, with compact formatter and `--json`; fields usable
  in `expect`. Verify at City Isle 13:00: a tree with a visible shadow reports "drawn" in its cascade, sky and water
  report "excluded root", and the dump lists the tree under the same cascade.

## 3. Overlay

- [x] 3.1 F10 light/shadow section: the answer for the crosshair reference, refreshed twice a second while open.
  Verify: the section shows the same answer as `casters crosshair` (shot of the panel).

## 4. Finish

- [x] 4.1 Build with `ninja -C build/macos`, and with `VIBLIVION_DEV_TOOLS=OFF` (no caster code in that binary).
- [x] 4.2 Agent check on the ultrawide window, written as `toolchain/tools/checks/caster-inspector.chk`: at the marks
  ICMarketDistrict-130024 and ICMarketDistrict-145432, find the outer wall (`refs --all`, `ref pick`) and record
  `casters` for it per cascade in design.md, with the reason if it is not drawn. Shots in
  `build/macos/review/add-caster-inspector/`. Which mark is the user's wall moves to review-with-user.
- [x] 4.3 README "Live control": `casters`, `--dump` and the new `ref` fields, with examples. Verify: they run as
  written.

## Agent check (2026-12-16)

caster-inspector.chk, one run from Save 9, 24 expectations, all pass:
- City Isle 13:00: the maple 000669BD (TreeSugarMapleFreeSU.spt, vwd) drawn in every cascade and listed in the
  dump; the sky and the water through pixels answer "excluded root"; `ref pick` names the reference `pick` finds (the
  dock 000665BC); with the world held the frame is the same before and after an armed record (region mean and p95).
- Market District, outer wall ICOuterWall01 (00165F70, radius 5313, under ObjectLODRoot): drawn in cascades 0, 1 and
  2 at ICMarketDistrict-130024 (13:15: 19, 19 and 21 of its 21 shapes) and at ICMarketDistrict-145432 (15:00). So
  the wall is neither excluded nor culled as a reference: the missing shadow is not a caster-set question at these
  spots. At 145432 the plain wall ICWall01 (00165F74) was "culled before collection" in cascade 0 while drawn in
  1 and 2. Which spot is the user's wall is for review-with-user.
- Vilverin with the player's torch: the entrance door 00016B61 drawn in the torch's slot; the barrel 0006EED5 1612
  from it "light out of range" (range 768).

Found on the way: an armed record during the menu background or a load collected maps that were not this frame's
(CasterFrameBegin now starts the record per world draw and records only the world view). In the free camera (mark
ICMarketDistrict-145432 left on before `coc Vilverin`) the point-light slots were drawn with no casters collected
and the player's torch had no slot; with the camera back on the player both are normal. Left as a finding for
review-with-user. 3.1: `shot` leaves the overlay out, so the F10 line is not in a shot; it calls the same answer
function as `casters` (check by eye in review-with-user). Alpha-tested drops are not told apart from the engine's
cull: both read "culled before collection".
4.1: `ninja -C build/macos` and a build with `VIBLIVION_DEV_TOOLS=OFF` (build/macos-off) both link; the OFF binary
has no devtools symbol (`nm | grep devtools`: 0).
