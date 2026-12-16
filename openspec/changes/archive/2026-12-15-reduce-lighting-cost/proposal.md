# Proposal

## Why

The user finds that the sun shadows cost a lot of frame rate. One smoke run at City Isle 13:00 (Save 9, 60 fps cap,
the user's window and ini, run `suncost2`) [measured] puts most of the cost not in the shadows themselves but in the
sky ambient's occlusion path, which only runs while the sun shadows are drawn:

| Setup | GPU per frame |
|---|---|
| Sun shadows off, sky ambient 0 | 13.9 ms |
| High, sky ambient 0 | 15.7 ms (+1.8) |
| High, sky ambient 100 | 19.7 ms (+4.0 more) |
| Off, sky ambient 100 | 12.3 ms |

With both on, the frame takes about 20 ms and the game falls from the 60 fps cap to about 50 fps. The sky ambient was
meant to cost under 0.2 ms; the sun shadows' High budget was 2–3 ms. An earlier run (`suncost`) measured Ultra about
1.4 ms above High [measured]. Windows of one run differ by up to about 1.5 ms with nothing changed (Off at sky 0 and
at sky 100 above), so the split is approximate; the +4.0 ms is well outside that.

**Update after the spike and the HSR test (design.md):** on the charger the frame takes 10.8 ms of GPU time with everything on and the
game stays at the 60 fps cap; the table above was most likely measured on battery. The real costs are the sun
shadow filter (1.83 ms) and the sky ambient (1.32 ms, 0.67 of it the GTAO taps). A build without the receivers'
storage writes then took 4.0 ms less: the writes turn hidden surface removal off, which multiplies every part.

## What Changes

- **Receiver writes without storage writes** (the main win; design.md, HSR test): the sky ambient's marks and the
  sun record move from per-fragment storage buffer writes into one extra colour attachment of the world pass,
  written only by the receivers. A shader that writes device memory turns hidden surface removal off on Apple GPUs;
  with both writes out of the shaders the frame took 7.2 ms of GPU time instead of 11.2 [measured, `hsrA`/`hsrB`].
  The GTAO composite and the contact shadows read the attachment instead of the buffers.
- **Sky ambient read**: one bilinear sample of the previous occlusion with a depth check (done, about 0.16 ms).
- **Sun shadow receivers, optional**: skip the filter where the sun's term is zero, a gather early out in the PCF,
  fewer PCSS taps on Ultra; only if the cost requirements are not met after the attachment (the filter measured
  0.34 ms without the writes).
- **Cascade passes** only if the receivers are done and the CPU is still the limit: cascade 1 redraws every frame
  on High (about 1.2–1.5 ms of engine CPU per frame [measured]).
- No setting changes. Every effect at its off state still renders the original image.

Visual goal: the same image as now (no visible difference in shadows or ambient). Verify in game at City Isle 13:00
on the pier: sun shadows High, sky ambient 100, compare against the current build's shots (shadow edges at the rock
bases and posts, ambient on the planks), and read the GPU time in the F10 overlay.

## Capabilities

### New Capabilities

### Modified Capabilities
- `sun-shadows`: a cost requirement for the presets.
- `sky-ambient`: a cost requirement for the ambient term with its occlusion path (the capability comes from
  add-sky-ambient, which must be archived before this change).

## Impact

- `src/RHI/Vulkan/VkReplacement.cpp` (receiver GLSL: `sky_mark`, `ssh_record`, `sky_occlusion`, optionally the
  filters), `src/RHI/Vulkan/VkDevice.cpp` and `VkPipelines.cpp` (the extra attachment in the world pass and the
  pipeline key), `VkSkyAmbient.cpp` and `VkSunShadows.cpp` (the buffers and clears go), `VkSSAO.cpp` and
  `VkContactShadows.cpp` (read the attachment), possibly `Main::RenderSunShadows` in `src/Oblivion/Misc/Main.cpp`.
- Depends on add-sky-ambient (archived first) and add-sun-shadows. measure-render-costs later checks the limits
  under controlled conditions.
