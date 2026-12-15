# Proposal

## Why

Every open change is now finished and checked by the agent alone (see openspec/ROADMAP.md). Some checks still need
the user:
- whether the image looks right on the ultrawide window;
- using menus by hand;
- the user's own marks and reports;
- hardware the agent cannot switch.

This change collects them all, so the user is needed once, at the end, instead of in every change.

## What Changes

- One review session, in the order of the roadmap. For each item the agent first shows its evidence from
  `build/macos/review/<change>/` (shots, `ab` composites, numbers) and puts the game at the spot through `vibctl`
  (`--attach user` on the user's own running game where the item allows it). The user then judges or acts.
- Every finding is written down here (tasks.md notes) and becomes a fix or a new change. No archived change is
  reopened.
- No code changes in this change itself.

Goal and check in game: the items in tasks.md, each at its spot and hour on the ultrawide window.

## Capabilities

### New Capabilities
None.

### Modified Capabilities
None.

## Impact

- The user's time: one session, with the game running on the ultrawide window, a gamepad at hand, and the Mac on
  battery for one short run.
- Follow-up fixes or changes for whatever the user rejects.
- Prerequisite: steps 1–11 of openspec/ROADMAP.md are archived.
