// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESCombatStyle.h).
#ifndef TESSHARED_TESCOMBATSTYLE_H
#define TESSHARED_TESCOMBATSTYLE_H

#include "TESShared/Settings/Setting.h"
#include "TESShared/TESForm.h"
#ifdef XENON
#include "Gamebryo2.0/CORELIBS/NiSystem/NiEndian.h"
#endif

// GLOBAL PC1.2.1 0x00B35590 XB1.2.1 0x82A70B44 PC1.2 0x00B35590 PC1.1 0x00AF1E00 PC1.0 0x00ADA1C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAIDefaultDodgeChance;
// GLOBAL PC1.2.1 0x00B35598 XB1.2.1 0x82A70B4C PC1.2 0x00B35598 PC1.1 0x00AF1DA0 PC1.0 0x00ADA168 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAIDefaultAcrobaticDodgeChance;
// GLOBAL PC1.2.1 0x00B355A0 XB1.2.1 0x82A70B54 PC1.2 0x00B355A0 PC1.1 0x00AF1D98 PC1.0 0x00ADA160 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAIDefaultDodgeLeftRightChance;
// GLOBAL PC1.2.1 0x00B355A8 XB1.2.1 0x82A70B5C PC1.2 0x00B355A8 PC1.1 0x00AF1CD8 PC1.0 0x00ADA0A0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultDodgeLeftRightMinTime;
// GLOBAL PC1.2.1 0x00B355B0 XB1.2.1 0x82A70B64 PC1.2 0x00B355B0 PC1.1 0x00AF1D48 PC1.0 0x00ADA110 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultDodgeLeftRightMaxTime;
// GLOBAL PC1.2.1 0x00B355B8 XB1.2.1 0x82A70B6C PC1.2 0x00B355B8 PC1.1 0x00AF1DA8 PC1.0 0x00ADA170 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultDodgeForwardMinTime;
// GLOBAL PC1.2.1 0x00B355C0 XB1.2.1 0x82A70B74 PC1.2 0x00B355C0 PC1.1 0x00AF1DB8 PC1.0 0x00ADA180 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultDodgeForwardMaxTime;
// GLOBAL PC1.2.1 0x00B355C8 XB1.2.1 0x82A70B7C PC1.2 0x00B355C8 PC1.1 0x00AF1DD8 PC1.0 0x00ADA1A0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultDodgeBackwardMinTime;
// GLOBAL PC1.2.1 0x00B355D0 XB1.2.1 0x82A70B84 PC1.2 0x00B355D0 PC1.1 0x00AF1D14 PC1.0 0x00ADA0DC XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultDodgeBackwardMaxTime;
// GLOBAL PC1.2.1 0x00B355D8 XB1.2.1 0x82A70B8C PC1.2 0x00B355D8 PC1.1 0x00AF1D7C PC1.0 0x00ADA144 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultIdleMinTime;
// GLOBAL PC1.2.1 0x00B355E0 XB1.2.1 0x82A70B94 PC1.2 0x00B355E0 PC1.1 0x00AF1D58 PC1.0 0x00ADA120 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultIdleMaxTime;
// GLOBAL PC1.2.1 0x00B355E8 XB1.2.1 0x82A70B9C PC1.2 0x00B355E8 PC1.1 0x00AF1E50 PC1.0 0x00ADA218 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAIDefaultBlockChance;
// GLOBAL PC1.2.1 0x00B355F0 XB1.2.1 0x82A70BA4 PC1.2 0x00B355F0 PC1.1 0x00AF1E40 PC1.0 0x00ADA208 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAIDefaultAttackChance;
// GLOBAL PC1.2.1 0x00B355F8 XB1.2.1 0x82A70BAC PC1.2 0x00B355F8 PC1.1 0x00AF1E30 PC1.0 0x00ADA1F8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultAttackDuringRecoilStaggerBonus;
// GLOBAL PC1.2.1 0x00B35600 XB1.2.1 0x82A70BB4 PC1.2 0x00B35600 PC1.1 0x00AF1CF8 PC1.0 0x00ADA0C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultAttackDuringUnconsciousBonus;
// GLOBAL PC1.2.1 0x00B35608 XB1.2.1 0x82A70BBC PC1.2 0x00B35608 PC1.1 0x00AF1E80 PC1.0 0x00ADA248 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultAttackHandBonus;
// GLOBAL PC1.2.1 0x00B35610 XB1.2.1 0x82A70BC4 PC1.2 0x00B35610 PC1.1 0x00AF1D3C PC1.0 0x00ADA104 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAIDefaultPowerAttackChance;
// GLOBAL PC1.2.1 0x00B35618 XB1.2.1 0x82A70BCC PC1.2 0x00B35618 PC1.1 0x00AF1E10 PC1.0 0x00ADA1D8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultPowerAttackRecoilStaggerBonus;
// GLOBAL PC1.2.1 0x00B35620 XB1.2.1 0x82A70BD4 PC1.2 0x00B35620 PC1.1 0x00AF1EB0 PC1.0 0x00ADA278 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultPowerAttackUnconsciousBonus;
// GLOBAL PC1.2.1 0x00B35628 XB1.2.1 0x82A70BDC PC1.2 0x00B35628 PC1.1 0x00AF1E20 PC1.0 0x00ADA1E8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAIDefaultPowerAttackNormalChance;
// GLOBAL PC1.2.1 0x00B35630 XB1.2.1 0x82A70BE4 PC1.2 0x00B35630 PC1.1 0x00AF1D04 PC1.0 0x00ADA0CC XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAIDefaultPowerAttackForwardChance;
// GLOBAL PC1.2.1 0x00B35638 XB1.2.1 0x82A70BEC PC1.2 0x00B35638 PC1.1 0x00AF1DC0 PC1.0 0x00ADA188 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAIDefaultPowerAttackBackwardChance;
// GLOBAL PC1.2.1 0x00B35640 XB1.2.1 0x82A70BF4 PC1.2 0x00B35640 PC1.1 0x00AF1CEC PC1.0 0x00ADA0B4 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAIDefaultPowerAttackLeftChance;
// GLOBAL PC1.2.1 0x00B35648 XB1.2.1 0x82A70BFC PC1.2 0x00B35648 PC1.1 0x00AF1D34 PC1.0 0x00ADA0FC XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAIDefaultPowerAttackRightChance;
// GLOBAL PC1.2.1 0x00B35650 XB1.2.1 0x82A70C04 PC1.2 0x00B35650 PC1.1 0x00AF1D6C PC1.0 0x00ADA134 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultHoldMinTime;
// GLOBAL PC1.2.1 0x00B35658 XB1.2.1 0x82A70C0C PC1.2 0x00B35658 PC1.1 0x00AF1D60 PC1.0 0x00ADA128 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultHoldMaxTime;
// GLOBAL PC1.2.1 0x00B35660 XB1.2.1 0x82A70C14 PC1.2 0x00B35660 PC1.1 0x00AF1E18 PC1.0 0x00ADA1E0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultOptimalRangeMult;
// GLOBAL PC1.2.1 0x00B35668 XB1.2.1 0x82A70C1C PC1.2 0x00B35668 PC1.1 0x00AF1DE8 PC1.0 0x00ADA1B0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultMaximumRangeMult;
// GLOBAL PC1.2.1 0x00B35670 XB1.2.1 0x82A70C24 PC1.2 0x00B35670 PC1.1 0x00AF1EC4 PC1.0 0x00ADA28C XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultSwitchToMeleeDistance;
// GLOBAL PC1.2.1 0x00B35678 XB1.2.1 0x82A70C2C PC1.2 0x00B35678 PC1.1 0x00AF1E48 PC1.0 0x00ADA210 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultSwitchToRangedDistance;
// GLOBAL PC1.2.1 0x00B35680 XB1.2.1 0x82A70C34 PC1.2 0x00B35680 PC1.1 0x00AF1D1C PC1.0 0x00ADA0E4 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultBuffStandoffDistance;
// GLOBAL PC1.2.1 0x00B35688 XB1.2.1 0x82A70C3C PC1.2 0x00B35688 PC1.1 0x00AF1D50 PC1.0 0x00ADA118 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultRangedStandoffDistance;
// GLOBAL PC1.2.1 0x00B35690 XB1.2.1 0x82A70C44 PC1.2 0x00B35690 PC1.1 0x00AF1EE4 PC1.0 0x00ADA2AC XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultGroupStandoffDistance;
// GLOBAL PC1.2.1 0x00B35778 XB1.2.1 0x82A70D2C PC1.2 0x00B35778 PC1.1 0x00AF1E08 PC1.0 0x00ADA1D0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAIDefaultRushingAttackPercentChance;
// GLOBAL PC1.2.1 0x00B35780 XB1.2.1 0x82A70D34 PC1.2 0x00B35780 PC1.1 0x00AF1EDC PC1.0 0x00ADA2A4 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultRushingAttackDistanceMult;
// GLOBAL PC1.2.1 0x00B35770 XB1.2.1 0x82A70D24 PC1.2 0x00B35770 PC1.1 0x00AF1D84 PC1.0 0x00ADA14C XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAIDefaultDoNotAcquire;
// Advanced data defaults, used when a style has none. Names follow the fields.
// GLOBAL PC1.2.1 0x00B35698 XB1.2.1 0x82A70C4C PC1.2 0x00B35698 PC1.1 0x00AF1E58 PC1.0 0x00ADA220 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultDodgeFatigueBase;
// GLOBAL PC1.2.1 0x00B356A0 XB1.2.1 0x82A70C54 PC1.2 0x00B356A0 PC1.1 0x00AF1C30 PC1.0 0x00AD9FF8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultDodgeFatigueMult;
// GLOBAL PC1.2.1 0x00B356A8 XB1.2.1 0x82A70C5C PC1.2 0x00B356A8 PC1.1 0x00AF1D8C PC1.0 0x00ADA154 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultDodgeSpeedBase;
// GLOBAL PC1.2.1 0x00B356B0 XB1.2.1 0x82A70C64 PC1.2 0x00B356B0 PC1.1 0x00AF1E38 PC1.0 0x00ADA200 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultDodgeSpeedMult;
// GLOBAL PC1.2.1 0x00B356B8 XB1.2.1 0x82A70C6C PC1.2 0x00B356B8 PC1.1 0x00AF1D0C PC1.0 0x00ADA0D4 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultDodgeDuringAttackMult;
// GLOBAL PC1.2.1 0x00B356C0 XB1.2.1 0x82A70C74 PC1.2 0x00B356C0 PC1.1 0x00AF1ECC PC1.0 0x00ADA294 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultDodgeNoAttackMult;
// GLOBAL PC1.2.1 0x00B356C8 XB1.2.1 0x82A70C7C PC1.2 0x00B356C8 PC1.1 0x00AF1E9C PC1.0 0x00ADA264 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultDodgeBackDuringAttackMult;
// GLOBAL PC1.2.1 0x00B356D0 XB1.2.1 0x82A70C84 PC1.2 0x00B356D0 PC1.1 0x00AF1E70 PC1.0 0x00ADA238 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultDodgeBackNoAttackMult;
// GLOBAL PC1.2.1 0x00B356D8 XB1.2.1 0x82A70C8C PC1.2 0x00B356D8 PC1.1 0x00AF1DB0 PC1.0 0x00ADA178 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultDodgeForwardWhileAttackingMult;
// GLOBAL PC1.2.1 0x00B356E0 XB1.2.1 0x82A70C94 PC1.2 0x00B356E0 PC1.1 0x00AF1EF4 PC1.0 0x00ADA2BC XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultDodgeForwardNotAttackingMult;
// GLOBAL PC1.2.1 0x00B356E8 XB1.2.1 0x82A70C9C PC1.2 0x00B356E8 PC1.1 0x00AF1F00 PC1.0 0x00ADA2C8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultBlockSkillBase;
// GLOBAL PC1.2.1 0x00B356F0 XB1.2.1 0x82A70CA4 PC1.2 0x00B356F0 PC1.1 0x00AF1EA4 PC1.0 0x00ADA26C XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultBlockSkillMult;
// GLOBAL PC1.2.1 0x00B356F8 XB1.2.1 0x82A70CAC PC1.2 0x00B356F8 PC1.1 0x00AF1E60 PC1.0 0x00ADA228 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultBlockDuringAttackMult;
// GLOBAL PC1.2.1 0x00B35700 XB1.2.1 0x82A70CB4 PC1.2 0x00B35700 PC1.1 0x00AF1D74 PC1.0 0x00ADA13C XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultBlockNoAttackMult;
// GLOBAL PC1.2.1 0x00B35708 XB1.2.1 ? PC1.2 0x00B35708 PC1.1 0x00AF1EEC PC1.0 0x00ADA2B4 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultAttackSkillBase;
// GLOBAL PC1.2.1 0x00B35710 XB1.2.1 ? PC1.2 0x00B35710 PC1.1 0x00AF1E78 PC1.0 0x00ADA240 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultAttackSkillMult;
// GLOBAL PC1.2.1 0x00B35718 XB1.2.1 0x82A70CCC PC1.2 0x00B35718 PC1.1 0x00AF1F10 PC1.0 0x00ADA2D8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultAttackDuringAttackMult;
// GLOBAL PC1.2.1 0x00B35720 XB1.2.1 0x82A70CD4 PC1.2 0x00B35720 PC1.1 0x00AF1E28 PC1.0 0x00ADA1F0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultAttackDuringBlockMult;
// GLOBAL PC1.2.1 0x00B35728 XB1.2.1 0x82A70CDC PC1.2 0x00B35728 PC1.1 0x00AF1DCC PC1.0 0x00ADA194 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultAttackNoAttackMult;
// GLOBAL PC1.2.1 0x00B35730 XB1.2.1 0x82A70CE4 PC1.2 0x00B35730 PC1.1 0x00AF1DF8 PC1.0 0x00ADA1C0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultPowerAttackFatigueBase;
// GLOBAL PC1.2.1 0x00B35738 XB1.2.1 0x82A70CEC PC1.2 0x00B35738 PC1.1 0x00AF1ED4 PC1.0 0x00ADA29C XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fAIDefaultPowerAttackFatigueMult;
// Style flag defaults of DefaultCombatStyle. Names follow the flags.
// GLOBAL PC1.2.1 0x00B35740 XB1.2.1 ? PC1.2 0x00B35740 PC1.1 0x00AF1DF0 PC1.0 0x00ADA1B8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAIDefaultFleeDisabled;
// GLOBAL PC1.2.1 0x00B35748 XB1.2.1 ? PC1.2 0x00B35748 PC1.1 0x00AF1E90 PC1.0 0x00ADA258 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAIDefaultYieldEnabled;
// GLOBAL PC1.2.1 0x00B35750 XB1.2.1 ? PC1.2 0x00B35750 PC1.1 0x00AF1CE0 PC1.0 0x00ADA0A8 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAIDefaultRejectYield;
// GLOBAL PC1.2.1 0x00B35758 XB1.2.1 ? PC1.2 0x00B35758 PC1.1 0x00AF1C38 PC1.0 0x00ADA000 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAIDefaultPrefersRangedAttacks;
// GLOBAL PC1.2.1 0x00B35760 XB1.2.1 ? PC1.2 0x00B35760 PC1.1 0x00AF1E68 PC1.0 0x00ADA230 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAIDefaultMeleeAlertAllowed;
// GLOBAL PC1.2.1 0x00B35768 XB1.2.1 ? PC1.2 0x00B35768 PC1.1 0x00AF1EB8 PC1.0 0x00ADA280 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> iAIDefaultIgnoreAlliesInArea;

