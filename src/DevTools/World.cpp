// The channel's world commands (README "Live control"): move a reference or the player, freeze single actors in place,
// and read references as numbers, so a render check can set up a scene and keep it still.
// A freeze is the actor's own processing switch (bProcessMe, what `tai <actor>` flips): Actor::Process returns early
// and TESObjectCELL::RunAnimations skips the actor, so AI, movement and animation stop in the current pose. The game
// writes that switch into saves, so TESSaveLoadGame::SaveGame brackets the write with BeforeSave/AfterSave.
// The world hold (`freeze world`) is separate: BSTimer's hold stops every world clock (game time and the sun, weather,
// AI, physics, animation, particles, wind, shader time, FaceGen) and the renderer keeps its grain seed and volumetric
// jitter; actor freezes are untouched by it. A load releases it, and nothing of it is saved.
#include "DevTools/DevTools.h"
#include "DevTools/World.h"

#include "FpsUnlock.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkWorld.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/MobileObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/FaderManager.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/Menus/HUDInfoMenu.h"
#include "OBSE/Access.h"
#include "RHI/RHI.h"
#include "TESShared/BSTimer.h"
#include "TESShared/GridCell.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/TESModel.h"
#include "TESShared/TES.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESWorldSpace.h"

#include <algorithm>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <vector>

