# Tasks

## 1. Background pipeline builds

- [x] 1.1 Move the prewarm's module pinning (`ownerTryAddRef` per module hash) into a helper both the prewarm and the
  draw path use.
- [x] 1.2 Async pool (hardware threads / 2, at most 4, below normal) with a job queue and a pending set; results go
  through the prewarm hand-over (`m_kPrewarmed`) and `MergePrewarmed` clears the pending key (design 1).
- [x] 1.3 The draw-time lookup in VkDraw.cpp: on a miss, when async is allowed and the build would be monolithic,
  queue (once per key), record the manifest entry, and skip the draw; otherwise build on the spot as now.
- [x] 1.4 `PurgeModule` drops pending jobs of purged modules; teardown stops the pool before the caches are
  destroyed.
- [x] 1.5 The prewarm builds waiting async jobs before its next entry (design 3).

## 2. When async is allowed

- [x] 2.1 `[Display] bAsyncPipelines` (default 1) in RHIConfig; async only when it is on, the notice is allowed and no
  complete-render scope is open (design 2).
- [x] 2.2 `rhi::BeginCompleteRender` / `rhi::EndCompleteRender`; wrap the local map snapshot and any other one-shot
  render in the world found by searching the engine's `BSRenderedTexture` and offscreen render calls.

## 3. Counting

- [x] 3.1 VkProfile: skipped draws, async builds queued and finished, oldest pending age; one log line per second while
  anything is pending, a total at exit; the notice counts only on-the-spot compiles (design 4).

## 4. Bigger shipped list

- [x] 4.1 The seeding session of design 5 (one longer run, approved by the user): City Isle tour, Anvil Castle
  interior, travel route, one empty cache; replace `toolchain/pipelines.manifest`; trim as in design 5 if it holds
  more than about 800 entries.

## 5. Build, check, docs

- [x] 5.1 Build dev and release; lint.
- [x] 5.2 Agent check `toolchain/tools/checks/fix-world-stutters.chk`: one short Save 9 run with an empty cache and no
  shipped list (async on), numbers first: no world frame with on-the-spot compiles over 250 ms, async builds > 0,
  skipped draws > 0, every pending pipeline built within 2 s, clean quit; a second short run with
  `bAsyncPipelines=0` shows the on-the-spot compiles as before; a shot of an early world frame and of the map menu
  into `build/macos/review/fix-world-stutters/`.
- [x] 5.3 Docs: `docs/settings.md` (`bAsyncPipelines`), `src/RHI/README.md` (async builds, the complete-render scope),
  `docs/building.md` (how the list was seeded).
- [x] 5.4 A clean release run on a cold Metal cache for the user: added to the review-with-user change (5d.1), not done
  here.