// Plain settings, copied as one block.
// Type location src: FNV PDB.
// CLASS CombatStyleData. Name src: OR PDB
struct CombatStyleData
{
    char cDodgeChance;                  // 00. Name src: OR PDB
    char cDodgeLeftRightChance;                // 01. Name src: OR PDB
    UInt8 pad02[2];                     // 02. Name src: inferred
    float fDodgeLeftRightMinTime;              // 04. Name src: OR PDB
    float fDodgeLeftRightMaxTime;              // 08. Name src: OR PDB
    float fDodgeForwardMinTime;              // 0C. Name src: OR PDB
    float fDodgeForwardMaxTime;              // 10. Name src: OR PDB
    float fDodgeBackwardMinTime;            // 14. Name src: OR PDB
    float fDodgeBackwardMaxTime;            // 18. Name src: OR PDB
    float fIdleMinTime;                 // 1C. Name src: OR PDB
    float fIdleMaxTime;                 // 20. Name src: OR PDB
    char cBlockChance;                  // 24. Name src: OR PDB
    char cAttackChance;                 // 25. Name src: OR PDB
    UInt8 pad26[2];                     // 26. Name src: inferred
    float fAttackDuringRecoilStaggerBonus;         // 28. Name src: OR PDB
    float fAttackDuringUnconsciousBonus;       // 2C. Name src: OR PDB
    float fAttackHandBonus;             // 30. Name src: OR PDB
    char cPowerAttackChance;            // 34. Name src: OR PDB
    UInt8 pad35[3];                     // 35. Name src: inferred
    float fPowerAttackRecoilStaggerBonus;          // 38. Name src: OR PDB
    float fPowerAttackUnconsciousBonus;        // 3C. Name src: OR PDB
    char cPowerAttackNormalChance;      // 40. Name src: OR PDB
    char cPowerAttackForwardChance;     // 41. Name src: OR PDB
    char cPowerAttackBackwardChance;    // 42. Name src: OR PDB
    char cPowerAttackLeftChance;        // 43. Name src: OR PDB
    char cPowerAttackRightChance;       // 44. Name src: OR PDB
    UInt8 pad45[3];                     // 45. Name src: inferred
    float fHoldMinTime;                 // 48. Name src: OR PDB
    float fHoldMaxTime;                 // 4C. Name src: OR PDB
    UInt8 cFlags;                   // 50. Name src: OR PDB
    char cAcrobaticDodgeChance;              // 51. Name src: OR PDB
    UInt8 pad52[2];                     // 52. Name src: inferred
    float fOptimalRangeMult;             // 54. Name src: OR PDB
    float fMaximumRangeMult;                 // 58. Name src: OR PDB
    float fSwitchToMeleeDistance;              // 5C. Name src: OR PDB
    float fSwitchToRangedDistance;             // 60. Name src: OR PDB
    float fBuffStandoffDistance;             // 64. Name src: OR PDB
    float fRangedStandoffDistance;           // 68. Name src: OR PDB
    float fGroupStandoffDistance;            // 6C. Name src: OR PDB
    char cRushingAttackPercentChance;             // 70. Name src: OR PDB
    UInt8 pad71[3];                     // 71. Name src: inferred
    float fRushingAttackDistanceMult;           // 74. Name src: OR PDB
    UInt32 uNewFlags;               // 78. Name src: OR PDB

#ifdef XENON
    // Byte-swaps the little-endian file data; the char fields need no swap.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821DB398 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Endian();
#endif
};

