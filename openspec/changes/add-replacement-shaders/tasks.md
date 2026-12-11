# Tasks

## 1. Spike (go/no-go)

- [ ] 1.1 Add the registry lookup at BuildShader with interface validation and a log of fallbacks; verify that an empty registry changes nothing
- [ ] 1.2 Write the replacement for the most common SLS exterior first-pass permutation; compare on Save 9 with the image-diff script and record the go/no-go result in design.md

## 2. Family

- [ ] 2.1 Cover the SLS exterior first-pass permutations used in the benchmark scenes, generated from one source with defines; verify each with the image diff
- [ ] 2.2 Add the per-class switch to the ini and overlay and the comparison mode; verify switching mid-game shows no difference beyond the tolerance
- [ ] 2.3 Add the replacement pipelines to the prewarm manifest; verify no pipeline creation after warm-up in the benchmark suite

## 3. Finish

- [ ] 3.1 Document the switches in README.md; verify setting names match the code
- [ ] 3.2 Final check on the ultrawide window: City Isle noon and dusk, Imperial City, Vilverin, class switched off
