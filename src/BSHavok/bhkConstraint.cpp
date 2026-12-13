// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkConstraint.cpp).
#include "BSHavok/bhkAction.h"
#include "BSHavok/bhkBallAndSocketConstraint.h"
#include "BSHavok/bhkBreakableConstraint.h"
#include "BSHavok/bhkConstraint.h"
#include "BSHavok/bhkConstraintManager.h"
#include "BSHavok/bhkGenericConstraint.h"
#include "BSHavok/bhkHingeConstraint.h"
#include "BSHavok/bhkLimitedHingeConstraint.h"
#include "BSHavok/bhkMalleableConstraint.h"
#include "BSHavok/bhkPointToPathConstraint.h"
#include "BSHavok/bhkPoweredHingeConstraint.h"
#include "BSHavok/bhkPrismaticConstraint.h"
#include "BSHavok/bhkRagdollConstraint.h"
#include "BSHavok/bhkStiffSpringConstraint.h"
#include "BSHavok/bhkWheelConstraint.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkbase/error/hkError.h>
#include <hkbase/memory/hkMemory.h>
#include <hkbase/stream/hkOstream.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkdynamics/constraint/hkConstraintOwner.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <intrin.h>
#include <new.h>
#include "Port/PortLog.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <xmmintrin.h>
#include "BSHavok/bhkSerializable.h"
#include "Types.h"

// FUNCTION PC1.2.1 0x00539960 XB1.2.1 0x827D1C80 PC1.2 0x005399B0 PC1.1 0x0052E320 PC1.0 0x0052E8B0 XB1.0 ?.

// INIT PC1.2.1 0x00A12280 XB1.2.1 ? PC1.2 0x00A00400 PC1.1 0x009DD3B0 PC1.0 0x009CBD60 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7D50 XB1.2.1 0x82AEC494 PC1.2 0x00B9C750 PC1.1 0x00B62F48 PC1.0 0x00B492C8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkConstraint, bhkSerializable);

// GLOBAL PC1.2.1 0x00BA7D4C XB1.2.1 ? PC1.2 0x00B9C74C PC1.1 0x00B62F44 PC1.0 0x00B492C4 XB1.0 ?. Name src: OR PDB
UInt32 bhkConstraint::iCount;

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A0D20 XB1.2.1 0x827C04D8 PC1.2 0x006F9170 PC1.1 0x00732F00 PC1.0 0x007330D0 XB1.0 ?.
void hkConstraintCinfo::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    char pstr[32];
    if (pData)
        apStrings->Add(NiGetViewerString("Type", bhkConstraintManager::GetTypeName(static_cast<hkConstraintData*>(pData)->getType())));
    sprintf(pstr, "0x%8X", (UInt32)(uintptr_t)pEntityA);
    apStrings->Add(NiGetViewerString("hkEntityA", pstr));
    sprintf(pstr, "0x%8X", (UInt32)(uintptr_t)pEntityB);
    apStrings->Add(NiGetViewerString("hkEntityB", pstr));
    apStrings->Add(NiGetViewerString("ePriority", (int)ePriority));
}

