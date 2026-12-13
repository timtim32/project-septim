// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/ClassMenu.h).
#ifndef OBLIVION_CLASSMENU_H
#define OBLIVION_CLASSMENU_H

#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Misc/XKeyboardRequest.h"
#include "TESShared/ActorValue.h"
#include "TESShared/BSString.h"
#include "TESShared/TESSkillDef.h"
#include "Types.h"

class TESClass;

// Type location src: OR PDB.
// CLASS ClassMenu. Name src: EXE
class ClassMenu : public Menu
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class SkillsMenu;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00596710 XB1.2.1 ? PC1.2 0x00596670 PC1.1 0x00589430 PC1.0 0x005895E0 XB1.0 ?.
    static void Close();
    // GLOBAL PC1.2.1 0x00B3B274 XB1.2.1 ? PC1.2 0x00B3B274 PC1.1 0x00AFBC4C PC1.0 0x00AE26A4 XB1.0 ?. Name src: OR PDB
    static bool CustomClassNameHasBeenSet;
    // Whether every required tile was found. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsWellFormedMenu();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eClassList = 1,
        eClassListScroll = 2,
        eClassListMarker = 3,
        eDoneButton = 4,
        eCreateButton = 5,
        eClassItem = 99,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum Stage
    {
        STG_NONE = 0,
        STG_BEGIN = 1,
        STG_SPEC = 1,
        STG_ATTR = 2,
        STG_SKIL = 3,
        STG_NAME = 4,
        STG_CONF = 5,
        STG_COUNT = 6,
    };
    // FUNCTION PC1.2.1 0x00596EF0 XB1.2.1 ? PC1.2 0x00596E50 PC1.1 0x00589F80 PC1.0 0x0058A160 XB1.0 ?.
    ClassMenu();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00596FC0 XB1.2.1 0x822FAF48 PC1.2 0x00596F20 PC1.1 0x0058A040 PC1.0 0x0058A220 XB1.0 ?.
    virtual SInt32 GetClass();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00596760 XB1.2.1 0x822FB728 PC1.2 0x005966C0 PC1.1 0x005894A0 PC1.0 0x00589650 XB1.0 ?.
    virtual void DoStillDown(SInt32 id, Tile* tile);
    // FUNCTION PC1.2.1 0x00596C70 XB1.2.1 ? PC1.2 0x00596BD0 PC1.1 0x00589C10 PC1.0 0x00589DC0 XB1.0 ?.
    virtual ~ClassMenu();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005966B0 XB1.2.1 0x822FB240 PC1.2 0x00596610 PC1.1 0x00589470 PC1.0 0x00589620 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00596FE0 XB1.2.1 0x822FB270 PC1.2 0x00596F40 PC1.1 0x00589C90 PC1.0 0x00589E40 XB1.0 ?.
    virtual void DoClick(SInt32 aiID, Tile* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00597170 XB1.2.1 0x822FB458 PC1.2 0x005970D0 PC1.1 0x00589B80 PC1.0 0x00589D30 XB1.0 ?.
    virtual void DoEnter(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00596980 XB1.2.1 0x822FBD60 PC1.2 0x005968E0 PC1.1 0x005896D0 PC1.0 0x00589880 XB1.0 ?.
    virtual bool DoGamepad(Interface::enumGamepadButtons aiButton, float afValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005971C0 XB1.2.1 ? PC1.2 0x00597120 PC1.1 0x00589BD0 PC1.0 0x00589D80 XB1.0 ?.
    virtual void DoLeave(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00596900 XB1.2.1 0x822FBC80 PC1.2 0x00596860 PC1.1 0x00589650 PC1.0 0x00589800 XB1.0 ?.
    virtual void DoWheelMove(SInt32 aiID, Tile* apTarget);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005976B0 XB1.2.1 0x822FB498 PC1.2 0x00597610 PC1.1 0x0058A3D0 PC1.0 0x0058A5B0 XB1.0 ?.
    virtual void DoIdle();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00596BC0 XB1.2.1 ? PC1.2 0x00596B20 PC1.1 0x00589B30 PC1.0 0x00589CE0 XB1.0 ?.
    TESClass* GetTESClass(Tile* apTarget);

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00596CF0 XB1.2.1 0x822FBFC0 PC1.2 0x00596C50 PC1.1 0x00589780 PC1.0 0x00589930 XB1.0 ?.
    void UpdateClassDisplay(TESClass* apClass);
    // Adds a class list item tile.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005971E0 XB1.2.1 0x822FBA88 PC1.2 0x00597140 PC1.1 0x00589E10 PC1.0 0x00589FF0 XB1.0 ?.
    Tile* AddClass(const char* apName, TESClass* apClass, SInt32 aiIndex, SInt32 aiSelected);
    // Rebuilds the class list, optionally clicking the selected class.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00597340 XB1.2.1 0x822FB960 PC1.2 0x005972A0 PC1.1 0x0058A060 PC1.0 0x0058A240 XB1.0 ?.
    void UpdateClassList(bool abSelect);
    // Confirms the chosen class.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00596A00 XB1.2.1 0x822FC4A0 PC1.2 0x00596960 PC1.1 0x00589980 PC1.0 0x00589B30 XB1.0 ?.
    static void Finish();
    // Confirms the custom class name.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005974E0 XB1.2.1 0x822FC3F0 PC1.2 0x00597440 PC1.1 0x0058A200 PC1.0 0x0058A3E0 XB1.0 ?.
    static void DoAction();
    // Applies the custom class to the player.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005973F0 XB1.2.1 0x822FBE40 PC1.2 0x00597350 PC1.1 0x0058A110 PC1.0 0x0058A2F0 XB1.0 ?.
    void CustomClassWasModified();
    // Orders classes by name, case-insensitively.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00596C20 XB1.2.1 ? PC1.2 0x00596B80 PC1.1 0x00589750 PC1.0 0x00589900 XB1.0 ?.
    static SInt32 SortFunc(TESClass* apFirst, TESClass* apSecond);

private:
    Tile* pClassList;          // 28. Name src: OR PDB
    Tile* pScrollBar;          // 2C. Name src: OR PDB
    Tile* pScrollMarker;          // 30. Name src: OR PDB
    Tile* pPCClass;           // 34. Name src: OR PDB
    Tile* pSelectedTile;           // 38. Name src: OR PDB
    TESClass* pClass;   // 3C. Name src: OR PDB
    TESClass* pCustomClass;        // 40 player class. Name src: OR PDB
    SInt32 iIndex;  // 44. Name src: OR PDB
    SInt32 iSaveValue[3];        // 48 chosen value by creation step. Name src: OR PDB
    bool bSkipIdle;            // 54. Name src: OR PDB
public:
    UInt8 pad55[0x3];       // 55. Name src: inferred
private:
    Stage eStage;           // 58 custom class creation step. Name src: OR PDB
public:
    // Custom class being built; its destructor only frees the name.
    // Type location src: inferred.
    // CLASS ClassMenu::CustomClassData. Name src: OR PDB
    struct CustomClassData
    {
        SPECIALIZATION eSpecial;         // 00. Name src: OR PDB
        ActorValue::Index eFavAttr[2];   // 04. Name src: OR PDB
        ActorValue::Index eMajSkil[7];   // 0C. Name src: OR PDB
        BSStringT<char> strName;         // 28. Name src: OR PDB
    };
private:
    CustomClassData tCustomData; // 5C. Name src: OR PDB
public:
#ifdef XENON
    XKeyboardRequest kKeyboard;     // 8C Xbox only: class name entry through the on-screen keyboard. Name src: inferred
#endif
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00597540 XB1.2.1 0x822FAFC8 PC1.2 0x005974A0 PC1.1 0x0058A260 PC1.0 0x0058A440 XB1.0 ?.
    static Tile* Create(TESClass* apClass);
};

// Name src: EXE.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline ClassMenu::Stage& operator++(ClassMenu::Stage& aeStage)
{
    aeStage = (ClassMenu::Stage)(aeStage + 1);
    return aeStage;
}
// Name src: EXE.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline ClassMenu::Stage& operator--(ClassMenu::Stage& aeStage)
{
    aeStage = (ClassMenu::Stage)(aeStage - 1);
    return aeStage;
}

// Whether every required tile was found.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool ClassMenu::IsWellFormedMenu()
{
    if (!pClassList || !pScrollBar || !pScrollMarker)
        return false;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00596FC0 XB1.2.1 0x822FAF48 PC1.2 0x00596F20 PC1.1 0x0058A040 PC1.0 0x0058A220 XB1.0 ?.
// FUNCTION PC1.2.1 0x00596CE0 XB1.2.1 0x822FC8F8 PC1.2 0x00596C40 PC1.1 0x00589C80 PC1.0 0x00589E30 XB1.0 ?.
inline SInt32 ClassMenu::GetClass()
{
    return 0x406;
}

#endif
