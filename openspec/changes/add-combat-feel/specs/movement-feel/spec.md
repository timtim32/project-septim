# Spec Delta

## Purpose

Gives the player's movement physical weight: head bob in step with the walk, a slight roll into strafes, a dip on
landing, and smooth starts and stops. The pack's switch controls it, and every value can be tuned live.

## ADDED Requirements

### Requirement: Head bob in first person
In first person, while the player walks or runs on the ground, the camera SHALL bob down and sideways once per step.
The step length SHALL be set in units. The bob size SHALL be scaled by the head-bob setting and grow with speed. It
SHALL stop when standing still, in the air, swimming, and in third person.

#### Scenario: Walking and running
- **WHEN** the player walks and then runs forward in first person with default values
- **THEN** the camera dips about 0.9 units per step walking and about 1.9 units running

#### Scenario: Third person
- **WHEN** the player runs in third person
- **THEN** the camera does not bob

### Requirement: Strafe roll
In first person, the camera SHALL roll slightly toward the side the player strafes to. The roll SHALL be scaled with
the sideways speed, up to the strafe-roll setting at run speed. It SHALL return smoothly to level when the strafe
stops.

#### Scenario: Strafe at run speed
- **WHEN** the player strafes right at run speed with default values
- **THEN** the camera rolls to the right, at most 3.8°, and levels again within about 0.3 s after the key is released

### Requirement: Landing dip
When the player lands after a fall or jump, the camera SHALL dip and spring back. The dip SHALL grow with the fall
time and be scaled by the landing-dip setting.

#### Scenario: Jump down a step
- **WHEN** the player jumps and lands on lower ground
- **THEN** the camera dips briefly and is back at its height within about 0.4 s

### Requirement: Smooth starts and stops
The player's ground movement speed SHALL move toward the target speed with an acceleration time constant when
speeding up and a deceleration time constant when slowing down. A value of 0 SHALL keep the instant change. It SHALL
not apply while the player is in the air, swimming, knocked out or dead.

#### Scenario: Start and stop
- **WHEN** the player starts running and then releases the key with default values
- **THEN** the speed reaches its target within about 0.1 s, and slows to standstill over about 0.3 s

#### Scenario: Off
- **WHEN** both time constants are 0
- **THEN** the speed changes instantly as without the pack
