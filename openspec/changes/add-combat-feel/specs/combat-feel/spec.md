# Spec Delta

## Purpose

Makes melee and spell combat feel responsive and weighty. It shortens the dead time around attacks and casts, gives
hits a visible reaction on the target and the camera, and makes spell projectiles fly with punch. All values can be
tuned live and switched off as a whole.

## ADDED Requirements

### Requirement: One switch for the whole pack
The game SHALL have one setting that turns the combat and movement feel pack on or off. With it off, attack, cast,
hit, projectile, camera and movement behaviour SHALL be the same as without the pack. The switch SHALL take effect in
the next frame, without a reload.

#### Scenario: Pack off is vanilla
- **WHEN** the switch is off and the player swings a longsword and casts Flare at an Arena combatant
- **THEN** press to impact, press to spell release, projectile speed and the target's reaction match the vanilla
  measurement (docs/combat-feel-research.md sections 6 and 9.2) within one frame

#### Scenario: Switch live
- **WHEN** the switch is turned off in the overlay during a fight
- **THEN** the next attack plays at vanilla speed and no hit-stop or camera shake follows

### Requirement: Every value tunable live
Every value of the pack SHALL be an ini setting in a `[GameFeel]` section and a slider on the overlay's *Feel* tab.
The defaults SHALL be the values the user tuned on 2026-12-16. A slider change SHALL apply from the next frame and be
kept in Oblivion.ini after exit.

#### Scenario: Default values
- **WHEN** the game starts with no `[GameFeel]` section in Oblivion.ini
- **THEN** the values match the defaults below:
  - melee wind-up 137 %, recovery 158 %, blend-in 23 ms;
  - hit-stop 46 ms;
  - cast wind-up 100 %, recovery 150 %, blend-in 55 ms;
  - cast buffer 207 ms;
  - projectile launch 430 %, cruise 180 %, ease 352 ms;
  - knockdown from magnitude 20 with force 58.

#### Scenario: Saved value wins
- **WHEN** Oblivion.ini holds a `[GameFeel]` value from an earlier session
- **THEN** that value is used instead of the default

### Requirement: Values that break behaviour are not reachable
Sliders and ini values SHALL be limited so that no value produces broken animation or silently disables a feature.
The attack and cast blend-in SHALL be at least 12 ms. The knockdown threshold SHALL be at least magnitude 1. Turning
knockdown off SHALL be done with its force set to 0.

#### Scenario: Blend at its minimum
- **WHEN** the attack blend-in is set to 0 in Oblivion.ini
- **THEN** 12 ms is used and swings play whole, not mixed with the previous animation

#### Scenario: Knockdown threshold at its minimum
- **WHEN** the knockdown threshold slider is moved to its lowest value
- **THEN** it stops at 1 and spells of magnitude 1 or more knock NPCs down

### Requirement: Faster attack phases
With the pack on, melee attack animations SHALL play at the weapon's speed times a wind-up factor until the hit, and
times a recovery factor after it. They SHALL blend in over the attack blend-in time. This SHALL apply to every actor.

#### Scenario: Press to impact
- **WHEN** the player swings an iron longsword at an adjacent target with default values
- **THEN** the hit lands about 370 ms after the press, against 470 ms with the pack off

### Requirement: Power attack replaces a winding-up swing
When the player holds the attack for a power attack while the normal swing is still winding up, the power attack
SHALL replace that swing instead of following it.

#### Scenario: Hold during the wind-up
- **WHEN** the player keeps holding attack while a normal swing has not reached its hit
- **THEN** the power attack starts in place of the swing, and only one hit lands

### Requirement: Hit-stop on melee hits
A melee hit SHALL slow the attacker's and the target's animation to the hit-stop scale for the hit-stop time. Power
attacks and two-handed weapons SHALL use the heavy multiplier. Blocked hits SHALL use a shorter stop. Hit-stop SHALL
follow game time, so it does not run on during a menu or pause.

#### Scenario: Normal hit
- **WHEN** the player lands a normal longsword hit with default values
- **THEN** both actors' animations run at 50 % for 46 ms, then return to normal speed

#### Scenario: Paused during the stop
- **WHEN** the game is paused within a hit-stop
- **THEN** the stop continues for its remaining time after the pause ends

### Requirement: Melee hit reaction on the target
A melee hit that is not blocked SHALL make the target flinch with a force between the flinch minimum and maximum,
scaled with the damage. The knockback push SHALL last the knockback time. A setting of 0 SHALL keep the game's own
value.

#### Scenario: Flinch and short push
- **WHEN** the player hits a bandit with a longsword with default values
- **THEN** the bandit flinches with a force of at least 20, and its knockback ends after 200 ms instead of 1 s

