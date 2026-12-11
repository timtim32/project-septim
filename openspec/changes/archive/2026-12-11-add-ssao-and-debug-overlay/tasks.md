# Tasks

## 1. Ambient occlusion pass

- [x] 1.1 Add Device::ApplyAmbientOcclusion and AmbientOcclusionParams to the RHI and the Vulkan front/worker split; verify it builds
- [x] 1.2 Write the AO, blur and composite shaders and pipelines (VkSSAO.cpp); verify the game runs with no Vulkan errors in the log
- [x] 1.3 Call it from Main::DrawWorld after the world scene with the D3D projection; verify the weapon and HUD are not darkened
- [x] 1.4 Add iSSAOStrength, iSSAORadius, iSSAOFadeDistance and bSSAODebug to [Display]; verify they persist after exit
- [x] 1.5 Add the Ambient Occlusion and AO Radius rows to the Video menu; verify stepping them changes the image
- [x] 1.6 Report the pass status (running, skipped and why, failed) for the overlay; verify it reads "running" in game

## 2. Debug overlay

- [x] 2.1 Vendor Dear ImGui 1.91.9 in src/ThirdParty/imgui and build it into the RHI library; verify it links
- [x] 2.2 Render the overlay at Present (VkOverlay.cpp); verify the panel draws over the game
- [x] 2.3 Route SDL events to the overlay, F10 / Cmd+D toggle, gate game input while open; verify sliders move without turning the camera
- [x] 2.4 Register the SSAO settings as sliders, checkbox and status line; verify the values written to the ini match the sliders

## 3. Finish

- [x] 3.1 Set the defaults from in-game tuning (last tuned: strength 215, radius 27, fade 14379; defaults 200, 28, 14000) and align the Video menu steps with them; verify a fresh ini gets the new defaults
- [x] 3.2 Add Dear ImGui to the Windows build (toolchain/build_x64.py) and src/ThirdParty/README.md; verify the file list matches CMakeLists.txt
- [x] 3.3 Document the settings and the F10 overlay in README.md and the settings comment block; verify every setting name matches the code
- [x] 3.4 Final check on the ultrawide window: AO on/off/debug view and overlay toggle (checked in game, plus a harness run in the Imperial Prison); the MSAA skip path was not exercised
