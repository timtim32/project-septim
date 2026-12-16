# Rendering modernisation research: Oblivion on Apple Silicon (Vulkan)

Research date: 2026-12-11. Target: MacBook Pro 14-inch (Mac17,9), Apple M5 Pro (20-core GPU), 64 GB, macOS 27.0,
Vulkan through MoltenVK 1.4.2. Branch at the time of writing: `feature/ssao` (HEAD `2dcf328`).

This is a **research phase** deliverable. Nothing in the renderer was changed while writing it. The findings are meant
to be reviewed before any OpenSpec change is written or adapted.

## How to read the evidence labels

Every number and capability claim in these documents carries one of these labels:

| Label | Meaning |
|---|---|
| **[measured]** | Measured by us on the target machine during this research (method and raw data are in [appendix B](appendix-b-baseline-profile.md)). |
| **[verified]** | Checked by us in this repository's source code, or queried from the device with a Vulkan program ([appendix A](appendix-a-device-capabilities.md)). |
| **[published]** | Taken from a cited third-party source. The source's own hardware is stated; it is never the M5 Pro unless said so. |
| **[estimate]** | Our engineering estimate. It must be measured before anyone budgets with it. |
| **[assumption]** | Something we believe but could not check. Listed again in [section 11](11-risks-and-open-questions.md). |

## Contents

| # | Document | What it answers |
|---|---|---|
| 1 | [Executive summary](01-executive-summary.md) | The short answer, for readers with five minutes |
| 2 | [Current renderer assessment](02-renderer-assessment.md) | How the game and the Vulkan backend render today, and what limits them |
| 3 | [Apple Silicon and Vulkan compatibility](03-apple-vulkan-compatibility.md) | What the M5 Pro can do natively, what MoltenVK exposes, what needs workarounds, what is impossible |
| 4 | [Technique research](04-technique-research.md) | Per-technique evaluation across lighting/GI, shadows, materials, atmosphere, reflections, terrain/vegetation, water and architecture, plus prior Oblivion projects |
| 5 | [Decision matrix](05-decision-matrix.md) | All candidates scored on one page |
| 6 | [Recommended architecture](06-recommended-architecture.md) | What the renderer should become, and what it should not |
| 7 | [Pipeline diagram](07-pipeline-diagram.md) | Today's frame and the proposed frame |
| 8 | [Performance and scalability](08-performance-and-scalability.md) | GPU budgets, quality presets (Low to Experimental), internal resolution |
| 9 | [Benchmarking methodology](09-benchmarking-methodology.md) | How every later change must be measured |
| 10 | [Roadmap](10-roadmap.md) | Phases 1 to 5 |
| 11 | [Risks and open questions](11-risks-and-open-questions.md) | What we do not know yet |
| 12 | [References](12-references.md) | Sources |
| 13 | [Prioritised recommendations](13-prioritised-recommendations.md) | Implement / prototype / avoid, and visual gain per GPU millisecond |
| 14 | [Cross-platform review](14-cross-platform-review.md) | Whether the fork's graphics work leans on Mac-only choices that would break or run badly on Windows and Linux drivers |
| A | [Appendix A: device capabilities](appendix-a-device-capabilities.md) | Raw Vulkan feature dump of the target |
| B | [Appendix B: baseline profile](appendix-b-baseline-profile.md) | The measured baseline used throughout |
| C | [Appendix C: effect costs](appendix-c-effect-costs.md) | Every effect measured against its cost limit (measure-render-costs) |

## Where this came from

- Two code-reading passes over this repository: the Vulkan RHI backend (`src/RHI/`) and the game-side renderer
  (`src/BSShader/`, `src/Oblivion/`, NiDX9 renderer). Key claims were re-checked by hand; the ones that were are
  labelled [verified].
- A Vulkan capability query program run on the target machine (appendix A).
- Two profiling runs with the game's own frame profiler (`VK_RHI_PROFILE=1`) on the save "Save 9 - City Isle",
  exterior at 13:00 and the Vilverin interior (appendix B).
- Web research on Apple GPUs, MoltenVK and KosmicKrisp, modern lighting/GI/shadows/reflections, and
  environment/material techniques and prior Oblivion and Skyrim renderer projects. Sources are in section 12.

## Relation to the open OpenSpec changes

Six effect changes are still open (`add-sun-shafts`, `add-height-fog`, `add-depth-of-field`, `add-motion-blur`,
`add-contact-shadows`, `add-screen-space-reflections`). [Section 13](13-prioritised-recommendations.md#135-what-this-means-for-the-open-openspec-changes)
proposes how each one should change in the light of this research. They were deliberately not edited yet.