namespace devtools
{
namespace
{
const float kDeg = 57.29578f;

// What `freeze` holds: form IDs (an actor whose cell unloads is found again by ID) and each one's processing switch
// before the freeze.
struct Frozen
{
    UInt32 uiId;
    bool bWasProcessing;
};
std::vector<Frozen> s_kFrozen;
bool s_bSaving = false;
bool s_bWorldHeld = false;
uint64_t s_uiHeldFrame = 0;
TESForm* s_pHeldPlace = nullptr;  // the worldspace (or interior) the hold began in

TESForm* PlayerPlace()
{
    TESObjectCELL* pCell = pPlayer ? pPlayer->GetParentCell() : nullptr;
    if (!pCell)
        return nullptr;
    TESWorldSpace* pWorld = pCell->GetWorldSpace();
    return pWorld ? (TESForm*)pWorld : (TESForm*)pCell;
}

void WriteWorldHold(JsonWriter& w, bool abChanged)
{
    w.BeginObject().Member("target", "world").MemberBool("world_frozen", s_bWorldHeld).MemberBool("changed", abChanged);
    if (s_bWorldHeld)
        w.Member("frame", (unsigned long long)s_uiHeldFrame);
    else
        w.Member("frame", (unsigned long long)GetFrame());
    w.Member("frozen_actors", (int)s_kFrozen.size()).EndObject();
}

Frozen* FindFrozen(UInt32 auiId)
{
    for (Frozen& f : s_kFrozen)
        if (f.uiId == auiId)
            return &f;
    return nullptr;
}

Actor* ActorById(UInt32 auiId)
{
    TESForm* p = TESForm::GetFormByNumericID(auiId);
    return p ? dynamic_cast<Actor*>(p) : nullptr;
}

std::string RefLabel(TESObjectREFR* apRef)
{
    TESBoundObject* pBase = apRef->GetObjectReference();
    const char* pName = pBase ? TESFullName::GetFullName((TESForm*)pBase) : nullptr;
    return pName && *pName ? std::string(pName) : FormName(pBase ? (TESForm*)pBase : (TESForm*)apRef);
}

float RefHeading(TESObjectREFR* apRef) { return WrapDegrees(apRef->GetAngleOnReference().z * kDeg); }

// The place a reference is in: worldspace editor ID and cell grid, or the interior's editor ID.
void WritePlace(JsonWriter& w, TESObjectREFR* apRef)
{
    TESObjectCELL* pCell = apRef->GetParentCell();
    TESWorldSpace* pWorld = pCell ? pCell->GetWorldSpace() : nullptr;
    w.MemberBool("interior", pCell && !pWorld);
    w.Member("worldspace", pWorld ? FormName(pWorld) : std::string());
    if (pWorld)
    {
        NiPoint3 k = apRef->GetLocationOnReference();
        char ac[32];
        snprintf(ac, sizeof(ac), "%d,%d", (int)floorf(k.x / 4096.0f), (int)floorf(k.y / 4096.0f));
        w.Member("cell", ac);
    }
    else
        w.Member("cell", pCell ? FormName(pCell) : std::string());
}

// The fields `ref` gives, also each entry of `refs` and the end of `move`, `freeze` and `unfreeze`.
void WriteRefFields(JsonWriter& w, TESObjectREFR* apRef)
{
    TESBoundObject* pBase = apRef->GetObjectReference();
    const char* pName = pBase ? TESFullName::GetFullName((TESForm*)pBase) : nullptr;
    w.Member("ref", Hex(apRef->GetFormID())).Member("editor_id", FormName(apRef));
    w.Key("base").BeginObject().Member("id", pBase ? Hex(pBase->GetFormID()) : std::string());
    w.Member("editor_id", pBase ? FormName(pBase) : std::string()).EndObject();
    w.Member("name", pName ? pName : "");
    NiPoint3 k = apRef->GetLocationOnReference();
    w.Member("x", k.x).Member("y", k.y).Member("z", k.z).Member("heading", RefHeading(apRef));
    WritePlace(w, apRef);
    w.MemberBool("disabled", apRef->GetDisabled());
    w.MemberBool("actor", apRef->IsActor());
    // Scene fields (add-caster-inspector): the model, the world bound of the 3D, the reference's "visible when
    // distant" flag (its LOD stands in for it beyond the loaded cells) and where the 3D hangs in the scene.
    TESModel* pModel = pBase && pModelLoader ? pModelLoader->GetModelForBoundObject(pBase, apRef) : nullptr;
    const char* pPath = pModel ? pModel->GetModel() : nullptr;
    w.Member("model", pPath ? pPath : "");
    w.MemberBool("vwd", (apRef->GetFormFlags() >> 15) & 1);
    if (NiAVObject* p3D = apRef->Get3D())
    {
        const NiBound& b = p3D->GetWorldBound();
        w.Key("bound").BeginObject().Member("x", b.m_kCenter.x).Member("y", b.m_kCenter.y);
        w.Member("z", b.m_kCenter.z).Member("radius", b.m_fRadius).EndObject();
        // Where it hangs: the node names from below the scene root down (two levels), and its own parent's.
        std::vector<NiAVObject*> kChain;
        for (NiAVObject* p = p3D->GetParent(); p && p->GetParent(); p = p->GetParent())
            kChain.push_back(p);
        std::string kRoot;
        for (int i = (int)kChain.size() - 1, n = 0; i >= 0 && n < 2; i--, n++)
        {
            const char* pName = kChain[i]->GetName();
            kRoot += std::string(kRoot.empty() ? "" : " / ") + (pName && *pName ? pName : "(unnamed)");
        }
        const char* pParent = p3D->GetParent() ? p3D->GetParent()->GetName() : nullptr;
        w.Member("root", kRoot).Member("parent", pParent ? pParent : "");
        w.MemberBool("hidden", p3D->GetAppCulled());
    }
    if (apRef->IsActor())
    {
        w.MemberBool("processing", ((Actor*)apRef)->bProcessMe);
        w.MemberBool("frozen", FindFrozen(apRef->GetFormID()) != nullptr);
    }
}

// The head bone's world position (it moves with animation), when the reference has a skeleton; creatures without a
// head bone (mud crabs) give the first spine or pelvis bone they have. apBone gets the bone's name.
bool HeadPosition(TESObjectREFR* apRef, NiPoint3& arPos, const char*& arBone)
{
    NiNode* p3D = (NiNode*)apRef->Get3D();
    if (!p3D)
        return false;
    for (const char* pName :
         {"Bip01 Head", "Bip01 Neck", "Bip01 Spine2", "Bip01 Spine1", "Bip01 Spine", "Bip01 Pelvis"})
        if (NiAVObject* pBone = p3D->GetObjectByName(pName))
        {
            arPos = pBone->GetWorldTranslate();
            arBone = pName;
            return true;
        }
    return false;
}

// The camera's centre ray onto the first surface it hits that is not apSkip or the player (10000 units).
bool CrosshairHit(TESObjectREFR* apSkip, NiPoint3& arHit)
{
    CameraInfo k = GetCameraInfo();
    float fH = k.fHeading / kDeg, fP = k.fPitch / kDeg;
    NiPoint3 kDir(sinf(fH) * cosf(fP), cosf(fH) * cosf(fP), -sinf(fP));
    NiPoint3 kFrom = k.kPos;
    for (int i = 0; i < 8; i++)
    {
        NiPoint3 kTo(kFrom.x + kDir.x * 10000.0f, kFrom.y + kDir.y * 10000.0f, kFrom.z + kDir.z * 10000.0f);
        bhkPickData pd;
        CFilter kFilter = pPlayer->GetCollisionFilter();
        pd.m_filterInfo = (kFilter.iFilter & 0xFFFF001A) | 0x1A;  // as the game's line-of-sight pick
        pd.SetFrom(kFrom);
        pd.SetTo(kTo);
        NiAVObject* pHit = tes->Pick(pd);
        if (!pd.hasHit())
            return false;
        NiPoint3 kAt;
        pd.CalcHitPoint(kAt);
        TESObjectREFR* pRef = pHit ? TESObjectREFR::FindReferenceFor3D(pHit) : nullptr;
        if (pRef != apSkip && pRef != (TESObjectREFR*)pPlayer)
        {
            arHit = kAt;
            return true;
        }
        kFrom = NiPoint3(kAt.x + kDir.x * 2.0f, kAt.y + kDir.y * 2.0f, kAt.z + kDir.z * 2.0f);  // past it
    }
    return false;
}

// Puts a non-player reference at a position (and heading) in the player's worldspace or interior, as SetPos and
// SetAngle do, and into the cell there when that is another one.
void PlaceRef(TESObjectREFR* apRef, const NiPoint3& akPos, bool abHeading, float afHeadingDeg)
{
    TESObjectCELL* pOld = apRef->GetParentCell();
    apRef->SetLocationOnReference(akPos);
    if (abHeading)
        apRef->SetAngleOnReferenceZ(afHeadingDeg / kDeg);
    if (MobileObject* pMobile = dynamic_cast<MobileObject*>(apRef))
        if (bhkCharacterController* pController = pMobile->GetCharController())
            if (pController->getState() != 4)
                pController->SetPosition(akPos);
    if (NiNode* p3D = (NiNode*)apRef->Get3D())
    {
        p3D->SetTranslate(akPos);
        if (abHeading)
            p3D->SetRotate(apRef->GetOrientation());
        bhkNiCollisionObject::ResetSim(p3D, 1);
        p3D->Update(0.0f, false);
    }
    TESObjectCELL* pHere = pPlayer->GetParentCell();
    TESWorldSpace* pWorld = pHere->GetWorldSpace();
    TESObjectCELL* pTarget =
        pWorld ? pWorld->GetCellFromCellCoord((int)floorf(akPos.x / 4096.0f), (int)floorf(akPos.y / 4096.0f)) : pHere;
    if (pTarget && pTarget != pOld)
        TESObjectREFR::MoveRefToNewSpace(apRef, pWorld ? nullptr : pHere, pWorld);
}

void PlacePlayer(const NiPoint3& akPos, bool abHeading, float afHeadingDeg)
{
    char ac[96];
    snprintf(ac, sizeof(ac), "player.setpos x %.1f", akPos.x);
    FpsUnlock::RunCommand(ac);
    snprintf(ac, sizeof(ac), "player.setpos y %.1f", akPos.y);
    FpsUnlock::RunCommand(ac);
    snprintf(ac, sizeof(ac), "player.setpos z %.1f", akPos.z);
    FpsUnlock::RunCommand(ac);
    if (abHeading)
    {
        snprintf(ac, sizeof(ac), "player.setangle z %.2f", afHeadingDeg);
        FpsUnlock::RunCommand(ac);
    }
}

// Freezes or releases one actor; false with the reason when it cannot be.
bool SetFrozen(Actor* apActor, bool abFreeze)
{
    Frozen* f = FindFrozen(apActor->GetFormID());
    if (abFreeze)
    {
        if (!f)
            s_kFrozen.push_back({apActor->GetFormID(), apActor->bProcessMe});
        apActor->bProcessMe = false;
        return true;
    }
    if (!f)
        return false;
    apActor->bProcessMe = f->bWasProcessing;
    s_kFrozen.erase(s_kFrozen.begin() + (f - s_kFrozen.data()));
    return true;
}

TESObjectREFR* RefArg(Command& c, const char* apKey = "ref")
{
    std::string kError, kCode;
    TESObjectREFR* p = ResolveRef(c.Arg(apKey), kError, kCode);
    if (!p)
        c.Fail(kError, kCode.c_str());
    return p;
}
}  // namespace

TESObjectREFR* ResolveRef(const std::string& akRef, std::string& arError, std::string& arCode)
{
    TESObjectREFR* pRef = nullptr;
    std::string kName = akRef;
    if (akRef.empty())
    {
        arError = "needs a reference: a form ID in hex, player or crosshair", arCode = "args";
        return nullptr;
    }
    if (akRef == "player")
        pRef = pPlayer;
    else if (akRef == "crosshair")
    {
        if (pPlayer->IsFlyCam())
        {
            arError = "nothing under the crosshair in the free camera (use refs, or pick for the reference at a pixel)";
            arCode = "state";
            return nullptr;
        }
        HUDInfoMenu* pHud = HUDInfoMenu::pInstance;
        pRef = pHud ? PRIV(pHud, HUDInfoMenu_pLastObject) : nullptr;
        if (!pRef)
        {
            arError = "nothing under the crosshair", arCode = "state";
            return nullptr;
        }
    }
    else
    {
        char* pEnd = nullptr;
        UInt32 uiId = (UInt32)strtoul(akRef.c_str(), &pEnd, 16);
        if (*pEnd)
        {
            arError = "not a form ID in hex, player or crosshair: " + akRef, arCode = "args";
            return nullptr;
        }
        TESForm* pForm = TESForm::GetFormByNumericID(uiId);
        pRef = pForm ? dynamic_cast<TESObjectREFR*>(pForm) : nullptr;
        if (!pRef)
        {
            arError = pForm ? Hex(uiId) + " is not a reference" : "no form " + Hex(uiId);
            arCode = "unknown";
            return nullptr;
        }
        kName = Hex(uiId);
    }
    if (!pRef->Get3D() || !pRef->GetParentCell())
    {
        arError = "reference " + kName + " is not in a loaded cell", arCode = "state";
        return nullptr;
    }
    return pRef;
}

// ---- ref and refs ---------------------------------------------------------------------------------------------------
CommandStatus CmdRef(Command& c)
{
    if (!InWorld())
        return c.Fail("not in the world", "state");
    TESObjectREFR* pRef = RefArg(c);
    if (!pRef)
        return CMD_FAILED;
    JsonWriter& w = c.kResult;
    w.BeginObject();
    WriteRefFields(w, pRef);
    NiPoint3 kHead;
    const char* pBone = nullptr;
    if (HeadPosition(pRef, kHead, pBone))
    {
        w.Key("head").BeginObject().Member("x", kHead.x).Member("y", kHead.y).Member("z", kHead.z);
        w.Member("bone", pBone).EndObject();
    }
    w.EndObject();
    NiPoint3 k = pRef->GetLocationOnReference();
    char ac[160];
    snprintf(ac, sizeof(ac), "ref %s %s %.0f %.0f %.0f", Hex(pRef->GetFormID()).c_str(), RefLabel(pRef).c_str(), k.x,
             k.y, k.z);
    c.kStatus = ac;
    return CMD_DONE;
}

CommandStatus CmdRefs(Command& c)
{
    if (!InWorld())
        return c.Fail("not in the world", "state");
    float fRadius = (float)c.Num("radius", 2000.0);
    bool bAll = c.Arg("all") == "1";
    // --model TEXT: only references whose model path contains it (any case), e.g. "wall".
    std::string kModel = c.Arg("model");
    for (char& ch : kModel)
        ch = (char)tolower((unsigned char)ch);
    NiPoint3 kCam = GetCameraInfo().kPos;
    std::vector<TESObjectCELL*> kCells;
    if (TESObjectCELL* pInterior = tes->GetInterior())
        kCells.push_back(pInterior);
    else if (GridCellArray* pGrid = tes->GetGridCellA())
        for (UInt32 x = 0; x < pGrid->GetDimension(); x++)
            for (UInt32 y = 0; y < pGrid->GetDimension(); y++)
                if (GridCell* g = pGrid->Get(x, y))
                    if (g->pCell)
                        kCells.push_back(g->pCell);
    std::vector<std::pair<float, TESObjectREFR*>> kHits;
    for (TESObjectCELL* pCell : kCells)
    {
        // No cell lock (TESObjectCELL keeps it protected): this runs on the main thread at the frame's safe point,
        // where the game itself adds and removes references.
        for (BSSimpleList<TESObjectREFR*>* p = pCell->GetRefList(); p; p = p->m_pkNext)
        {
            TESObjectREFR* pRef = p->m_item;
            if (!pRef || pRef == (TESObjectREFR*)pPlayer || pRef->GetDisabled() || pRef->GetDeleted() ||
                !pRef->Get3D() || (!bAll && !pRef->IsActor()))
                continue;
            NiPoint3 k = pRef->GetLocationOnReference();
            float dx = k.x - kCam.x, dy = k.y - kCam.y, dz = k.z - kCam.z;
            float fDist = sqrtf(dx * dx + dy * dy + dz * dz);
            if (fDist > fRadius)
                continue;
            if (!kModel.empty())
            {
                TESBoundObject* pBase = pRef->GetObjectReference();
                TESModel* pM = pBase && pModelLoader ? pModelLoader->GetModelForBoundObject(pBase, pRef) : nullptr;
                std::string kPath = pM && pM->GetModel() ? pM->GetModel() : "";
                for (char& ch : kPath)
                    ch = (char)tolower((unsigned char)ch);
                if (kPath.find(kModel) == std::string::npos)
                    continue;
            }
            kHits.push_back(std::make_pair(fDist, pRef));
        }
    }
    std::sort(kHits.begin(), kHits.end(),
              [](const std::pair<float, TESObjectREFR*>& a, const std::pair<float, TESObjectREFR*>& b) {
                  return a.first < b.first;
              });
    size_t uiShown = kHits.size() > 100 ? 100 : kHits.size();
    JsonWriter& w = c.kResult;
    w.BeginObject().Member("radius", fRadius).MemberBool("all", bAll).Key("refs").BeginArray();
    for (size_t i = 0; i < uiShown; i++)
    {
        w.BeginObject();
        WriteRefFields(w, kHits[i].second);
        w.Member("distance", kHits[i].first).EndObject();
    }
    w.EndArray().Member("count", (int)kHits.size()).Member("skipped", (int)(kHits.size() - uiShown)).EndObject();
    char ac[160];
    snprintf(ac, sizeof(ac), "refs: %d within %.0f%s", (int)kHits.size(), fRadius,
             kHits.empty() ? "" : (", nearest " + RefLabel(kHits[0].second)).c_str());
    c.kStatus = ac;
    return CMD_DONE;
}

// ---- move -----------------------------------------------------------------------------------------------------------
CommandStatus CmdMove(Command& c)
{
    if (!InWorld())
        return c.Fail("not in the world", "state");
    TESObjectREFR* pRef = RefArg(c);
    if (!pRef)
        return CMD_FAILED;
    std::string kTo = c.Arg("to");
    NiPoint3 kPos;
    bool bHeading = false;
    float fHeading = 0.0f;
    std::string kWhat;
    if (kTo.empty())
    {
        for (const char* k : {"x", "y", "z"})
            if (!c.Has(k))
                return c.Fail("move needs x y z [heading], or to player|mark|crosshair", "args");
        kPos = NiPoint3((float)c.Num("x", 0), (float)c.Num("y", 0), (float)c.Num("z", 0));
        bHeading = c.Has("heading"), fHeading = (float)c.Num("heading", 0);
        kWhat = "coordinates";
    }
    else if (kTo == "player")
    {
        if (pRef == (TESObjectREFR*)pPlayer)
            return c.Fail("the player is already at the player", "args");
        kPos = pPlayer->GetLocationOnReference();
        bHeading = true, fHeading = RefHeading(pPlayer);
        kWhat = "player";
    }
    else if (kTo == "mark")
    {
        Mark m;
        std::string kError;
        if (!FindMark(c.Arg("mark"), m, kError))
            return c.Fail(kError, "unknown");
        if (!MarkIsHere(m))
            return c.Fail("mark " + m.kName + " is in " + m.kKind + " " + m.kPlace +
                              ", not where the player is (go there with vibctl mark first)",
                          "state");
        kPos = NiPoint3(m.x, m.y, m.z);
        bHeading = true, fHeading = m.fHeading;
        kWhat = "mark " + m.kName;
    }
    else if (kTo == "crosshair")
    {
        if (!CrosshairHit(pRef, kPos))
            return c.Fail("the camera's centre ray hits nothing within 10000 units", "state");
        NiPoint3 kCam = GetCameraInfo().kPos;
        bHeading = true, fHeading = WrapDegrees(atan2f(kCam.x - kPos.x, kCam.y - kPos.y) * kDeg);
        kWhat = "crosshair";
    }
    else
        return c.Fail("move --to player|mark NAME|crosshair", "args");
    if (pRef == (TESObjectREFR*)pPlayer)
        PlacePlayer(kPos, bHeading, fHeading);
    else
        PlaceRef(pRef, kPos, bHeading, fHeading);
    JsonWriter& w = c.kResult;
    w.BeginObject().Member("to", kWhat);
    w.Key("target").BeginObject().Member("x", kPos.x).Member("y", kPos.y).Member("z", kPos.z);
    if (bHeading)
        w.Member("heading", fHeading);
    w.EndObject();
    WriteRefFields(w, pRef);
    if (pRef->IsActor() && pRef != (TESObjectREFR*)pPlayer && !FindFrozen(pRef->GetFormID()))
        w.Member("note", "not frozen: its AI may walk it away (vibctl freeze)");
    w.EndObject();
    char ac[160];
    snprintf(ac, sizeof(ac), "move %s to %s (%.0f %.0f %.0f)", RefLabel(pRef).c_str(), kWhat.c_str(), kPos.x, kPos.y,
             kPos.z);
    c.kStatus = ac;
    return CMD_DONE;
}

// ---- freeze and unfreeze -------------------------------------------------------------------------------------------
namespace
{
// A load still finishing: its loading menu, or the fade from black that closes it. The fade runs on the game timer,
// so a world hold taken now would keep the loading screen up until unfreeze world.
bool LoadFinishing()
{
    return !InWorld() || Tile::GetMenuByClass(Interface::eLoadingMenu) ||
           (pFaderManager && pFaderManager->IsFaderActive(FADER_TO_BLACK));
}

CommandStatus FreezeWorld(Command& c)
{
    bool bChanged = !s_bWorldHeld;
    SetWorldHold(true, "vibctl freeze world");
    WriteWorldHold(c.kResult, bChanged);
    c.kStatus = "world frozen";
    return CMD_DONE;
}
}  // namespace

CommandStatus CmdFreeze(Command& c)
{
    std::string kArg = c.Arg("ref");
    if (kArg == "on" || kArg == "off")
        return c.Fail("freeze world holds the whole world; freeze REF one actor", "args");
    if (!InWorld())
        return c.Fail("not in the world", "state");
    if (kArg == "world")
    {
        if (!LoadFinishing())
            return FreezeWorld(c);
        // Right after a load or a move to another place: hold once the loading screen and its fade are done.
        c.kPoll = [](Command& c) {
            if (LoadFinishing())
                return Now() - c.fStarted > 30.0 ? c.Fail("freeze world: the load did not finish in 30 s", "timeout")
                                                 : CMD_PENDING;
            return FreezeWorld(c);
        };
        return CMD_PENDING;
    }
    TESObjectREFR* pRef = RefArg(c);
    if (!pRef)
        return CMD_FAILED;
    if (pRef == (TESObjectREFR*)pPlayer)
        return c.Fail("the player cannot be frozen", "args");
    Actor* pActor = pRef->IsActor() ? (Actor*)pRef : nullptr;
    if (!pActor)
        return c.Fail(Hex(pRef->GetFormID()) + " " + RefLabel(pRef) + " is not an actor", "args");
    SetFrozen(pActor, true);
    JsonWriter& w = c.kResult;
    w.BeginObject();
    WriteRefFields(w, pRef);
    w.Member("frozen_count", (int)s_kFrozen.size()).EndObject();
    c.kStatus = "freeze " + Hex(pRef->GetFormID()) + " " + RefLabel(pRef);
    return CMD_DONE;
}

CommandStatus CmdUnfreeze(Command& c)
{
    std::string kArg = c.Arg("ref");
    JsonWriter& w = c.kResult;
    if (kArg == "world")
    {
        bool bChanged = s_bWorldHeld;
        SetWorldHold(false, "vibctl unfreeze world");
        WriteWorldHold(w, bChanged);
        c.kStatus = "world released";
        return CMD_DONE;
    }
    if (kArg == "all")  // the actors only: the world hold stays
    {
        std::vector<Frozen> kAll = s_kFrozen;
        w.BeginObject().Key("released").BeginArray();
        for (const Frozen& f : kAll)
        {
            Actor* pActor = ActorById(f.uiId);
            if (pActor)
                SetFrozen(pActor, false);
            w.BeginObject().Member("ref", Hex(f.uiId));
            w.Member("name", pActor ? RefLabel(pActor) : std::string()).EndObject();
        }
        s_kFrozen.clear();
        w.EndArray().Member("count", (int)kAll.size()).EndObject();
        char ac[64];
        snprintf(ac, sizeof(ac), "unfreeze all: %d released", (int)kAll.size());
        c.kStatus = ac;
        return CMD_DONE;
    }
    if (!InWorld())
        return c.Fail("not in the world", "state");
    TESObjectREFR* pRef = RefArg(c);
    if (!pRef)
        return CMD_FAILED;
    Actor* pActor = pRef->IsActor() ? (Actor*)pRef : nullptr;
    if (!pActor || !SetFrozen(pActor, false))
        return c.Fail(Hex(pRef->GetFormID()) + " " + RefLabel(pRef) + " is not frozen by vibctl", "state");
    w.BeginObject().Key("released").BeginArray();
    w.BeginObject().Member("ref", Hex(pRef->GetFormID())).Member("name", RefLabel(pRef)).EndObject();
    w.EndArray();
    WriteRefFields(w, pRef);
    w.EndObject();
    c.kStatus = "unfreeze " + Hex(pRef->GetFormID()) + " " + RefLabel(pRef);
    return CMD_DONE;
}

void SetWorldHold(bool abHold, const char* apWhy)
{
    if (abHold == s_bWorldHeld)
        return;
    s_bWorldHeld = abHold;
    appTimer.SetHold(abHold);
    if (rhi::g_pActiveDevice)
        rhi::g_pActiveDevice->SetWorldFrozen(abHold);
    if (abHold)
    {
        s_uiHeldFrame = GetFrame();
        s_pHeldPlace = PlayerPlace();
        Event(EV_LOAD, "world frozen (%s)", apWhy);
    }
    else
        Event(EV_LOAD, "world released after %llu frames (%s)", (unsigned long long)(GetFrame() - s_uiHeldFrame),
              apWhy);
}

bool WorldHeld() { return s_bWorldHeld; }
uint64_t WorldHeldFrame() { return s_uiHeldFrame; }

void WorldFrame(bool abLoading)
{
    if (!s_bWorldHeld)
        return;
    if (abLoading)
        SetWorldHold(false, "a load started");
    else if (InWorld() && PlayerPlace() != s_pHeldPlace)
        SetWorldHold(false, "the player went to another worldspace or interior");
}

int ReleaseAllFrozen()
{
    int n = 0;
    for (const Frozen& f : s_kFrozen)
        if (Actor* pActor = ActorById(f.uiId))
        {
            pActor->bProcessMe = f.bWasProcessing;
            n++;
        }
    s_kFrozen.clear();
    return n;
}

// The save guard (DevTools.h): the save holds each frozen actor's processing as it was before the freeze; the
// running game keeps them frozen.
void BeforeSave()
{
    s_bSaving = true;
    for (const Frozen& f : s_kFrozen)
        if (Actor* pActor = ActorById(f.uiId))
            pActor->bProcessMe = f.bWasProcessing;
}

void AfterSave()
{
    if (!s_bSaving)
        return;
    s_bSaving = false;
    for (const Frozen& f : s_kFrozen)
        if (Actor* pActor = ActorById(f.uiId))
            pActor->bProcessMe = false;
}
}  // namespace devtools
