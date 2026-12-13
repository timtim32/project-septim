// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESBipedModelForm.h).
#ifndef TESSHARED_TESBIPEDMODELFORM_H
#define TESSHARED_TESBIPEDMODELFORM_H

#include "TESShared/BaseFormComponent.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESModel.h"
#include "Oblivion/AI/Actor.h"

class TESForm;

class TESObjectREFR;

// BMDT subrecord.
// Type location src: FNV PDB.
// CLASS BIPED_MODEL. Name src: OR PDB
struct BIPED_MODEL
{
    UInt16 sBipedObjectSlots; // 00 biped slots covered. Name src: OR PDB
    UInt8 sFlags;       // 02. Name src: OR PDB
    UInt8 pad03;        // 03. Name src: inferred
};

// Worn models of armor and clothing, one set per sex. Names follow xOBSE.
// Type location src: OR PDB.
// CLASS TESBipedModelForm. Name src: EXE
class TESBipedModelForm : public BaseFormComponent
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    // Returns the model path a reference overrides for an object, if any.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004693E0 XB1.2.1 0x82190320 PC1.2 0x00469290 PC1.1 0x00462F50 PC1.0 0x00462F90 XB1.0 ?.
    static const char* GetWorldModel(TESForm* object, TESObjectREFR* ref);
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum HIDDEN_SLOT
    {
        HIDE_NONE = 0,
        HIDE_RINGS = 1,
        HIDE_AMULET = 2,
    };
    // Writes the biped model subrecords.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00468D60 XB1.2.1 0x8218FED8 PC1.2 0x00468C10 PC1.1 0x004629A0 PC1.0 0x004629E0 XB1.0 ?.
    void Save();
    // Whether two biped forms share a slot.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00468FD0 XB1.2.1 ? PC1.2 0x00468E80 PC1.1 0x00462B50 PC1.0 0x00462B90 XB1.0 ?.
    bool FillsMatchingBipedSlots(TESBipedModelForm* apOther);
    // Checks a biped flag.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00468FF0 XB1.2.1 ? PC1.2 0x00468EA0 PC1.1 0x00462B70 PC1.0 0x00462BB0 XB1.0 ?.
    bool FillsBipedSlot(BIPED_OBJECT aeBipedObject, bool abCheckJewelry);
    // Whether the form fills a ring or amulet slot. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00469050 XB1.2.1 ? PC1.2 0x00468F00 PC1.1 0x00462BD0 PC1.0 0x00462C10 XB1.0 ?.
    UInt32 IsJewelry();
    // Whether the not-playable flag (0x40) is clear.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00469080 XB1.2.1 ? PC1.2 0x00468F30 PC1.1 0x00462C00 PC1.0 0x00462C40 XB1.0 ?.
    bool GetPlayable();
    // Returns the biped model of an armor or clothing form, or 0.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004691B0 XB1.2.1 ? PC1.2 0x00469060 PC1.1 0x00462C10 PC1.0 0x00462C50 XB1.0 ?.
    static TESBipedModelForm* GetFormAsBipedModel(TESForm* apForm);
    // Returns the ground model path for a sex.
    // Ground model path for a sex, falling back to the male one.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004692E0 XB1.2.1 ? PC1.2 0x00469190 PC1.1 0x00462E50 PC1.0 0x00462E90 XB1.0 ?.
    const char* GetWorldModel(SEX aeSex);
    // Biped model path for a sex, falling back to the male one.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00469330 XB1.2.1 0x821905A0 PC1.2 0x004691E0 PC1.1 0x00462EA0 PC1.0 0x00462EE0 XB1.0 ?.
    const char* GetBipedModel(SEX aeSex);
    // Icon path for a sex, falling back to the male one.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00469380 XB1.2.1 ? PC1.2 0x00469230 PC1.1 0x00462EF0 PC1.0 0x00462F30 XB1.0 ?.
    const char* GetIcon(SEX aeSex);
    const char* GetIconDefaultPath();
    // Icon of a form as worn by the owner of a reference (sex of an NPC owner).
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00469440 XB1.2.1 0x82190320 PC1.2 0x004692F0 PC1.1 0x00462FB0 PC1.0 0x00462FF0 XB1.0 ?.
    static const char* GetIcon(TESForm* apObj, TESObjectREFR* apRef);
    
    // FUNCTION PC1.2.1 0x004690D0 XB1.2.1 0x8218FC58 PC1.2 0x00468F80 PC1.1 0x00462C70 PC1.0 0x00462CB0 XB1.0 ?.
    TESBipedModelForm();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00468CC0 XB1.2.1 0x8218FD88 PC1.2 0x00468B70 PC1.1 0x00462920 PC1.0 0x00462960 XB1.0 ?.
    virtual void InitializeDataComponent();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00468D10 XB1.2.1 0x8218FE38 PC1.2 0x00468BC0 PC1.1 0x00462960 PC1.0 0x004629A0 XB1.0 ?.
    virtual void ClearDataComponent();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00468DF0 XB1.2.1 0x8218FFD0 PC1.2 0x00468CA0 PC1.1 0x00462A30 PC1.0 0x00462A70 XB1.0 ?.
    virtual void CopyComponent(BaseFormComponent* component);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00468E80 XB1.2.1 0x821900C8 PC1.2 0x00468D30 PC1.1 0x00462AB0 PC1.0 0x00462AF0 XB1.0 ?.
    virtual bool CompareComponent(BaseFormComponent* component);

