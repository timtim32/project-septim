# Spec Delta

## MODIFIED Requirements

### Requirement: Structured events
The game SHALL record events with a time, a frame number, a type and fields. The types SHALL be:
- pipeline created, shader compiled, shader compile failed, Vulkan validation message;
- setting changed, cell loaded, load phase, warning;
- combat.

`vibctl events [--since S] [--type T]` SHALL return the matching ones.

Combat events SHALL cover:
- attack start, phase changes and end;
- hit resolution, damage and reactions;
- cast press, start and release;
- projectile launch and hit;
- effect start;
- the feel pack's own actions.

Each event SHALL carry the actor's reference.

#### Scenario: Filter by type
- **WHEN** a setting was changed and `vibctl events --type setting --since 10` is run
- **THEN** the reply lists that change with its old and new value, and no other types

#### Scenario: Combat events of a cast
- **WHEN** the player casts Flare at an Arena combatant and `vibctl events --type combat` is run
- **THEN** the reply lists cast-press, cast-start, cast-release, proj-launch, proj-hit and effect-start, in that order,
  with times that give press to release and the flight time
