# shader-hot-reload Specification

## Purpose
Lets shader work be seen while the game runs: hand-written GLSL lives in files, a development build picks up an edit
within seconds without a restart, and a broken edit never takes the picture away.

## Requirements

### Requirement: Shader sources are files
Every hand-written run-time GLSL source SHALL be kept as a file in the repository, not as text inside C++ code. Shaders
the game generates (translated original shaders, fixed function) SHALL stay generated.

#### Scenario: Editing a replacement shader
- **WHEN** a developer wants to change a replacement shader
- **THEN** they edit a `.glsl` file, not a string in a C++ source

### Requirement: Embedded in every build
The shader files SHALL be built into the game, so a build reads no shader files at run time unless it is a development
build reading the source tree. The game SHALL render the same with the embedded sources as before the move.

#### Scenario: Release build
- **WHEN** a release package runs on a machine without the source tree
- **THEN** every effect and replacement shader works

#### Scenario: Same image after the move
- **WHEN** the same frame is rendered with the game before and after the move to files
- **THEN** the images are identical

### Requirement: Development builds read the source tree
A development build SHALL compile its shaders from the shader files in the source tree it was built from, when that
tree exists, and SHALL fall back to the embedded sources when it does not.

#### Scenario: Worktree build
- **WHEN** a development build from a worktree starts
- **THEN** it compiles the shader files from that worktree

### Requirement: Reload on command
`vibctl reload-shaders` SHALL recompile the shader files that changed since they were last compiled and use the new
modules from the next frame on, for every pipeline that used them. The reply SHALL give the files, the module count and
the time taken.

#### Scenario: Edited effect
- **WHEN** a post effect's shader file is edited and `vibctl reload-shaders` is run
- **THEN** the next frames show the edit, with no restart, and an event of type `shader` lists the compile

### Requirement: Reload on save
While a development build runs, saving a shader file SHALL reload it as `reload-shaders` does, within two seconds,
with no command needed.

#### Scenario: Watching along
- **WHEN** the agent saves an edit to the shader of a focused model
- **THEN** the model on screen changes within two seconds, and the status line names the reloaded file

### Requirement: A failed compile keeps the old shader
When a changed shader file does not compile, the game SHALL keep drawing with the last working version, SHALL record a
compile-failed event with the file, line and message, and SHALL show the error on the status line.

#### Scenario: Syntax error
- **WHEN** a shader file is saved with a syntax error
- **THEN** the image does not change, `vibctl events --type shader` gives the file, line and error text, and the game
  keeps running
