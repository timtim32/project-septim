// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/XInputManager.h).
#ifndef BSSHARED_XINPUTMANAGER_H
#define BSSHARED_XINPUTMANAGER_H

#include "Types.h"

#if defined(XENON) || defined(VIBLIVION_SDL)
#ifndef XENON
// XInput's shapes; XInputManager.cpp fills them from SDL game controllers.
struct XINPUT_GAMEPAD { UInt16 wButtons; UInt8 bLeftTrigger, bRightTrigger; SInt16 sThumbLX, sThumbLY, sThumbRX, sThumbRY; };
struct XINPUT_STATE { UInt32 dwPacketNumber; XINPUT_GAMEPAD Gamepad; };
struct XINPUT_VIBRATION { UInt16 wLeftMotorSpeed, wRightMotorSpeed; };
struct XINPUT_CAPABILITIES { UInt8 Type, SubType; UInt16 Flags; XINPUT_GAMEPAD Gamepad; XINPUT_VIBRATION Vibration; };
enum
{
    XINPUT_GAMEPAD_DPAD_UP = 0x0001, XINPUT_GAMEPAD_DPAD_DOWN = 0x0002, XINPUT_GAMEPAD_DPAD_LEFT = 0x0004,
    XINPUT_GAMEPAD_DPAD_RIGHT = 0x0008, XINPUT_GAMEPAD_START = 0x0010, XINPUT_GAMEPAD_BACK = 0x0020,
    XINPUT_GAMEPAD_LEFT_THUMB = 0x0040, XINPUT_GAMEPAD_RIGHT_THUMB = 0x0080, XINPUT_GAMEPAD_LEFT_SHOULDER = 0x0100,
    XINPUT_GAMEPAD_RIGHT_SHOULDER = 0x0200, XINPUT_GAMEPAD_A = 0x1000, XINPUT_GAMEPAD_B = 0x2000,
    XINPUT_GAMEPAD_X = 0x4000, XINPUT_GAMEPAD_Y = 0x8000,
    XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE = 7849, XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE = 8689,
    XINPUT_GAMEPAD_TRIGGER_THRESHOLD = 30,
};
#endif
// One XInput pad. Oblivion's copy is 0xC8 bytes; only the members the ported callers touch are named.
// Type location src: FNV PDB.
class XGamePad
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825A5350 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    XGamePad();
    // 0x7FFF while the digital button behind input aiButton is down.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825A5018 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    SInt16 GetDigitalValue(SInt32 aiButton);
    // Updates the state flags and held/pressed/released masks of one button.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825A5130 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void UpdateButton(SInt32 aiButton, UInt32 auiDelta);
    // Stores an axis and splits it into its positive and negative half buttons.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825A51E0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void SetAxis(SInt32 aiButton, SInt16 asValue);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825A5430 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool Activate();
    // Reads the pad and rebuilds every button value.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825A54D0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Update(UInt32 auiDelta);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Deactivate()
    {
        for (SInt32 i = 0; i < 4; i++)
            auiDeadZone[i] = 0x3332;
        for (SInt32 i = 0; i < 4; i++)
            auiPadB8[i] = 0;
        bActive = false;
        auiButtonMask[0] = 0;
        auiButtonMask[2] = 0;
        auiButtonMask[3] = 0;
        auiButtonMask[1] = 0;
    }
    // Stores a button's state; clearing it also drops the button from the held masks.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825A5260 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void SetButtonState(SInt32 aiButton, UInt32 auiState);
    // Runs the motors at the given strengths (0..1) for auiDuration milliseconds.
    // Name src: FNV PDB. Args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825A4F78 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Rumble(float afLeft, float afRight, UInt32 auiDuration);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    SInt16 GetButtonValue(UInt32 auiButton) { return asButtonValue[auiButton]; }

    XINPUT_STATE kState;            // 00 last XInputGetState result. Name src: inferred
    SInt16 asButtonValue[30];       // 10 analog value per button. Name src: inferred
    UInt8 aucButtonState[30];       // 4C toggle-flag bits per button. Name src: inferred
    UInt8 pad6A[2];                 // 6A. Name src: inferred
    UInt32 auiButtonMask[4];        // 6C per-button bit masks, cleared with the button. Name src: inferred
    bool bActive;                   // 7C. Name src: FNV PDB
    UInt8 pad7D[0x84 - 0x7D];       // 7D. Name src: inferred
    UInt32 iRumbleDuration;         // 84. Name src: FNV PDB
    UInt32 uiThumbsHeldTime;        // 88 time both thumbsticks have been held down. Name src: inferred
    UInt32 iDevice;                 // 8C XInput user index, -1 until assigned. Name src: FNV PDB
    XINPUT_CAPABILITIES kCaps;      // 90. Name src: inferred
    bool bConnected;                // A4. Name src: inferred
    bool bJustConnected;            // A5. Name src: inferred
    bool bJustDisconnected;         // A6. Name src: inferred
    UInt8 padA7;                    // A7. Name src: inferred
    UInt32 auiDeadZone[4];          // A8 thumbstick dead zones, 0x3332 each. Name src: inferred
    UInt32 auiPadB8[4];             // B8. Name src: inferred
};

