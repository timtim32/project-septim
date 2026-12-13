// On-screen keyboard for the pad; see PadKeyboardMenu.h.
#include "Oblivion/Interface/PadKeyboardMenu.h"

#ifdef VIBLIVION_SDL
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/GamepadUI.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Misc/Main.h"
#include <string.h>

// Our own layout; the frame and the focus box are the game's prefabs.
static const char kacXML[] = R"XML(
<menu name="PadKeyboardMenu">
	<class> 1050 </class>
	<stackingtype> &no_click_past; </stackingtype>
	<locus> &true; </locus>
	<explorefade> 0.15 </explorefade>
	<user0> </user0>
	<user1> </user1>
	<user2> </user2>
	<rect name="pkb_frame">
		<include src="generic_background.xml"/>
		<user0> 800 </user0>
		<user1> 500 </user1>
		<depth> 20 </depth>
		<x> <copy src="screen()" trait="width"/> <sub src="me()" trait="width"/> <div> 2 </div> </x>
		<y> <copy src="screen()" trait="height"/> <sub src="me()" trait="height"/> <sub> 48 </sub> </y>
		<text name="pkb_prompt">
			<string> <copy src="PadKeyboardMenu" trait="user0"/> </string>
			<font> 2 </font>
			<red> 117 </red> <green> 59 </green> <blue> 33 </blue> <alpha> 255 </alpha>
			<depth> 3 </depth>
			<x> <copy src="parent()" trait="width"/> <sub src="me()" trait="width"/> <div> 2 </div> </x>
			<y> 0 </y>
		</text>
		<text name="pkb_text">
			<id> 1 </id>
			<string> <copy src="PadKeyboardMenu" trait="user1"/> </string>
			<font> 1 </font>
			<wrapwidth> 740 </wrapwidth>
			<red> 0 </red> <green> 0 </green> <blue> 0 </blue> <alpha> 255 </alpha>
			<depth> 3 </depth>
			<x> <copy src="parent()" trait="width"/> <sub src="me()" trait="width"/> <div> 2 </div> </x>
			<y> 34 </y>
		</text>
		<rect name="pkb_keys">
			<id> 2 </id>
			<locus> &true; </locus>
			<depth> 2 </depth>
			<x> 40 </x>
			<y> 84 </y>
			<width> 720 </width>
			<height> 310 </height>
		</rect>
		<rect name="pkb_hintbar">
			<id> 3 </id>
			<locus> &true; </locus>
			<depth> 2 </depth>
			<x> 40 </x>
			<y> 394 </y>
			<width> 720 </width>
			<height> 96 </height>
		</rect>
	</rect>
	<template name="pkb_hint">
		<rect name="pkb_hint">
			<locus> &true; </locus>
			<depth> 1 </depth>
			<user0> </user0>
			<user1> </user1>
			<image name="pkb_hint_icon">
				<filename> <copy src="parent()" trait="user0"/> </filename>
				<width> 40 </width>
				<height> 40 </height>
				<depth> 1 </depth>
				<x> 0 </x>
				<y> 0 </y>
			</image>
			<text name="pkb_hint_text">
				<string> <copy src="parent()" trait="user1"/> </string>
				<font> 1 </font>
				<red> 117 </red> <green> 59 </green> <blue> 33 </blue> <alpha> 255 </alpha>
				<depth> 2 </depth>
				<x> 46 </x>
				<y> <copy> 40 </copy> <sub src="me()" trait="height"/> <div> 2 </div> </y>
			</text>
		</rect>
	</template>	<template name="pkb_key">
		<rect name="pkb_key">
			<target> &true; </target>
			<locus> &true; </locus>
			<depth> 1 </depth>
			<height> 58 </height>
			<clicksound> 1 </clicksound>
			<user0> </user0>
			<rect name="pkb_key_focus">
				<include src="focus_box.xml"/>
				<visible> <copy src="parent()" trait="mouseover"/> <eq> 1 </eq> </visible>
				<x> 6 </x>
				<y> 8 </y>
				<depth> 1 </depth>
				<width> <copy src="parent()" trait="width"/> <sub> 12 </sub> </width>
				<height> <copy src="parent()" trait="height"/> <sub> 16 </sub> </height>
			</rect>
			<text name="pkb_key_text">
				<string> <copy src="parent()" trait="user0"/> </string>
				<font> 1 </font>
				<red> 117 </red> <green> 59 </green> <blue> 33 </blue> <alpha> 255 </alpha>
				<depth> 3 </depth>
				<x> <copy src="parent()" trait="width"/> <sub src="me()" trait="width"/> <div> 2 </div> </x>
				<y> <copy src="parent()" trait="height"/> <sub src="me()" trait="height"/> <div> 2 </div> </y>
			</text>
		</rect>
	</template>
