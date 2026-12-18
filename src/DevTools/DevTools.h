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
    EV_COMBAT,       // melee timing: attack button, attack start with key times, phase changes, hit resolution
    EV_COOP,         // co-op sessions: socket, connections, handshake, refusals, lost peers (src/Coop)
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
// and runs the commands that arrived. See docs/live-control.md.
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

// Shadow caster record (Casters.cpp, add-caster-inspector): `vibctl casters` arms it for one frame; the shadow passes
// then describe each map they consider and the accumulator reports the geometry each map collects. Callers test
// g_bCasterArmed first, so an unarmed frame pays one branch.
struct CasterMap
{
    int iKind = 0;              // 0 a sun cascade, 1 a point-light slot
    int iIndex = 0;             // the cascade or the slot
    bool bDrawn = false;        // drawn this frame; false: kept from uiDrawnFrame
    uint64_t uiDrawnFrame = 0;  // the frame it was last drawn
    float afCenter[3] = {};  // sun: the centre of the cascade's sphere, its radius (half the box) and the depth the
    float fRadius = 0.0f;  // box reaches toward the sun beyond it; the light direction and the box's axes
    float fBack = 0.0f;
    float afDir[3] = {}, afRight[3] = {}, afUp[3] = {};
    float afLight[3] = {};  // point: the light's position and range, and the light
    float fRange = 0.0f;
    const void* pLight = nullptr;
};
#ifdef VIBLIVION_DEV_TOOLS
extern bool g_bCasterArmed;
// A root the shadow passes hide this frame (sky, weather, water, grass, first person, the body, distant land).
// Before the frame's shadow passes: a fresh record; abRecord false (the menu background, a capture into a texture)
// records nothing.
void CasterFrameBegin(bool abRecord);
void CasterExcluded(const char* apName, const void* apRoot);
void CasterMapBegin(const CasterMap& akMap);
void CasterMapEnd();
void CasterGeometry(const void* apGeometry);  // BSShaderAccumulator::RegisterObject while a map is open
// After the frame's shadow passes (also when there were none), with each one's status line.
void CasterFrameDone(const char* apSunStatus, const char* apPointStatus);
// Report.cpp: Shift+F10 / F10 > Debug > Report issue asks for an issue report bundle (Viblivion-reports/); ReportFrame
// builds it over the next frames at the safe point (called from Tick). Nothing outside a loaded world.
void RequestReport();
void ReportFrame();
// The crosshair reference's answer as one line for the F10 overlay, refreshed twice a second while it is shown.
const char* CasterCrosshairText();
#else
constexpr bool g_bCasterArmed = false;
inline void CasterFrameBegin(bool) {}
inline void CasterExcluded(const char*, const void*) {}
inline void CasterMapBegin(const CasterMap&) {}
inline void CasterMapEnd() {}
inline void CasterGeometry(const void*) {}
inline void CasterFrameDone(const char*, const char*) {}
inline void RequestReport() {}
inline void ReportFrame() {}
inline const char* CasterCrosshairText() { return ""; }
#endif

#ifdef VIBLIVION_DEV_TOOLS
// Copies the events with sequence number > auiAfter, oldest first, into apOut (at most aiMax); returns the count.
// *apDropped gets how many matching events the ring had already overwritten.
int ReadEvents(uint64_t auiAfter, EventRecord* apOut, int aiMax, uint64_t* apDropped);
#endif
}  // namespace devtools

#endif
