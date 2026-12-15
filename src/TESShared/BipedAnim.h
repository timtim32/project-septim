// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BipedAnim.h).
#ifndef TESSHARED_BIPEDANIM_H
#define TESSHARED_BIPEDANIM_H

#include "Oblivion/AI/Actor.h"
#include "TESShared/IOManager.h"
#include "TESShared/BipedAnimDef.h"

// Skinned-mesh data of an actor's body parts. Only the destructor is declared.
// Type location src: OR PDB.
// CLASS BipedAnim. Name src: OR PDB
class BipedAnim
{
    friend class Actor;
    friend class TESSaveLoadGame;
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00478730 XB1.2.1 0x821A2AD0 PC1.2 0x00478570 PC1.1 0x004714D0 PC1.0 0x00471570 XB1.0 ?.
    BipedAnim(TESObjectREFR* actor, NiNode* node);
    // FUNCTION PC1.2.1 0x0047AB80 XB1.2.1 0x821A2C40 PC1.2 0x0047A9C0 PC1.1 0x00472100 PC1.0 0x004721C0 XB1.0 ?.
    ~BipedAnim() throw();
    // Clears every slot under the skin lock.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004796F0 XB1.2.1 ? PC1.2 0x00479530 PC1.1 0x00471F10 PC1.0 0x00471FD0 XB1.0 ?.
    void RemoveAllParts();
    // Wears an amulet in the amulet slot.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0047B9A0 XB1.2.1 0x821A47D0 PC1.2 0x0047B7E0 PC1.1 0x004749C0 PC1.0 0x00474A50 XB1.0 ?.
    void AttachBipedAmulet(class TESObjectCLOT* apAmulet);
    // Wears a ring in the left or right ring slot.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0047A640 XB1.2.1 0x821A4330 PC1.2 0x0047A480 PC1.1 0x00473BD0 PC1.0 0x00473C60 XB1.0 ?.
    void AttachBipedRing(class TESObjectCLOT* apRing, bool abLeft);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0047B7D0 XB1.2.1 0x821A6B40 PC1.2 0x0047B610 PC1.1 0x004746A0 PC1.0 0x00474730 XB1.0 ?.
    void AttachHelmet(class BSFaceGenModel* apfgModel, NiNode* apNode);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004792F0 XB1.2.1 0x821A69D0 PC1.2 0x00479130 PC1.1 - PC1.0 - XB1.0 ?.
    NiNode* CloneHelmet(class BSFaceGenModel* apfgModel, NiNode* apNode);
    // Returns the node of a body part slot.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00477EC0 XB1.2.1 ? PC1.2 0x00477DD0 PC1.1 0x00470DC0 PC1.0 0x00470E80 XB1.0 ?.
    NiNode* GetParentBone(BIPED_BONE aeType);
protected:
    // Attaches the skinned parts of a model under a skin attachment node and binds them to the skeleton;
    // returns the attachment node, or 0 when the model is not skinned.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0047B5B0 XB1.2.1 0x821A5B38 PC1.2 0x0047B3F0 PC1.1 0x00474480 PC1.0 0x00474510 XB1.0 ?.
    NiAVObject* ApplySkinnedObjects(NiNode* apClone, BIPED_OBJECT aeBipedObject, bool abFirstPerson, BSFaceGenModel* apfgModel);
    // Binds one skinned part to the skeleton under a parent.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0047B090 XB1.2.1 0x821A5D60 PC1.2 0x0047AED0 PC1.1 0x00473F70 PC1.0 0x00474000 XB1.0 ?.
    void AttachSkinnedObject(NiNode* apNode, NiNode* apParentNode, BIPED_OBJECT aeBipedObject, bool abFirstPerson, BSFaceGenModel* apfgModel);
public:
    // Returns the node of the torch slot if a light is worn there.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00478180 XB1.2.1 ? PC1.2 0x00477FF0 PC1.1 0x00470DD0 PC1.0 0x00470E90 XB1.0 ?.
    NiNode* GetBipedTorchClone();
    void RestoreTorch(NiAVObject* apTorch, NiNode* apFallback);
    static NiAVObject* FindNamedWeapon(NiNode* apBone, TESObjectWEAP* apWeapon);
    static NiAVObject* FindAttachedBow(NiNode* apBone);
    // Queues the load of the helmet of this biped, if the slot is filled.
    // Queues the model load of every worn part of an NPC; returns the helmet task.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004788E0 XB1.2.1 0x821A4D10 PC1.2 0x00478720 PC1.1 - PC1.0 - XB1.0 ?.
    NiPointer<class QueuedHelmet> QueueBipedParts(IO_TASK_PRIORITY aePriority, class QueuedFile* apParent);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // Queues the worn parts on the loader queue at a byte priority.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00471110 PC1.0 0x004711B0 XB1.0 ?.
    void QueueBipedParts(UInt8 aucPriority);
    // Hands the helmet to the FaceGen head queue.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00470DF0 PC1.0 0x00470EB0 XB1.0 ?.
    void QueueHelmetLoad(UInt8 aucPriority);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00471EA0 PC1.0 0x00471F60 XB1.0 ?.
    void LoadHelmetParts(class BSFaceGenModel*& arpfgModel, NiNode*& arpNode);
#endif
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004781D0 XB1.2.1 ? PC1.2 0x00478040 PC1.1 - PC1.0 - XB1.0 ?.
    NiPointer<class QueuedHelmet> QueueHelmetLoad(IO_TASK_PRIORITY aePriority, class QueuedFile* apParent);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00479450 XB1.2.1 0x821A6D78 PC1.2 0x00479290 PC1.1 0x00472650 PC1.0 0x004726E0 XB1.0 ?.
    static NiAVObject* LoadAndAttachAddOn(const char* apFilename, BIPED_OBJECT aeAttachmentType,
        TESObjectREFR* apRequester, NiAVObject* apObj3D);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00478220 XB1.2.1 0x821A7088 PC1.2 0x00478090 PC1.1 0x00470E20 PC1.0 0x00470EE0 XB1.0 ?.
    static void AddFlames(NiNode* apClonedFrom, NiNode* apNode, BIPED_OBJECT aeAttachmentType, TESObjectREFR* apRequester);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00479140 XB1.2.1 0x821A64D8 PC1.2 0x00478F80 PC1.1 0x004722B0 PC1.0 0x00472340 XB1.0 ?.
    static void AttachToParent(NiNode* apSkeleton, NiNode* apNode, NiNode* apClonedFromNode, BipedAnim* apBipedAnim,
        BIPED_OBJECT aeBipedObject, BSFaceGenModel* apfgModel);

