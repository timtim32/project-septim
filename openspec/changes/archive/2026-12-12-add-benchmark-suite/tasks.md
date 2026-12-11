# Tasks

## 1. Timing

- [x] 1.1 Add timestamp pairs around each backend effect as new VkProfile.csv columns; verify the SSAO cost appears in its own column on Save 9
- [x] 1.2 Guard the VK_KHR_portability_subset header use; verify the build with the current headers and with the macro undefined

## 2. Scenes and runner

- [x] 2.1 Write the benchmark scene fragments and create any missing saves; verify each scene by a screenshot
- [x] 2.2 Write the macOS runner (ini backup and restore, profiler on, CSV and screenshot collection, summary); verify the ini is byte-identical afterwards
- [x] 2.3 Write the image-diff script; verify it on the earlier tonemap and bloom comparison shots
- [x] 2.4 Document a KosmicKrisp run (brew mesa, VK_DRIVER_FILES) and record B1 and B6 on both drivers

## 3. Finish

- [x] 3.1 Record the baseline for all scenes at port-effects-off and the user's settings in docs/rendering-research/appendix-b-baseline-profile.md (B1-B8; B9 left out at the user's request)
- [x] 3.2 Document the suite in README.md; final check on the ultrawide window that a full run leaves the game settings unchanged