// Advanced settings, only allocated when USE_ADVANCED_SETTINGS is set.
// Type location src: OR PDB.
// CLASS AdvancedCombatStyleData. Name src: OR PDB
struct AdvancedCombatStyleData
{
    float fDodgeFatigueMult;          // 00. Name src: OR PDB
    float fDodgeFatigueBase;          // 04. Name src: OR PDB
    float fDodgeSpeedBase;            // 08. Name src: OR PDB
    float fDodgeSpeedMult;            // 0C. Name src: OR PDB
    float fDodgeDuringAttackMult;         // 10. Name src: OR PDB
    float fDodgeNoAttackMult;      // 14. Name src: OR PDB
    float fDodgeBackDuringAttackMult;     // 18. Name src: OR PDB
    float fDodgeBackNoAttackMult;  // 1C. Name src: OR PDB
    float fDodgeForwardWhileAttackingMult;         // 20. Name src: OR PDB
    float fDodgeForwardNotAttackingMult;      // 24. Name src: OR PDB
    float fBlockSkillMult;            // 28. Name src: OR PDB
    float fBlockSkillBase;            // 2C. Name src: OR PDB
    float fBlockDuringAttackMult;         // 30. Name src: OR PDB
    float fBlockNoAttackMult;      // 34. Name src: OR PDB
    float fAttackSkillMult;           // 38. Name src: OR PDB
    float fAttackSkillBase;           // 3C. Name src: OR PDB
    float fAttackDuringAttackMult;        // 40. Name src: OR PDB
    float fAttackNoAttackMult;     // 44. Name src: OR PDB
    float fAttackDuringBlockMult;        // 48. Name src: OR PDB
    float fPowerAttackFatigueBase;    // 4C. Name src: OR PDB
    float fPowerAttackFatigueMult;    // 50. Name src: OR PDB

