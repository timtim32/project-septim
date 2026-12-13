// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/Menus/PersuasionMenu.h).
#ifndef OBLIVION_PERSUASIONMENU_H
#define OBLIVION_PERSUASIONMENU_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Oblivion/Interface/Menu.h"
#include "Types.h"

// Enum src: OR PDB
// Type location src: inferred.
enum REACTION
{
    REACTION_NONE = 0,
    REACTION_LOVE = 1,
    REACTION_LIKE = 2,
    REACTION_DISLIKE = 3,
    REACTION_HATE = 4,
};

// Enum src: OR PDB
// Type location src: inferred.
enum PERSUADE
{
    PERSUADE_NONE = -1,
    PERSUADE_ADMIRE = 0,
    PERSUADE_JOKE = 1,
    PERSUADE_BULLY = 2,
    PERSUADE_BOAST = 3,
    PERSUADE_COUNT = 4,
    PERSUADE_BRIBE = 5,
    PERSUADE_ENTER = 6,
};

class Actor;

// Type location src: OR PDB.
// CLASS PersuasionMenu. Name src: EXE
class PersuasionMenu : public Menu
{
public:
    // One of the four persuasion wedges.
    // Type location src: inferred.
    // CLASS PersuasionMenu::Wedge. Name src: OR PDB
    struct Wedge
    {
        REACTION eReaction;         // 00. Name src: OR PDB
        PERSUADE ePersuade;         // 04. Name src: OR PDB
        SInt32 iPointPercentage;    // 08 -1 until assigned. Name src: OR PDB
        bool bPicked;               // 0C. Name src: OR PDB
        UInt8 pad0D[3];             // 0D. Name src: inferred
        Tile* pDimmer;              // 10. Name src: OR PDB
    };