### Requirement: Player camera on melee hits
When the player hits or is hit in melee, the camera SHALL shake with a strength that decays over time: stronger for
heavy hits and when the player is hit, weaker for blocked hits. A heavy hit by the player SHALL widen the field of view
briefly by the FOV punch. The shake SHALL be scaled by the shake setting.

#### Scenario: Heavy hit
- **WHEN** the player lands a power attack
- **THEN** the camera shakes and the field of view widens by up to 10° (default 100 tenths), then returns within
  about 0.2 s

### Requirement: Faster cast phases
With the pack on, cast animations (self, touch and target, normal and alternative) SHALL play at a cast wind-up factor
until the release, and at a cast recovery factor after it. They SHALL blend in over the cast blend-in time. This
SHALL apply to every caster.

#### Scenario: Press to release
- **WHEN** the player casts a target spell with default values
- **THEN** the spell releases about 330 ms after the press, against 630 ms with the pack off, and the next cast is
  possible after about 670 ms instead of 1130 ms

### Requirement: Cast buffer
A cast key press made while the player cannot cast SHALL be kept for the cast buffer time. The cast SHALL start as
soon as casting is possible within that time. A buffer time of 0 SHALL turn the buffer off.

#### Scenario: Press during the follow-through
- **WHEN** the player presses cast 0.15 s before the previous cast ends
- **THEN** the second cast starts when the first ends, without a new press

#### Scenario: Press too early
- **WHEN** the player presses cast more than the buffer time before casting is possible
- **THEN** no cast starts from that press

### Requirement: Release kick
When the player releases a spell, the camera SHALL get a short kick scaled by the release-kick setting. The field of
view SHALL pulse by the release FOV setting, with 0 meaning no pulse. Other casters' releases SHALL not move the
player's camera.

#### Scenario: Player release
- **WHEN** the player releases Flare with default values
- **THEN** the camera shakes briefly and the field of view does not change

### Requirement: Projectile speed curve
Ball, bolt and fog spell projectiles of every caster SHALL fly at their base speed times a factor. The factor SHALL
start at the launch percentage and ease to the cruise percentage over the ease time.

#### Scenario: Flight time
- **WHEN** the player casts Flare at a target 300 units away with default values
- **THEN** the ball arrives in about 100 ms, against about 230 ms with the pack off

#### Scenario: Fog projectile follows the curve
- **WHEN** the player casts Snowball at a wall 1420 units away
- **THEN** it arrives in about 480 ms, against about 1690 ms with the pack off

### Requirement: Projectiles fly straight
A spell projectile SHALL stay on the line it was aimed along while its speed changes, for every pitch.

#### Scenario: Aimed up and down
- **WHEN** the player casts a ball, a bolt and a fog projectile at 25° up and at 12° down
- **THEN** the line from launch to impact is within 1° of the aim, the same as with the pack off

### Requirement: Spell hit reaction at the contact point
A hostile spell that hits an actor SHALL give the target a hit-stop. Magnitude 20 or more SHALL use a longer stop.
The target SHALL flinch at the body part nearest the contact point, pushed along the spell's flight direction, with a
force that grows with the magnitude. A touch spell SHALL use the direction from caster to target.

#### Scenario: Flare on an NPC
- **WHEN** Flare (magnitude 6) hits an Arena combatant with default values
- **THEN** the combatant's animation stops for 60 ms and it flinches at the contact point, away from the caster

### Requirement: Spell knockdown for NPCs
A hostile spell with a magnitude at or above the knockdown threshold SHALL knock an NPC over as a ragdoll. The push
SHALL go along the flight direction, from just before the contact point. Its force SHALL scale with the magnitude
over the threshold, up to twice the knockdown force. The player SHALL never be knocked down by this.

#### Scenario: Flash Bolt on an NPC
- **WHEN** Flash Bolt (magnitude 20) hits an Arena combatant with default values
- **THEN** the combatant falls as a ragdoll away from the caster and gets up as after any knockdown

#### Scenario: Player hit by a strong spell
- **WHEN** an NPC's magnitude 30 spell hits the player
- **THEN** the player flinches and the camera shakes, but the player stays on their feet

### Requirement: Player camera on spell hits
When a hostile spell hits the player, the camera SHALL shake with a strength that grows with the magnitude. When the
player's own spell hits an actor, the camera SHALL shake lightly.

#### Scenario: Player hit by Flare
- **WHEN** an NPC's Flare hits the player
- **THEN** the camera shakes, and the shake has died out about 0.6 s later