    // FUNCTION PC1.2.1 0x004A9BF0 XB1.2.1 0x821DB298 PC1.2 0x004A9900 PC1.1 0x004A1EA0 PC1.0 0x004A1FD0 XB1.0 ?.
    AdvancedCombatStyleData() throw();

#ifdef XENON
    // Byte-swaps the little-endian file data.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Endian()
    {
        NiEndian::Swap32((char*)&fDodgeFatigueMult, 1);
        NiEndian::Swap32((char*)&fDodgeFatigueBase, 1);
        NiEndian::Swap32((char*)&fDodgeSpeedBase, 1);
        NiEndian::Swap32((char*)&fDodgeSpeedMult, 1);
        NiEndian::Swap32((char*)&fDodgeDuringAttackMult, 1);
        NiEndian::Swap32((char*)&fDodgeNoAttackMult, 1);
        NiEndian::Swap32((char*)&fDodgeBackDuringAttackMult, 1);
        NiEndian::Swap32((char*)&fDodgeBackNoAttackMult, 1);
        NiEndian::Swap32((char*)&fDodgeForwardWhileAttackingMult, 1);
        NiEndian::Swap32((char*)&fDodgeForwardNotAttackingMult, 1);
        NiEndian::Swap32((char*)&fBlockSkillMult, 1);
        NiEndian::Swap32((char*)&fBlockSkillBase, 1);
        NiEndian::Swap32((char*)&fBlockDuringAttackMult, 1);
        NiEndian::Swap32((char*)&fBlockNoAttackMult, 1);
        NiEndian::Swap32((char*)&fAttackSkillMult, 1);
        NiEndian::Swap32((char*)&fAttackSkillBase, 1);
        NiEndian::Swap32((char*)&fAttackDuringAttackMult, 1);
        NiEndian::Swap32((char*)&fAttackNoAttackMult, 1);
        NiEndian::Swap32((char*)&fAttackDuringBlockMult, 1);
        NiEndian::Swap32((char*)&fPowerAttackFatigueBase, 1);
        NiEndian::Swap32((char*)&fPowerAttackFatigueMult, 1);
    }
#endif
};