</menu>
)XML";

// Four rows of ten, unshifted and shifted.
static const char kaacChars[2][PadKeyboardMenu::NUM_CHARS + 1] = {
    "1234567890qwertyuiopasdfghjkl'zxcvbnm,.-",
    "!@#$%^&*()QWERTYUIOPASDFGHJKL\"ZXCVBNM;:_" };
static const char* const kapSpecial[4] = { "Shift", "Space", "Delete", "Done" };

// The pad's keys, as the 360 hint bars show them: two rows of glyph and label.
static const struct { const char* pIcon; const char* pField; const char* pConsole; SInt32 iX, iY; } kaHints[] = {
    { "Menus\\Icons\\icon_xbox_a.dds", "Type", "Type", 0, 0 }, { "Menus\\Icons\\icon_xbox_x.dds", "Delete", "Delete", 180, 0 },
    { "Menus\\Icons\\icon_xbox_y.dds", "Space", "Space", 360, 0 }, { "Menus\\Icons\\icon_xbox_lt.dds", "Shift", "Shift", 540, 0 },
    { "Menus\\Icons\\icon_xbox_lb.dds", "", "", 0, 48 }, { "Menus\\Icons\\icon_xbox_rb.dds", "Move", "History", 44, 48 },
    { "Menus\\Icons\\icon_xbox_forward.dds", "Done", "Enter", 270, 48 }, { "Menus\\Icons\\icon_xbox_b.dds", "Cancel", "Close", 450, 48 } };

// Key codes of InterfaceManager::GetChar, as EditableTextField::HandleKey and MenuConsole::Idle take them.
enum { CODE_BACKSPACE = 0x80000000, CODE_LEFT = 0x80000001, CODE_RIGHT = 0x80000002, CODE_UP = 0x80000003,
       CODE_DOWN = 0x80000004, CODE_END = 0x80000006, CODE_ENTER = 0x80000008 };

static PadKeyboardMenu* s_pOpen;
static EditableTextField* s_pField;   // the field being edited, while one is
static char s_acOriginal[0x400];      // its text when the keyboard opened, for B
static UInt32 s_uiRetryTime;          // after a failed open

PadKeyboardMenu::PadKeyboardMenu()
{
    pTextTile = pKeysTile = pHintTile = 0;
    memset(apKeys, 0, sizeof(apKeys));
    iSelected = 0;
    bShift = false;
    bConsole = false;
    pTarget = 0;
}

PadKeyboardMenu::~PadKeyboardMenu()
{
    if (s_pOpen == this)
        s_pOpen = 0;
}

void PadKeyboardMenu::AttachTileByID(SInt32 aiID, Tile* apTile)
{
    if (aiID == 1)
        pTextTile = apTile;
    else if (aiID == 2)
        pKeysTile = apTile;
    else if (aiID == 3)
        pHintTile = apTile;
}

bool PadKeyboardMenu::IsOpen()
{
    return s_pOpen != 0;
}

bool GamepadUI::KeyboardOpen()
{
    return PadKeyboardMenu::IsOpen();
}

void PadKeyboardMenu::FieldEditing(EditableTextField* apField, bool abEditing)
{
    if (abEditing)
    {
        if (s_pField != apField)
        {
            const char* pText = apField->GetEnteredText();
            strncpy(s_acOriginal, pText ? pText : "", sizeof(s_acOriginal) - 1);
        }
        s_pField = apField;
    }
    else if (s_pField == apField)
        s_pField = 0;
}

void PadKeyboardMenu::Update()
{
    MenuConsole* pConsole = MenuConsole::Instance(false);
    bool bConsoleUp = pConsole && pConsole->IsVisible();
    if (s_pOpen)
    {
        if (!Controls::PadUI() || (s_pOpen->bConsole ? !bConsoleUp : (!s_pField || !s_pField->EditingText())))
        {
            Close();
            return;
        }
        if (appMain->GetControls()->CheckMenuButton(Interface::eButtonStart) == Interface::eButtonDownEvent)
            s_pOpen->Finish();
        if (s_pOpen)
            s_pOpen->Refresh();
        return;
    }
    if (!Controls::PadUI() || GetTickCount() < s_uiRetryTime)
        return;
    bool bOpened = true;
    if (bConsoleUp)
        bOpened = Open(true);
    else if (s_pField && s_pField->EditingText())
        bOpened = Open(false);
    if (!bOpened)
        s_uiRetryTime = GetTickCount() + 2000;   // not every frame
}

