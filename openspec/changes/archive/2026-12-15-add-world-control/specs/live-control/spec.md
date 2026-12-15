# Spec Delta

## ADDED Requirements

### Requirement: Console commands on a reference
`vibctl console --ref REF "COMMAND"` SHALL run the command with that reference as its calling reference, so
reference functions such as `moveto`, `setpos` and `getpos` act on it. REF takes the same forms as the world-control
commands. An unknown or unloaded REF SHALL fail without running the command.

#### Scenario: Move an NPC to the player
- **WHEN** `vibctl console --ref <NPC> "moveto player"` is run with the NPC in a loaded cell
- **THEN** the command succeeds, and `vibctl ref <NPC>` reports a position next to the player's

#### Scenario: Unknown reference
- **WHEN** `vibctl console --ref 12345678 "getpos x"` is run and no such reference exists
- **THEN** the command fails saying so, and nothing runs

### Requirement: Selected reference carries over
`vibctl console` without `--ref` SHALL run the command with the console's selected reference, as the game's own
console does, so a reference picked with `prid` in one call is used by the next. The harness's timed console
commands SHALL keep running with no calling reference.

#### Scenario: prid then getpos
- **WHEN** `vibctl console "prid <NPC>"` is followed by `vibctl console "getpos x"`
- **THEN** the second reply prints the NPC's x, the same value `vibctl console --ref <NPC> "getpos x"` prints

### Requirement: Marks in another worldspace
`vibctl mark NAME` and `vibctl start --mark NAME` SHALL reach a world mark in a worldspace the player is not in by
loading the mark's cell in that worldspace as `coc` does, then placing the player and camera as for a mark in the
current worldspace. The mark SHALL be reached within 30 s of the command, or the command SHALL fail with a timeout.

#### Scenario: Market District from City Isle
- **WHEN** `vibctl start --mark ICMarketDistrict-130024` is run with the newest save (Save 9) at City Isle
- **THEN** within 30 s `vibctl state` reports worldspace ICMarketDistrict, the player at the mark's position and
  heading (within 1 unit and 1 degree), and the mark's hour
