# shader-preparation Specification

## Purpose
TBD - created by archiving change add-loading-feedback. Update Purpose after archive.

## Requirements

### Requirement: Package shaders compiled in parallel at start-up
Package shaders the engine creates during start-up SHALL be compiled on worker threads in parallel. Before the game
shows its main menu, the start-up SHALL wait until they are all built, and then for at most 3 seconds while the
prewarm builds the pipelines they make possible, while the loading screen counts them. A shader already in the SPIR-V cache or the
shipped SPIR-V SHALL not be compiled again.

#### Scenario: Cold first start
- **WHEN** the release starts with an empty SPIR-V cache
- **THEN** the package shaders compile on several threads while the loading screen counts them, the main menu shows
  once all are built, and no frame in the world afterwards waits 250 ms or more for compiles

### Requirement: Shipped pipeline manifest
Every desktop release SHALL ship a pipeline manifest seeded from the game's own scenes (`VkShaders/pipelines.manifest`
beside the binary): at least a city (City Isle), an interior (Anvil Castle) and a wilderness travel route. It holds
pipeline descriptions by shader hash and state only, no game data. The start-up prewarm SHALL build its entries while
the loading screen and the main menu run.

#### Scenario: First start prewarms
- **WHEN** a release starts for the first time
- **THEN** the log names the shipped manifest's entries, and the prewarm builds them before the world loads

#### Scenario: Seeded from several places
- **WHEN** the shipped manifest is reseeded
- **THEN** it holds the pipelines of the city, interior and travel runs together, and `docs/building.md` names the
  runs that made it

### Requirement: Pipeline cache never blocks start-up
The device SHALL start with an empty pipeline cache. The saved cache SHALL be read and handed to the driver on a
background thread, and merged into the cache in use when the driver is done. A release SHALL keep its cache and its manifest in files
named with its version (`pipelines-<version>.bin`, `pipelines-<version>.manifest`); a development build keeps
`pipelines.bin` and `pipelines.manifest`. A cache of another
version is not read; a cache larger than 256 MB is not read either.

#### Scenario: Old development cache in the game folder
- **WHEN** a release starts in a game folder holding a 64 MB `pipelines.bin` from development runs
- **THEN** the release does not read it, and the loading screen shows within one second

#### Scenario: Development manifest in the game folder
- **WHEN** a release starts in a game folder whose cache holds a development build's manifest of thousands of pipelines
- **THEN** the release prewarms only the shipped manifest and its own, and the main menu does not wait for the rest

#### Scenario: Own cache from the last run
- **WHEN** a release starts with its own cache from its last run
- **THEN** the first frame does not wait for it, and pipelines built after the merge come from it

### Requirement: World frames never wait for a full pipeline build
While the player is in the world (no menu open; also behind a loading screen, which hides the world), a draw whose pipeline is not built yet SHALL
not hold the frame for a full pipeline build. The pipeline SHALL be built on background threads and the draw SHALL be
left out of the frames until it is ready. The setting `[Display] bAsyncPipelines` (default 1) SHALL turn this off.

#### Scenario: Load into the world with a cold cache
- **WHEN** a save loads into the world with empty pipeline caches and `bAsyncPipelines=1`
- **THEN** no world frame waits 250 ms or more for compiles, and the log counts the pipelines built in the
  background and the draws left out while they were building

#### Scenario: Object appears when its pipeline is ready
- **WHEN** a draw was left out because its pipeline was building
- **THEN** it is drawn from the first frame after the pipeline is ready, normally within one second

#### Scenario: Turned off
- **WHEN** `bAsyncPipelines=0`
- **THEN** every draw waits for its pipeline, as before this change

### Requirement: Menus and one-off renders stay complete
In menus, the loading screen's own image and renders the game makes once (such as the local map), every draw SHALL
wait for its pipeline as before. A pipeline that can be linked quickly from prepared parts SHALL still be linked before the draw.

#### Scenario: Menus stay complete
- **WHEN** the inventory, the map or a loading screen is open
- **THEN** every draw waits for its pipeline as before, and nothing in them is left out

#### Scenario: Local map after a cold load
- **WHEN** the player walks out of a cell soon after a cold load and opens the local map
- **THEN** the map shows the cell without holes

### Requirement: Pipelines the world waits for come first
Background pipeline builds for draws that are being left out SHALL be started before the remaining start-up prewarm
entries.

#### Scenario: Prewarm still running in the world
- **WHEN** the player is in the world while the prewarm still has entries left and a draw is left out
- **THEN** that draw's pipeline is built before the prewarm builds more entries
