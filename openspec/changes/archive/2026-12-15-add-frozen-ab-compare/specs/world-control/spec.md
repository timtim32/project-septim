# Spec Delta

## MODIFIED Requirements

### Requirement: Unfreeze actors
`vibctl unfreeze REF` SHALL restore the actor's processing to what it was before vibctl froze it. `vibctl unfreeze
all` SHALL do so for every actor vibctl froze, and SHALL leave the world hold (`freeze world`) as it is. The reply
SHALL list the actors released.

#### Scenario: NPC walks again
- **WHEN** a frozen NPC that was walking is released with `vibctl unfreeze <NPC>`
- **THEN** within 5 s `vibctl ref <NPC>` reports a different position

#### Scenario: Unfreeze all
- **WHEN** two NPCs are frozen and `vibctl unfreeze all` is run
- **THEN** the reply lists both, and `vibctl ref` reports neither as frozen

#### Scenario: Unfreeze all leaves the world held
- **WHEN** the world is held with `vibctl freeze world` and `vibctl unfreeze all` is run
- **THEN** `vibctl state` still reports `world_frozen: true`
