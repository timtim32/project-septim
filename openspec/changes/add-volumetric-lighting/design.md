# Design

## Context

See proposal.md and the research (A3; Wronski 2014, Hillaire 2015). FrameParams provides camera, previous camera, sun
and weather data; the depth pyramid provides linear depth; the sun cascades are a depth array with a comparison
sampler; the sky ambient is an SH9 in FrameParams. The world colour is still pre-HDR at the AO point.

## Goals / Non-Goals

**Goals:** shadowed sun in-scattering in exteriors, ambient in-scattering, optional point lights; stable over time;
palette-locked. **Non-Goals:** volumetric clouds; shadowed point-light shafts (need point-light shadows, a later
change); volumetrics on alpha-blended geometry beyond what the pass at the AO point covers.

## Decisions

- **Froxel grid with exponential depth slices** out to a distance below the weather's fog-far (beyond it the
  analytic height fog formula takes over), sized by quality; RGBA16F scattering + extinction, two history volumes.
- **Three compute passes**: inject (density, sun through the cascades with a Henyey-Greenstein phase, SH ambient,
  point lights at Ultra), temporal blend with the reprojected previous volume (jittered slice offsets), integrate
  front to back.
- **Apply at the height fog point** by sampling the integrated volume at each pixel's depth; sky pixels sample the
  last slice so the horizon matches.
- **Palette lock**: the medium's albedo is the weather fog colour; total extinction is capped so transmittance at
  fog-far matches the analytic height fog, so the authored fog wall does not move.
- **Interiors**: no sun term; ambient from the cell, low density by default; point lights at Ultra.
- **Off states**: quality 0 records no volume passes and leaves height fog and sun shafts as they are.

## Risks / Trade-offs

- [Ghosting on fast turns] -> history rejection by reprojected depth and a clamped history weight.
- [Light leaking through thin walls with coarse cascades] -> cascade bias and a minimum distance from geometry; tested in the castle hall scene.
- [Look drift: too hazy or too bright] -> defaults tuned against the original at dawn, noon, dusk, night, rain and an Oblivion plane.
- [Cost on the 14-inch chassis] -> quality levels; measured on the sustained run in the benchmark suite.
