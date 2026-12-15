// Included in the test game's frame harness after it loads a disposable save.
#include "Oblivion/AI/MiddleHighProcess.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectWEAP.h"

static void RequireAttachment(bool condition, const char* message)
{
    if (!condition)
    {
        HarnessLog(message);
        fprintf(stderr, "Biped attachment check failed: %s\n", message);
        ExitProcess(1);
    }
}

static bool HasChild(NiNode* bone, NiAVObject* clone)
{
    for (UInt32 i = 0; clone && i < bone->GetArrayCount(); ++i)
        if (bone->GetAt(i) == clone)
            return true;
    return false;
}

// Exercise the missing-sheath fallback with the NPC's actual biped and inventory.
class MissingSheathProcess : public MiddleHighProcess
{
public:
    NiNode* GetSheathedWeaponBone(BipedAnim*) override { return 0; }
};

// Use real scene nodes and the same names assigned by TESObjectREFR::AttachWeapon.
class AttachmentProcess : public MiddleHighProcess
{
public:
    void SetBones(NiNode* hand, NiNode* back)
    {
        pTorchBone = hand;
        pWeaponBone = hand;
        pSheathedWeaponBone = back;
    }
};

static void CheckNamedAttachments(Character* actor, TESObjectWEAP* bow)
{
    NiPointer<NiNode> hand = new NiNode(0), back = new NiNode(0);
    NiPointer<NiNode> sibling = new NiNode(0), clone = new NiNode(0);
    hand->AttachChild(sibling, true);
    hand->AttachChild(clone, true);
    clone->SetName("Bow");
    AttachmentProcess process;
    process.SetCurrentWeapon(new ItemChange(bow, 1), 0);
    process.SetBones(hand, back);
    process.ForceWeaponDrawnSheathed(false, 0, 0, actor);
    RequireAttachment(HasChild(hand, sibling) && HasChild(back, clone), "Named bow moved the wrong child");
    process.ForceWeaponDrawnSheathed(true, 0, 0, actor);
    RequireAttachment(HasChild(hand, clone), "Named bow did not return to hand");

    TESObjectWEAP* melee = dynamic_cast<TESObjectWEAP*>(TESForm::GetFormByNumericID(0x19171));
    RequireAttachment(melee && melee->GetWeaponType() != WEAPON_MARKSMAN_BOW, "Missing melee fixture");
    process.SetCurrentWeapon(new ItemChange(melee, 1), 0);
    process.SetBones(hand, 0);
    char name[32];
    sprintf(name, "Weapon (%08X)", melee->GetFormID());
    clone->SetName(name);
    const char* path = melee->GetModel();
    // Hold a second reference so the loader entry survives the detach.
    pModelLoader->LoadFile(path, true, NiBSLODNode::LOD_MULT_ACTORS, 1);
    pModelLoader->LoadFile(path, true, NiBSLODNode::LOD_MULT_ACTORS, 1);
    Model* model = pModelLoader->FindModel(path);
    RequireAttachment(model && model->GetRefCount() >= 2, "Missing model references");
    UInt16 count = model->GetRefCount();
    bool wasLoading = pSaveLoadGame->GetLoading();
    pSaveLoadGame->SetLoading(true);
    process.ForceWeaponDrawnSheathed(false, 0, 0, actor);
    process.ForceWeaponDrawnSheathed(false, 0, 0, actor);
    pSaveLoadGame->SetLoading(wasLoading);
    RequireAttachment(!clone->GetParent() && HasChild(hand, sibling) && pModelLoader->FindModel(path) == model &&
                          model->GetRefCount() == count - 1,
                      "Missing sheath removed sibling or miscounted model references");
    pModelLoader->ReleaseFile(path);
    HarnessLog("PASS: named bow and melee cleanup");
}

