# Design

## Context

The prototype is in the working tree of branch `claude/oblivion-combat-feel-1df1e9`, uncommitted:
- `src/Oblivion/Misc/GameFeel.{h,cpp}`, ~500 lines.
- Hooks in the animation, actor, player, process, caster and projectile code.
- The research and measurements in `docs/combat-feel-research.md` (sections 6-9).

It works and is tuned. The proposal explains why it is being made proper. This design covers what changes between the
prototype and the proper version, and the engine facts the code depends on.

Engine facts found while building the prototype:
- **Animation time.** Attack groups 0x11-0x1A are already scaled by the actor's attack speed in `Animation::Update`;
  cast groups 0x22-0x27 are not.
- **Blend-in.** `StartGroup` with a blend under 0.01 s takes the `Activate` path, which does not clear the previous
  sequence. The result is half-mixed animations (seen when the blend slider was at 0).
- **Projectile velocity.** The character controller's projectile state keeps the previous frame's velocity:
  - The vertical part is always kept.
  - For fog projectiles (no gain), the horizontal part is kept too.
  - Only ball and bolt projectiles renew the horizontal part from the move.

  A speed change that touches only the move bends the flight.
- **Knockdown.** `KnockExplosion` ragdolls an actor and pushes it away from a source point. With the source just
  behind the contact point along the flight, the push acts where the spell struck.
- **Settings persistence.** The overlay saves `[GameFeel]` values to the shared Oblivion.ini on exit. A saved value
  overrides the code default. This is how a slider at 0 silently disabled knockdown.

## Goals / Non-Goals

**Goals:**
- Same behaviour and defaults as the tuned prototype. Measurements within a frame of
  docs/combat-feel-research.md 8.1 and 9.7.
- Every value stays a live F10 slider (the user's request; a later change locks values for release).
- Pack off is vanilla.
- No new saved-game state.

**Non-Goals:**
- Deciding which values become constants or player options, and how the F10-only settings behave in a release build.
  That is the later tuning change.
- Reactions for actors caught in a spell's area but not hit directly.

## Decisions

**1. One feel module, thin hooks.**
- `GameFeel` owns all settings, state and formulas.
- The engine files only call it at their decision points: phase speed, blend, time scale, hit, release, projectile
  move, collide, camera, velocity.
- *Alternative:* logic inline at each hook. Rejected, because the tuning change will touch every value, and one file
  keeps that change small.

**2. Hooks that need class internals live in the class.**
- The prototype's free functions become members:
  - `GameFeelSpellReaction` becomes an `Actor` member, since it needs the 3D root, Havok bodies and process.
  - `GameFeelKeepProjectileLine` becomes a `MagicProjectile` member, since it needs the controller proxy.
- `GameFeelAccess` (the friend struct for `Main`'s frame counter and world root) is replaced by the existing public
  accessors where they exist.
- *Alternative:* keep the friend struct and free functions. Rejected: they hide a dependency in the wrong file.

**3. Hit-stop on game time.**
- The prototype timed stops with `std::chrono::steady_clock`, so a stop kept running through a pause.
- Stops now count down from the frame delta the engine passes to the animation update. Ends are stored as game-time
  seconds advanced once per frame from the main loop's frame time, which does not advance while paused.
- *Alternative:* the engine's own timer. Rejected because it is not one clock for every caller.

**4. Projectile speed state on the projectile.**
- The prototype kept the previous speed factor per projectile in a 64-entry table keyed by address, which needed a
  reuse guard.
- The proper version stores the previous factor in a new, unsaved `MagicProjectile` member.
- After a load, it is recomputed from the saved age, so a projectile in flight across a save continues on its curve.
- *Alternative:* the table. Rejected: address reuse, a fixed size, and a search per projectile per frame.

**5. Straight flight by scaling the kept velocity.**
- Each frame, before the move, the controller proxy's velocity is multiplied by the change of the speed factor since
  the previous frame. The move carries the new speed.
- This works whether the controller renews the horizontal part (ball, bolt) or keeps it (fog). It leaves the first
  frame's marker velocity alone.
- *Alternative:* recompute the velocity from the aim pitch. Rejected: it would duplicate the controller's direction
  handling and its unit conversion.

**6. Spell reactions reuse the vanilla systems.**
- The flinch is the vanilla hit blend (`DoHit`) plus `TestForce` on the body nearest the contact point, as `HitMe`
  does for melee.
- The knockdown is the vanilla `KnockExplosion`.
- The player is excluded from knockdown in the feel module, not in the engine call.

**7. Limits in the setting layer.**
- The minimum blend (12 ms) and the minimum knockdown threshold (1) are enforced where the value is read, not only on
  the slider, so a saved ini value cannot break them.
- Knockdown off is force 0.

**8. Who gets what.**
- All actors: phase speeds, projectile curve, hit reactions.
- Player only: input (cast buffer, power-attack replace), camera, movement smoothing.
- NPCs only: spell knockdown.

**9. Events stay development-only.**
- The `combat` events compile out of release builds with the rest of DevTools.
- The pack does not depend on them; they are how it is measured and checked.

**10. Agent check in the Arena, not City Isle.**
- The project rule is a City Isle smoke run. Combat needs an opponent at a known distance and range.
- The check therefore loads Save 9 and moves to the Arena pit with `PositionCell`, as every prototype measurement did.
- It is still one short run at the 60 fps cap.

## Risks / Trade-offs

- **Faster NPC casts and attacks change the difficulty.**
  → Accepted by the user (scope "for everyone"). The tuning change can scale NPCs apart.
- **Strong spells can knock an NPC down again before it gets up.**
  → `KnockExplosion` ignores actors already knocked; the threshold and force stay tunable.
- **Area spells react only on the directly hit actor.**
  → Recorded as a non-goal. The others still take damage as vanilla.
- **Saved `[GameFeel]` values in a user's ini override new defaults.**
  → Intended (the spec's "saved value wins"). README says how to reset a value: delete the line.
- **Hit-stop slows the animation per actor, not the AI.** An NPC's decision timers keep running during a stop.
  → Stops are 46-90 ms; no effect was seen in the playtests.
- **Shared game folder.** Agent runs use the same My Games ini as the user's game.
  → Runs set the values they need with `set` inside the run and never overlap with the user's game (memory rule).

## Migration Plan

- Setting names stay the prototype's names, so a user's tuned ini carries over.
- Rollback in game: the pack switch, F10 > Feel > Mode, off.
- Rollback in code: revert the change. No save data depends on it.
