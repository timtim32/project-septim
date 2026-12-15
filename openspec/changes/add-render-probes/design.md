# Design

## Context

See proposal.md, Why, for the inventory of what the renderer already has. The constraints that shape the design:
- **The receiver tag** (VkDevice.h `m_kRecvTag`, VkSkyAmbient.cpp `ActivateRecvTag`/`RecvTagInPass`): R32G32_UINT,
  the size of the world target, added as colour attachment 1 to passes on the world target while the sky occlusion or
  the sun record is active, cleared to ~0 by the first. Only when that target is single-sample and the pass has no
  other render target. Receivers write `repl_oTag` at location 1 at the end of `shader_main` (VkReplacement.cpp wrapper);
  every other pipeline has write mask 0 there; integer formats never blend (VkPipelines.cpp).
- **Light-term helpers**: `ssh_sun_visibility_for` (sun_shadow_ps.glsl), `psh_visibility_for` (point shadows),
  `sky_ambient` (sky_ambient_ps.glsl). The GLSL sources and the patches (`PatchLightColours` for hair HAIR2000, AD,
  DiffusePt and grass; `PatchSm3Lighting`; the leaf patches) all call these.
- **Storage writes turn hidden surface removal off** on Apple GPUs (reduce-lighting-cost, HSR test: about 4.0 ms of
  11.2, measured). Anything probe mode writes per fragment goes into colour attachments.
- **Draws**: the front end (game thread) `Emit`s, the worker records. Pipelines are keyed by render-target formats
  and write masks, so a changed attachment set means other pipelines. Fragment push constants hold 16 bytes (the point
  shadow rows). Pass names exist as event labels (VkProfile.cpp `W_BeginEvent`).
- **Commands** run on the game thread at the frame's safe point; a command that needs later frames returns pending
  with a poll (Commands.cpp, as `shot` and `wait`). `rhi::RequestScreenshot` is the existing readback request path.
- **References**: `TESObjectREFR::FindReferenceFor3D(NiAVObject*)` finds the reference of a scene-graph node.
- **Frame order** (config.yaml): world → AO, contact shadows, height fog composites → first-person pass (clears depth)
  → image space (HDR, bloom) → UI → Present.

## Goals / Non-Goals

**Goals:**
- Every probe value is exact for the frame it names: no value from another frame, and no value from a draw hidden by
  a later one.
- Probe mode costs nothing until used and nothing after `probe off`.

**Non-Goals:**
- Freezing the frame (add-frozen-ab-compare), caster queries (add-caster-inspector), report bundles
  (add-issue-report-bundle).
- Values from passes outside the world target (water reflection, shadow maps, sky cubemap) and from the first-person
  pass's light terms: the first-person pass draws after the `world` tap. `final` shows it as colour only.
- MSAA support.

## Decisions

### D1. Probe mode widens the receiver tag to RGBA32UI
In probe mode the tag is R32G32B32A32_UINT and is active on every world-target pass of every frame (not only while
the sky occlusion or sun record is): `r` and `g` as today, `b` the draw ID, `a` the packed terms (D3). Outside probe
mode the tag stays as it is, so nothing changes.

Alternatives:
- A second, separate R32 attachment for the draw ID. Rejected: a third attachment in the main pass, and a second clear.
- Storage writes. Rejected: they turn off hidden surface removal (Context).

