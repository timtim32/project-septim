# Tasks

## 1. Timing

- [ ] 1.1 Add timestamp pairs around each backend effect as new VkProfile.csv columns; verify the SSAO cost appears in its own column on Save 9
- [ ] 1.2 Guard the VK_KHR_portability_subset header use; verify the build with the current headers and with the macro undefined

## 2. Scenes and runner

- [ ] 2.1 Write the benchmark scene fragments and create any missing saves; verify each scene by a screenshot
- [ ] 2.2 Write the macOS runner (ini backup and restore, profiler on, CSV and screenshot collection, summary); verify the ini is byte-identical afterwards
- [ ] 2.3 Write the image-diff script; verify it on the earlier tonemap and bloom comparison shots
- [ ] 2.4 Document a KosmicKrisp run (brew mesa, VK_DRIVER_FILES) and record B1 and B6 on both drivers

## 3. Finish

- [ ] 3.1 Record the baseline for all scenes at port-effects-off and the user's settings in docs/rendering-research/appendix-b-baseline-profile.md
- [ ] 3.2 Document the suite in README.md; final check on the ultrawide window that a full run leaves the game settings unchanged
