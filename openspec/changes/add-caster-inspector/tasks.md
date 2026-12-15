# Tasks

Checks are one short run each with `vibctl` (60 fps cap, sound off): Save 9 for City Isle, `coc Vilverin` within the
run, and the Market District marks.

## 1. Scene fields

- [ ] 1.1 `ref` and `refs --all` report model path, world bounds, LOD/VWD flag and parent root; `ref crosshair` and
  `ref pick X Y` resolve the reference behind the pixel through the probe draw table. Verify at City Isle: `ref pick`
  on a building and `pick` on the same pixel name the same reference; `refs --all` in the Market District lists the
  wall pieces with their models.

## 2. Caster record

- [ ] 2.1 `CasterRecord`: armed for one frame by a request, appended to by the cascade collection with the reason per
  rejected reference (excluded root, redraw schedule with last-drawn frame, bounds/`fBack`, frustum, alpha test, and
  "culled before collection"). Verify: an `ab` with and without an armed record gives identical images.
- [ ] 2.2 The same for the point-light faces (slot not assigned, out of range, face frustum). Verify in Vilverin: a
  wall beside the shadowed torch reports "drawn" in its slot, an object beyond the radius "light out of range".
- [ ] 2.3 `vibctl casters REF|crosshair|pick X Y` and `--dump FILE`, with compact formatter and `--json`; fields usable
  in `expect`. Verify at City Isle 13:00: a tree with a visible shadow reports "drawn" in its cascade, sky and water
  report "excluded root", and the dump lists the tree under the same cascade.

## 3. Overlay

- [ ] 3.1 F10 light/shadow section: the answer for the crosshair reference, refreshed twice a second while open.
  Verify: the section shows the same answer as `casters crosshair` (shot of the panel).

## 4. Finish

- [ ] 4.1 Build with `ninja -C build/macos`, and with `VIBLIVION_DEV_TOOLS=OFF` (no caster code in that binary).
- [ ] 4.2 Agent check on the ultrawide window, written as `toolchain/tools/checks/caster-inspector.chk`: at the marks
  ICMarketDistrict-130024 and ICMarketDistrict-145432, find the outer wall (`refs --all`, `ref pick`) and record
  `casters` for it per cascade in design.md, with the reason if it is not drawn. Shots in
  `build/macos/review/add-caster-inspector/`. Which mark is the user's wall moves to review-with-user.
- [ ] 4.3 README "Live control": `casters`, `--dump` and the new `ref` fields, with examples. Verify: they run as
  written.
