// On-screen keyboard for the pad (VIBLIVION_SDL): opens over a text field being edited (names, save names, the
// class name) or the console while the pad is in use, and types into it as the keyboard would.
#ifndef OBLIVION_INTERFACE_PADKEYBOARDMENU_H
#define OBLIVION_INTERFACE_PADKEYBOARDMENU_H

#ifdef VIBLIVION_SDL
#include "Oblivion/Interface/Menu.h"
#include "Types.h"

class EditableTextField;

class PadKeyboardMenu : public Menu
{
public:
    // The Xbox-only DownloadsMenu's class: a free menu slot on the PC.
    enum { CLASS = 0x41A };
    enum { NUM_CHARS = 40, KEY_SHIFT = NUM_CHARS, KEY_SPACE, KEY_DELETE, KEY_DONE, NUM_KEYS };

    PadKeyboardMenu();
    virtual ~PadKeyboardMenu();
    virtual void AttachTileByID(SInt32 aiID, Tile* apTile);
    virtual SInt32 GetClass() { return CLASS; }
    virtual void DoClick(SInt32 aiID, Tile* apTarget);
    virtual void DoEnter(SInt32 aiID, Tile* apTarget);
    virtual bool DoKey(SInt32 aiKey);
    virtual bool DoGamepad(Interface::enumGamepadButtons aiButton, float afValue);

    // InterfaceManager::Idle, menu mode, after the pad's presses: opens, refreshes or closes the keyboard.
    static void Update();
    // EditableTextField::SetEditing and its destructor report here.
    static void FieldEditing(EditableTextField* apField, bool abEditing);
    static bool IsOpen();

private:
    static bool Open(bool abConsole);
    static void Close();
    void Press(SInt32 aiKey);
    void Send(SInt32 aiCode);
    void Select(SInt32 aiKey);
    void Move(SInt32 aiButton);
    void Finish();
    void Cancel();
    void Relabel();
    void Refresh();

    Tile* pTextTile;            // the text being edited
    Tile* pKeysTile;            // holds the keys
    Tile* pHintTile;            // holds the button hints
    Tile* apKeys[NUM_KEYS];
    SInt32 iSelected;
    bool bShift;
    bool bConsole;              // types into the console, else into the field's menu
    Menu* pTarget;              // the menu whose DoKey edits the field
};
#endif

#endif
