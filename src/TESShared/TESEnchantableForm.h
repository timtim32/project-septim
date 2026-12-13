// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESEnchantableForm.h).
#ifndef TESSHARED_TESENCHANTABLEFORM_H
#define TESSHARED_TESENCHANTABLEFORM_H

#include "TESShared/BaseFormComponent.h"
#include "TESShared/Magic/MagicSystem.h"

class TESForm;

class EnchantmentItem;

// Type location src: OR PDB.
// CLASS TESEnchantableForm. Name src: EXE
class TESEnchantableForm : public BaseFormComponent
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class ItemChange;
    friend class EnchantmentMenu;
    friend class SigilStoneMenu;
    friend class TESAmmo;
    friend class TESObjectARMO;
    friend class TESObjectBOOK;
    friend class TESObjectCLOT;
    friend class TESObjectWEAP;
public:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046A7B0 XB1.2.1 0x82191ED8 PC1.2 0x0046A670 PC1.1 0x004642C0 PC1.0 0x00464310 XB1.0 ?.
    void Save();
    
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046A880 XB1.2.1 0x82192070 PC1.2 0x0046A740 PC1.1 0x00464390 PC1.0 0x004643E0 XB1.0 ?.
    void InitItem(TESForm* apForm);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004695A0 XB1.2.1 0x821917E8 PC1.2 0x00469460 PC1.1 0x004630A0 PC1.0 0x004630E0 XB1.0 ?.
    static EnchantmentItem* GetFormEnchanting(TESForm* apForm);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00484340 XB1.2.1 ? PC1.2 0x00484170 PC1.1 0x0047D150 PC1.0 0x0047D2C0 XB1.0 ?.
    static UInt32 GetFormEnchantmentAmount(TESForm* apForm);
    
    // FUNCTION PC1.2.1 0x0046A790 XB1.2.1 ? PC1.2 0x0046A650 PC1.1 0x004644B0 PC1.0 0x00464500 XB1.0 ?.
    TESEnchantableForm();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0046A770 XB1.2.1 0x82191EC0 PC1.2 0x0046A630 PC1.1 0x004642A0 PC1.0 0x004642F0 XB1.0 ?.
    virtual void InitializeDataComponent();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046A800 XB1.2.1 0x82191F68 PC1.2 0x0046A6C0 PC1.1 0x00464310 PC1.0 0x00464360 XB1.0 ?.
    virtual void CopyComponent(BaseFormComponent* component);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0046A840 XB1.2.1 0x82191FE0 PC1.2 0x0046A700 PC1.1 0x00464350 PC1.0 0x004643A0 XB1.0 ?.
    virtual bool CompareComponent(BaseFormComponent* component);
    // Shared with other getters of a field at 0x0C.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00943410 XB1.2.1 ? PC1.2 F0x0055B220 PC1.1 F0x0078D6C0 PC1.0 F0x007FF050 XB1.0 ?.
    virtual MagicSystem::CastingType GetCastingType() { return (MagicSystem::CastingType)eCastingType; } // 04

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    EnchantmentItem* GetFormEnchanting() { return pFormEnchanting; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetFormEnchantmentAmount() { return iAmountofEnchantment; }

private:
    EnchantmentItem* pFormEnchanting;   // 04. Name src: OR PDB
    UInt16 iAmountofEnchantment;             // 08 maximum charge, weapons only. Name src: OR PDB
public:
    UInt16 pad0A;                   // 0A. Name src: inferred
private:
    MagicSystem::CastingType eCastingType;             // 0C. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCastingType(MagicSystem::CastingType aCastingType) { eCastingType = aCastingType; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFormEnchanting(EnchantmentItem* aFormEnchanting) { pFormEnchanting = aFormEnchanting; }
};

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004695A0 XB1.2.1 0x821917E8 PC1.2 0x00469460 PC1.1 0x004630A0 PC1.0 0x004630E0 XB1.0 ?.
inline EnchantmentItem* TESEnchantableForm::GetFormEnchanting(TESForm* apForm)
{
    TESEnchantableForm* pEF = dynamic_cast<TESEnchantableForm*>(apForm);
    if (pEF)
        return pEF->pFormEnchanting;
    return 0;
}

#endif