bool PadKeyboardMenu::Open(bool abConsole)
{
    InterfaceManager* pim = InterfaceManager::Instance(false, true);
    Menu* pTargetMenu = 0;
    if (!abConsole)
    {
        // the menu whose tile A was pressed on owns the field; else the top one
        Tile* pFocus = pim->GetCurrentFocusTarget();
        Tile* pTop = Tile::GetMenuByClass(pim->GetEnterStackTop());
        pTargetMenu = pFocus ? pFocus->GetMenu() : 0;
        if (!pTargetMenu)
            pTargetMenu = pTop ? pTop->GetMenu() : 0;
        if (!pTargetMenu)
            return false;
    }
    float fDepth = Tile::GetMaximumDepth();
    Tile* pTile = pim->GetMenusRoot()->ReadXMLText("PadKeyboardMenu.xml", kacXML);
    Menu* pBase = pTile ? pTile->GetMenu() : 0;
    if (!pBase || pBase->GetClass() != CLASS)
        return false;
    pBase->SetMenuTile(dynamic_cast<TileMenu*>(pTile));
    PadKeyboardMenu* pMenu = (PadKeyboardMenu*)pBase;
    if (!pMenu->pTextTile || !pMenu->pKeysTile)
        return false;
    pTile->Set(Tile::eDepth, fDepth);
    pMenu->bConsole = abConsole;
    pMenu->pTarget = pTargetMenu;
    for (SInt32 i = 0; i < NUM_KEYS; i++)
    {
        Tile* pKey = pMenu->RenderTemplate(pMenu->pKeysTile, "pkb_key", 0);
        if (!pKey)
            return false;
        pMenu->apKeys[i] = pKey;
        pKey->Set(Tile::eID, (float)(100 + i));
        if (i < NUM_CHARS)
        {
            pKey->Set(Tile::eX, (float)(i % 10 * 72));
            pKey->Set(Tile::eY, (float)(i / 10 * 62));
            pKey->Set(Tile::eWidth, 72.0f);
        }
        else
        {
            pKey->Set(Tile::eX, (float)((i - NUM_CHARS) * 180));
            pKey->Set(Tile::eY, 248.0f);
            pKey->Set(Tile::eWidth, 180.0f);
            pKey->Set(Tile::eUser0, kapSpecial[i - NUM_CHARS]);
        }
    }
    pMenu->Relabel();
    pTile->Set(Tile::eUser0, abConsole ? "Console" : "");
    if (pMenu->pHintTile)
    {
        for (SInt32 i = 0; i < sizeof(kaHints) / sizeof(kaHints[0]); i++)
        {
            Tile* pHint = pMenu->RenderTemplate(pMenu->pHintTile, "pkb_hint", 0);
            if (!pHint)
                break;
            pHint->Set(Tile::eX, (float)kaHints[i].iX);
            pHint->Set(Tile::eY, (float)kaHints[i].iY);
            pHint->Set(Tile::eUser0, kaHints[i].pIcon);
            pHint->Set(Tile::eUser1, abConsole ? kaHints[i].pConsole : kaHints[i].pField);
        }
    }
    pBase->PrepForVisibility(0);
    s_pOpen = pMenu;
    pMenu->Refresh();
    pMenu->Select(0);
    return true;
}

void PadKeyboardMenu::Close()
{
    PadKeyboardMenu* pMenu = s_pOpen;
    s_pOpen = 0;
    if (pMenu && pMenu->GetMenuTile())
    {
        pMenu->GetMenuTile()->Set(0x1772, 2.0f);
        pMenu->StartFadeOut();
    }
}

void PadKeyboardMenu::Relabel()
{
    char acLabel[2] = { 0, 0 };
    for (SInt32 i = 0; i < NUM_CHARS; i++)
    {
        acLabel[0] = kaacChars[bShift ? 1 : 0][i];
        apKeys[i]->Set(Tile::eUser0, acLabel);
    }
}

void PadKeyboardMenu::Refresh()
{
    if (bConsole)
    {
        char acLine[0x800];
        acLine[0] = 0;
        DebugText::Instance(true)->GetDebugText(acLine, (float)iConsoleXPos, (float)iConsoleYPos, 1);
        pMenu->Set(Tile::eUser1, acLine);
    }
    else if (s_pField)
        pMenu->Set(Tile::eUser1, s_pField->GetDisplayText());
}

void PadKeyboardMenu::Send(SInt32 aiCode)
{
    if (bConsole)
    {
        MenuConsole* pConsole = MenuConsole::Instance(false);
        if (pConsole)
            pConsole->Idle(aiCode);
    }
    else if (pTarget)
        pTarget->DoKey(aiCode);
    if (s_pOpen == this)
        Refresh();
}

void PadKeyboardMenu::Select(SInt32 aiKey)
{
    if (aiKey < 0 || aiKey >= NUM_KEYS)
        return;
    iSelected = aiKey;
    InterfaceManager::Instance(false, true)->SetCurrentFocusTarget(apKeys[aiKey], 0xFDD, 0);
}

