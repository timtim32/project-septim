# Proposal

## Why

Oblivion's world has no contact darkening: grass, rocks, furniture and NPCs float on the ground and corners look flat.
ENB/OBGE added ambient occlusion by hooking D3D9; with the source we can add it as a native Vulkan pass. Tuning such
an effect needs live controls in game, so this change also adds a debug overlay for render settings.

## What Changes

- Screen-space ambient occlusion over the world scene, before the first-person pass, from the world depth buffer and
  the camera projection. Settings: strength (0 = off), radius, fade distance, debug view.
- The settings live in `[Display]` of Oblivion.ini and as two rows (Ambient Occlusion, AO Radius) in the Video menu.
- An in-game debug overlay (Dear ImGui, vendored in `src/ThirdParty/imgui`) toggled with F10 or Cmd/Ctrl+D. While it
  is open the mouse and keyboard go to the overlay; settings register themselves as sliders, checkboxes and status
  lines.

Verify in game: load a save in the Imperial City market or a cave interior, open the overlay, toggle
"Show occlusion only" and step Strength between 0 and 200: corners, the base of walls, grass and NPC feet darken;
the sky and distant terrain do not.

## Capabilities

### New Capabilities

- `ambient-occlusion`: screen-space darkening of creases and contact areas in the world scene, with its settings.
- `debug-overlay`: the in-game panel of live render settings, its toggle and its input handling.

### Modified Capabilities

(none)

## Impact

- `src/RHI/RHI.h` (Device::ApplyAmbientOcclusion, Device::DrawOverlay, overlay frame structs),
  `src/RHI/Vulkan/VkSSAO.cpp`, `src/RHI/Vulkan/VkOverlay.cpp`, `VkFront.cpp`, `VkDevice.cpp` (Present), `VkDevice.h`.
- `src/RHI/DebugOverlay.{h,cpp}`, `src/Port/SDL/PlatformSDL.cpp` and `InputSDL.cpp` (event routing, input gating).
- `src/Oblivion/Misc/Main.cpp` (settings, call in DrawWorld), `src/Oblivion/Interface/Menus/VideoMenu.cpp` (rows).
- New dependency: Dear ImGui 1.91.9 (MIT), built into the RHI library by CMakeLists.txt; the Windows build
  (toolchain/build_x64.py) does not compile it yet.
