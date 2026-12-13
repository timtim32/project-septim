// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsdevices/xenon/xinputmanager.cpp).
#include "BSShared/XInputManager.h"

#if defined(XENON) || defined(VIBLIVION_SDL)
#ifndef XENON
#include "Port/Platform.h"
#include <stdlib.h>
#include <string.h>

// The XInput calls the pads make, answered from SDL game controllers.
#ifndef ERROR_SUCCESS
#define ERROR_SUCCESS 0
#endif
#ifndef ERROR_DEVICE_NOT_CONNECTED
#define ERROR_DEVICE_NOT_CONNECTED 1167
#endif
enum { XINPUT_FLAG_GAMEPAD = 1 };
typedef UInt16 WORD;

static UInt32 XInputGetState(UInt32 auiPad, XINPUT_STATE* apState)
{
    port::XPadState kPad;
    if (!port::InputPollXPad(auiPad, kPad))
        return ERROR_DEVICE_NOT_CONNECTED;
    apState->dwPacketNumber++;
    apState->Gamepad.wButtons = kPad.usButtons;
    if ((kPad.usButtons & 0x0320) == 0x0320)
        apState->Gamepad.wButtons &= ~0x0020;   // L + R + Minus toggles the stats overlay (FpsUnlock::DrawStats), not Wait
    apState->Gamepad.bLeftTrigger = kPad.ucLeftTrigger;
    apState->Gamepad.bRightTrigger = kPad.ucRightTrigger;
    apState->Gamepad.sThumbLX = kPad.sThumbLX;
    apState->Gamepad.sThumbLY = kPad.sThumbLY;
    apState->Gamepad.sThumbRX = kPad.sThumbRX;
    apState->Gamepad.sThumbRY = kPad.sThumbRY;
    return ERROR_SUCCESS;
}

static UInt32 XInputGetCapabilities(UInt32 auiPad, UInt32, XINPUT_CAPABILITIES* apCaps)
{
    port::XPadState kPad;
    if (!port::InputPollXPad(auiPad, kPad))
        return ERROR_DEVICE_NOT_CONNECTED;
    memset(apCaps, 0, sizeof(*apCaps));
    apCaps->Type = 1;   // XINPUT_DEVTYPE_GAMEPAD
    return ERROR_SUCCESS;
}

static UInt32 XInputSetState(UInt32 auiPad, XINPUT_VIBRATION* apVibration)
{
    port::InputRumbleXPad(auiPad, apVibration->wLeftMotorSpeed, apVibration->wRightMotorSpeed);
    return ERROR_SUCCESS;
}
#endif

SInt32 XInputManager::iStartPad = -1;

