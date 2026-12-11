# 7. Pipeline diagrams

## 7.1 Today

Measured GPU time per category, exterior, native 3024×1834. The first figure has the port effects off, the second has
the user's settings **[measured]**.

```mermaid
flowchart TD
    subgraph water["water: 0.94 / 0.91 ms"]
        W1[Planar reflection: sky + LOD] --> W2[FFT heightmap + ripple sim]
    end
    subgraph offscreen["offscreen: under 0.01 ms"]
        O1[Actor shadow depth maps] --> O2[Window reflection cube]
    end
    subgraph scene["scene: 3.08 / 8.06 ms"]
        S1[NiDrawScene: multipass forward<br/>lit passes → alpha-test → grass → sky → fog passes<br/>→ sorted alpha → water] --> S2[Port SSAO<br/>full res, 4 fragment passes]
        S2 --> S3[First person: depth clear + draw]
    end
    subgraph post["post: 0.71 / 2.54 ms"]
        P1[Nighteye] --> P2[HDR: luminance, adaptation,<br/>bright pass, bloom, combine/tonemap]
        P2 --> P3[Refraction, get-hit]
        P3 --> P4[Port: FXAA/SMAA → grade/LUT → CAS → lens]
    end
    water --> offscreen --> scene --> post --> H[HUD, menus] --> PR[Present: blit to swapchain]
```

Notes:

- All port effects run as fragment passes. Each one breaks the render pass and stores everything (`storeOp` STORE).
- AO multiplies the final lit colour, including specular and emissive.

## 7.2 Proposed (end of Phase 3)

The cost labels are budgets for the High preset at native resolution **[estimate]**. Section 8 gives the full budget
table.

```mermaid
flowchart TD
    FP[Engine: FrameParams<br/>camera, prev camera, sun, weather colours, fog, interior] --> CSM

    subgraph shadows["shadows: 1.5–3.0 ms"]
        CSM[Sun cascades 0–1 every frame,<br/>2–3 cached / sun-stepped<br/>depth only, engine culling]
    end
    subgraph water["water: 0.9–1.5 ms"]
        WR[Planar reflection at preset tier<br/>sky → terrain → statics → actors]
    end
    subgraph opaque["opaque world: ≈ today's scene cost"]
        OP[Engine draw stream unchanged<br/>replacement shaders where registered:<br/>sun CSM, SH ambient × AO, wrap/transmission,<br/>normalised spec + spec AA, terrain anti-tiling, LOD match<br/>+ side outputs: normal, material byte]
    end
    subgraph compute["compute: 1.5–3.0 ms"]
        C1[Depth pyramid: linear + min/max mips] --> C2[GTAO / SSILVB half res + denoise]
        C1 --> C3[Contact shadows, sun]
        C1 --> C4[Froxel fog: inject sun via CSM + local lights, integrate]
        SV[Sky SH + sky-visibility probes] --> C4
    end
    subgraph late["alpha-test, grass, blended, water"]
        L1[Engine order unchanged<br/>water: colour copy → refraction + absorption]
    end
    subgraph post["post: 1.0–2.0 ms"]
        P1[HDR: adaptation, mip bloom, tonemap] --> P2[AA → grade/LUT → CAS → lens]
        P2 --> P3[Spatial upscaler if scene scale below 100 %]
    end

    CSM --> OP
    WR --> OP
    OP --> C1
    C2 -.->|AO for next frame / ambient| OP
    C3 --> L1
    C4 --> L1
    L1 --> P1
    P3 --> H[HUD, menus] --> PR[Present]
```

Notes:

- Where no replacement shader exists for a draw, it renders exactly as today. The compute results are then applied
  as screen-space multiplies, as AO is now.
- Froxel fog is High and above; SSILVB is Ultra and above. Lower presets use GTAO and height fog (section 8).
- On MoltenVK, the opaque pass and the late pass are separate Metal render passes because compute runs between them.
  That is one deliberate split, not one per effect as today.
