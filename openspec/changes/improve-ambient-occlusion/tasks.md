# Tasks

## 1. Spike

- [ ] 1.1 Port GTAO to a compute shader at half resolution with a debug view; compare with the old SSAO on Save 9 and Vilverin and record the strength mapping in design.md

## 2. Pass

- [ ] 2.1 Add the denoise and the bilateral upsample composite; verify no halos at the City Isle grass and Vilverin pillars
- [ ] 2.2 Add the quality setting to the ini and overlay; verify each level with the benchmark suite and record the AO cost per scene
- [ ] 2.3 Remove the old fragment passes; verify MSAA still skips cleanly with the reason in the overlay

## 3. Finish

- [ ] 3.1 Document the settings in README.md and the settings comment block; verify every setting name matches the code
- [ ] 3.2 Final check on the ultrawide window: City Isle noon, Vilverin, Great Forest, strength 0