    // Type location src: inferred.
    // CLASS PersuasionMenu::Pie. Name src: OR PDB
    struct Pie
    {
        Wedge Wedges[4];            // 00. Name src: OR PDB
        float fMaxAward;            // 50. Name src: OR PDB
        SInt32 iTimer;              // 54 last disposition update. Name src: OR PDB
        SInt32 iCurrentQuadrant;    // 58 hovered wedge. Name src: OR PDB
        SInt32 iSelectedQuadrant;   // 5C. Name src: OR PDB
        bool bGamePlayed;           // 60. Name src: OR PDB
        UInt8 pad61[3];             // 61. Name src: inferred
    };

    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumPlayState
    {
        PERSUASION_CAN_PLAY = 0,
        PERSUASION_CANT_PLAY = 1,
        PERSUASION_PLAYING = 2,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum enumIDs
    {
        eSelectButton = 0,
        eGradientPiece = 1,
        eDemandText = 4,
        eBribeText = 5,
        eDoneText = 6,
        eDemandButton = 7,
        eBribeButton = 8,
        eDoneButton = 9,
        eDispositionNumber = 10,
        eReactionText = 11,
        eMaxAwardText = 15,
        eGradient25 = 16,
        eGradient50 = 17,
        eGradient75 = 18,
        eGradient100 = 19,
        eDimmerAdmire = 20,
        eDimmerJoke = 21,
        eDimmerBully = 22,
        eDimmerBoast = 23,
        eRotateButton = 24,
        eRotateText = 25,
        eStartButton = 26,
        eCantPersuadeText = 27,
        eNPCNameText = 28,
    };
    // FUNCTION PC1.2.1 0x005BE240 XB1.2.1 0x82336918 PC1.2 0x005BE110 PC1.1 0x005AFE50 PC1.0 0x005B0170 XB1.0 ?.
    PersuasionMenu();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005BE200 XB1.2.1 0x82337098 PC1.2 0x005BE0D0 PC1.1 0x005AF660 PC1.0 0x005AF980 XB1.0 ?.
    virtual void DoLeave(SInt32 id, Tile* tile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BE230 XB1.2.1 0x82339E38 PC1.2 0x005BE100 PC1.1 0x005AF4B0 PC1.0 0x005AF7D0 XB1.0 ?.
    virtual SInt32 GetClass();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x005AF4C0 PC1.0 0x005AF7E0 XB1.0 ?.
    virtual ~PersuasionMenu() {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C0440 XB1.2.1 0x82336F38 PC1.2 0x005C0380 PC1.1 0x005B1640 PC1.0 0x005B1960 XB1.0 ?.
    virtual void DoClick(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005BE070 XB1.2.1 0x82336DD8 PC1.2 0x005BDF40 PC1.1 0x005AF4D0 PC1.0 0x005AF7F0 XB1.0 ?.
    virtual void AttachTileByID(SInt32 id, Tile* tile);

    // Click handlers.
    // Plays the spoken reaction for a persuasion result.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005BE400 XB1.2.1 0x823376F0 PC1.2 0x005BE340 PC1.1 0x005AFE70 PC1.0 0x005B0190 XB1.0 ?.
    void VerbalResponse(PERSUADE etype, SInt32 bflag);
private:
    // Resets the four wedges and assigns them to random slots. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static UInt32 GetRandom();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BF7D0 XB1.2.1 0x82338838 PC1.2 0x005BF710 PC1.1 0x005B0AB0 PC1.0 0x005B0DD0 XB1.0 ?.
    static void InitWheel();
public:
    // Orders the four wedges by the target's shuffled slots.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BE380 XB1.2.1 0x8229CE98 PC1.2 0x005BE2C0 PC1.1 0x005AF790 PC1.0 0x005AFAB0 XB1.0 ?.
    void CalculatePersuasionReactions();
private:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005BF170 XB1.2.1 0x82338F98 PC1.2 0x005BF0B0 PC1.1 0x005B04C0 PC1.0 0x005B07E0 XB1.0 ?.
    static void UpdateGameText(bool abJustBribeText);
public:
    // Closes the menu and returns to the dialog menu.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BE270 XB1.2.1 0x82337568 PC1.2 0x005BE1B0 PC1.1 0x005AF690 PC1.0 0x005AF9B0 XB1.0 ?.
    static void Close();
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BEA10 XB1.2.1 ? PC1.2 0x005BE950 PC1.1 0x005AFC10 PC1.0 0x005AFF30 XB1.0 ?.
    void TryClose();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BEA40 XB1.2.1 0x82339610 PC1.2 0x005BE980 PC1.1 0x005AFC40 PC1.0 0x005AFF60 XB1.0 ?.
    void TryRotate();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BF470 XB1.2.1 0x823382E0 PC1.2 0x005BF3B0 PC1.1 0x005B0780 PC1.0 0x005B0AA0 XB1.0 ?.
    void Bribe();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BFB90 XB1.2.1 0x823396C8 PC1.2 0x005BFAD0 PC1.1 0x005B0E20 PC1.0 0x005B1140 XB1.0 ?.
    void TrySelect(SInt32 quadrant = -1);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BEB70 XB1.2.1 0x82339C90 PC1.2 0x005BEAB0 PC1.1 0x005AFD50 PC1.0 0x005B0070 XB1.0 ?.
    bool CanPersuade();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BE6F0 XB1.2.1 ? PC1.2 0x005BE630 PC1.1 0x005AF940 PC1.0 0x005AFC60 XB1.0 ?.
    SInt32 GetQuadrant(NiPoint3 apos);
    // Rotates the wedge slots and refreshes the effect tiles.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005BE5C0 XB1.2.1 0x82337C20 PC1.2 0x005BE500 PC1.1 0x005AF810 PC1.0 0x005AFB30 XB1.0 ?.
    void RotateEffects(bool bClockwise);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BE800 XB1.2.1 0x82337FA0 PC1.2 0x005BE740 PC1.1 0x005AFA40 PC1.0 0x005AFD60 XB1.0 ?.
    void OnQuadrantHovered();
private:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005BEA90 XB1.2.1 0x82339AE0 PC1.2 0x005BE9D0 PC1.1 0x005AFC90 PC1.0 0x005AFFB0 XB1.0 ?.
    static void DisplayGradients(bool abDisplay);
    // Disposition change of one persuasion action.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005BE780 XB1.2.1 0x82337E88 PC1.2 0x005BE6C0 PC1.1 0x005AF9C0 PC1.0 0x005AFCE0 XB1.0 ?.
    float GetReactionEffect(REACTION eReaction);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BEC70 XB1.2.1 0x823370D0 PC1.2 0x005BEBB0 PC1.1 0x005B0020 PC1.0 0x005B0340 XB1.0 ?.
    virtual void DoIdle();
#if defined(XENON) || defined(VIBLIVION_SDL)
    // The d-pad and left stick pick a wedge; A, B, X and Y select, close, rotate and bribe.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x823393C0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    virtual bool DoGamepad(Interface::enumGamepadButtons aeButton, float afValue);
#endif

private:
    PersuasionMenu::enumPlayState ePersuasionState;                   // 28 state. Name src: OR PDB
    Pie Persuasion;                 // 2C. Name src: OR PDB
    Tile* pMaxAwardText; // 90. Name src: OR PDB
    Tile* pCantPersuadeText; // 94. Name src: OR PDB
    Tile* pGradient25; // 98. Name src: inferred
    Tile* pGradient50; // 9C. Name src: inferred
    Tile* pGradient75; // A0. Name src: inferred
    Tile* pGradient100; // A4. Name src: inferred
    Tile* pGradientPiece; // A8. Name src: OR PDB
    Tile* pDemandText; // AC. Name src: OR PDB
    Tile* pBribeText; // B0. Name src: OR PDB
    Tile* pDoneText; // B4. Name src: OR PDB
    Tile* pBribeButton; // B8. Name src: OR PDB
    Tile* pDoneButton; // BC. Name src: OR PDB
    Tile* pRotateButton; // C0. Name src: OR PDB
    Tile* pStartButton; // C4. Name src: OR PDB
    Tile* pRotateText; // C8. Name src: OR PDB
    Tile* pDispositionNumber; // CC. Name src: OR PDB
    Tile* pReactionText; // D0. Name src: OR PDB
    Tile* pNPCName; // D4. Name src: OR PDB
    Actor* pSpeaker;                // D8. Name src: OR PDB
    SInt32 iRadiusCircle;            // DC. Name src: OR PDB
    SInt32 iCircleCenterX;                // E0. Name src: OR PDB
    SInt32 iCircleCenterY;                // E4. Name src: OR PDB
    SInt32 iRadiusMiddleCircle;            // E8. Name src: OR PDB
    SInt32 iNPCDisposition;                   // EC. Name src: OR PDB
    SInt32 iNPCDispositionChange;                   // F0. Name src: OR PDB
public:
    SInt32 idipchange;                  // F4. Name src: OR PDB
    SInt32 itotaldipchange;                  // F8. Name src: OR PDB
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0059DA30 XB1.2.1 ? PC1.2 0x005BE140 PC1.1 F0x00590420 PC1.0 F0x00590620 XB1.0 ?.
    virtual void DoDownClick(SInt32 id, Tile* tile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005C01D0 XB1.2.1 0x82336980 PC1.2 0x005C0110 PC1.1 0x005B13E0 PC1.0 0x005B1700 XB1.0 ?.
    static Tile* Create(Actor* apSpeaker);
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005BE870 XB1.2.1 0x82338090 PC1.2 0x005BE7B0 PC1.1 0x005AFAA0 PC1.0 0x005AFDC0 XB1.0 ?.
    static bool CanBribe();
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x005BE230 XB1.2.1 0x82339E38 PC1.2 0x005BE100 PC1.1 0x005AF4B0 PC1.0 0x005AF7D0 XB1.0 ?.
inline SInt32 PersuasionMenu::GetClass()
{
    return 0x40A;
}

#endif
