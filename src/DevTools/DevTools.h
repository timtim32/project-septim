// Development tools: the live control channel (vibctl), structured events and the status line. Built only with the
// CMake option VIBLIVION_DEV_TOOLS (default on, off for release packages and the Switch); without it every call here
// is an inline no-op, so callers need no #ifdef of their own.
//
// Events are short records (time, frame, type, text) in a fixed ring that any thread may write; vibctl reads them
// with `vibctl events`. The text is free form, with key=value fields where a reader wants to filter or compare.
#ifndef DEVTOOLS_DEVTOOLS_H
#define DEVTOOLS_DEVTOOLS_H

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
// Copies the events with sequence number > auiAfter, oldest first, into apOut (at most aiMax); returns the count.
// *apDropped gets how many matching events the ring had already overwritten.
int ReadEvents(uint64_t auiAfter, EventRecord* apOut, int aiMax, uint64_t* apDropped);
#endif
}

#endif
