# loading-screen Specification

## Purpose
TBD - created by archiving change add-loading-feedback. Update Purpose after archive.

## Requirements

### Requirement: Loading screen until the game's first image
From the moment the renderer exists until the game's start-up is done and it presents its own first image (an intro
movie or the main menu), the game window SHALL show a loading screen at least four times a second, also while the
game's main thread is busy. It SHALL use the launcher's look: the dark background, "Project Septim" and the
launcher's fonts.

#### Scenario: First start
- **WHEN** a player presses Play for the first time
- **THEN** the game window shows the loading screen within one second, and it stays until the intro or main menu

#### Scenario: Intro movies during loading
- **WHEN** the intro movies (the logos and the legal page) play while the game loads, as in the original
- **THEN** each movie shows with its picture and sound, and the loading screen shows before the first movie, between
  movies and after the last one, whenever no movie frame came for 250 ms

#### Scenario: Black start-up frames
- **WHEN** the game presents a black frame right after the renderer starts
- **THEN** the loading screen stays, and the first frame of the game that shows is its intro or main menu

#### Scenario: Main menu loading
- **WHEN** the start-up is done and the engine loads its main menu before showing it
- **THEN** the loading screen keeps updating until the main menu's first frame

#### Scenario: Busy main thread
- **WHEN** the engine loads its game data for several seconds without presenting
- **THEN** the loading screen keeps updating during that time

### Requirement: Step, progress and motion
The loading screen SHALL name the current step: "Starting the renderer", "Preparing shaders", "Starting the game" or
"Loading game data".
A step with a known count SHALL show it as text and as a bar ("Preparing shaders: 340 of 657"). Every step SHALL
show an element that moves on every update, so a working game never looks frozen. After 20 seconds in one step, the
screen SHALL add "This can take a minute on the first start."

#### Scenario: Shaders counted
- **WHEN** the game compiles package shaders at start-up
- **THEN** the screen shows "Preparing shaders" with the number done and the total, and the bar grows

#### Scenario: Step without a count
- **WHEN** the engine loads its game data
- **THEN** the screen shows "Loading game data" and its moving element, without a bar

### Requirement: Shader notice in the world
When a frame in the world waits longer than 250 ms for pipelines or shaders compiled on the render thread, the game
SHALL show a small "Preparing shaders…" notice in a corner of the screen for two seconds. The notice SHALL NOT show
in menus that cover the world, and Original Oblivion SHALL keep it.

#### Scenario: Cold pipeline in the world
- **WHEN** entering a new area makes a frame compile pipelines for 400 ms
- **THEN** the notice shows for two seconds, then goes

#### Scenario: Short compile
- **WHEN** a frame compiles one pipeline in 20 ms
- **THEN** no notice shows
