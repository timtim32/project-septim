# Spec Delta

## ADDED Requirements

### Requirement: Preset cost
At City Isle 13:00 in clear weather on the user's window, with the sky ambient at strength 0, sun shadows on High SHALL add at most 1.5 ms of GPU time per frame over quality 0, and Ultra at most 2.5 ms, without a visible change to the shadows compared with the build before this requirement.

#### Scenario: High on the pier
- **WHEN** the harness switches quality between 0 and High at City Isle 13:00 within one run
- **THEN** the GPU time per frame differs by at most 1.5 ms between the two windows

#### Scenario: Same shadows
- **WHEN** a shot on High is compared with the same shot from the build before this requirement
- **THEN** shadow edges at the rock bases and the pier posts are in the same places and equally soft