protected:
    BIPED_MODEL bipedModelData;                          // 04. Name src: OR PDB

public:
    // Takes a hidden-slot flag: 1 rings, 2 amulet.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetHideSlot(HIDDEN_SLOT aeSlot);
    // Sets or clears one biped slot bit.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00469020 XB1.2.1 ? PC1.2 0x00468ED0 PC1.1 0x00462BA0 PC1.0 0x00462BE0 XB1.0 ?.
    void SetFillsBipedSlot(BIPED_OBJECT aeBipedObject, bool abSet);
    // Sets the ground model path for one sex.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00469090 XB1.2.1 ? PC1.2 0x00468F40 PC1.1 0x00462C30 PC1.0 0x00462C70 XB1.0 ?.
    void SetWorldModel(SEX aeSex, const char* apModel);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004690B0 XB1.2.1 ? PC1.2 0x00468F60 PC1.1 0x00462C50 PC1.0 0x00462C90 XB1.0 ?.
    void SetBipedModel(SEX aeSex, const char* apModel);
    // Ground model for a sex; the female one falls back to the male one.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00469240 XB1.2.1 ? PC1.2 0x004690F0 PC1.1 0x00462DB0 PC1.0 0x00462DF0 XB1.0 ?.
    TESModel* GetWorldTESModel(SEX aeSex);
    // Biped model for a sex; the female one falls back to the male one.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00469290 XB1.2.1 0x82190530 PC1.2 0x00469140 PC1.1 0x00462E00 PC1.0 0x00462E40 XB1.0 ?.
    TESModel* GetBipedTESModel(SEX aeSex);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004691D0 XB1.2.1 0x82190240 PC1.2 0x00469080 PC1.1 0x00462D40 PC1.0 0x00462D80 XB1.0 ?.
    void AddToBiped(class BipedAnim* apBiped, SEX aeSex, BIPED_OBJECT aeBipedObject);

protected:
    TESModel bipedModel[SEX_COUNT];    // 08. Name src: OR PDB
    TESModel worldModel[SEX_COUNT];   // 38. Name src: OR PDB
    TESIcon inventoryIcon[SEX_COUNT];           // 68. Name src: OR PDB
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004694A0 XB1.2.1 0x82190428 PC1.2 0x00469350 PC1.1 0x00463010 PC1.0 0x00463050 XB1.0 ?.
    static TESModel* GetWorldTESModel(TESForm* form, TESObjectREFR* ref);
};

#endif
