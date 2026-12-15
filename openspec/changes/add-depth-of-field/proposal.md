# Proposal

## Why

Oblivion's distant LOD looks flat and low detail; a soft distant blur hides it and adds depth. Dialogue scenes gain focus on the speaker when the background blurs.

## What Changes

- World depth from the depth pyramid of add-frame-params-and-depth-pyramid (taken before the first-person clear), so the post stage can read it.
- Depth of field in the post stage with four modes in `iDOF:Display`, default 4: 4 dialogue only (nothing in normal play; the dialogue focus of mode 2, fading in and out with the menu; the user's choice after testing, since the gameplay modes are not yet pleasant to play), 1 distant blur (focus at a fixed distance, blur grows beyond it), 2 also dialogue focus (focus on the speaker while a dialogue or barter menu is open), 3 auto focus (the focus follows what is at the screen centre, at any distance, and blurs both behind and in front of it; dialogue focus still applies; on the sky the focus distance setting is used).
- The first-person weapon and hands are never blurred.
- Strength, focus distance and transition in the overlay; mode row in the Video menu.

Verify in game: from the Imperial City walls look over Lake Rumare: distant hills soften, the city stays sharp; talk to a merchant in the Market District with mode 2: the background blurs and the merchant stays sharp; with mode 3 look at a nearby wall and then at the distant hills: the wall is sharp and the distance blurs, then the hills are sharp and the wall blurs; the weapon in first person stays sharp in all cases.

## Capabilities

### New Capabilities

- `depth-of-field`: depth-based blur of out-of-focus parts of the world image.

### Modified Capabilities

(none)

## Impact

- src/RHI (DoF passes), Main::DrawWorld (focus from the dialogue target), Main.cpp settings, VideoMenu.cpp row. Depends on add-post-antialiasing for the post stage and add-frame-params-and-depth-pyramid for world depth.
- Low priority after the research (docs/rendering-research/13-prioritised-recommendations.md): conventional post-processing, off by default.
