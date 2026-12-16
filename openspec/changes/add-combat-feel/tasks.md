# Tasks

The prototype code is in the working tree (see design.md Context). Each task reworks or keeps that code; "verify"
uses one short `vibctl` run from Save 9 in the Arena pit (`player.PositionCell 314.6 344.2 -14 135 ICArena`), 60 fps
cap, sound off, with `vibctl events --type combat` for the numbers. Runs never overlap with the user's game.

## 1. Feel module, settings and events

- [ ] 1.1 Keep `GameFeel.{h,cpp}` as the one feel module with all `[GameFeel]` settings at the tuned defaults (spec
  "Every value tunable live"), listed in `src/Oblivion.vcproj`; verify `ninja -C build/macos` builds and `vibctl get
  GameFeel:<name>` returns each default in a run whose ini has no `[GameFeel]` section.
- [ ] 1.2 Enforce the limits where values are read: blend-in at least 12 ms, knockdown threshold at least 1, knockdown
  off by force 0; slider ranges to match. Verify in a run: `set GameFeel:iGFAttackBlendMs 0` then a swing logs a
  whole attack (phase events Start → Hit → End, no half-mixed sequence), and threshold 0 in the ini acts as 1.
- [ ] 1.3 Replace the `GameFeelAccess` friend struct with public accessors (frame counter, world root) and drop the
  `friend` line from `Main.h`; verify the build and that the camera shake still runs (feel events after a hit).
- [ ] 1.4 Keep the *Feel* tab between *Water & sky* and *Debug* with its sections Pack, Attack timing, Impact, Magic,
  Movement and every slider; verify with `vibctl ui`/overlay row list that all rows are present in that order.
- [ ] 1.5 Keep the `combat` event type (DevTools) and its events; verify `vibctl events --type combat` after a cast
  lists cast-press, cast-start, cast-release, proj-launch, proj-hit, effect-start in that order (spec live-control).
- [ ] 1.6 README: the *Feel* tab in the overlay section, every `[GameFeel]` setting with its default, range and
  meaning, how to reset one (delete the ini line), and `combat` in the events type list; verify each setting name in
  the README exists in `GameFeel.cpp` (a grep over both).

## 2. Melee timing and impact

- [ ] 2.1 Keep the attack phase speed, blend and power-attack replace hooks (Animation.cpp, PlayerCharacter.cpp);
  verify press → impact with an iron longsword is about 370 ms on and about 470 ms off.
- [ ] 2.2 Move hit-stop timing from `steady_clock` to game time (design decision 3); verify a hit's stop lasts 46 ms
  of game time in the events, and with a menu opened mid-stop (`vibctl ui open`) the stop ends after its remaining
  time once the menu closes.
- [ ] 2.3 Keep the flinch, knockback time and melee camera shake/FOV punch; verify after a hit the events show
  `react flinch` with force ≥ 20, `react knockback` with 0.2 s, and `feel hitstop`.

## 3. Spell timing

- [ ] 3.1 Keep the cast group speed and blend (groups 0x22-0x27); verify press → release about 330 ms on and 630 ms
  off for a target spell, and about 235 ms on for a touch spell.
- [ ] 3.2 Keep the cast buffer (player); verify a second cast key press 0.75 s after the first logs `feel cast-buffer
  fired` and a second cast-start right after the first cast ends, and a press made earlier than the buffer time
  starts nothing.
- [ ] 3.3 Keep the release kick (player only); verify an NPC's cast leaves the player's camera trauma at 0 (a state or
  feel event) and the player's release raises it.

## 4. Spell flight

- [ ] 4.1 Store the previous speed factor on `MagicProjectile` (unsaved member, recomputed from the age after load)
  and remove the 64-entry table (design decision 4); verify flight times over ~1420 units: ball about 450 ms, bolt
  about 200 ms, fog about 480 ms.
- [ ] 4.2 Make the kept-velocity scaling a `MagicProjectile` member used by ball, bolt and fog (design decision 5);
  verify aimed at 25° up and 12° down, each kind's launch-to-impact line is within 1° of the aim with the pack on and
  off.
- [ ] 4.3 Verify a save and load with a fog projectile in flight continues on its curve (no jump in the next frames'
  speed in a `proj-*` trace) and leaves no error in the events.

## 5. Spell impact

- [ ] 5.1 Make the spell reaction an `Actor` member (design decision 2) called from the ball, bolt and fog collide and
  the touch branch; verify Flare on a combatant logs `feel spell-hit` with hit-stop 60 ms and a flinch.
- [ ] 5.2 Keep the NPC-only knockdown; verify Flash Bolt (magnitude 20) logs `react knockdown` with `ragdoll=1
  knocked=1` and `GetKnockedState` on the combatant reads non-zero right after, and a magnitude 30 spell cast by an
  NPC at the player logs no knockdown for the player.
- [ ] 5.3 Keep the player camera shake on spell hits; verify a feel event for the player hit with a shake that grows
  with magnitude.

## 6. Movement

- [ ] 6.1 Keep head bob, strafe roll and landing dip in the first-person camera and the velocity smoothing in
  `HighProcess::Move`; verify with `feel ramp` events: speed-up to target within about 0.1 s, slow-down about 0.3 s,
  maximum bob about 0.9 units walking and 1.9 running, roll present while strafing, none in third person.

## 7. Integration and agent check

- [ ] 7.1 Lint the changed files with `toolchain/tools/lint.py` (install clang-format 18 if missing) and fix what it
  reports; verify it exits clean.
- [ ] 7.2 Write `toolchain/tools/checks/combat-feel.chk` (plus a small events helper if the check language cannot
  compute durations): one short run, Save 9 to the Arena, pack off then on, melee swing, Flare, Flash Bolt, aim up
  and down, the cast buffer, a walk and strafe; expectations on the numbers of groups 2-6. Verify `vibctl check
  toolchain/tools/checks/combat-feel.chk` passes on the ultrawide window, evidence (events dump, numbers) in
  `build/macos/review/add-combat-feel/`.
- [ ] 7.3 One shot of the knockdown in third person for the review (numbers cannot show the look), saved with the
  evidence; look at it and note what it shows.
- [ ] 7.4 Add a review-with-user item: the user plays an Arena fight with the pack on and off and judges melee, magic
  and movement feel, with the evidence of 7.2 and 7.3; verify the item is in `openspec/changes/review-with-user/tasks.md`.
- [ ] 7.5 Update `docs/combat-feel-research.md` with the final measurements of 7.2 and a pointer to this change; verify
  the numbers match the check output.

## Workflow follow-up

- Archive the change and sync its specs (`openspec archive add-combat-feel`) once all tasks are done.
- A later change fine-tunes the values and locks them for a release without the F10 overlay.
