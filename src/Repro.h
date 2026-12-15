// Repro scripts: a block of console lines and @directives that reproduces a bug the same way on every machine.
//
// Run one by pasting it into the console (Ctrl+V) when its first line is "@repro <title>", or with the console
// command "repro <file>". "repro" alone runs the clipboard, "repro stop" ends a running script.
//
//   @repro WarehouseLock push-out after moveto
//   @fps 60
//   coc WarehouseLock
//   player.moveto 0002B5C7
//   @wait 1s
//   @expect player.GetPos X == 1523.76 +- 0.05
//
// Lines run in order until one waits; a menu or the console pauses the script with the game. Commands that load an
// area (coc, moveto, PositionWorld, ...) wait for the load and its background references before the next line.
// Under @fps, time waits are counted in frames (@wait 1s at @fps 60 is 60 frames). Directives:
//   @repro <title>              first line; names the run
//   @fps <N> | off              fixed game step of 1/N s per frame (and the frame cap), for frame-rate bugs
//   @wait <N>s | <N>ms | <N>f   game time or frames; "@wait load" waits for any pending load
//   @hold <input> <duration>    holds a control (forward, jump, attack, ...) or key:<DIK> for the duration
//   @view first | third         puts the camera in first or third person
//   @press / @release <input>   holds until released ("@release all"); @tap <input> presses for one frame
//   @expect <expr> <op> <value> [+- <tol>]   checks a value: ==, !=, <, <=, >, >= (< and > take no tolerance)
//   @let <name> = <expr>        keeps a value; later lines read it as $name ("@expect $x0 - player.GetPos X > 4")
//   @ref <name> = <expr>        keeps the reference an expression returns
//                               ("@ref box = player.PlaceAtMe 0001C6D1 1 55 0"); $name reads as its form ID
//                               ("$box.GetPos Z", "prid $box")
//   @print <expr>               logs a value; @echo <text> logs text
//   @screenshot <name>          saves the next frame as Repro_<name>.png beside the game
//   @keep                       leave the world as the script left it (no restore)
// A script's SetINI of [HAVOK] bPhysicsInterpolation takes effect at once (the game otherwise reads it at startup).
// When the script ends (or stops early) everything is put back in reverse: held inputs, @fps, @view, game and INI
// settings changed with SetGS/SetINI (and the time multiplier), the debug toggles (tgm, tai, tcl, ...), then the world
// from a save made at the start. Loading another game or quitting mid-run puts the settings back and leaves the world.
// Each run owns a unique recovery save. Repro.log records its path before the first step so it can be loaded
// after an interruption. A failed restore leaves that save in place and fails the run.
// Results go to the console and to Repro.log next to the game.
#ifndef REPRO_H
#define REPRO_H

class Script;

namespace Repro
{
extern bool bActive;

// Main::OnIdle, once per frame after the timer update; only does work while a script runs.
void Tick();
inline void Update()
{
    if (bActive)
        Tick();
}

// Whether a single line or a multi-line text starts a repro script (first non-blank/comment line is "@repro").
bool IsScript(const char* apFirstLine);
bool IsScriptText(const char* apText);
// Starts a script from its text; apSource names where it came from (clipboard, a file). False on errors,
// which are printed to the console.
bool Start(const char* apText, const char* apSource);
// The console's "repro" command: "repro", "repro <file>", "repro stop". False when the line is not one.
bool ConsoleCommand(const char* apLine);
// Ends the running script early, at the next frame; teardown still runs.
void Stop(const char* apReason);
// The game is closing: puts back settings before they are written to the INI. Nothing when no script runs.
void Shutdown();
// A successful player MoveTo deliberately stops the interpreter. Distinguish it from failed dispatch.
void OnPlayerMoved(const Script* apScript);
void OnCommandFailure(const Script* apScript);
// The temporary save must not rotate backups or become the player's most recent save.
bool IsRecoverySave(const char* apName);
// A save has loaded or the game is going back to the main menu. Unless the script itself asked for it, the
// script stops and its world is not restored, since the player chose another one.
void OnWorldReplaced();
}  // namespace Repro

#endif
