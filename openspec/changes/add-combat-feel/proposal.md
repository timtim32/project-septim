# Proposal

## Why

Oblivion's combat feels slow and weightless. The problem is not the overall animation speed. It is the pacing and
the lack of response when a hit lands:
- About 110-150 ms of dead time before each swing, and ~230 ms before each spell release.
- Long recoveries.
- No reaction from the enemy when it is hit.
- Spell projectiles that crawl at a constant speed.
- First-person movement with almost no head bob, flat strafing and instant starts and stops.

A prototype on branch `claude/oblivion-combat-feel-1df1e9` fixed these behind live sliders. The user tuned it in Arena
playtests on 2026-12-16 and judged the result good. This change turns that prototype into a proper, documented, tested
part of the engine with the user's values as defaults. No new feel techniques are added: the user reviewed further
polish ideas (docs/combat-feel-research.md section 10) and chose to finish what exists first.

## What Changes

- **Melee timing.** Attack groups play faster before the hit (wind-up) and after it (recovery), with a short blend-in.
  Power attacks can replace a swing that is still winding up.
- **Melee impact:**
  - Hit-stop on the attacker and the target, longer on heavy hits.
  - A flinch on the target (partial ragdoll), shorter knockback.
  - A trauma-based camera shake and an FOV punch for the player.
- **Spell timing.** Cast groups (CastSelf, CastTouch, CastTarget and their Alt forms) play faster before and after the
  release, for every caster. A cast key press made while casting is blocked is buffered and fires when casting is free
  again (player only). A camera kick marks the player's release.
- **Spell flight.** Ball, bolt and fog projectiles launch fast and ease to a cruise speed, flying straight along the
  aim line whatever the pitch.
- **Spell impact.** A hostile spell that hits an actor causes:
  - hit-stop on the target;
  - a flinch at the contact point, along the flight direction;
  - a ragdoll knockdown along the flight, for NPCs hit by a spell of at least the threshold magnitude (the player
    never falls);
  - camera shake when the player is hit.
- **Movement feel (first person, player):**
  - head bob that follows the step;
  - strafe roll;
  - a landing dip;
  - acceleration and deceleration smoothing of the root-motion velocity.
- **Controls.** Every value is an ini setting in a `[GameFeel]` section, shown as a slider on a new *Feel* tab in the
  F10 overlay. One switch turns the whole pack off and restores vanilla behaviour.
- **All settings stay tunable.** Every slider the prototype has stays in the F10 overlay, the user's tuned values as
  defaults. Nothing is fixed yet.
- **Development events.** A `combat` event type in development builds records:
  - attack phases, hit resolution, damage and reactions;
  - cast press, release, projectile launch, hits and effect starts;
  - the feel pack's own actions.

  This is how the pack is measured.
- The prototype's loose ends are made proper:
  - Wall-clock timing becomes game-time timing.
  - The projectile speed table becomes per-projectile state.
  - Hooks are placed in their owning classes.
  - Slider ranges reject values that break behaviour (blend-in under 12 ms, knockdown threshold 0).

## Not in this change

- **Final tuning and lock-down.** A later change fine-tunes every value and fixes them for a release, where the F10
  overlay is not available to the player. That change decides which values become constants, which stay player
  options, and how settings behave in a release build.
- **New feel techniques.** Examples: weapon bounce, directional reactions, audio layers, contact effects, viewmodel
  sway (research section 10).
- **Poise, parry and raycast spells.** Ruled out earlier (research sections 5 and 9.6).

## Verify in game

From Save 9, move to the Arena pit (`player.PositionCell 314.6 344.2 -14 135 ICArena`). Place a Blue Team combatant
with the player's stats 150-300 units in front, with AI off.

1. Melee:
   - Swing an iron longsword with the pack on and off (F10 > Feel > Mode).
   - Pack on: the hit lands ~370 ms after the press instead of 470-590 ms.
   - The target visibly flinches and is pushed only briefly.
2. Magic: cast Flare and Flash Bolt.
   - Pack on: press to release ~330 ms instead of 630 ms.
   - The ball reaches a target 300 units away in ~100 ms instead of ~230 ms.
   - Flash Bolt (magnitude 20) knocks the combatant over away from the caster.
3. Aim 25° up and 12° down: the projectile hits on its aim line.
4. Walk and strafe in first person: the view bobs with the step and rolls slightly into strafes.

The `combat` events give the numbers for each point.

## Capabilities

### New Capabilities
- `combat-feel`: pacing and impact of melee attacks and spells for all actors, and the player's camera response to
  combat. Covers attack and cast phase speeds, the cast buffer, hit-stop, flinch, knockback, spell knockdown, the
  projectile speed curve, camera shake and FOV punch, and the pack's on/off switch.
- `movement-feel`: the player's first-person movement response. Covers head bob, strafe roll, landing dip and
  acceleration smoothing.

### Modified Capabilities
- `debug-overlay`: the default tab order gains a *Feel* tab between *Water & sky* and *Debug*.
- `live-control`: structured events gain the `combat` type.

## Impact

- Code:
  - New: `src/Oblivion/Misc/GameFeel.{h,cpp}`.
  - Hooks:
    - `TESShared/Animation.cpp`: phase speed, blend, actor time scale.
    - `Oblivion/AI/Actor.cpp`: attack, hit and spell reactions.
    - `Oblivion/AI/PlayerCharacter.cpp`: attack and cast input, camera.
    - `Oblivion/AI/HighProcess.cpp`: velocity smoothing.
    - `Oblivion/Magic/MagicCaster.cpp`, plus the ball, bolt and fog projectiles.
    - `Oblivion/Magic/MagicProjectile.h`: per-projectile speed state.
    - `Oblivion/Misc/Main.{h,cpp}`: overlay tab.
    - `DevTools`: event type.
  - `src/Oblivion.vcproj` lists the new file; the CMake source list follows it.
- Gameplay:
  - With the pack on, fights are faster and NPCs can be knocked down by strong spells.
  - Save games are not affected: no new saved state.
  - With the pack off the game behaves as vanilla.
- Settings: `[GameFeel]` in Oblivion.ini; a user's previously saved prototype values carry over under the same names.
- Docs: README (Feel tab, settings, `combat` events); `docs/combat-feel-research.md` holds the research and
  measurements.
