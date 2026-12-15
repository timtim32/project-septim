// OBSE's input layer over the game's Controls state. The top half is what game code includes (Types.h only).
#pragma once
#ifdef VIBLIVION_OBSE

#include "Types.h"

struct _DIMOUSESTATE2;
class Menu;

namespace OBSEHooks
{
    // Controls::Controls, at the end: binds OBSE to the game's key, mouse and control map arrays.
    void InputInit(char (*apKeyState)[0x100], _DIMOUSESTATE2* apMouseState, UInt8 (*apControlMap)[0x1D],
                   bool abMouseButtonsSwapped);
    // Controls::Poll, at the end: applies disabled/held/hammered/tapped keys and mouse moves, raises key events.
    void InputPoll();
    // Controls::GetBufferedKeyStateChange, once the keyboard check passes: keys queued by MenuTapKey and co.
    // Returns 1 press, 2 release, 0 when none is queued.
    SInt32 InputFakeBufferedKey(UInt32* apKey);
    // InterfaceManager key dispatch, before the top menu's DoKey: true while text input owns that menu's keys
    // (OBSE swapped the menu's DoKey vtable slot for one that always returns true).
    bool MenuKeysDisabled(Menu* apMenu);
}

#endif

// OBSE side; obse_prefix.h defines OBSE_CORE
#ifdef OBSE_CORE

#ifndef DIRECTINPUT_VERSION
#define DIRECTINPUT_VERSION 0x0800
#endif
#include <dinput.h>
#include <deque>

// display name of a DirectInput key code (256+ are mouse buttons, 264/265 the wheel)
const char* OBSEKeyName(UInt32 keycode);

// last 10 reserved for the mouse (wheel up, wheel down and up to 8 buttons)
#define kMaxMacros		266
#define kControlsMapped	29
#define kMaxButtons		264

enum KeyControlState : UInt8 {
	kStateUnmodified = 0,
	kStateDisabled   = 1 << 0,  // the game will not react to presses
	kStateSignalled  = 1 << 1,  // a real press was detected
	kStateTap        = 1 << 2,  // the game reacts to a single press
	kStateHolded     = 1 << 3,  // the game reacts to continuous presses
	kStateHammered   = 1 << 4,  // pressed in even frames
	kStateAHammered  = 1 << 5,  // pressed in odd frames
	kStatePSignalled = 1 << 6,  // a real press was detected the previous frame
};
DEFINE_ENUM_FLAG_OPERATORS(KeyControlState)

enum KeyEvent {
	KeyEvent_Down = 0,
	KeyEvent_Up   = 1,
	KeyEvent_Hold = 2,
};

struct DIMOUSESTATEInn {
	LONG    lX;
	LONG    lY;
	LONG    lZ;
	KeyControlState    rgbButtons[8];
};

// OBSE's OSInputGlobalsEx: OBSE extended the game's input object; here it points at the game's arrays
class OSInputGlobalsEx {
public:
	// game state (Controls), bound by OBSEHooks::InputInit
	UInt8*			CurrentKeyState;		// keyboardState[0]
	UInt8*			PreviousKeyState;		// keyboardState[1]
	DIMOUSESTATE2*	CurrentMouseState;		// mouseState[0]
	DIMOUSESTATE2*	PreviousMouseState;		// mouseState[1]
	UInt8*			KeyboardInputControls;	// cControlMap[0]
	UInt8*			MouseInputControls;		// cControlMap[1]
	UInt8*			JoystickInputControls;	// cControlMap[2]
	UInt32			oldMouseButtonSwap;		// mouseButtonsSwapped
	UInt8			FrameIndex;
	UInt8			MouseDisabled;

	KeyControlState	KeyMaskState[256];
	DIMOUSESTATEInn MouseMaskState;
	float			MouseAxisMovementPerSecond[2];
	float			MouseAxisAccumulator[2];
	float			lastFrameLength;
	DWORD			lastFrameTime;
	std::deque<DIDEVICEOBJECTDATA> fakeBuffered;
	UInt8			ReproHoldCount[kMaxButtons];

	void SetMask(UInt16 keycode);
	void SetUnMask(UInt16 keycode);
	UInt8 GetMaskStatus(UInt16 keycode);
	void SetTap(UInt16 keycode);
	void SetHold(UInt16 keycode);
	void SetUnHold(UInt16 keycode);
	// One update per repro input source. Distinct sources can map to the same key.
	void SetReproHold(UInt16 keycode, bool down);
	void SetHammer(UInt16 keycode, bool AHammer);
	void SetUnHammer(UInt16 keycode);
	bool IsKeyPressedSimulated(UInt16 keycode);  // simulated keypresses
	bool WasKeyPressedSimulated(UInt16 keycode);
	bool IsKeyPressedReal(UInt16 keycode);  // real keypresses
	bool WasKeyPressedReal(UInt16 keycode);
	void FakeBufferedKeyTap(UInt32 key);
	void FakeBufferedKeyPress(UInt32 key);
	void FakeBufferedKeyRelease(UInt32 key);
	UInt16 GetMouseControlKey(UInt16 ctrl);
	UInt8 GetControlFromKeycode(UInt16 keycode);

	void InputPollFakeHandle();
	int GetBufferedKeyStateChange(UInt32* key);
private:
	inline void SendKeyEvent(UInt16 idx);
	inline void SendMouseEvent(UInt16 idx);
	inline void SendControlEvents();
	inline void SendWheelEvents();
};

// null until the game's Controls exist
extern OSInputGlobalsEx* g_inputGlobal;

// text input: makes DoKey of every menu of apMenu's class report the key as handled. One class at a time;
// enabling needs no menu.
bool ToggleMenuShortcutKeys(bool bEnable, Menu* menu = nullptr);
// the game's keyboard layout map; 0 for unmapped keys
char ScancodeToChar(UInt32 scanCode, bool bUppercase);

namespace PluginAPI {
	void DisableKey(UInt16 dxCode);
	void EnableKey(UInt16 dxCode);
	void DisableControl(UInt16 controlCode);
	void EnableControl(UInt16 controlCode);
	bool IsKeyPressedReal(UInt16 dxCode);
	bool IsKeyPressedSimulated(UInt16 dxCode);
	bool IsControlPressedReal(UInt16 controlCode);
	bool IsControlPressedSimulated(UInt16 controlCode);
}

#endif
