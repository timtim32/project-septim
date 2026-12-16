# Design

## Context

See proposal.md - Why. The benchmark runner (`toolchain/tools/bench/bench.py`) already runs fixed scenes (B1–B9),
alternates configurations per run (A B A B), backs up and restores the ini, discards pipeline-creation and spike
frames, and writes per-effect GPU columns (`gpu_fx_ao`, `gpu_fx_depth`, `gpu_fx_cs`, `gpu_fx_bloom`,
`gpu_fx_tonemap`, `gpu_fx_post`) to `summary.md` and `results.json`. `--warmup` adds one discarded run per scene,
`--set Section:key=value` overrides settings, and `bench.py compare` diffs two runs. What is missing is a record of
the machine state, an on/off pairing per effect, and a check against limits.

Limits known today:

| Effect | Column | Scene | Resolution | Settings | Limit | Source |
|---|---|---|---|---|---|---|
| Ambient occlusion | gpu_fx_ao (+ gpu_fx_depth) | B1, B6 | 3024×1834 | quality high | 1.5 ms | ambient-occlusion spec, "Cost limit" |
| Contact shadows | gpu_fx_cs | B1 at 16:00 | 3024×1834 | strength 100 | 0.6 ms | contact-shadows spec, "Cost" |
| Height fog | (its column) | B5 | 3024×1834 | default | 0.3 ms | add-height-fog proposal (estimate) |
| Sky ambient | (its column) | B1 | 3024×1834 | default | 0.2 ms | add-sky-ambient proposal |
| Sun shadows | (its column) | B1, B3 | 3024×1834 | preset High | 3 ms | add-sun-shadows proposal (about 2–3 ms) |
| Volumetric lighting | (its column) | B3 | 3024×1834 | Ultra | 1.5 ms | volumetric-lighting spec |

Rows for effects that do not exist yet are added by their changes; the cost mode skips a row whose column is absent.

## Goals / Non-Goals

**Goals:** one command that measures every existing effect under recorded conditions and judges it against its
limit; numbers that can be compared between runs on different days.

**Non-Goals:** optimising an effect that fails (each failure becomes a follow-up item in that effect's area); CPU
cost limits; measuring on the KosmicKrisp driver (the runner already supports it, this change measures MoltenVK only).

## Decisions

- **Conditions from macOS tools, not from the game.** `pmset -g batt` (power source), `pmset -g` (`powermode`, or
  `lowpowermode` on older systems), `pmset -g therm` (thermal warning level) and `sysctl -n vm.loadavg`, read by the
  runner before each run and stored in `results.json`. Alternative: reading them in the game; rejected, the runner
  already owns the run and the game should not grow macOS-only probes.
- **Not representative instead of refusing.** A run on battery still runs and records, marked not representative;
  `--require-mains` makes the runner stop instead. This keeps the basic per-change checks possible (agreed: those may
  be basic) while the limits table gives no verdict for them. Load threshold 2.0 for the 1-minute average
  (assumption, to be checked against an idle Mac's value in task 1.1).
- **On/off pairs per effect over a full A/B run.** The cost mode builds, per effect, an "on" and an "off" settings
  set from the user configuration (off = the effect's own off switch from the limits row) and runs them alternated,
  like `--configs off,user` does now. The effect's own column is the cost; the total GPU difference is reported next
  to it as a check that the column catches the whole cost (a large gap means work outside the timed range).
  Alternative: one run with the effect toggled mid-run by console command; rejected, toggling recompiles pipelines
  inside the measured window and the halves see different frames.
- **Three measured runs plus warm-up by default**, spread reported as min–max of the run means; the verdict uses the
  mean of the run means. Alternative: one long run; rejected, run-to-run spread is the uncertainty that matters
  (thermal state, streaming).
- **Limits file as ini** (`toolchain/tools/bench/limits.ini`, one section per effect: column, scenes, resolution,
  settings to turn on, off switch, limit, source), the same format as the scene and settings files.
- **Ultrawide too.** Each effect is measured at native 3024×1834 (where the limits apply) and once on the 3440×1378
  window the user plays in, reported without a verdict.

## Risks / Trade-offs

- [The Mac is never fully idle while the user works] → the run checks conditions per run and marks only the affected
  runs; the user starts the full measurement when away from the machine.
- [A column misses part of an effect's cost, e.g. its barriers or a shared depth pyramid] → the total GPU difference
  is shown next to the column; ambient occlusion and contact shadows list the depth pyramid column as shared.
- [Scenes vary between runs (NPCs, weather timers)] → three runs per side and the spread in the table; screenshots
  of on and off runs kept for checking that the effect was active.
- [Long runs: about 6 effects × 2 sides × 4 runs × 1.5 min ≈ 72 min at native, estimate] → effects can be selected
  with `--effects`; the full set is meant to run unattended.

## Migration Plan

Additive: existing `run`, `summary` and `compare` keep working; old `results.json` files without conditions are read
as "conditions unknown".

## Agent check (2026-12-16)

Results in docs/rendering-research/appendix-c-effect-costs.md; the limits table at native: ambient occlusion 0.70 /
0.83 ms, height fog 0.14, sun shadows 1.27 and volumetric lighting 0.38 pass; contact shadows 1.37 ms (limit 0.6) and
sky ambient 0.65 ms (limit 0.5) fail. Those two and the contact shadow blocks under distant trees (seen in the masks)
are the follow-ups.

Deviations from the design, found while measuring:
- **Busy, not load average.** The 1-minute load average still holds the previous game run (5.2 right after one,
  3.8-4.3 a minute later, 3.0-3.4 with no game at all on this 18-core Mac), so a threshold on it marked the runner's own
  runs. The runner judges the CPU use of other processes instead (`ps`, the game left out, in cores): 0.9-1.8 with the
  user's apps open (Slack, Mail, an Android emulator), limit 3. The load average is still recorded. The first full
  measurement stopped after 600 s of waiting (other processes above 3 cores the whole time); the second used
  `--idle-wait 3600` and finished with every run representative.
- **Thermal reading**: `pmset -g therm` prints "No thermal warning level has been recorded" when cool; a warning level
  or CPU speed limit above zero marks the run.
- **Volumetric lighting interacts with two rows.** It replaces the height fog while on and draws the sun cascades for
  itself, so with the user's Ultra setting the height fog measured 0.00 ms and the sun shadows 0.06 ms. Both rows now
  turn it off on both sides.
- **Masks from one held frame.** Bench shots of different runs differ (water, NPCs), so the 4.2 masks come from
  `vibctl ab` on one held frame per effect (cost-masks.chk), not from the cost mode's run screenshots (those are kept
  per run for checking that an effect was on).
- **Ultrawide**: the 3024-wide display fits 3440x1378 as 3024x1210; one pair per effect, reported without a verdict.
- **Background runs**: bench.py now starts the game like vibctl, behind the user's apps without focus or mouse
  (`VIBLIVION_BACKGROUND=1`) and without the intro movies, after the user asked during the first measurement.
- 2.3: the FAIL verdict showed with the real limits (contact shadows, sky ambient), so no lowered limit was needed;
  `--limit-scale` remains for that test. 4.1: `summary` and `compare` read a results folder from 2026-12-13 (no
  conditions: "conditions unknown"); no game code changed, so no rebuild was needed.
- A real run on battery is for review-with-user (task 5.1 there).