// GLOBAL PC1.2.1 - XB1.2.1 0x82A83FC4 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
UInt32 XInputManager::auiPadData[4];

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x825A5350 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
XGamePad::XGamePad()
{
    kState.dwPacketNumber = 0;
    kState.Gamepad.sThumbLX = 0;
    kState.Gamepad.sThumbLY = 0;
    kState.Gamepad.sThumbRX = 0;
    kState.Gamepad.sThumbRY = 0;
    kState.Gamepad.wButtons = 0;
    bActive = false;
    memset(asButtonValue, 0, sizeof(asButtonValue));
    memset(aucButtonState, 0, sizeof(aucButtonState));
    for (SInt32 i = 0; i < 4; i++)
        auiButtonMask[i] = 0;
    for (SInt32 i = 0; i < 4; i++)
        auiDeadZone[i] = 0x3332;
    for (SInt32 i = 0; i < 4; i++)
        auiPadB8[i] = 0;
    memset(&kCaps, 0, sizeof(kCaps));
    iRumbleDuration = 0;
    uiThumbsHeldTime = 0;
    iDevice = -1;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x825A5018 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
SInt16 XGamePad::GetDigitalValue(SInt32 aiButton)
{
    UInt32 uiDown;
    switch (aiButton)
    {
    case 1:
        uiDown = kState.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_UP;
        break;
    case 2:
        uiDown = kState.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_DOWN;
        break;
    case 4:
        uiDown = kState.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_RIGHT;
        break;
    case 5:
        uiDown = kState.Gamepad.wButtons & XINPUT_GAMEPAD_DPAD_LEFT;
        break;
    case 6:
        uiDown = kState.Gamepad.wButtons & XINPUT_GAMEPAD_START;
        break;
    case 7:
        uiDown = kState.Gamepad.wButtons & XINPUT_GAMEPAD_BACK;
        break;
    case 8:
        uiDown = kState.Gamepad.wButtons & XINPUT_GAMEPAD_LEFT_THUMB;
        break;
    case 9:
        uiDown = kState.Gamepad.wButtons & XINPUT_GAMEPAD_RIGHT_THUMB;
        break;
    case 10:
        uiDown = kState.Gamepad.wButtons & XINPUT_GAMEPAD_A;
        break;
    case 11:
        uiDown = kState.Gamepad.wButtons & XINPUT_GAMEPAD_B;
        break;
    case 12:
        uiDown = kState.Gamepad.wButtons & XINPUT_GAMEPAD_X;
        break;
    case 13:
        uiDown = kState.Gamepad.wButtons & XINPUT_GAMEPAD_Y;
        break;
    case 14:
        uiDown = kState.Gamepad.wButtons & XINPUT_GAMEPAD_RIGHT_SHOULDER;
        break;
    case 15:
        uiDown = kState.Gamepad.wButtons & XINPUT_GAMEPAD_LEFT_SHOULDER;
        break;
    default:
        return 0;
    }
    if (uiDown)
        return 0x7FFF;
    return 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x825A5130 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XGamePad::UpdateButton(SInt32 aiButton, UInt32 auiDelta)
{
    UInt32 uiMask = 1 << aiButton;
    UInt8 ucOld = aucButtonState[aiButton];
    SInt16 sValue = asButtonValue[aiButton];
    if (sValue)
    {
        UInt8 ucState = sValue < 0 ? 0x81 : 1;
        if ((ucState ^ ucOld) & 0x80)
            ucState |= 8;
        if (!(ucOld & 1))
        {
            ucState |= 0x18;
            auiButtonMask[1] |= uiMask;
        }
        auiButtonMask[0] |= uiMask;
        aucButtonState[aiButton] = ucState;
    }
    else if (ucOld & 1)
    {
        auiButtonMask[2] |= uiMask;
        aucButtonState[aiButton] = 0xA;
    }
    else
        aucButtonState[aiButton] = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x825A51E0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XGamePad::SetAxis(SInt32 aiButton, SInt16 asValue)
{
    asButtonValue[aiButton] = asValue;
    if (asValue > 0)
    {
        asButtonValue[aiButton + 1] = asValue;
        asButtonValue[aiButton + 2] = 0;
    }
    else if (asValue < 0)
    {
        asButtonValue[aiButton + 1] = 0;
        asButtonValue[aiButton + 2] = -asValue;
    }
    else
    {
        asButtonValue[aiButton + 2] = 0;
        asButtonValue[aiButton + 1] = 0;
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x825A5430 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool XGamePad::Activate()
{
    if ((SInt32)iDevice < 0 || XInputGetCapabilities(iDevice, XINPUT_FLAG_GAMEPAD, &kCaps))
        return false;
    for (SInt32 i = 0; i < 4; i++)
        auiDeadZone[i] = 0x3332;
    for (SInt32 i = 0; i < 4; i++)
        auiPadB8[i] = 0;
    bActive = true;
    bConnected = true;
    bJustConnected = true;
    return true;
}

// Clamps a thumbstick axis to the +-0x7FFF button range, zero inside the dead zone.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
static inline SInt16 ThumbValue(SInt16 asValue, SInt32 aiDeadZone)
{
    if (abs(asValue) <= aiDeadZone)
        asValue = 0;
    float fValue = asValue;
    if (fValue > 32767.0f)
        return 0x7FFF;
    if (fValue < -32767.0f)
        return -0x7FFF;
    return asValue;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x825A54D0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XGamePad::Update(UInt32 auiDelta)
{
    bool bWasConnected = bConnected;
    bConnected = XInputGetState(iDevice, &kState) == ERROR_SUCCESS;
    bJustDisconnected = bWasConnected && !bConnected;
    bJustConnected = !bWasConnected && bConnected;
    if (!bConnected)
    {
        if (bJustDisconnected && bActive)
            Deactivate();
        return;
    }
    if (bJustConnected || !bActive)
        Activate();
    if (!bActive)
        return;
    asButtonValue[1] = GetDigitalValue(1);
    asButtonValue[2] = -GetDigitalValue(2);
    asButtonValue[0] = asButtonValue[asButtonValue[1] ? 1 : 2];
    asButtonValue[5] = -GetDigitalValue(5);
    asButtonValue[4] = GetDigitalValue(4);
    asButtonValue[3] = asButtonValue[asButtonValue[4] ? 4 : 5];
    for (SInt32 i = 6; i <= 13; i++)
        asButtonValue[i] = GetDigitalValue(i);
    asButtonValue[15] = GetDigitalValue(15);
    asButtonValue[14] = GetDigitalValue(14);
    SInt32 iTrigger = kState.Gamepad.bLeftTrigger >= XINPUT_GAMEPAD_TRIGGER_THRESHOLD ? kState.Gamepad.bLeftTrigger : 0;
    asButtonValue[16] = iTrigger * 0x7FFF / 255;
    iTrigger = kState.Gamepad.bRightTrigger >= XINPUT_GAMEPAD_TRIGGER_THRESHOLD ? kState.Gamepad.bRightTrigger : 0;
    asButtonValue[17] = iTrigger * 0x7FFF / 255;
    SetAxis(21, ThumbValue(kState.Gamepad.sThumbLX, XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE));
    SetAxis(18, ThumbValue(kState.Gamepad.sThumbLY, XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE));
    SetAxis(27, ThumbValue(kState.Gamepad.sThumbRX, XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE));
    SetAxis(24, ThumbValue(kState.Gamepad.sThumbRY, XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE));
    auiButtonMask[3] = 0;
    auiButtonMask[2] = 0;
    auiButtonMask[1] = 0;
    auiButtonMask[0] = 0;
    for (SInt32 i = 0; i < 30; i++)
        UpdateButton(i, auiDelta);
    if ((auiButtonMask[0] & 0xC0) == 0xC0)
        uiThumbsHeldTime += auiDelta;
    else
        uiThumbsHeldTime = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x825A5988 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XInputManager::UpdateRumble(UInt32 auiDelta)
{
    for (SInt32 i = 0; i < 4; i++)
    {
        XGamePad& kPad = kPads[i];
        if (kPad.bActive && kPad.iRumbleDuration)
        {
            kPad.iRumbleDuration -= auiDelta;
            if ((SInt32)kPad.iRumbleDuration <= 0)
            {
                XINPUT_VIBRATION kVibration;
                kVibration.wLeftMotorSpeed = 0;
                kVibration.wRightMotorSpeed = 0;
                kPad.iRumbleDuration = 0;
                XInputSetState(kPad.iDevice, &kVibration);
            }
        }
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x825A59F8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XInputManager::DeactivateAll()
{
    for (SInt32 i = 3; i >= 0; i--)
    {
        if (kPads[i].bActive)
            kPads[i].Deactivate();
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825A5A68 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XInputManager::Poll(UInt32 auiDelta)
{
    iStartPad = -1;
    for (UInt32 i = 0; i < 4; i++)
    {
        kPads[i].Update(auiDelta);
        if ((kPads[i].aucButtonState[6] & 0x10) || (kPads[i].aucButtonState[10] & 0x10))
            iStartPad = i;
    }
    UpdateRumble(auiDelta);
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x825A5AE8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
SInt32 XInputManager::Init()
{
    bChange = false;
    kPads[0].iDevice = 0;
    kPads[2].iDevice = 2;
    kPads[1].iDevice = 1;
    kPads[3].iDevice = 3;
    Poll(0);
    SInt32 iCount = kPads[0].bConnected ? 1 : 0;
    if (kPads[1].bConnected)
        iCount++;
    if (kPads[2].bConnected)
        iCount++;
    if (kPads[3].bConnected)
        iCount++;
    return iCount;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x825A5B88 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
XInputManager::XInputManager()
{
    Init();
    auiPadData[0] = 0;
    auiPadData[1] = 0;
    auiPadData[2] = 0;
    auiPadData[3] = 0;
}

// Name src: FNV PDB. Args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x825A5320 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
bool XInputManager::SomeonePressedStart(SInt32* apPad)
{
    if (iStartPad != -1)
    {
        if (apPad)
            *apPad = iStartPad;
        return true;
    }
    return false;
}

// Name src: FNV PDB. Args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x825A4F78 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XGamePad::Rumble(float afLeft, float afRight, UInt32 auiDuration)
{
    XINPUT_VIBRATION kVibration;
    kVibration.wLeftMotorSpeed = (WORD)afLeft > 1 ? 0xFFFF : (WORD)(afLeft * 65535.0f);
    kVibration.wRightMotorSpeed = (WORD)afRight > 1 ? 0xFFFF : (WORD)(afRight * 65535.0f);
    iRumbleDuration = auiDuration;
    XInputSetState(iDevice, &kVibration);
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x825A5260 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void XGamePad::SetButtonState(SInt32 aiButton, UInt32 auiState)
{
    if (aiButton >= 30)
        return;
    aucButtonState[aiButton] = auiState;
    if (!auiState)
    {
        auiButtonMask[0] &= !(1 << aiButton);
        auiButtonMask[1] &= !(1 << aiButton);
        auiButtonMask[2] &= !(1 << aiButton);
        auiButtonMask[3] &= !(1 << aiButton);
    }
}
#endif  // XENON || VIBLIVION_SDL
