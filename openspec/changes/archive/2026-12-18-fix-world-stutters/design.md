# Design

## Context

See proposal.md (Why). Current state, read on 2026-12-18:

- The RHI worker looks up a draw's pipeline in `m_kPipelines` (VkDraw.cpp, the bind step before each draw). On a miss
  it calls `CreatePipeline`, records the key in the manifest, and the frame waits. A null pipeline (build failed)
  skips the draw already (`return false`).
- `CreatePipeline`: with graphics pipeline libraries (GPL) it fast-links four cached parts and queues an optimised
  build on `OptimizerThread`; without GPL it builds a monolithic pipeline. Under MoltenVK GPL is off ("graphics
  pipeline libraries off" in the release's RHI.log), so every miss is a monolithic build.
- The prewarm (VkPrewarm.cpp) already builds pipelines off the worker: it pins the shader modules' owners
  (`ownerTryAddRef`) so a module cannot be freed mid-build, builds on its own threads, and hands the results back
  through `m_kPrewarmed`, merged into `m_kPipelines` by `MergePrewarmed` on the worker. `PurgeModule` drops prewarmed
  results of purged modules.
- `rhi::SetShaderNoticeAllowed` already tells the RHI each frame whether the player is in the world with no menu and
  no loading screen (Main.cpp main loop).

## Goals / Non-Goals

**Goals:** no world frame holds for a full pipeline build; misses become a short pop-in of that draw; a bigger
shipped list makes misses rare.

**Non-Goals:** async shader (SPIR-V) compiles: those are already pooled and counted at start-up. Threading the engine
(Viblivion #113). Changing pipeline libraries on drivers that have them.

## Decisions

### 1. Skip the draw, build in the background

On a miss, when async is allowed (decision 2) and the pipeline would be built monolithically:

1. Look the key up in a pending set; if it's already pending, skip the draw.
2. Otherwise pin both modules' owners (the prewarm's pinning code, moved to a shared helper), add the key to the
   pending set, queue an async job, record the key in the manifest, and skip the draw.
3. A pool of background threads (hardware threads / 2, at most 4, below-normal priority) builds the job with the
   shared pipeline cache and pushes the result to the same hand-over list the prewarm uses. `MergePrewarmed` already
   runs on the worker each frame; it also clears the key from the pending set.
4. `PurgeModule` also drops pending jobs of a purged module (their result is dropped when it comes back, as the
   optimiser does today).

Skipping is done where a null pipeline is already handled, so no new draw path is needed.

*Alternatives:* draw with a fallback pipeline (a generic shader with the same vertex layout): no pop-in but wrong
looks, and Oblivion's shader variety makes a correct fallback per draw a project of its own. Waiting with a time
budget (build at most N ms per frame on the spot): still stalls on Metal, where one build is ~100 ms.

### 2. When async is allowed

Only when all hold: `[Display] bAsyncPipelines=1`, the player is in a cell with no menu open other than the loading
screen, and the engine is not inside a "complete render" scope. Behind the loading screen counts: the first frames
after a load draw the world under the loading screen and the game's black fade (frames 9-12 in a City Isle run,
measured 2026-12-18), and those are the frames that built 30-33 pipelines on the spot (the 4.2 s frame of the user's
clean run). The loading screen's own image is built before, in its first frames, while the player has no cell yet or
from earlier loads. The scope is a new pair
`rhi::BeginCompleteRender()` / `rhi::EndCompleteRender()` for renders the game makes once in the world, where a missing
draw would stay wrong: the local map snapshot (BSShaderPPLightingProperty's local map pass and its caller) and any
other one-shot render found in task 2.2 (none: the cube-map renders are point-light shadows, redrawn as lights
move, where a draw left out for a frame is harmless). With GPL on, the fast link stays on the spot (it is cheap) and async is not
used.

*Alternative:* decide by render target (only per-frame targets may skip). The RHI cannot tell a one-shot target from
a per-frame one reliably; the engine knows.

### 3. The prewarm gives way

The prewarm threads check the async queue before each entry and build a waiting async job first. This keeps one pool
of build threads busy at a time instead of two pools fighting for the cores.

### 4. Counting and logging

VkProfile counts per frame: draws skipped, async builds queued and finished, and the oldest pending age. The RHI log
gets one line per second while anything is pending ("async pipelines: N pending, M built, K draws skipped, oldest
X ms") and a total at exit. The shader notice keeps counting only on-the-spot compiles, so it stops showing for
pipelines in the world.

### 5. Seeding the bigger list

One seeding session (approved by the user on 2026-12-18, longer than the usual quick run), all with one empty
`VK_RHI_SHADER_CACHE` so the manifest accumulates, muted, in the background:

1. Save 9 (City Isle) with the city tour (`sHarnessTour` from `toolchain/tools/sweeps/tour_cells.txt`).
2. Save 10 (Anvil Castle, interior), a short look around.
3. Save 9 with a travel route (`fHarnessMoveSpeed`, about 40 s outdoors).

The resulting manifest replaces `toolchain/pipelines.manifest` (done 2026-12-18: 221 entries, no trim needed; the
city tour visits every city's exterior in about 75 s). If it holds more than about 800 entries the cold
prewarm grows past a minute on Metal (94 entries took 8.5 s); then keep the ones seen in at least two runs (each run
seeded into its own cache too, intersected by a small script).

## Risks / Trade-offs

- **Pop-in.** An object can be missing for a few frames after it first appears; on a cold Metal cache with many misses
  at once (30 after a load) up to about a second. The bigger list makes this rare; `bAsyncPipelines=0` restores the
  old behaviour.
- **Half-drawn objects.** If an object's depth or shadow pipeline is ready and its colour pipeline is not, its
  silhouette can show for those frames. The agent check takes a shot at the first frames after a load to see how it
  looks.
- **One-shot renders missed.** A one-off render not wrapped in the complete-render scope could keep a hole (for
  example in the local map). Task 2.2 searches for them; the check opens the map after a cold load.
- **Manifest across platforms.** The list is seeded on macOS; pipeline keys include formats that may differ on other
  drivers. The prewarm log already counts "unresolved" entries; Windows and Linux users' logs will tell.
- **Viblivion #113.** Textual conflicts in VkDraw.cpp/VkDevice.h when it is merged; the lookup stays in one function
  to keep that small.
