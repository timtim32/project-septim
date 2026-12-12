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