// FUNCTION PC1.2.1 0x008A0250 XB1.2.1 0x827BF4F0 PC1.2 0x006F86A0 PC1.1 0x007324E0 PC1.0 0x007326B0 XB1.0 ?.
bhkConstraint::~bhkConstraint()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A0860 XB1.2.1 0x827BF6F8 PC1.2 0x006F8CB0 PC1.1 0x00732AA0 PC1.0 0x00732C70 XB1.0 ?.
void bhkConstraint::CopyMembers(bhkSerializable* pDest, NiCloningProcess& arCloneData)
{
    bool bcreated;
    hkSerializableCinfo* pBase = CreateCinfo(bcreated);
    hkConstraintCinfo* pinfo = static_cast<hkConstraintCinfo*>(pBase);
    if (static_cast<BSCloningProcess&>(arCloneData).Scale.x != 1.0f)
        pinfo->CloneData(0, arCloneData);
    bhkSerializable* pBodyA = pinfo->GetEntityA() ? (bhkSerializable*)pinfo->GetEntityA()->getUserData() : 0;
    bhkSerializable* pBodyB = pinfo->GetEntityB() ? (bhkSerializable*)pinfo->GetEntityB()->getUserData() : 0;
    pinfo->pEntityA = 0;
    pinfo->pEntityB = 0;
    if (pBodyA)
    {
        NiObject* pc;
        if (arCloneData.m_pkCloneMap->GetAt(pBodyA, pc))
            pinfo->pEntityA = pc ? static_cast<hkEntity*>(static_cast<bhkSerializable*>(pc)->GethkObject()) : 0;
        if (pBodyB)
        {
            NiObject* pCloneB = arCloneData.m_pkCloneMap->GetAt(pBodyB, pc) ? pc : pBodyB->CreateClone(arCloneData);
            pinfo->pEntityB = pCloneB ? static_cast<hkEntity*>(static_cast<bhkSerializable*>(pCloneB)->GethkObject()) : 0;
        }
    }
    bhkSerializable::CopyMembers(pDest, arCloneData);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008A0320 XB1.2.1 0x827BF9E0 PC1.2 0x006F8770 PC1.1 0x00732590 PC1.0 0x00732760 XB1.0 ?.
void bhkConstraint::LinkObject(NiStream& arStream)
{
    arStream.GetLinkCount();
    bhkEntity* penta = (bhkEntity*)arStream.GetObjectFromLinkID();
    bhkEntity* pentb = (bhkEntity*)arStream.GetObjectFromLinkID();
    bool bCreated;
    hkSerializableCinfo* pSerializable = CreateCinfo(bCreated);
    hkConstraintCinfo* pi = static_cast<hkConstraintCinfo*>(pSerializable);
    if (pi && penta)
    {
        pi->SetEntities(penta, pentb);
    }
    bhkSerializable::LinkObject(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008A0420 XB1.2.1 0x827BF540 PC1.2 0x006F8870 PC1.1 0x00732670 PC1.0 0x00732840 XB1.0 ?.
bool bhkConstraint::IsEqual(NiObject* apObject)
{
    bool bres = ((bhkAction*)this)->bhkAction::IsEqual(apObject);
    if (bres)
    {
        bhkConstraint* pOther = (bhkConstraint*)apObject;
        hkEntity* pEntityA = pOther->GethkEntityA();
        bres &= GethkEntityA() == pEntityA;
        hkEntity* pEntityB = pOther->GethkEntityB();
        bres &= GethkEntityB() == pEntityB;
    }
    return bres;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008A0490 XB1.2.1 0x827BFB60 PC1.2 0x006F88E0 PC1.1 0x007326D0 PC1.0 0x007328A0 XB1.0 ?.
void bhkConstraint::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkSerializable::GetViewerStrings(apStrings);
    bool bCreated;
    hkSerializableCinfo* pInfo = CreateCinfo(bCreated);
    if (pInfo)
    {
        hkConstraintCinfo* pi = static_cast<hkConstraintCinfo*>(pInfo);
        if (pi)
        {
            pi->GetViewerStrings(apStrings);
            KillCinfo(true);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A0530 XB1.2.1 0x827BFCC0 PC1.2 0x006F8980 PC1.1 0x00732770 PC1.0 0x00732940 XB1.0 ?.
hkEntity* bhkConstraint::GethkEntityA()
{
    hkConstraintInstance* pc = this ? static_cast<hkConstraintInstance*>(phkObject) : 0;
    hkEntity* pEntity = 0;
    if (pc)
        pEntity = pc->getEntityA();
    return pEntity;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A0550 XB1.2.1 0x827BFCE8 PC1.2 0x006F89A0 PC1.1 0x00732790 PC1.0 0x00732960 XB1.0 ?.
hkEntity* bhkConstraint::GethkEntityB()
{
    hkConstraintInstance* pc = this ? static_cast<hkConstraintInstance*>(phkObject) : 0;
    hkEntity* pEntity = 0;
    if (pc)
        pEntity = pc->getEntityB();
    return pEntity;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A05B0 XB1.2.1 0x827BFD90 PC1.2 0x006F8A00 PC1.1 0x007327F0 PC1.0 0x007329C0 XB1.0 ?.
void bhkConstraint::Link(bool abAttach)
{
    hkConstraintInstance* pc = **this;
    if (pc)
        pc->m_userData = (hkUlong)(abAttach ? this : 0);
    bhkSerializable::Link(abAttach);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A05E0 XB1.2.1 0x827BFDC0 PC1.2 0x006F8A30 PC1.1 0x00732820 PC1.0 0x007329F0 XB1.0 ?.
hkWorld* bhkConstraint::GethkWorld()
{
    hkWorld* pw = 0;
    hkConstraintInstance* pc = **this;
    if (pc && pc->getOwner())
    {
        hkEntity* pe = GethkEntityA();
        if (pe)
            pw = pe->getWorld();
    }
    return pw;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A06E0 XB1.2.1 0x827BFF20 PC1.2 0x006F8B30 PC1.1 0x00732900 PC1.0 0x00732AD0 XB1.0 ?.
bool bhkConstraint::Add(bhkWorld* apWorld)
{
    hkConstraintInstance* pc = this ? (hkConstraintInstance*)phkObject : 0;
    bool bResult = false;
    if (pc)
    {
        if (apWorld)
        {
            hkWorld* pcur = GethkWorld();
            if (pcur != apWorld->GethkWorld())
            {
                Remove();
                ProcessEntityB(apWorld, true);
                apWorld->Add(pc);
                bResult = true;
            }
        }
        else
            Remove();
    }
    return bResult;
}

// Bethesda's extension of the Havok constraint instance.
// Type location src: OR PDB.
// CLASS ahkConstraintInstance. Name src: OR PDB
class ahkConstraintInstance : public hkConstraintInstance
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setEntityA(hkEntity* apEntity)
    {
        if (apEntity)
            apEntity->addReference();
        if (m_entities[0])
            m_entities[0]->removeReference();
        m_entities[0] = apEntity;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void setEntityB(hkEntity* apEntity)
    {
        if (apEntity)
            apEntity->addReference();
        if (m_entities[1])
            m_entities[1]->removeReference();
        m_entities[1] = apEntity;
    }
};


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A07B0 XB1.2.1 0x827C0250 PC1.2 0x006F8C00 PC1.1 0x007329C0 PC1.0 0x00732B90 XB1.0 ?.
void hkConstraintCinfo::CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData)
{
    SetData(apData);
    apData->removeReference();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A0C30 XB1.2.1 0x827C0380 PC1.2 0x006F9080 PC1.1 0x00732E30 PC1.0 0x00733000 XB1.0 ?.
void hkConstraintCinfo::LoadBinary(NiStream& arStream)
{
    arStream.ReadMultipleLinkIDs();
    CreateData();
    NiStreamLoadBinary(arStream.Istr(), ePriority);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A0C80 XB1.2.1 0x827C03F8 PC1.2 0x006F90D0 PC1.1 0x00732E70 PC1.0 0x00733040 XB1.0 ?.
void hkConstraintCinfo::SaveBinary(NiStream& arStream)
{
    UInt32 ilinks = 2;
    NiStreamSaveBinary(arStream.Ostr(), ilinks);
    arStream.SaveLinkID(pEntityA ? (NiObject*)pEntityA->getUserData() : 0);
    arStream.SaveLinkID(pEntityB ? (NiObject*)pEntityB->getUserData() : 0);
    CreateData();
    NiStreamSaveBinary(arStream.Ostr(), ePriority);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A01F0 XB1.2.1 0x827BF4E0 PC1.2 0x006F8640 PC1.1 0x00732480 PC1.0 0x00732650 XB1.0 ?.
void hkConstraintCinfo::LoadOld(NiStream& arStream, oldhkConstraintCinfo* apInfo)
{
    CreateData();
}

#ifdef VIBLIVION
void bhkReadOldConstraintCinfo64(NiStream& arStream, void* apInfo, UInt32 auiSize, const DiskField* apFields, UInt32 auiCount)
{
    UInt8 aucImage[0xA0];
    if (auiSize > sizeof(aucImage))
        auiSize = sizeof(aucImage);
    arStream.Istr().BinaryRead(aucImage, auiSize, 0, 0);
    DiskToMem(apInfo, aucImage, auiSize, apFields, auiCount);
    PortLog("x64: old bhkConstraint in %s\n", arStream.GetFileName());
}
#endif

// Name src: inferred.
// FUNCTION PC1.2.1 0x008BED90 XB1.2.1 0x827D0A08 PC1.2 0x007170E0 PC1.1 0x007908B0 PC1.0 0x00790B40 XB1.0 ?.
void hkWrapperConstraintData::SetWrapped(hkConstraintData* apChild)
{
    if (apChild)
        apChild->addReference();
    if (m_pChild)
        m_pChild->removeReference();
    m_pChild = apChild;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A0200 XB1.2.1 0x827BF648 PC1.2 0x006F8650 PC1.1 0x00732490 PC1.0 0x00732660 XB1.0 ?.
void hkConstraintCinfo::SetData(hkConstraintData* apData)
{
    if (pData)
    {
        ((hkConstraintData*)pData)->m_userData = 0;
        ((hkConstraintData*)pData)->removeReference();
    }
    if (apData)
    {
        apData->addReference();
        apData->m_userData = (hkUlong)this;
    }
    pData = apData;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008A0940 XB1.2.1 0x827BF850 PC1.2 0x006F8D90 PC1.1 0x00732B70 PC1.0 0x00732D40 XB1.0 ?.
void bhkConstraint::LoadBinary(NiStream& arStream)
{
    if (arStream.m_BSStreamHeader.uiVersion < 6)
    {
        const char* pdude = arStream.m_BSStreamHeader.pAuthor;
        const char* pcFileName = arStream.GetFileName();
        if (!*pdude)
            pdude = "Please";
        {
            char assertBuf[0x200];
            hkOstream ostr(assertBuf, 0x200, true);
            ostr << "File " << pcFileName << " contains an old bhkConstraint! " << pdude << " re-export\n";
            hkError::getInstance().message(hkError::MESSAGE_WARNING, 0x234f2250, assertBuf, ".\\bhkConstraint.cpp", 0x133);
        }
        arStream.ReadMultipleLinkIDs();
    }
    bhkSerializable::LoadBinary(arStream);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A02C0 XB1.2.1 0x827BF948 PC1.2 0x006F8710 PC1.1 0x00732540 PC1.0 0x00732710 XB1.0 ?.
SInt32 bhkConstraint::LoadCInfo(NiStream& arStream)
{
    bool bCreated;
    hkSerializableCinfo* pBase = CreateCinfo(bCreated);
    hkConstraintCinfo* pi = static_cast<hkConstraintCinfo*>(pBase);
    if (arStream.m_BSStreamHeader.uiVersion < 6)
        pi->LoadOld(arStream, 0);
    else
        pi->LoadBinary(arStream);
    ((hkConstraintData*)pi->pData)->m_userData = 0;
    return QCinfoSize();
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008A03A0 XB1.2.1 0x827BFA80 PC1.2 0x006F87F0 PC1.1 0x00732600 PC1.0 0x007327D0 XB1.0 ?.
bool bhkConstraint::RegisterStreamables(NiStream& arStream)
{
    hkEntity* pEntity = GethkEntityB();
    bhkSerializable* pWrapper = pEntity ? (bhkSerializable*)pEntity->getUserData() : 0;
    if (pWrapper)
        pWrapper->RegisterStreamables(arStream);
    return bhkSerializable::RegisterStreamables(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008A03E0 XB1.2.1 0x827BFB00 PC1.2 0x006F8830 PC1.1 0x00732640 PC1.0 0x00732810 XB1.0 ?.
void bhkConstraint::SaveBinary(NiStream& arStream)
{
    bool bCreated;
    hkSerializableCinfo* pBase = CreateCinfo(bCreated);
    hkConstraintCinfo* pi = static_cast<hkConstraintCinfo*>(pBase);
    pi->SaveBinary(arStream);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A04D0 XB1.2.1 0x827BFBF0 PC1.2 0x006F8920 PC1.1 0x00732710 PC1.0 0x007328E0 XB1.0 ?.
void bhkConstraint::SetEntityA(hkEntity* apEntity)
{
    if (this)
    {
        ahkConstraintInstance* pc = (ahkConstraintInstance*)phkObject;
        if (pc)
            pc->setEntityA(apEntity);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A0500 XB1.2.1 0x827BFC58 PC1.2 0x006F8950 PC1.1 0x00732740 PC1.0 0x00732910 XB1.0 ?.
void bhkConstraint::SetEntityB(hkEntity* apEntity)
{
    if (this)
    {
        ahkConstraintInstance* pc = (ahkConstraintInstance*)phkObject;
        if (pc)
            pc->setEntityB((hkEntity*)apEntity);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A0570 XB1.2.1 0x827BFD10 PC1.2 0x006F89C0 PC1.1 0x007327B0 PC1.0 0x00732980 XB1.0 ?.
void bhkConstraint::SethkObject(hkReferencedObject* aphkObject)
{
    hkConstraintInstance* pc = this ? (hkConstraintInstance*)phkObject : 0;
    if (aphkObject != pc)
    {
        if (pc)
        {
            hkConstraintOwner* pco = pc->getOwner();
            if (pco)
                pco->removeConstraint(pc);
        }
        bhkRefObject::SethkObject(aphkObject);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A0610 XB1.2.1 0x827BFE40 PC1.2 0x006F8A60 PC1.1 0x00732850 PC1.0 0x00732A20 XB1.0 ?.
void bhkConstraint::Init(hkSerializableCinfo* apInfo)
{
    if (apInfo)
    {
        hkConstraintCinfo* pInfo = static_cast<hkConstraintCinfo*>(apInfo);
        if (pInfo)
        {
            hkConstraintInstance* po = new hkConstraintInstance(pInfo->GetEntityA(), pInfo->GetEntityB(),
                pInfo->pData, (hkConstraintInstance::ConstraintPriority)pInfo->ePriority, hkConstraintInstance::DO_ADD_REFERENCES);
            SethkObject(po);
            po->removeReference();
            PostInit(apInfo);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A0760 XB1.2.1 0x827BFFF0 PC1.2 0x006F8BB0 PC1.1 0x00732980 PC1.0 0x00732B50 XB1.0 ?.
bool bhkConstraint::Remove()
{
    bool bres = false;
    char* pHkWorld = (char*)GethkWorld();
    bhkWorld* pbw = pHkWorld ? ((ahkWorld*)pHkWorld)->GetbhkWorld() : 0;
    if (pbw)
    {
        bres = pbw->Remove((hkConstraintInstance*)phkObject);
        ProcessEntityB(pbw, false);
    }
    return bres;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A0A70 XB1.2.1 0x827C0068 PC1.2 0x006F8EC0 PC1.1 0x00732C90 PC1.0 0x00732E60 XB1.0 ?.
bool bhkConstraint::ProcessEntityB(bhkWorld* apWorld, bool abAdd)
{
    bool bResult = false;
    hkWorldObject* pEntityB = (hkWorldObject*)GethkEntityB();
    if (abAdd)
    {
        bhkWorldObject* pOwner = pEntityB ? (bhkWorldObject*)pEntityB->getUserData() : 0;
        if (pOwner)
        {
            if (!pOwner->IsAddedToWorld())
            {
                hkWorldObject* pEntityA = GethkEntityA();
                CFilter kFilter(pEntityB->getCollidable()->getCollisionFilterInfo());
                kFilter.SetGroup(pEntityA->getCollidable()->getCollisionFilterInfo() >> 16);
                pEntityB->getCollidable()->setCollisionFilterInfo(kFilter.iFilter);

            }
            if (!apWorld->IsBatchingAdds())
            {
                pOwner->Add(apWorld);
                if (!pOwner->GethkWorld())
                {
                    {
                        char acBuffer[0x200];
                        hkOstream kStream(acBuffer, 0x200, true);
                        kStream << "A Constraint is being added to the world before its target bodies have been added. Did an bad actor skeleton just switch from keyframed?\n";
                        hkError::getInstance().message(hkError::MESSAGE_WARNING, 0x234f24fc, acBuffer, ".\\bhkConstraint.cpp", 0x2B0);
                    }
                    pOwner->ForceAdd(apWorld);
                }
            }
        }
        else
        {
            bResult = true;
            SetEntityB(apWorld ? apWorld->GetFixedhkRigidBody() : 0);
        }
    }
    else if (pEntityB == (hkWorldObject*)(apWorld ? apWorld->GetFixedhkRigidBody() : 0))
        SetEntityB(0);
    return bResult;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0096DB50 XB1.2.1 ? PC1.2 F0x006CEDC0 PC1.1 - PC1.0 - XB1.0 ?.

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00539980 XB1.2.1 ? PC1.2 0x005399D0 PC1.1 0x0052E340 PC1.0 0x0052E8D0 XB1.0 ?.
bhkTransform& bhkTransform::operator=(const bhkTransform& arSrc)
{
    Rot.Col0.m_quad = arSrc.Rot.Col0.m_quad;
    Rot.Col1.m_quad = arSrc.Rot.Col1.m_quad;
    Rot.Col2.m_quad = arSrc.Rot.Col2.m_quad;
    Trans.m_quad = arSrc.Trans.m_quad;
    return *this;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A07E0 XB1.2.1 0x827C02B8 PC1.2 0x006F8C30 PC1.1 0x00732A30 PC1.0 0x00732C00 XB1.0 ?.
void bhkConstraint::GetCinfo(hkConstraintCinfo& arInfo)
{
    hkConstraintInstance* pc = this ? (hkConstraintInstance*)phkObject : 0;
    if (pc)
    {
        arInfo.SetData(pc->getData());
        arInfo.pEntityA = pc->getEntityA();
        arInfo.pEntityB = pc->getEntityB();
        arInfo.ePriority = pc->getPriority();
    }
    else
    {
        if (arInfo.pData)
        {
            ((hkConstraintData*)arInfo.pData)->m_userData = 0;
            ((hkConstraintData*)arInfo.pData)->removeReference();
        }
        arInfo.pData = 0;
        arInfo.SetEntities((hkEntity*)0, (hkEntity*)0);
    }
}
