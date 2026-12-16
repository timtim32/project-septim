# Proposal

## Why

Each rendering change on the roadmap states a GPU cost limit (contact shadows 0.6 ms, ambient occlusion 1.5 ms,
volumetric lighting 1.5 ms on Ultra) or a cost goal, but the per-change checks are now deliberately basic: one
benchmark run, often on battery in low power mode with other work on the Mac. Those numbers are not representative
(the contact shadow pass measured 0.35 ms in one battery run and 1.53–1.57 ms in later ones in the same scene).
One dedicated pass under controlled conditions settles every effect's real cost at once and checks it against its
limit, instead of each change waiting for an idle machine on mains power.

## What Changes

- The benchmark runner records the measurement conditions with every run: power source, low power mode, thermal
  state and load average before the run, and marks a run "not representative" when any is off (battery, low power
  mode, thermal pressure, load above a threshold).
- A cost mode in the runner: per effect, alternating runs with that effect on and off (the rest at the user
  configuration), with a warm-up run, several measured runs, and the effect's own column plus the frame difference
  reported with run-to-run spread.
- A limits file in the benchmark tool listing each effect's limit (column, scene, resolution, settings, ms, and the
  spec or proposal it comes from). The summary gains a limits table: measured mean, spread, limit, pass or fail.
- One full measurement of every effect that exists when this change is applied, at native 3024×1834 and on the
  3440×1378 ultrawide window, written to `docs/rendering-research/` as a new appendix and to each effect's change or
  archived design notes. Effects over their limit get a follow-up item; fixing them is not part of this change.
- The change is re-runnable: later effects add a limits row and are measured with the same command.

No visual change: the image is the same with this change as without it. Verification in game is the benchmark suite
itself: run the cost mode on mains power with the Mac idle and compare the limits table against the specs; the
screenshots of the on and off runs show each effect was really on.

## Capabilities

### New Capabilities

### Modified Capabilities
- `render-benchmarks`: the runner records and judges measurement conditions, gains a per-effect on/off cost mode with
  repeated runs, and checks measured costs against a limits file.

## Impact

- `toolchain/tools/bench/bench.py` (conditions, cost mode, limits table), a new `toolchain/tools/bench/limits.ini`,
  and the per-scene settings it uses.
- `README.md` benchmark section; a new appendix in `docs/rendering-research/`.
- Updates the cost notes of add-contact-shadows, improve-ambient-occlusion (archived) and any later effect change
  already done; changes no rendering code.
- Depends on the benchmark suite (archived benchmark-suite change). Can be applied at any point in the roadmap; the
  user's plan is to run it once the current effects are in, and again after later ones.
