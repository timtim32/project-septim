// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/MenuConsole.h).
#ifndef OBLIVION_MENUCONSOLE_H
#define OBLIVION_MENUCONSOLE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include <stdarg.h>
#include "TESShared/BSString.h"
#include "Types.h"
#include <string>
#include <vector>

class ScriptCompiler;

// Console line list; elements are copied with BSStringT<char>::Set.
typedef NiTList<BSStringT<char> > MenuConsoleLineList;

class NiSourceTexture;

// The console. Only the members used so far are declared.
// Type location src: OR PDB.
// CLASS MenuConsole. Name src: OR PDB
class MenuConsole
{
    // GLOBAL PC1.2.1 0x00B3A6FC XB1.2.1 ? PC1.2 0x00B3A6FC PC1.1 0x00AFABD4 PC1.0 0x00AE1684 XB1.0 ?. Name src: OR PDB
    static MenuConsole* pInstance;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void Release()
    {
        if (pInstance)
            delete pInstance;
        pInstance = 0;
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00585F40 XB1.2.1 0x822E52D0 PC1.2 0x00585F10 PC1.1 0x005793A0 PC1.0 0x00579550 XB1.0 ?.
    void PrintLine(const char* apMessage, ...);
private:
    // FUNCTION PC1.2.1 0x00585B60 XB1.2.1 0x822E3998 PC1.2 0x00585B30 PC1.1 0x00579020 PC1.0 0x005791D0 XB1.0 ?.
    MenuConsole();
    // FUNCTION PC1.2.1 0x00585940 XB1.2.1 ? PC1.2 0x00585910 PC1.1 0x00578B00 PC1.0 0x00578C90 XB1.0 ?.
    ~MenuConsole();
public:
    // Returns the console, creating it if asked.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00585C10 XB1.2.1 0x822E3998 PC1.2 0x00585BE0 PC1.1 0x005790C0 PC1.0 0x00579270 XB1.0 ?.
    static MenuConsole* Instance(bool create);
    // Whether the source texture's filename has a "\menus" directory component.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004053E0 XB1.2.1 ? PC1.2 0x004053A0 PC1.1 0x00404D60 PC1.0 0x00404D40 XB1.0 ?.
    static bool IsMenuTexture(NiSourceTexture* apTexture);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00585C90 XB1.2.1 0x822E5338 PC1.2 0x00585C60 PC1.1 0x00579140 PC1.0 0x005792F0 XB1.0 ?.
    void PrintLine(const char* apString, va_list axList);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005859C0 XB1.2.1 0x822E5578 PC1.2 0x00585990 PC1.1 0x00578E70 PC1.0 0x00579020 XB1.0 ?.
    bool ToggleVisible();
    // Handles a typed key while the console is open, returning whether it used it.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00586000 XB1.2.1 0x822E3AB0 PC1.2 0x00585FD0 PC1.1 0x00579450 PC1.0 0x00579600 XB1.0 ?.
    bool Idle(SInt32 aiKey);
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00585540 XB1.2.1 ? PC1.2 0x00585510 PC1.1 0x00578A00 PC1.0 0x00578BB0 XB1.0 ?.
    void Init();
    // Pastes clipboard text at the cursor; multi-line pastes run each non-empty line in order.
    void PasteFromClipboard();
public:
    // Splits text or the clipboard into console lines, removing characters the console cannot show. Blank lines and
    // '|' are dropped unless abKeepLayout (a repro script, whose line numbers must match what was copied).
    static void ParseTextLines(const char* apText, std::vector<std::string>& akLines, bool abKeepLayout, bool abDecodeUtf8);
    static void ReadClipboardLines(std::vector<std::string>& akLines, bool abKeepLayout);
private:
    // Copies the current input line (or console output scrollback if the prompt is empty) to the clipboard.
    void CopyToClipboard();
public:
    // Scrolls the console by some lines.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005855E0 XB1.2.1 ? PC1.2 0x005855B0 PC1.1 0x00578B90 PC1.0 0x00578D20 XB1.0 ?.
    void ScrollBy(SInt32 aiNumLines);
    // Lays out the console lines.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00585620 XB1.2.1 ? PC1.2 0x005855F0 PC1.1 0x00578BD0 PC1.0 0x00578D60 XB1.0 ?.
    void RefreshLines();
    // Shows or hides the console.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00585720 XB1.2.1 0x822E5638 PC1.2 0x005856F0 PC1.1 0x00578CE0 PC1.0 0x00578E70 XB1.0 ?.
    void SetVisible(char acState);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00585820 XB1.2.1 ? PC1.2 0x005857F0 PC1.1 0x00578DE0 PC1.0 0x00578F70 XB1.0 ?.
    void OnEnterMenuMode();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetLastMenuMode() { return bLastMenuMode; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsVisible() { return cVisible > 0; }

private:
    ScriptCompiler* pConsoleCompiler;    // 00. Name src: OR PDB
    MenuConsoleLineList xStrings;   // 04. Name src: OR PDB
    NiTList<BSStringT<char> > xInputs;    // 14. Name src: OR PDB
    SInt32 iInputsPos;               // 24. Name src: OR PDB
    SInt32 iNumStrings;               // 28. Name src: OR PDB
    SInt32 iLastString;               // 2C. Name src: OR PDB
    bool bLastMenuMode;         // 30 Name src: OR PDB. Name src: OR PDB
    char cVisible;              // 31 Name src: OR PDB. Name src: OR PDB
    bool bIsActive;             // 32 Name src: OR PDB. Name src: OR PDB
public:
    UInt8 pad33;                // 33. Name src: inferred
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ScriptCompiler* QConsoleCompiler() { return pConsoleCompiler; }
};

extern SInt32 iConsoleLineSpacing;
extern SInt32 iConsoleXPos;
extern SInt32 iConsoleYPos;

#endif