static void CheckBipedAttachments()
{
    static bool checked = false;
    static UInt32 actorID = 0;
    if (checked || !s_bHarnessInWorld)
        return;
    if (!actorID)
    {
        for (UInt32 i = 0; i < pDataHandler->GetCompiledFileCount(); ++i)
            if (TESFile* file = pDataHandler->GetCompiledFile(i))
                HarnessLog(file->GetFilename());
        TESNPC* base = dynamic_cast<TESNPC*>(TESForm::GetFormByNumericID(0x545D9)); // Tilmo
        RequireAttachment(base != 0, "Missing fixture NPC");
        NiPoint3 position = pPlayer->GetLocationOnReference();
        position.x += 72.0f;
        TESObjectREFR* ref = pDataHandler->CreateReferenceAtLocation(
            base, position, pPlayer->GetData()->Angle, pPlayer->GetParentCell(), pPlayer->GetWorldSpace(), 0);
        RequireAttachment(ref != 0, "Could not create fixture NPC");
        actorID = ref->GetFormID();
        HarnessLog("Created attachment fixture NPC");
        return;
    }
    Character* actor = dynamic_cast<Character*>(TESForm::GetFormByNumericID(actorID));
    RequireAttachment(actor != 0, "Fixture NPC disappeared");
    // The spawned NPC's skeleton and high process are initialized on subsequent frames.
    if (!actor->GetBiped() || !actor->Get3D() || actor->GetCurrentProccesType() != PROCESS_TYPE_HIGH)
        return;
    checked = true;
    BipedAnim* biped = actor->GetBiped();
    BaseProcess* process = actor->GetCurrentAIProcess();
    NiNode* hand = biped->GetParentBone(BIPED_BONE_TORCH);
    NiNode* back = biped->GetParentBone(BIPED_BONE_BACK_WEAPON);
    TESObjectLIGH* light = dynamic_cast<TESObjectLIGH*>(TESForm::GetFormByNumericID(0x2CF9F)); // Torch02
    TESObjectWEAP* bow = dynamic_cast<TESObjectWEAP*>(TESForm::GetFormByNumericID(0x25231)); // WeapIronBow
    RequireAttachment(hand && back && light && bow, "Missing standard bones or equipment");

    if (ItemChange* old = process->GetCurrentWeapon(true))
        actor->UnEquipObject(old->GetContainerObject(), 1, 0, false, true, false);
    process->SetWeaponDrawn(false);
    process->SetWantWeaponDrawn(false);
    // Stock the inventory without triggering the NPC's automatic best-weapon selection.
    actor->AddBoundObjectItem(bow, 0, 1);
    actor->AddBoundObjectItem(light, 0, 1);
    actor->EquipObject(light, 1, 0, true, false);
    process->Update3dModel(actor);
    NiNode* torch = biped->GetBipedTorchClone();
    RequireAttachment(torch && hand->GetAt(0) == torch, "Expected the equipped torch at hand child zero");

    // A pending clothing update defers attaching the newly equipped bow until the rebuild.
    process->Set3DUpdateFlag(true);
    // Queue the worn item directly so the save's menu state cannot request a drawn bow.
    actor->GetExtra()->GetContainerChanges()->AddWorn(bow, 1, actor, 0, false, false);
    BIPOBJECT* weapon = biped->GetBipObject(BO_WEAPON);
    RequireAttachment(process->IsCurrentWeaponBow() && !weapon->pPartClone, "Bow was not queued for the rebuild");
    RequireAttachment(process->GetCurrentTorch(true) && biped->GetBipedTorchClone() == torch && hand->GetAt(0) == torch,
                      "Torch must still be equipped when the rebuild starts");
    process->Update3dModel(actor);
    // The graph must own a clone before the test dereferences its non-owning slot pointer.
    RequireAttachment(weapon->pParent == bow && HasChild(back, weapon->pPartClone) &&
                          weapon->pPartClone->GetParent() == back,
                      "Rebuilt bow missing from BackWeapon");
    RequireAttachment(biped->GetBipedTorchClone() == torch && HasChild(hand, torch) && torch->GetParent() == hand,
                      "Rebuilt torch missing from Torch");
    // Draw the bow beside the torch, then simulate a missing sheath during load.
    process->ForceWeaponDrawnSheathed(true, biped, 0, actor);
    RequireAttachment(hand->GetAt(0) == torch && HasChild(hand, weapon->pPartClone),
                      "Expected the drawn bow and torch together on the hand");
    process->ForceWeaponDrawnSheathed(false, biped, 0, actor);
    RequireAttachment(HasChild(back, weapon->pPartClone) && HasChild(hand, torch) &&
                          weapon->pPartClone->GetTranslate().y == 26.726f,
                      "Normal sheathe missed bow beside torch");
    process->ForceWeaponDrawnSheathed(true, biped, 0, actor);
    {
        NiPointer<NiAVObject> keepTorch = hand->DetachChild(torch);
        RequireAttachment(!hand->GetAt(0) && HasChild(hand, weapon->pPartClone), "Expected a gap before the bow");
        process->ForceWeaponDrawnSheathed(false, biped, 0, actor);
        RequireAttachment(HasChild(back, weapon->pPartClone), "Sheathe missed bow after gap");
        hand->AttachChild(keepTorch, true);
    }
    process->ForceWeaponDrawnSheathed(true, biped, 0, actor);
    NiPointer<NiNode> scabbard = new NiNode(0);
    scabbard->SetName("Scb");
    back->AttachChild(scabbard, true);
    process->ForceWeaponDrawnSheathed(false, biped, 0, actor);
    RequireAttachment(HasChild(back, weapon->pPartClone), "Bow did not join scabbard");
    weapon->pPartClone->SetTranslate(NiPoint3::ZERO);
    process->ForceWeaponDrawnSheathed(false, biped, 0, actor);
    RequireAttachment(weapon->pPartClone->GetTranslate().y == 26.726f && scabbard->GetTranslate() == NiPoint3::ZERO,
                      "Already sheathed bow transformed scabbard");
    process->ForceWeaponDrawnSheathed(true, biped, 0, actor);
    RequireAttachment(HasChild(back, scabbard) && HasChild(hand, weapon->pPartClone), "Draw moved scabbard");
    back->DetachChild(scabbard);
    HarnessLog("PASS: normal sheathe, sparse hand and scabbard");
    MissingSheathProcess missingSheath;
    missingSheath.SetCurrentWeapon(new ItemChange(bow, 1), 0);
    bool wasLoading = pSaveLoadGame->GetLoading();
    pSaveLoadGame->SetLoading(true);
    missingSheath.ForceWeaponDrawnSheathed(false, biped, 0, actor);
    pSaveLoadGame->SetLoading(wasLoading);
    RequireAttachment(process->GetCurrentWeapon(true) && !weapon->pPartClone && biped->GetBipedTorchClone() == torch &&
                          HasChild(hand, torch),
                      "Missing sheath lost the worn bow or its neighboring torch");
    NiMatrix3 offset;
    offset.MakeXRotation(0.1164658219f);
    const NiPoint3 shift(0.0f, 26.726f, 0.0f);
    torch->SetTranslate(shift);
    process->ForceWeaponDrawnSheathed(true, biped, 0, actor);
    RequireAttachment(torch->GetTranslate() == shift, "Missing bow transformed torch");
    torch->SetRotate(offset);
    back->AttachChild(torch, true);
    actor->RemoveWeapon();
    RequireAttachment(HasChild(hand, torch) && torch->GetTranslate() == NiPoint3::ZERO &&
                          torch->GetRotate() == NiMatrix3::IDENTITY,
                      "Empty weapon slot failed to restore torch");
    process->Set3DUpdateFlag(true);
    process->Update3dModel(actor);
    RequireAttachment(weapon->pParent == bow && HasChild(back, weapon->pPartClone) &&
                          weapon->pPartClone->GetParent() == back,
                      "Worn bow did not return when its sheath became available");
    RequireAttachment(biped->GetBipedTorchClone() == torch && HasChild(hand, torch) && torch->GetParent() == hand,
                      "Torch lost while restoring the bow");
    // A rebuild discards the previous weapon before it restores the saved torch.
    // Remove only the pending visual slot so inventory can restore it next time.
    back->AttachChild(torch, true);
    torch->SetTranslate(shift);
    torch->SetRotate(offset);
    static_cast<TESNPC*>(actor->GetObjectReference())->InitParts(actor, biped);
    biped->RemoveBipedWeapon();
    biped->LoadBipedParts();
    RequireAttachment(!weapon->pPartClone && biped->GetBipedTorchClone() == torch && HasChild(hand, torch) &&
                          torch->GetTranslate() == NiPoint3::ZERO && torch->GetRotate() == NiMatrix3::IDENTITY,
                      "Discarding saved weapon lost or misplaced saved torch");
    process->Set3DUpdateFlag(true);
    process->Update3dModel(actor);
    RequireAttachment(HasChild(back, weapon->pPartClone) && HasChild(hand, torch), "Second rebuild lost attachment");
    HarnessLog("PASS: saved torch recovery during rebuild");
    NiAVObject* bowClone = weapon->pPartClone;
    // The no-biped attachment path uses a direct child named Bow. Exercise that cleanup
    // on the same hand and verify that unrelated children keep their scene membership.
    NiPointer<NiNode> namedBow = new NiNode(0);
    namedBow->SetName("Bow");
    hand->AttachChild(namedBow, true);
    NiPointer<NiNode> sibling = new NiNode(0);
    hand->AttachChild(sibling, true);
    NiNode* side = biped->GetParentBone(BIPED_BONE_SIDE_WEAPON);
    RequireAttachment(side != 0, "Missing side attachment");
    side->AttachChild(torch, true);
    torch->SetTranslate(shift);
    torch->SetRotate(offset);
    actor->UnEquipObject(bow, 1, 0, false, false, false);
    RequireAttachment(!process->GetCurrentWeapon(true) && !weapon->pParent && !weapon->pPartClone &&
                          !HasChild(back, bowClone),
                      "Bow still equipped or attached after unequip");
    RequireAttachment(biped->GetBipedTorchClone() == torch && HasChild(hand, torch) && torch->GetParent() == hand,
                      "Original torch lost during unequip");
    RequireAttachment(!namedBow->GetParent() && !HasChild(hand, namedBow) && HasChild(hand, sibling) &&
                          sibling->GetParent() == hand,
                      "Shared hand cleanup removed the wrong children");
    RequireAttachment(torch->GetTranslate() == NiPoint3::ZERO && torch->GetRotate() == NiMatrix3::IDENTITY,
                      "Torch kept sheath transform after unequip");
    HarnessLog("PASS: missing sheath and torch recovery");
    CheckNamedAttachments(actor, bow);
    HarnessLog("PASS: biped attachments");
}
