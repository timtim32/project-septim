# Tasks

## 1. Spike

- [x] 1.1 Add a temporary debug setting that turns off one part at a time (mark write, mark clear, GTAO taps, sun record write, sun shadow filter); one smoke run at City Isle 13:00 (sun shadows High, sky ambient 100, user ini) stepping through them; record the GPU ms per part in design.md and pick the tasks below by the result

## 2. Sky ambient occlusion

- [x] 2.1 Replace the four GTAO taps with one bilinear sample and a depth check (four taps only where it fails); verify the AO at the rock bases and under the pier matches shots from the build before (difference map), no double darkening
- [x] 2.2 Hidden surface removal test: a temporary build without the receivers' storage writes; record the cost in design.md
- [x] 2.3 Add the extra `R32G32_UINT` attachment to the world pass while the sky occlusion or the sun record is active (cleared at the frame's first pass on the world target, loaded after), with the format in the pipeline key and write mask 0 for every non-receiver pipeline
- [x] 2.4 Receivers write marks and the sun record to output location 1 instead of the storage buffers; the GTAO composite and the contact shadow pass read the attachment; remove the buffers, their clears and bindings 50 and 52; verify the AO at the rock bases and under the pier and the contact shadows at the posts match the build before (difference maps), no double darkening, and the GPU time with sun shadows High and sky ambient 100 against the HSR test's 7.2 ms

## 3. Sun shadow receivers (optional: only if 4.3 misses a cost limit; not needed, see design.md "Receiver tag")

- [x] 3.1 Run the cascade filter only where the sun's term is above zero, with the derivatives outside the branch; verify identical shots (difference map) and the time saved
- [x] 3.2 Add the gather early out to the PCF; verify shadow edges at the rock bases and posts match the build before (difference map)
- [x] 3.3 Fewer PCSS taps on Ultra; verify Ultra's soft edges match the build before: `ab` of the old and new tap count at the rock bases and posts (City Isle 13:00, world held), maximum difference small and `line` profiles across the edges with the same width, and the GPU time saved

  Done (2026-12-15): 8 blocker and 12 filter taps on golden-angle (Vogel) discs, scaled to the Poisson disc's RMS
  radius; see design.md "Agent check".

## 4. Finish

- [x] 4.1 Build; one smoke run with comparison mode and all features off (all lines max diff 0.000000); remove the temporary debug setting, bit 32 and `VIB_NO_SHADER_WRITES`
- [x] 4.2 Agent check on the ultrawide window, written as `toolchain/tools/checks/reduce-lighting-cost.chk`: City
  Isle at 12 and 19 h with sun shadows High and Ultra and sky ambient 100; fps and frame ms from `state` per case,
  GPU cost from `ab --profile`, recorded in design.md; shots in `build/macos/review/reduce-lighting-cost/`. The look by
  the user moved to review-with-user.
- [x] 4.3 Record the final costs in design.md against the two cost requirements (High at most 1.5 ms over quality 0, Ultra 2.5 ms, sky ambient 0.5 ms over strength 0); README.md unchanged unless a setting changed

  Done (2026-12-15): reduce-lighting-cost.chk passes; the sky ambient's cost is over its 0.5 ms requirement (0.62 ms),
  recorded in design.md "Agent check" and carried to measure-render-costs.

## Workflow follow-up

- Archive add-sky-ambient before archiving this change (the sky-ambient capability comes from it).
