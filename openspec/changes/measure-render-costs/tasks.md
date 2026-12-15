# Tasks

## 1. Conditions

- [ ] 1.1 Record power source, low power mode, thermal state and load average per run in results.json and summary.md, mark runs not representative, add `--require-mains`; read the conditions through one function that a test override (`VIB_BENCH_CONDITIONS=battery|lowpower|hot|busy`) can replace; verify each override gives a marked run and `--require-mains` refuses it, a real run on mains power with the Mac idle is not marked, and note the idle load average in design.md. A real run on battery moved to review-with-user.

## 2. Cost mode

- [ ] 2.1 Add `toolchain/tools/bench/limits.ini` with the rows from design.md for the effects that exist
- [ ] 2.2 Add the cost mode (`bench.py cost --effects ... --runs N`): on/off settings per effect, warm-up, alternated measured runs, the effect column and total GPU difference with spread, screenshots of both sides; verify with contact shadows in B1
- [ ] 2.3 Add the limits table to the summary (mean, spread, limit, pass or fail; no verdict when not representative); verify a forced failure by a lowered limit

## 3. Measure

- [ ] 3.1 Run the full measurement of every existing effect at native on mains power with the Mac idle (wait with `--require-mains` until the load average is at the idle level; ask no one), and once on the 3440×1378 window; write the results as a new appendix in docs/rendering-research/ and in the cost notes of each effect's change or archived design
- [ ] 3.2 List every effect over its limit as a follow-up item with its measured cost. Known before the run: the sky ambient at 0.62 ms over strength 0 against its 0.5 ms limit (reduce-lighting-cost design.md "Agent check").

## 4. Finish

- [ ] 4.1 Check that `bench.py run`, `summary` and `compare` still work on an old results folder; build with `ninja -C build/macos`
- [ ] 4.2 Agent check on the ultrawide window: for each effect, the difference mask of its on and off screenshots (from the cost mode) lies where the effect draws (for example sky pixels unchanged for AO, the far plane only for fog); list any effect whose mask spills elsewhere as a follow-up. Masks in `build/macos/review/measure-render-costs/`. A look at the pairs by the user moved to review-with-user.
- [ ] 4.3 Document the cost mode, `--require-mains`, the conditions and limits.ini in README.md
