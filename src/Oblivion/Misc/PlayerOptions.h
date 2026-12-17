// Player options (openspec: player-options): the registry of every player-facing feature this project added, over
// the ini settings that already carry them. The Video menu, the Game Feel page, the master switch Original Oblivion,
// the first-start quality preset, the self-check and later the launcher all read this one table.
//
// A feature has a group (graphics or gameplay), the label of its menu row, its switch setting with the value that
// turns it off (its vanilla value), at most one strength setting, and member settings: every setting the master
// switch forces to its vanilla value. The switch and the strength are members too.
//
// Original Oblivion (General:bOriginalOblivion) swaps live values: on, each member's value goes to a stored copy and
// the live value becomes vanilla; off, the stored copies come back. While it is on, Tick() moves any value written
// since (F10, vibctl, the console) into the stored copy and puts vanilla back, and the ini is written with the stored
// copies, so the file always holds the player's own choices.
#ifndef PLAYEROPTIONS_H
#define PLAYEROPTIONS_H

#include "Types.h"

class Setting;

namespace PlayerOptions
{
enum Group
{
    GROUP_GRAPHICS,
    GROUP_GAMEPLAY
};

struct Member
{
    const char* pKey;   // "iSSAOStrength:Display"
    SInt32 iVanilla;    // the value the original game behaves as (bools 0/1)
};

struct Feature
{
    const char* pId;          // "ao"
    Group eGroup;
    const char* pLabel;       // the menu row's label: "Ambient Occlusion"
    const char* pSwitch;      // the member whose vanilla value turns the feature off
    const char* pStrength;    // the strength member, or 0
    const Member* paMembers;  // switch and strength included
    UInt32 uiMembers;
    bool bDefaultOff;         // the High preset leaves it at the original look (Tonemapping, Chromatic Aberration,
                              // Sun Shafts); all others are on by default
};

UInt32 Count();
const Feature& Get(UInt32 auiIndex);
// The feature with this id, or 0.
const Feature* Find(const char* apId);

// The setting of a member key, or 0 when no setting has that key.
Setting* Resolve(const char* apKey);
// A setting's value as an int (bools 0/1, floats truncated), and the reverse.
SInt32 ValueOf(const Setting* apSetting);
void SetValueOf(Setting* apSetting, SInt32 aiValue);

// Before the ini is read: notes every member's code default (the self-check compares it with the preset's High
// column). After the ini is read: the first-start preset (on platforms that have one) and a stored switch.
void BeforeIniLoad();
void AfterIniLoad();
// The ini had the port's keys but no preset tier: its values are the player's, the first-start preset keeps them.
bool IniFromBefore();

// Original Oblivion.
bool OriginalOn();
void SetOriginal(bool abOn);
// While the switch is on, moves values written since the last call into the stored copies; once per frame.
void Tick();
// Around every write of the whole ini: the stored copies go to the file, the live values stay vanilla.
void BeforeIniWrite();
void AfterIniWrite();

// Whether this setting (or the int/bool it holds) is a member of a registered feature.
bool IsMember(const void* apValue);
// Whether the switch holds this member at its vanilla value now.
bool IsForced(const void* apValue);
// A member's own value: the stored copy while the switch is on, else the live value. False for a non-member.
bool StoredValue(const Setting* apSetting, SInt32& arValue);
// The reason menu rows of members are greyed with while the switch is on.
extern const char* const kpForcedReason;

// The registry's own consistency (every member resolves, every feature has a vanilla switch value, no key twice);
// 0 when all is right, else a static text naming the first failure. The menus add their own row checks.
const char* SelfCheckRegistry();
// The code default noted by BeforeIniLoad, for the default == High assertion.
bool CodeDefault(const char* apKey, SInt32& arValue);
}

#endif
