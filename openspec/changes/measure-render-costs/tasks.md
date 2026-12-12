# Tasks

## 1. Conditions

- [ ] 1.1 Record power source, low power mode, thermal state and load average per run in results.json and summary.md, mark runs not representative, add `--require-mains`; verify on battery (marked) and on mains power with the Mac idle (not marked), and note the idle load average in design.md

## 2. Cost mode

- [ ] 2.1 Add `toolchain/tools/bench/limits.ini` with the rows from design.md for the effects that exist
- [ ] 2.2 Add the cost mode (`bench.py cost --effects ... --runs N`): on/off settings per effect, warm-up, alternated measured runs, the effect column and total GPU difference with spread, screenshots of both sides; verify with contact shadows in B1
- [ ] 2.3 Add the limits table to the summary (mean, spread, limit, pass or fail; no verdict when not representative); verify a forced failure by a lowered limit

## 3. Measure

- [ ] 3.1 Run the full measurement of every existing effect at native on mains power with the Mac idle, and once on the 3440×1378 window; write the results as a new appendix in docs/rendering-research/ and in the cost notes of each effect's change or archived design
- [ ] 3.2 List every effect over its limit as a follow-up item with its measured cost

## 4. Finish

- [ ] 4.1 Check that `bench.py run`, `summary` and `compare` still work on an old results folder; build with `ninja -C build/macos`
- [ ] 4.2 In-game check on the ultrawide window: the on and off screenshots of each effect differ only where the effect draws
- [ ] 4.3 Document the cost mode, `--require-mains`, the conditions and limits.ini in README.md