// The d-pad walks the grid and wraps; the bottom row's four keys span the ten columns.
void PadKeyboardMenu::Move(SInt32 aiButton)
{
    SInt32 iRow = iSelected < NUM_CHARS ? iSelected / 10 : 4;
    SInt32 iCol = iSelected < NUM_CHARS ? iSelected % 10 : (iSelected - NUM_CHARS) * 10 / 4 + 1;
    SInt32 iCols = iRow == 4 ? 4 : 10;
    SInt32 iIndex = iRow == 4 ? iSelected - NUM_CHARS : iCol;
    switch (aiButton)
    {
    case Interface::eButtonDPadLeft:
        iIndex = (iIndex + iCols - 1) % iCols;
        break;
    case Interface::eButtonDPadRight:
        iIndex = (iIndex + 1) % iCols;
        break;
    case Interface::eButtonDPadUp:
        iRow = (iRow + 4) % 5;
        break;
    case Interface::eButtonDPadDown:
        iRow = (iRow + 1) % 5;
        break;
    }
    if (aiButton == Interface::eButtonDPadUp || aiButton == Interface::eButtonDPadDown)
    {
        if (iRow == 4)
            iIndex = iCol * 4 / 10;
        else if (iCols == 4)
            iIndex = iCol;
    }
    Select(iRow == 4 ? NUM_CHARS + iIndex : iRow * 10 + iIndex);
}

void PadKeyboardMenu::Press(SInt32 aiKey)
{
    if (aiKey < NUM_CHARS)
        Send((UInt8)kaacChars[bShift ? 1 : 0][aiKey]);
    else if (aiKey == KEY_SHIFT)
    {
        bShift = !bShift;
        Relabel();
    }
    else if (aiKey == KEY_SPACE)
        Send(' ');
    else if (aiKey == KEY_DELETE)
        Send(CODE_BACKSPACE);
    else if (aiKey == KEY_DONE)
        Finish();
}

// Enter: the field takes the text (its menu applies it and the keyboard closes); the console runs the line.
void PadKeyboardMenu::Finish()
{
    Send(CODE_ENTER);
}

// B: the field gets its old text back; the console closes.
void PadKeyboardMenu::Cancel()
{
    if (bConsole)
    {
        MenuConsole* pConsole = MenuConsole::Instance(false);
        if (pConsole && pConsole->IsVisible() && !pConsole->ToggleVisible())
            InterfaceManager::Instance(false, true)->PopFromEnterStack(3, false);
        Close();
        return;
    }
    if (s_pField)
    {
        s_pField->SetText(s_acOriginal);
        Send(CODE_END);
    }
    Send(CODE_ENTER);
}

void PadKeyboardMenu::DoClick(SInt32 aiID, Tile* apTarget)
{
    if (aiID >= 100 && aiID < 100 + NUM_KEYS)
    {
        iSelected = aiID - 100;
        Press(iSelected);
    }
}

void PadKeyboardMenu::DoEnter(SInt32 aiID, Tile* apTarget)
{
    if (aiID >= 100 && aiID < 100 + NUM_KEYS)
        iSelected = aiID - 100;
}

// Typed keys (the keyboard closes on the first, as the device changes) go to what it edits.
bool PadKeyboardMenu::DoKey(SInt32 aiKey)
{
    if (!bConsole && pTarget)
        return pTarget->DoKey(aiKey);
    return false;
}

bool PadKeyboardMenu::DoGamepad(Interface::enumGamepadButtons aiButton, float afValue)
{
    if (Interface::GetTopMenuID() != (Interface::enumMenus)CLASS && !bConsole)
        return false;
    switch (aiButton)
    {
    case Interface::eButtonDPadUp:
    case Interface::eButtonDPadDown:
    case Interface::eButtonDPadLeft:
    case Interface::eButtonDPadRight:
        Move(aiButton);
        return true;
    case Interface::eButtonA:
        Press(iSelected);
        return true;
    case Interface::eButtonB:
        Cancel();
        return true;
    case Interface::eButtonX:
        Send(CODE_BACKSPACE);
        return true;
    case Interface::eButtonY:
        Send(' ');
        return true;
    case Interface::eButtonLT:
        Press(KEY_SHIFT);
        return true;
    case Interface::eButtonLB:
        Send(bConsole ? CODE_UP : CODE_LEFT);
        return true;
    case Interface::eButtonRB:
        Send(bConsole ? CODE_DOWN : CODE_RIGHT);
        return true;
    case Interface::eButtonRT:
    case Interface::eButtonLThumb:
    case Interface::eButtonRThumb:
        return true;
    }
    return false;
}
#endif
