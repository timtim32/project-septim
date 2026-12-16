// The channel's world commands (World.cpp: move, freeze, unfreeze, ref, refs) and the Commands.cpp helpers they
// share. Inside the control channel only; the rest of the game calls DevTools.h.
#ifndef DEVTOOLS_WORLD_H
#define DEVTOOLS_WORLD_H

#include "DevTools/Channel.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Types.h"

#include <string>
#include <vector>

class TESForm;
class TESObjectREFR;

namespace devtools
{
// ---- Commands.cpp ---------------------------------------------------------------------------------------------------
bool InWorld();
std::string Hex(UInt32 auiId);
std::string FormName(TESForm* apForm);  // editor ID, or the form ID in hex
float WrapDegrees(float afDeg);

struct CameraInfo
{
    NiPoint3 kPos;
    float fHeading = 0.0f, fPitch = 0.0f;  // degrees; pitch positive looks down
    float fFovX = 0.0f, fFovY = 0.0f;  // degrees
    bool bFree = false;
};
CameraInfo GetCameraInfo();

// A line of Viblivion-marks.txt (F10 Cheats > Teleport > Mark spot).
struct Mark
{
    std::string kName, kKind, kPlace;
    float x, y, z, fHeading, fPitch, fHour;
    int iMode;  // 0 the player, 1 the player with collision off, 2 the free camera
};
// The mark of that name (exact, else the last one it starts, as bench.py), or false with arError listing the marks.
bool FindMark(const std::string& akName, Mark& arMark, std::string& arError);
// Whether the player is in the mark's worldspace or interior.
bool MarkIsHere(const Mark& m);

// ---- World.cpp ------------------------------------------------------------------------------------------------------
// A reference from a form ID in hex, `player` or `crosshair`, loaded (3D and a parent cell); null with arError and
// arCode ("args", "unknown", "state") when it is not.
TESObjectREFR* ResolveRef(const std::string& akRef, std::string& arError, std::string& arCode);
CommandStatus CmdMove(Command& c);
CommandStatus CmdFreeze(Command& c);
CommandStatus CmdUnfreeze(Command& c);
CommandStatus CmdRef(Command& c);
CommandStatus CmdRefs(Command& c);
// ---- Casters.cpp ----------------------------------------------------------------------------------------------------
CommandStatus CmdCasters(Command& c);
// The world hold (freeze world / unfreeze world, add-frozen-ab-compare): BSTimer's hold and the renderer's per-frame
// inputs. SetWorldHold logs an event with the reason when it changes; WorldHeldFrame is the frame the hold began.
void SetWorldHold(bool abHold, const char* apWhy);
bool WorldHeld();
uint64_t WorldHeldFrame();
// Once per frame (CommandsFrame): a load or a move to another worldspace or interior releases the hold.
void WorldFrame(bool abLoading);
}  // namespace devtools

#endif
