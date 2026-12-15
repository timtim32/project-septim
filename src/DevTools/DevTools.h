// Development tools: the live control channel (vibctl), structured events and the status line. Built only with the
// CMake option VIBLIVION_DEV_TOOLS (default on, off for release packages and the Switch); without it every call here
// is an inline no-op, so callers need no #ifdef of their own.
//
// Events are short records (time, frame, type, text) in a fixed ring that any thread may write; vibctl reads them
// with `vibctl events`. The text is free form, with key=value fields where a reader wants to filter or compare.
#ifndef DEVTOOLS_DEVTOOLS_H
#define DEVTOOLS_DEVTOOLS_H

#include <stdarg.h>
#include <stdint.h>

namespace devtools
{
enum EventType
{
    EV_LOAD,         // load phases: process start, main menu, load started, in world, shaders idle
    EV_SETTING,      // a setting changed (old -> new)
    EV_SHADER,       // a shader module compiled, failed or was reloaded
    EV_PIPELINE,     // a pipeline was created
    EV_CELL,         // a cell was attached
    EV_VALIDATION,   // a Vulkan validation message (VIBLIVION_VALIDATION=1)
    EV_WARNING,      // anything the renderer or game logs as a problem
    EV_COMMAND,      // a vibctl command and its result
    EV_COUNT
};

// The type's name as vibctl filters on it ("load", "setting", ...); null for an unknown value.
const char* EventTypeName(int aiType);

#ifdef VIBLIVION_DEV_TOOLS
// Records an event; printf-style text, cut at 240 characters. Safe from any thread, never blocks.
void Event(EventType aeType, const char* apFormat, ...)
#if defined(__GNUC__) || defined(__clang__)
    __attribute__((format(printf, 2, 3)))
#endif
    ;
// The game frame events are stamped with; set by the game at the start of each frame.
void SetFrame(uint64_t auiFrame);
uint64_t GetFrame();
// Seconds since the process started (the events' time base).
double Now();
#else
inline void Event(EventType, const char*, ...) {}
inline void SetFrame(uint64_t) {}
inline uint64_t GetFrame() { return 0; }
inline double Now() { return 0.0; }
#endif

// One recorded event, as copied out of the ring.
struct EventRecord
{
    uint64_t uiSeq;     // 1-based, increasing; a gap means the ring overwrote entries
    double fTime;
    uint64_t uiFrame;
    int iType;
    char acText[240];
};

#ifdef VIBLIVION_DEV_TOOLS
// The control channel. Start (once, with the user folder that gets vibctl.port) begins listening on 127.0.0.1;
// Tick runs on the main thread at the frame's safe point (after the overlay's button actions): it stamps the frame
// and runs the commands that arrived. See README "Live control".
void Start(const char* apUserDir);
void Tick();
// Interface::PrintLine's text, so `vibctl console` can return what a command printed.
void ConsoleLine(const char* apFormat, va_list aArgs);
// The status line's text, or null when it is hidden (60 s after the last command; shader errors show for 10 s).
const char* StatusText();
// The frame of the newest event of a type (0: none yet), for `wait shaders-idle`.
uint64_t LastEventFrame(EventType aeType);
// Render probes (Probes.cpp): probe mode on or off (as the first probe query and `probe off` do); the crosshair's
// draw and terms as one line for the overlay, refreshed twice a second while probe mode is on; the buffer view
// names (index = DebugViewParams::iProbeView).
void SetProbeMode(bool abOn);
const char* ProbeCrosshairText();
// World commands (World.cpp): around a save, the actors `vibctl freeze` holds get their processing as it was before
// the freeze, so the save never stores them frozen; after it they are frozen again.
void BeforeSave();
void AfterSave();
// Releases every actor `vibctl freeze` holds (vibctl quit, the run's time limit); returns how many.
int ReleaseAllFrozen();
extern const char* const kProbeViewNames[];
extern const int kProbeViewCount;
#else
inline void Start(const char*) {}
inline void Tick() {}
inline void ConsoleLine(const char*, va_list) {}
inline const char* StatusText() { return nullptr; }
inline void SetProbeMode(bool) {}
inline const char* ProbeCrosshairText() { return ""; }
inline void BeforeSave() {}
inline void AfterSave() {}
inline int ReleaseAllFrozen() { return 0; }
#endif

#ifdef VIBLIVION_DEV_TOOLS
// Copies the events with sequence number > auiAfter, oldest first, into apOut (at most aiMax); returns the count.
// *apDropped gets how many matching events the ring had already overwritten.
int ReadEvents(uint64_t auiAfter, EventRecord* apOut, int aiMax, uint64_t* apDropped);
#endif
}  // namespace devtools

#endif