// The four pads; the Xbox Controls object derives from it.
// Type location src: FNV PDB.
class XInputManager
{
public:
    enum { NUM_BUTTONS = 30 };

    XGamePad kPads[4];              // 000. Name src: inferred
    bool bChange;                   // 320. Name src: inferred
    UInt8 aucPad321[3];             // 321. Name src: inferred
    UInt32 uiActivePad;             // 324 pad that drives the game. Name src: inferred

    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825A5B88 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    XInputManager();
    // Assigns the pad device indices and polls once; returns the number of connected pads.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825A5AE8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    SInt32 Init();
    // Polls every pad; auiDelta is the frame time in milliseconds.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825A5A68 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Poll(UInt32 auiDelta);
    // Counts down the rumble of every pad and stops it once it runs out.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825A5988 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void UpdateRumble(UInt32 auiDelta);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825A59F8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void DeactivateAll();
    // Cleared by the constructor, otherwise unused.
    // Name src: inferred.
    // GLOBAL PC1.2.1 - XB1.2.1 0x82A83FC4 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static UInt32 auiPadData[4];
    // Stops the rumble of every pad.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825A52D8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void StopAllRumble();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool IsPadActive(SInt32 aiPad)
    {
        if (aiPad >= 0 && aiPad <= 3)
            return kPads[aiPad].bActive;
        return false;
    }
    // Pad that pressed start, if any.
    // Name src: FNV PDB. Args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x825A5320 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static bool SomeonePressedStart(SInt32* apPad);
    // Pad whose start press is pending, -1 for none.
    // Name src: inferred.
    // GLOBAL PC1.2.1 - XB1.2.1 0x82A4D9B8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static SInt32 iStartPad;

    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    SInt32 GetButtonValue(UInt32 auiButton)
    {
        if (uiActivePad <= 3)
            return kPads[uiActivePad].GetButtonValue(auiButton);
        return 0;
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    UInt32 GetButtonState(UInt32 auiButton)
    {
        if (uiActivePad <= 3)
            return kPads[uiActivePad].aucButtonState[auiButton];
        return 0;
    }
    // Name src: inferred. Bounds-checked GetButtonState
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    UInt32 GetButtonStateChecked(SInt32 aiButton)
    {
        if (uiActivePad <= 3 && aiButton < NUM_BUTTONS)
            return kPads[uiActivePad].aucButtonState[aiButton];
        return 0;
    }
    // Rumbles the active pad.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Rumble(float afLeft, float afRight, UInt32 auiDuration)
    {
        if (uiActivePad <= 3)
            kPads[uiActivePad].Rumble(afLeft, afRight, auiDuration);
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void SetButtonState(UInt32 auiButton, UInt32 auiState)
    {
        if (uiActivePad <= 3)
            kPads[uiActivePad].SetButtonState(auiButton, auiState);
    }
};
#endif  // XENON || VIBLIVION_SDL

#endif
