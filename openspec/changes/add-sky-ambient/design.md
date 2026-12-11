# Design

## Context

See proposal.md. Sky::UpdateColors blends ten weather colour types over the day; interiors use XCLL ambient. Today AO
multiplies the final colour after the world is drawn, including sun, specular and emissive light.

## Goals / Non-Goals

**Goals:** directional ambient from the weather colours; AO on ambient only for replaced shaders; the original look as
the floor and the off state. **Non-Goals:** sky visibility probes against leaking under large overhangs (a later
change); bounce light from surfaces (SSILVB, later); image-based specular reflections (later probes change).

## Decisions

- **SH9 built from an analytic sky model of the weather colours**: upper colour at the zenith, horizon colour at the
  horizon, lower colour below, plus a sun lobe from the sun colour scaled down (the sun itself is a direct light). It is
  cheap enough to build on the CPU in DrawWorld and pass in FrameParams; no cubemap capture.
- **Floor and blend**: ambient = max(flat weather ambient, mix(flat, SH(N), strength)) per channel, so nothing gets
  darker than the original ambient at strength 1 unless AO darkens it.
- **AO on ambient**: replacement shaders sample the previous frame's AO, reprojected with FrameParams' previous
  view-projection, and multiply only the ambient term; they mark their pixels in a stencil bit, and the AO composite
  skips marked pixels. Pixels drawn by original shaders keep today's AO multiply.
- **Interiors**: SH from the XCLL ambient with a fixed mild up/down gradient, strength reduced by default.
- **Oblivion planes and other special worldspaces** use the same weather colours, so their red skies give red ambient
  without special cases.

## Risks / Trade-offs

- [Sky light leaking into caves mouths and under overhangs] -> AO plus a conservative default strength; sky visibility probes as a follow-up change.
- [Reprojected AO trails on fast camera turns] -> disocclusion check against depth, falling back to no AO for those pixels.
- [Look drift from the authored ambient] -> floor at the flat ambient; visual review at dawn, noon, dusk, night and rain.
