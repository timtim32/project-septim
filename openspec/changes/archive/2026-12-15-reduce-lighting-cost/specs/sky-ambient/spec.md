# Spec Delta

## ADDED Requirements

### Requirement: Ambient cost
The sky ambient, including its occlusion on the ambient term while the sun shadows are drawn, SHALL add at most 0.5 ms of GPU time per frame over strength 0 at City Isle 13:00 in clear weather on the user's window, without a visible change to the ambient or the ambient occlusion compared with the build before this requirement.

#### Scenario: With sun shadows
- **WHEN** the harness switches the sky ambient between 0 and 100 at City Isle 13:00 with sun shadows on High
- **THEN** the GPU time per frame differs by at most 0.5 ms between the two windows

#### Scenario: Same occlusion
- **WHEN** a shot with sky ambient 100 and sun shadows on High is compared with the same shot from the build before this requirement
- **THEN** the ambient occlusion at the rock bases and under the pier looks the same, with no double darkening