// Combat style form (CSTY). Field names follow xOBSE (obse/GameForms.h).
// Type location src: OR PDB.
// CLASS TESCombatStyle. Name src: EXE
class TESCombatStyle : public TESForm
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AA1F0 XB1.2.1 ? PC1.2 0x004A9F00 PC1.1 0x004A2620 PC1.0 0x004A2770 XB1.0 ?.
    static void DisplayDebugText(TESObjectREFR* apRef, SInt32 aiLineHeight, SInt32* apYLeft, SInt32* apYRight);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A98C0 XB1.2.1 ? PC1.2 0x004A95F0 PC1.1 0x004A2560 PC1.0 0x004A26B0 XB1.0 ?.
    static TESCombatStyle* GetDefaultCombatStyle();
    // FUNCTION PC1.2.1 0x004ABB40 XB1.2.1 0x829E2870 PC1.2 0x004AB850 PC1.1 0x004A4AD0 PC1.0 0x004A4C20 XB1.0 ?.
    TESCombatStyle();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9A00 XB1.2.1 0x821DA110 PC1.2 0x004A9730 PC1.1 0x004A3E40 PC1.0 0x004A3F90 XB1.0 ?.
    virtual void InitializeData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A96C0 XB1.2.1 0x821DA2C8 PC1.2 0x004A9430 PC1.1 0x004A1E50 PC1.0 0x004A1FA0 XB1.0 ?.
    virtual void ClearData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9B70 XB1.2.1 0x821DA318 PC1.2 F0x004AEFE0 PC1.1 0x004A1E80 PC1.0 0x004A7160 XB1.0 ?.
    virtual void InitItem();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9B90 XB1.2.1 0x821DA6C0 PC1.2 0x004A98A0 PC1.1 0x004A4180 PC1.0 0x004A42D0 XB1.0 ?.
    virtual void Save();
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004ABBC0 XB1.2.1 0x821DA338 PC1.2 0x004AB8D0 PC1.1 0x004A3F90 PC1.0 0x004A40E0 XB1.0 ?.
    virtual bool Load(TESFile* file);
    // Type location src: OR PDB.
    enum AttackChoice
    {
        kAttackChoice_Normal,
        kAttackChoice_Forward,
        kAttackChoice_Back,
        kAttackChoice_Left,
        kAttackChoice_Right,
        kAttackChoice_Count
    };

    // Type location src: OR PDB.
    enum NewCombatStyleFlags
    {
        DO_NOT_ACQUIRE = 0x01
    };

    // Type location src: OR PDB.
    enum CombatStyleFlags
    {
        USE_ADVANCED_SETTINGS    = 0x01,
        IGNORE_ALLIES_IN_AREA = 0x04,
        YIELD_ENABLED          = 0x08,
        REJECT_YIELD      = 0x10,
        FLEE_DISABLED    = 0x20,
        PREFER_RANGED      = 0x40,
        MELEE_ALERT_ALLOWED       = 0x80,
        USE_PA_PERCENT_CHANCE = 2,
    };

    // FUNCTION PC1.2.1 0x004A9980 XB1.2.1 0x821DA0A8 PC1.2 0x004A96B0 PC1.1 0x004A3DD0 PC1.0 0x004A3F20 XB1.0 ?.
    virtual ~TESCombatStyle();
