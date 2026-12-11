# Proposal

## Why

Oblivion's distant LOD looks flat and low detail; a soft distant blur hides it and adds depth. Dialogue scenes gain focus on the speaker when the background blurs.

## What Changes

- World depth from the depth pyramid of add-frame-params-and-depth-pyramid (taken before the first-person clear), so the post stage can read it.
- Depth of field in the post stage with two modes in `iDOF:Display`: 1 distant blur (focus at a fixed distance, blur grows beyond it), 2 also dialogue focus (focus on the speaker while a dialogue or barter menu is open).
- The first-person weapon and hands are never blurred.
- Strength, focus distance and transition in the overlay; mode row in the Video menu.

Verify in game: from the Imperial City walls look over Lake Rumare: distant hills soften, the city stays sharp; talk to a merchant in the Market District with mode 2: the background blurs and the merchant stays sharp; the weapon in first person stays sharp in all cases.

## Capabilities

### New Capabilities

- `depth-of-field`: depth-based blur of out-of-focus parts of the world image.

### Modified Capabilities

(none)

## Impact

- src/RHI (DoF passes), Main::DrawWorld (focus from the dialogue target), Main.cpp settings, VideoMenu.cpp row. Depends on add-post-antialiasing for the post stage and add-frame-params-and-depth-pyramid for world depth.
- Low priority after the research (docs/rendering-research/13-prioritised-recommendations.md): conventional post-processing, off by default.