### D2. Every colour-writing pipeline writes the draw ID
In probe mode, each module built for a world-target pass gets a probe variant. Translated DXSO, fixed-function and
replacement modules are all GLSL, so one injection at module build covers them: an `out uvec4` at location 1 and a
write of the draw ID at the end of `main`. Pipelines whose colour write mask on target 0 is 0 (depth-only passes such as
Lighting30's z pass) keep write mask 0 on the tag, so a z pass does not claim the pixel the lighting pass then shades.
Non-receivers write `b` only (mask B); receivers write all four.

The draw ID is the draw's index in the frame (front-end counter, reset per world frame), sent as a fragment push
constant: the push range grows from 16 to 32 bytes in every build. That changes nothing a draw does outside probe
mode; the pipeline layout is built once at start.

So `draw` at a pixel is the last draw that wrote colour there: alpha-blended draws over it claim it (their blend state
is in the table), alpha-tested fragments that were discarded do not.

Alternative: a "pick frame" that scissors every draw to the picked pixel with an occlusion query each. No shader
change and it lists the whole stack of draws, but that frame's image is wrong and there is no coverage per region.
Chosen by the user: draw ID per pixel.

### D3. Terms recorded in the helpers, written packed
The helpers keep the last value they computed in module globals (`repl_dbg_sun`, `repl_dbg_point[3]`, `repl_dbg_sky`,
`repl_dbg_cascade`), defined only in probe variants (`#define PROBES`). The wrapper packs them into `a`:
- sky-ambient ratio, 8 bits (sky ambient over the flat ambient, 0..2);
- point visibility, slots 0..2, 6 bits each;
- the cascade used, 3 bits (7 none);
- flags, 3 bits: sun term, point term, sky term present.

Because the patches call the same helpers, hair and the other patched translations get terms with no patch-specific
code (user's choice: also patched shaders). The sun visibility reported is the tag's `g` sun record for the same draw.
A receiver whose row has `kHookNoTag` (additive passes) writes `b` only: its terms are not the pixel's.

### D4. Buffers from what exists; fog and depth computed
| Buffer | Source |
|---|---|
| `world` | world target, copied at the tap before the first-person pass |
| `final` | back buffer, copied before the UI is drawn |
| `depth` | world depth at the `world` tap, made linear with the frame's projection |
| `ao` | the GTAO image of this frame (half size: the texel under the pixel) |
| `contact` | the contact-shadow term image |
| `sunVis`, `sunShare` | the tag's `g` |
| `cascade`, `sky`, `point` | the tag's `a` |
| `fog` | engine fog `saturate((d - near) / (far - near))` and height fog from depth and the height-fog parameters, on the CPU |
| `draw` | the tag's `b` |

`ao` and `contact` are reported absent when their effect did not run this frame; all tag channels when the draw has no
term output (flags) or is not the pixel's last writer.

### D5. Readback by request, at fixed taps
A query becomes a probe request on the game thread: the buffers, a rectangle (a pixel, a region, a line's bounding box)
and a frame count. The worker copies only that rectangle of each image at its tap into a host-visible staging buffer:
the `world`, `depth`, tag, AO and contact images at the tap before the first-person pass; `final` at the start of the
UI. The game thread reads the buffer once that frame's fence has signalled and builds the reply. `temporal` repeats the
copy for N frames. Rectangles are clipped to 4096x4096; a full-screen region at 3440x1378 copies about 19 MB of RGBA16F
plus the tag (estimate), once.

Alternative: copy all buffers every frame in probe mode. Rejected: costs every frame for queries that come rarely.

### D6. Draw table on the front end, references only for asked frames
In probe mode the front end appends an entry per draw: the draw ID, the event label (pass), render target, VS and PS
shader objects, blend state, primitive count and the geometry the BSShader render pass is drawing (a new
`rhi::SetDrawSource(const void* geometry, const char* name)` before each pass's draws, cleared after). The worker
fills what only it knows (the module hashes, the replacement row and class). For a frame a query asks about, the game
thread resolves geometry to reference (`FindReferenceFor3D`, form ID, base object, model path) at the end of that frame,
before the scene graph changes, for the entries the query needs. Two frames' tables are kept, the current and the one
being read.

### D7. Coverage from the draw channel
`coverage` reads `b` over the region and counts pixels per draw ID, then groups by the table's family and class or
original shader name. "No draw" is the ~0 clear value.

### D8. One buffer view in the debug-view path
`DebugViewParams` gets the buffer index. `DrawDebugView` samples the tag and the images directly (after the frame's
tags are written) and draws them full screen: scalars as a grey ramp, cascade and family as a fixed palette with
originals in red, the draw ID hashed to a colour. The F10 Debug tab gets a Probes section: a probe mode checkbox, the
buffer dropdown and a text row with `pick` at the crosshair, refreshed twice a second.

### D9. Command shape
`probe`, `region`, `line`, `temporal`, `pick`, `draws`, `coverage`, `view`, `probe off` are entries in Commands.cpp's
table; each is pending until its frame's data is read. vibctl gets argument parsing and compact formatters; `--json`
gives the raw reply, and `expect` works on it unchanged. Replies carry `frame`, `turned_on` (true when this query
turned probe mode on) and per buffer either `value` or `absent` with a reason.

## Risks / Trade-offs

- [Turning probe mode on builds a variant for every world pipeline: a hitch of seconds (estimate) on MoltenVK.] →
  The first query waits (bounded at 30 s) and says so; pipelines go through the existing prewarm path where it applies.
  The variant count is reported in the reply.
- [Probe variants change timing while on.] → GPU numbers are only compared with probe mode off; the reply says
  probe mode is on.
- [Blended draws claim pixels in `draw` and `pick`.] → The table gives the blend state; the reply flags a blended last
  writer, and a later change can add the draw stack (pick frame) if needed.
- [Fragment push constant size grows in every build.] → 32 bytes is within every device's minimum of 128; no draw
  pushes more outside probe mode.
- [A term recorded in a helper may not be the one the shader used for the pixel when a shader calls a helper twice.]
  → The helpers record the last call; the sources call each helper once per light. Verified per family in task 3.
- [`FindReferenceFor3D` is too slow for every draw.] → Only for the frames and entries a query asks about.

## Migration Plan

None: development builds only (`VIBLIVION_DEV_TOOLS`); release builds have no probe code beyond the push range size.
