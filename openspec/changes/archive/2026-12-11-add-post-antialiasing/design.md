# Design

## Context

See proposal.md. After DrawWorld's "post" section the game's image-space effects have written the final world image;
the interface is drawn after that into the same target. The SSAO pass showed the pattern for a custom pass
(EndRendering, own pipelines, reset bound-state caches).

## Goals / Non-Goals

**Goals:** a reusable post stage; FXAA and SMAA 1x. **Non-Goals:** temporal AA (needs jittered projection and
motion vectors), SMAA T2x/S2x.

## Decisions

- **One post stage call, `Device::ApplyPostProcess(const PostProcessParams&)`, after the image-space effects.** It
  carries every post setting, so the frame order of AA, grading, sharpening and lens effects is decided in one
  place (the backend) and each effect is a function in it. Alternative: one RHI call per effect (more Emit traffic
  and the order spread across Main.cpp).
- **Ping-pong through one scratch image the size of the target**, created on demand like the SSAO images; the last
  pass writes back into the target. Off costs nothing: the call returns before recording when every effect is off.
- **FXAA 3.11 (public domain) and SMAA 1x (MIT)** ported to GLSL for CompileModule; SMAA's three passes (edges,
  blend weights, neighbourhood blend) with the lookup textures uploaded as A8/R8G8 managed textures.
- **Luma from the LDR target** (the stage runs after tonemapping), as both algorithms expect.

## Risks / Trade-offs

- [FXAA blurs texture detail] -> SMAA is the default recommendation; sharpening comes later in the stage.
- [The post stage target differs with HDR off/on or scene scale] -> read the bound render target and viewport at
  call time, as SSAO does.