private:
    // Writes a value, with the default style's value in brackets when it differs. Names unknown.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A98D0 XB1.2.1 ? PC1.2 0x004A9600 PC1.1 0x004A2570 PC1.0 0x004A26C0 XB1.0 ?.
    void BuildValueString(char* apBuffer, float afValue, float afDefault);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9930 XB1.2.1 ? PC1.2 0x004A9660 PC1.1 0x004A25D0 PC1.0 0x004A2720 XB1.0 ?.
    void BuildValueString(char* apBuffer, SInt32 aiValue, SInt32 aiDefault);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A96F0 XB1.2.1 0x821DB4C8 PC1.2 0x004A9460 PC1.1 0x004A1F60 PC1.0 0x004A2090 XB1.0 ?.
    virtual char GetDodgeChance();                  // 37
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9700 XB1.2.1 0x821DB4D0 PC1.2 0x004A9470 PC1.1 0x004A1F70 PC1.0 0x004A20A0 XB1.0 ?.
    virtual char GetAcrobaticDodgeChance();              // 38
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9710 XB1.2.1 0x821DB4D8 PC1.2 0x004A9480 PC1.1 0x004A1F80 PC1.0 0x004A20B0 XB1.0 ?.
    virtual char GetDodgeLeftRightChance();                // 39
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00680CC0 XB1.2.1 0x821DB4E0 PC1.2 F0x00680650 PC1.1 0x004A1F90 PC1.0 0x004A20C0 XB1.0 ?.
    virtual float GetDodgeLeftRightMinTime();              // 3A
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9720 XB1.2.1 0x821DB4E8 PC1.2 0x0065A6E0 PC1.1 0x00646110 PC1.0 0x004A20D0 XB1.0 ?.
    virtual float GetDodgeLeftRightMaxTime();              // 3B
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00680CF0 XB1.2.1 0x821DB4F0 PC1.2 F0x00680680 PC1.1 0x004A1FA0 PC1.0 0x004A20E0 XB1.0 ?.
    virtual float GetDodgeForwardMinTime();              // 3C
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0065ABB0 XB1.2.1 0x821DB4F8 PC1.2 0x00629080 PC1.1 0x00646100 PC1.0 0x0061BB90 XB1.0 ?.
    virtual float GetDodgeForwardMaxTime();              // 3D
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9730 XB1.2.1 0x821DB500 PC1.2 F0x004BBE50 PC1.1 0x004A1FB0 PC1.0 0x004A20F0 XB1.0 ?.
    virtual float GetDodgeBackwardMinTime();            // 3E
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9740 XB1.2.1 0x821DB508 PC1.2 0x004A9490 PC1.1 0x004A1FC0 PC1.0 0x004A2100 XB1.0 ?.
    virtual float GetDodgeBackwardMaxTime();            // 3F
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9750 XB1.2.1 0x821DB510 PC1.2 0x004A94A0 PC1.1 0x004A1FD0 PC1.0 0x004A2110 XB1.0 ?.
    virtual float GetIdleMinTime();                 // 40
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0051F0A0 XB1.2.1 0x821DB518 PC1.2 0x004A94B0 PC1.1 0x004A1FE0 PC1.0 0x004A2120 XB1.0 ?.
    virtual float GetIdleMaxTime();                 // 41
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00799EA0 XB1.2.1 0x821DB520 PC1.2 0x0093BAF0 PC1.1 0x004A1FF0 PC1.0 0x00948F90 XB1.0 ?.
    virtual char GetBlockChance();                  // 42
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AF100 XB1.2.1 0x821DB528 PC1.2 0x004AEE10 PC1.1 0x004A2000 PC1.0 0x004A2130 XB1.0 ?.
    virtual char GetAttackChance();                 // 43
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9760 XB1.2.1 0x821DB530 PC1.2 0x004A94C0 PC1.1 0x004A2010 PC1.0 0x004A2140 XB1.0 ?.
    virtual float GetAttackDuringRecoilStaggerBonus();         // 44
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9770 XB1.2.1 0x821DB538 PC1.2 0x004A94D0 PC1.1 0x004A2020 PC1.0 0x004A2150 XB1.0 ?.
    virtual float GetAttackDuringUnconsciousBonus();       // 45
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9780 XB1.2.1 0x821DB540 PC1.2 0x004AEEA0 PC1.1 0x004A2030 PC1.0 0x004A2160 XB1.0 ?.
    virtual float GetAttackHandBonus();             // 46
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9790 XB1.2.1 0x821DB548 PC1.2 0x004A94E0 PC1.1 0x004A2040 PC1.0 0x004A2170 XB1.0 ?.
    virtual char GetPowerAttackChance();            // 47
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A97A0 XB1.2.1 0x821DB550 PC1.2 0x004AEEC0 PC1.1 0x004A2050 PC1.0 0x004A2180 XB1.0 ?.
    virtual float GetPowerAttackRecoilStaggerBonus();          // 48
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A97B0 XB1.2.1 0x821DB558 PC1.2 0x004A94F0 PC1.1 0x004A2060 PC1.0 0x004A2190 XB1.0 ?.
    virtual float GetPowerAttackUnconsciousBonus();        // 49
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A97C0 XB1.2.1 0x821DB560 PC1.2 0x004A9500 PC1.1 0x004A2070 PC1.0 0x004A21A0 XB1.0 ?.
    virtual char GetPowerAttackNormalChance();           // 4A
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A97D0 XB1.2.1 0x821DB568 PC1.2 0x004A9510 PC1.1 0x004A2080 PC1.0 0x004A21B0 XB1.0 ?.
    virtual char GetPowerAttackForwardChance();          // 4B
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A97E0 XB1.2.1 0x821DB570 PC1.2 0x004A9520 PC1.1 0x004A2090 PC1.0 0x004A21C0 XB1.0 ?.
    virtual char GetPowerAttackBackwardChance();             // 4C
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A97F0 XB1.2.1 0x821DB578 PC1.2 0x004A9530 PC1.1 0x004A20A0 PC1.0 0x004A21D0 XB1.0 ?.
    virtual char GetPowerAttackLeftChance();             // 4D
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9800 XB1.2.1 0x821DB580 PC1.2 0x004A9540 PC1.1 0x004A20B0 PC1.0 0x004A21E0 XB1.0 ?.
    virtual char GetPowerAttackRightChance();            // 4E
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004B9EE0 XB1.2.1 0x821DB588 PC1.2 0x004B9C50 PC1.1 0x004B1230 PC1.0 0x004A21F0 XB1.0 ?.
    virtual float GetHoldMinTime();                 // 4F
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9810 XB1.2.1 0x821DB590 PC1.2 0x004A9550 PC1.1 0x004A20C0 PC1.0 0x004A2200 XB1.0 ?.
    virtual float GetHoldMaxTime();                 // 50
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9820 XB1.2.1 0x821DB598 PC1.2 0x004A9560 PC1.1 0x004A20D0 PC1.0 0x004A2210 XB1.0 ?.
    virtual float GetOptimalRangeMult();             // 51
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004B9F60 XB1.2.1 0x821DB5A0 PC1.2 F0x00607240 PC1.1 0x004A20E0 PC1.0 0x004A2220 XB1.0 ?.
    virtual float GetMaximumRangeMult();                 // 52
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9830 XB1.2.1 0x821DB5A8 PC1.2 0x004A9570 PC1.1 0x004A20F0 PC1.0 0x004A2230 XB1.0 ?.
    virtual float GetSwitchToMeleeDistance();              // 53
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9840 XB1.2.1 0x821DB5B0 PC1.2 0x004A9580 PC1.1 0x004A2100 PC1.0 0x004A2240 XB1.0 ?.
    virtual float GetSwitchToRangedDistance();             // 54
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9850 XB1.2.1 0x821DB5B8 PC1.2 0x004A9590 PC1.1 0x004A2110 PC1.0 0x004A2250 XB1.0 ?.
    virtual float GetBuffStandoffDistance();             // 55
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9860 XB1.2.1 0x821DB5C0 PC1.2 0x004A95A0 PC1.1 0x004A2120 PC1.0 0x004A2260 XB1.0 ?.
    virtual float GetRangedStandoffDistance();           // 56
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9870 XB1.2.1 0x821DB5C8 PC1.2 0x004A95B0 PC1.1 0x004A2130 PC1.0 0x004A2270 XB1.0 ?.
    virtual float GetGroupStandoffDistance();            // 57
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9880 XB1.2.1 0x821DB5D0 PC1.2 0x004A95C0 PC1.1 0x004A2140 PC1.0 0x004A2280 XB1.0 ?.
    virtual char GetRushingAttackPercentChance();             // 58
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9890 XB1.2.1 0x821DB5D8 PC1.2 0x00629100 PC1.1 0x0061B990 PC1.0 0x004A2290 XB1.0 ?.
    virtual float GetRushingAttackDistanceMult();           // 59
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A98A0 XB1.2.1 0x821DBEC8 PC1.2 0x004A95D0 PC1.1 0x004A2540 PC1.0 0x004A2690 XB1.0 ?.
    virtual bool IsFlagSet(CombatStyleFlags flag);           // 5B
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A98B0 XB1.2.1 0x821DBEE0 PC1.2 0x004A95E0 PC1.1 0x004A2550 PC1.0 0x004A26A0 XB1.0 ?.
    virtual bool IsFlagSet(NewCombatStyleFlags flag);        // 5A
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFlag(CombatStyleFlags aeFlag, bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFlag(NewCombatStyleFlags aeFlag, bool abSet);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004ABDA0 XB1.2.1 0x821DA758 PC1.2 0x004ABAB0 PC1.1 0x004A41E0 PC1.0 0x004A4330 XB1.0 ?.
    virtual void Copy(TESForm* apCopy);                     // 2D
    // Advanced values, defaulting to game settings without advanced data. Names follow
    // the fields.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9CB0 XB1.2.1 0x821DB5E0 PC1.2 0x004A99C0 PC1.1 0x004A2150 PC1.0 0x004A22A0 XB1.0 ?.
    float GetDodgeFatigueMult();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9CF0 XB1.2.1 0x821DB658 PC1.2 0x004A9A00 PC1.1 0x004A2180 PC1.0 0x004A22D0 XB1.0 ?.
    float GetDodgeFatigueBase();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9D30 XB1.2.1 0x821DB6D0 PC1.2 0x004A9A40 PC1.1 0x004A21B0 PC1.0 0x004A2300 XB1.0 ?.
    float GetDodgeSpeedBase();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9D70 XB1.2.1 0x821DB748 PC1.2 0x004A9A80 PC1.1 0x004A21E0 PC1.0 0x004A2330 XB1.0 ?.
    float GetDodgeSpeedMult();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9DB0 XB1.2.1 0x821DB7C0 PC1.2 0x004A9AC0 PC1.1 0x004A2210 PC1.0 0x004A2360 XB1.0 ?.
    float GetDodgeDuringAttackMult();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9DF0 XB1.2.1 0x821DB838 PC1.2 0x004A9B00 PC1.1 0x004A2240 PC1.0 0x004A2390 XB1.0 ?.
    float GetDodgeNoAttackMult();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9E30 XB1.2.1 0x821DB8B0 PC1.2 0x004A9B40 PC1.1 0x004A2270 PC1.0 0x004A23C0 XB1.0 ?.
    float GetDodgeBackDuringAttackMult();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9E70 XB1.2.1 0x821DB928 PC1.2 0x004A9B80 PC1.1 0x004A22A0 PC1.0 0x004A23F0 XB1.0 ?.
    float GetDodgeBackNoAttackMult();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9EB0 XB1.2.1 0x821DB9A0 PC1.2 0x004A9BC0 PC1.1 0x004A22D0 PC1.0 0x004A2420 XB1.0 ?.
    float GetDodgeForwardWhileAttackingMult();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9EF0 XB1.2.1 0x821DBA18 PC1.2 0x004A9C00 PC1.1 0x004A2300 PC1.0 0x004A2450 XB1.0 ?.
    float GetDodgeForwardNotAttackingMult();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9F30 XB1.2.1 0x821DBA90 PC1.2 0x004A9C40 PC1.1 0x004A2330 PC1.0 0x004A2480 XB1.0 ?.
    float GetBlockSkillMult();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9F70 XB1.2.1 0x821DBB08 PC1.2 0x004A9C80 PC1.1 0x004A2360 PC1.0 0x004A24B0 XB1.0 ?.
    float GetBlockSkillBase();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9FB0 XB1.2.1 0x821DBB80 PC1.2 0x004A9CC0 PC1.1 0x004A2390 PC1.0 0x004A24E0 XB1.0 ?.
    float GetBlockDuringAttackMult();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A9FF0 XB1.2.1 0x821DBBF8 PC1.2 0x004A9D00 PC1.1 0x004A23C0 PC1.0 0x004A2510 XB1.0 ?.
    float GetBlockNoAttackMult();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AA030 XB1.2.1 ? PC1.2 0x004A9D40 PC1.1 0x004A23F0 PC1.0 0x004A2540 XB1.0 ?.
    float GetAttackSkillMult();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AA070 XB1.2.1 ? PC1.2 0x004A9D80 PC1.1 0x004A2420 PC1.0 0x004A2570 XB1.0 ?.
    float GetAttackSkillBase();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AA0B0 XB1.2.1 0x821DBC70 PC1.2 0x004A9DC0 PC1.1 0x004A2450 PC1.0 0x004A25A0 XB1.0 ?.
    float GetAttackDuringAttackMult();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AA0F0 XB1.2.1 0x821DBCE8 PC1.2 0x004A9E00 PC1.1 0x004A2480 PC1.0 0x004A25D0 XB1.0 ?.
    float GetAttackDuringBlockMult();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AA130 XB1.2.1 0x821DBD60 PC1.2 0x004A9E40 PC1.1 0x004A24B0 PC1.0 0x004A2600 XB1.0 ?.
    float GetAttackNoAttackMult();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AA170 XB1.2.1 0x821DBDD8 PC1.2 0x004A9E80 PC1.1 0x004A24E0 PC1.0 0x004A2630 XB1.0 ?.
    float GetPowerAttackFatigueBase();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004AA1B0 XB1.2.1 0x821DBE50 PC1.2 0x004A9EC0 PC1.1 0x004A2510 PC1.0 0x004A2660 XB1.0 ?.
    float GetPowerAttackFatigueMult();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004ABE50 XB1.2.1 0x821DA848 PC1.2 0x004ABB60 PC1.1 0x004A42A0 PC1.0 0x004A43F0 XB1.0 ?.
    virtual bool Compare(TESForm* apCompare);

private:
    CombatStyleData Data;               // 18. Name src: OR PDB

public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    CombatStyleData* GetData();
private:
    AdvancedCombatStyleData* pAdvancedData;         // 94. Name src: OR PDB
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    AdvancedCombatStyleData* GetAdvancedData() { return pAdvancedData; }
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline CombatStyleData* TESCombatStyle::GetData()
{
    return &Data;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESCombatStyle::SetFlag(CombatStyleFlags aeFlag, bool abSet)
{
    if (abSet)
        Data.cFlags |= aeFlag;
    else
        this->Data.cFlags &= ~aeFlag;
}

#endif
