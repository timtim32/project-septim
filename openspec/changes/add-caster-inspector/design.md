# Design

## Context

See proposal.md. The sun cascades collect casters in `src/Oblivion/Misc/Main.cpp` (cascade fit and redraw schedule
near the "Sun shadows: cascade" log line) and the point-light faces in the same file, drawn through
`src/RHI/Vulkan/VkPointShadows.cpp`. Neither keeps a record of which references were considered or why one was left
out. `vibctl ref`/`refs` (world-control) and `pick` (render-probes) already exist.

## Goals / Non-Goals

**Goals:** a per-reference answer, per sun cascade and per point-light slot, with the first reason a reference was
not drawn; a dump of a frame's casters; the scene fields on `ref`/`refs`. Costs nothing while nobody asks.

**Non-Goals:** fixing missing shadows (that follows from the answers); a visual caster view (the depth inset stays).

## Decisions

- **Record on request only.** `casters` arms a one-frame record (`CasterRecord`) at the next frame start; the
  collection code appends `{ref, cascade or slot, reason}` while armed and the reply comes when the frame ends. While
  not armed, the collection pays one predicted branch. Alternative: always record into a ring. Rejected: per-frame
  cost and memory for a debug question.
- **Reasons in walk order, first one wins.** The collection already tests in a fixed order: excluded root, cascade
  redraw schedule, bounds/`fBack`, frustum cull, alpha test. The recorder stores the test that rejected the reference.
  "Not redrawn this frame" carries the frame the cascade was last drawn. For point lights: slot not assigned, light out
  of range, face frustum cull.
- **References come from the NiNode walk.** A reference is the TESObjectREFR owning the geometry's root
  (`NiAVObject` user data, as `pick` already resolves it). Geometry without a reference (LOD/VWD batches, sky, water)
  reports its root name.
- **`ref` scene fields** come from the same walk: model path from the base object, world bounds from the root's
  bound, the LOD/VWD flag from the cell's distant-object list, the parent root name.
- **The F10 section** shows the answer for the crosshair reference, refreshed twice a second while the section is
  open, through the same recorder.
- Built with `VIBLIVION_DEV_TOOLS` only.

## Risks / Trade-offs

- [The engine culls before the port's caster code sees a reference] → report "culled before collection" when the
  reference is in a loaded cell but never reached the walk.
- [Arming a record changes the frame] → the record only appends to a vector; `ab` checks show no image difference.
