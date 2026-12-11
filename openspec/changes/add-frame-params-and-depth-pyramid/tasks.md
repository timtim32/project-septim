# Tasks

## 1. Frame data

- [ ] 1.1 Define FrameParams in RHI.h with a no-op default and the Emit/W_ split; fill it in Main::DrawWorld; verify the values in the overlay over a day on Save 9
- [ ] 1.2 Verify the weather colours and fog distances follow a weather change and the interior flag follows `coc Vilverin`

## 2. Depth pyramid

- [ ] 2.1 Build linear depth and min/max mips in compute at the AO point, only when requested; verify the debug view per level
- [ ] 2.2 Verify with the benchmark suite that the frame cost is unchanged when no effect requests the pyramid, and record its cost when requested

## 3. Finish

- [ ] 3.1 Document the debug views in README.md; verify setting names match the code
- [ ] 3.2 Final check on the ultrawide window: exterior day and night, interior, weather change