    // Inlined; no PC body.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BIPOBJECT* GetBipObject(BIPED_OBJECT aeSlot);
    // Inlined; no PC body.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESForm* GetParent(BIPED_OBJECT aeSlot) { return object[aeSlot].pParent; }

    // Returns the slot that holds an item, or 0.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00477E90 XB1.2.1 ? PC1.2 0x00477DA0 PC1.1 0x00470D90 PC1.0 0x00470E50 XB1.0 ?.
    BIPOBJECT* FindBipObject(TESForm* apObj);
protected:
    // Whether a worn biped item hides the ring (6, 7) or amulet (8) slot.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00478290 XB1.2.1 0x821A75F8 PC1.2 0x00478100 PC1.1 0x00470E80 PC1.0 0x00470F40 XB1.0 ?.
    bool GetSlotHidden(BIPED_OBJECT aeBipedObject);
    // Gives a "skin" geometry the race skin texture of its body part.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0047AC20 XB1.2.1 0x821A7120 PC1.2 0x0047AA60 PC1.1 0x004728D0 PC1.0 0x00472960 XB1.0 ?.
    void AdjustSkinComplexion(NiAVObject* apObject);

private:
    NiNode* root;                   // 000 Bip01. Name src: OR PDB
    BIPBONE bone[9];                  // 004. Name src: OR PDB
    BIPOBJECT object[16];                 // 04C. Name src: OR PDB
    float m_fWeaponOffset;                  // 14C. Name src: OR PDB
    TESObjectREFR* m_pRequester;                // 150. Name src: OR PDB

public:
    // Fills the slots from a skeleton.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00478070 XB1.2.1 0x821A2B30 PC1.2 0x00477EE0 PC1.1 0x00471010 PC1.0 0x004710B0 XB1.0 ?.
    void InitRoot(NiNode* apNode);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00478780 XB1.2.1 0x821A2CA0 PC1.2 0x004785C0 PC1.1 0x00471510 PC1.0 0x004715B0 XB1.0 ?.
    void RemovePart(BIPOBJECT* slot, bool abClear, SInt32 aiClearValue);
    // Name src: OR PDB
    void RemovePart(BIPED_OBJECT, bool, SInt32);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00479740 XB1.2.1 ? PC1.2 0x00479580 PC1.1 0x00471F50 PC1.0 0x00472010 XB1.0 ?.
    void RemovePart(TESForm* apObj);
    // Removes the part in slot 12.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00478DB0 XB1.2.1 ? PC1.2 0x00478BF0 PC1.1 0x00471C80 PC1.0 0x00471D40 XB1.0 ?.
    void RemoveBipedAmmo();
    // Put an item of the right form type into its slot; data points at the
    // item's component at +0x30.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00478CA0 XB1.2.1 ? PC1.2 0x00478AE0 PC1.1 0x00471B70 PC1.0 0x00471C30 XB1.0 ?.
    void SetBipedWeapon(TESObjectWEAP* apWeapon);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00478CE0 XB1.2.1 0x821A2FF0 PC1.2 0x00478B20 PC1.1 0x00471BB0 PC1.0 0x00471C70 XB1.0 ?.
    void RemoveBipedWeapon();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00478D70 XB1.2.1 ? PC1.2 0x00478BB0 PC1.1 0x00471C40 PC1.0 0x00471D00 XB1.0 ?.
    void SetBipedAmmo(TESAmmo* apAmmo);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00479F80 XB1.2.1 0x821A39F8 PC1.2 0x00479DC0 PC1.1 0x00473500 PC1.0 0x00473590 XB1.0 ?.
    void AttachBipedShield(TESObjectARMO* apShield);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00478DF0 XB1.2.1 ? PC1.2 0x00478C30 PC1.1 0x00471CC0 PC1.0 0x00471D80 XB1.0 ?.
    void SetBipedTorch(TESObjectLIGH* apTorch);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00478E30 XB1.2.1 0x821A3DD8 PC1.2 0x00478C70 PC1.1 0x00471D00 PC1.0 0x00471DC0 XB1.0 ?.
    void RemoveBipedTorch();
    // Removes the part in slot 13.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00478DD0 XB1.2.1 ? PC1.2 0x00478C10 PC1.1 0x00471CA0 PC1.0 0x00471D60 XB1.0 ?.
    void RemoveBipedShield();
    // Removes the part in a ring slot.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00478E80 XB1.2.1 ? PC1.2 0x00478CC0 PC1.1 0x00471D50 PC1.0 0x00471E10 XB1.0 ?.
    void RemoveBipedRing(bool abLeft);
    // Removes the part in slot 8.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00478EA0 XB1.2.1 ? PC1.2 0x00478CE0 PC1.1 0x00471D80 PC1.0 0x00471E40 XB1.0 ?.
    void RemoveBipedAmulet();
    // Saves and clears the worn slots, then equips the race body parts.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0047AB90 XB1.2.1 0x821A2EF0 PC1.2 0x0047A9D0 PC1.1 0x00472110 PC1.0 0x004721D0 XB1.0 ?.
    void InitNaked(class TESRace* apRace, SEX aeSex);
    // Puts an item into the slots its biped flags cover.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0047AA00 XB1.2.1 0x821A4AF8 PC1.2 0x0047A840 PC1.1 0x00471F90 PC1.0 0x00472050 XB1.0 ?.
    void SetBipedPart(TESForm* apParent, TESModel* apModel, BIPED_OBJECT aeObjectSlot);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00478A40 XB1.2.1 0x821A6680 PC1.2 0x00478880 PC1.1 0x00471DA0 PC1.0 0x00471E60 XB1.0 ?.
    BSFaceGenModel* LoadHelmetFaceGen();
    // Rebuilds the models of the worn parts.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0047BC40 XB1.2.1 0x821A4E78 PC1.2 0x0047BA80 PC1.1 0x00474C50 PC1.0 0x00474CE0 XB1.0 ?.
    void LoadBipedParts();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00478EC0 XB1.2.1 0x821A62E0 PC1.2 0x00478D00 PC1.1 0x00471670 PC1.0 0x00471710 XB1.0 ?.
    static void AttachToSkeleton(NiNode* apSkeleton, NiNode* apNode, NiNode* apParentNode);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00479780 XB1.2.1 0x821A30E8 PC1.2 0x004795C0 PC1.1 0x00472D50 PC1.0 0x00472DE0 XB1.0 ?.
    void AttachBipedWeapon(TESObjectWEAP* apWeapon);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00479C40 XB1.2.1 0x821A3630 PC1.2 0x00479A80 PC1.1 0x004731C0 PC1.0 0x00473250 XB1.0 ?.
    void AttachBipedAmmo(TESAmmo* apAmmo);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0047A2C0 XB1.2.1 0x821A3E88 PC1.2 0x0047A100 PC1.1 0x00473850 PC1.0 0x004738E0 XB1.0 ?.
    void AttachBipedTorch(TESObjectLIGH* apTorch);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiNode* GetRoot() { return root; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectREFR* GetRequester();
};

extern const char* bipedBoneName[9];
extern const char* bipedObjectName[16];
extern SInt32 objToBone[16];

extern BSCriticalSection sPartsCriticalSection;

#endif // TESSHARED_BIPEDANIM_H
