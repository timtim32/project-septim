## ADDED Requirements

### Requirement: Sunlight only on replaced surfaces
On surfaces drawn by the replacement shaders, contact shadows SHALL reduce only the sunlight, and SHALL not darken areas already in a sun-cascade shadow further.

#### Scenario: Shadow inside a shadow
- **WHEN** a pebble lies in the shadow of a wall
- **THEN** the area around the pebble is not darker than the wall's shadow
