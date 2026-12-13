// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkBreakableConstraint.cpp).
#include "BSHavok/bhkBreakableConstraint.h"
#include "BSHavok/bhkConstraintManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <math.h>

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkBreakableConstraintCinfo::SetThreshold(float afValue)
{
    if (pData) GetBreakableData()->m_solverResultLimit = afValue;
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkBreakableConstraintCinfo::SetRemoveWhenBroken(bool abTF)
{
    if (pData) GetBreakableData()->m_removeWhenBroken = abTF;
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float hkBreakableConstraintCinfo::GetThreshold()
{
    return pData ? GetBreakableData()->m_solverResultLimit : 0.0f;
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool hkBreakableConstraintCinfo::GetRemoveWhenBroken()
{
    return pData ? GetBreakableData()->getRemoveWhenBroken() : hkBool(false);
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool hkBreakableConstraintCinfo::GetIsBroken()
{
    return pData ? GetBreakableData()->getIsBroken() : hkBool(false);
}



// INIT PC1.2.1 0x00A127E0 XB1.2.1 ? PC1.2 0x00A00960 PC1.1 0x009E4460 PC1.0 0x009D2E30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA8098 XB1.2.1 ? PC1.2 0x00B9CA98 PC1.1 0x00B656C4 PC1.0 0x00B4BA4C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkBreakableConstraint, bhkConstraint);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008BF6C0 XB1.2.1 0x827D1470 PC1.2 0x007179E0 PC1.1 0x00790A70 PC1.0 0x00790D00 XB1.0 ?.
NiObject* bhkBreakableConstraint::CreateObject()
{
    return new bhkBreakableConstraint;
}

// FUNCTION PC1.2.1 0x008BF860 XB1.2.1 ? PC1.2 0x00717BB0 PC1.1 0x00790C00 PC1.0 0x00790E90 XB1.0 ?.

// GLOBAL PC1.2.1 0x00BA8094 XB1.2.1 ? PC1.2 0x00B9CA94 PC1.1 0x00B656C0 PC1.0 0x00B4BA48 XB1.0 ?. Name src: OR PDB
UInt32 bhkBreakableConstraint::iCount;

// FUNCTION PC1.2.1 0x008BF650 XB1.2.1 ? PC1.2 0x00717970 PC1.1 0x00790A10 PC1.0 0x00790CA0 XB1.0 ?.
bhkBreakableConstraint::~bhkBreakableConstraint()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BF750 XB1.2.1 0x827D14B8 PC1.2 0x00717A70 PC1.1 0x00790AF0 PC1.0 0x00790D80 XB1.0 ?.
NiObject* bhkBreakableConstraint::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkBreakableConstraint* pobj = new bhkBreakableConstraint;
    bhkConstraint::CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Old (pre-versioned) layout of the breakable constraint cinfo.
// Type location src: inferred.
struct oldhkBreakableConstraintCinfo : public oldhkConstraintCinfo
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    oldhkBreakableConstraintCinfo() {}  // 1.2 change: the read buffer was left uninitialised.
#else
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
    oldhkBreakableConstraintCinfo() : m_isBroken(false), m_removeWhenBroken(false), pad18(0), pad1C(0)
    {
        m_solverResultLimit = 100.0f;
    }
#endif
    hkBool m_isBroken;                  // 0C. Name src: OR PDB
    UInt8 pad0D;                        // 0D. Name src: inferred
    UInt16 pad0E;                       // 0E. Name src: inferred
    float m_solverResultLimit;                 // 10. Name src: inferred
    hkBool m_removeWhenBroken;          // 14. Name src: OR PDB
    UInt8 pad15;                        // 15. Name src: inferred
    UInt16 pad16;                       // 16. Name src: inferred
    UInt32 pad18;                       // 18. Name src: inferred
    UInt32 pad1C;                       // 1C. Name src: inferred
};

#ifdef VIBLIVION
static const DiskField kOldCinfo64[] = {
    VIBLIVION_OLD_CONSTRAINT_HEAD(oldhkBreakableConstraintCinfo),
    VIBLIVION_DISK_FIELD(oldhkBreakableConstraintCinfo, m_isBroken, 0xC),
    VIBLIVION_DISK_FIELD(oldhkBreakableConstraintCinfo, m_solverResultLimit, 0x10),
    VIBLIVION_DISK_FIELD(oldhkBreakableConstraintCinfo, m_removeWhenBroken, 0x14),
};
#endif

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BF530 XB1.2.1 0x827D12A0 PC1.2 0x00717800 PC1.1 0x007908F0 PC1.0 0x00790B80 XB1.0 ?.
void hkBreakableConstraintCinfo::CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData)
{
    ahkBreakableConstraintData* pd = (ahkBreakableConstraintData*)pData;
    ahkBreakableConstraintData* pnd = (ahkBreakableConstraintData*)apData;
    if (!pnd)
        pnd = new ahkBreakableConstraintData(0, 0);
    hkConstraintData* pcd = pd->m_constraintData;
    if (pcd)
    {
        hkConstraintData* pclone = bhkConstraintManager::Clone(pcd, arCloneData);
        if (pclone)
        {
            pnd->SetChild(pclone);
            pclone->removeReference();
        }
    }
    pnd->m_solverResultLimit = pd->m_solverResultLimit;
    pnd->m_removeWhenBroken = (pd->m_removeWhenBroken);
    pnd->m_breakNonRemovedInstances = (pd->m_breakNonRemovedInstances);
    hkConstraintCinfo::CloneData(pnd, arCloneData);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BF910 XB1.2.1 0x827D16E0 PC1.2 0x00717C60 PC1.1 0x00790C80 PC1.0 0x00790EB0 XB1.0 ?.
void hkBreakableConstraintCinfo::LoadBinary(NiStream& arStream)
{
    hkConstraintCinfo::LoadBinary(arStream);
    ahkBreakableConstraintData* pd = GetBreakableData();
    hkConstraintData* pcd = bhkConstraintManager::LoadBinary(arStream);
    pd->SetChild(pcd);
    pcd->removeReference();
    NiStreamLoadBinary(arStream, pd->m_solverResultLimit);
    NiStreamLoadBinary(arStream, pd->m_removeWhenBroken.m_bool);
    NiStreamLoadBinary(arStream, pd->m_breakNonRemovedInstances.m_bool);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BF9F0 XB1.2.1 0x827D17D0 PC1.2 0x00717D40 PC1.1 0x00790D50 PC1.0 0x00790F80 XB1.0 ?.
void hkBreakableConstraintCinfo::SaveBinary(NiStream& arStream)
{
    hkConstraintCinfo::SaveBinary(arStream);
    hkBreakableConstraintData* pd = static_cast<hkBreakableConstraintData*>(pData);
    bhkConstraintManager::SaveBinary(arStream, pd->m_constraintData);
    NiStreamSaveBinary(arStream, pd->m_solverResultLimit);
    NiStreamSaveBinary(arStream, pd->m_removeWhenBroken.m_bool);
    NiStreamSaveBinary(arStream, pd->m_breakNonRemovedInstances.m_bool);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008BF880 XB1.2.1 0x827D1620 PC1.2 0x00717BD0 PC1.1 0x00790C20 PC1.0 0x00791000 XB1.0 ?.
void hkBreakableConstraintCinfo::LoadOld(NiStream& arStream, oldhkConstraintCinfo* apInfo)
{
    oldhkBreakableConstraintCinfo cinfo;
    if (!apInfo)
    {
        apInfo = (oldhkConstraintCinfo*)&cinfo;
#ifdef VIBLIVION
        bhkReadOldConstraintCinfo64(arStream, apInfo, 0x20, kOldCinfo64, VIBLIVION_DISK_COUNT(kOldCinfo64));
#else
        arStream.Istr().BinaryRead(apInfo, 0x20, 0, 0);
#endif
    }
    oldhkBreakableConstraintCinfo* pOld = (oldhkBreakableConstraintCinfo*)apInfo;
    CreateData();
    hkBreakableConstraintData* pd = static_cast<hkBreakableConstraintData*>(pData);
    pd->setIsBroken(pOld->m_isBroken);
    pd->setRemoveWhenBroken(pOld->m_removeWhenBroken);
    pd->m_solverResultLimit = hkMath::sqrt(pOld->m_solverResultLimit);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BF5F0 XB1.2.1 0x827D13C8 PC1.2 0x007178C0 PC1.1 0x007909B0 PC1.0 0x00790C40 XB1.0 ?.
UInt32 hkBreakableConstraintCinfo::CreateData()
{
    if (!pData)
        pData = new ahkBreakableConstraintData(0, 0);
    return 0x20;
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BFBA0 XB1.2.1 0x827D1878 PC1.2 0x00717EF0 PC1.1 0x00790EF0 PC1.0 0x00791180 XB1.0 ?.
void hkBreakableConstraintCinfo::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    hkConstraintCinfo::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString("Threshold", GetThreshold()));
    apStrings->Add(NiGetViewerString("RemIfBroke", GetRemoveWhenBroken()));
    apStrings->Add(NiGetViewerString("Broken", GetIsBroken()));
    hkConstraintData* pd = GetWrappedConstraintData();
    if (pd)
    {
        hkConstraintCinfo* pi = bhkConstraintManager::GetInfo(pd->getType());
        if (pi)
        {
            pi->SetData(pd);
            pi->GetViewerStrings(apStrings);
            delete pi;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008BFD10 XB1.2.1 0x827D1B50 PC1.2 0x00718060 PC1.1 0x00791060 PC1.0 0x007912F0 XB1.0 ?.
hkSerializableCinfo* bhkBreakableConstraint::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkBreakableConstraintCinfo* pNew = new hkBreakableConstraintCinfo;
        hkSerializableCinfo* pSerializable = static_cast<hkSerializableCinfo*>(pNew);
        pInfo = pSerializable;
        if (phkObject)
        {
            hkConstraintCinfo* pkInfo = static_cast<hkConstraintCinfo*>(pSerializable);
            bhkConstraint::GetCinfo(*pkInfo);
        }
        arCreated = true;
    }
    else
    {
        arCreated = false;
    }
    return (hkSerializableCinfo*)pInfo;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x008BF130 XB1.2.1 ? PC1.2 0x00717B50 PC1.1 F0x00790350 PC1.0 F0x007905E0 XB1.0 ?.
void bhkBreakableConstraint::LoadBinary(NiStream& arStream)
{
    if (arStream.m_BSStreamHeader.uiVersion < 6)
    {
        arStream.ReadLinkID();
        bhkSerializable::LoadBinary(arStream);
    }
    else
    {
        bhkConstraint::LoadBinary(arStream);
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008BFAA0 XB1.2.1 ? PC1.2 0x00717DF0 PC1.1 F0x007905D0 PC1.0 F0x00790860 XB1.0 ?.
void bhkBreakableConstraint::LinkObject(NiStream& arStream)
{
    bool bcreated;
    hkBreakableConstraintCinfo* pi = (hkBreakableConstraintCinfo*)CreateCinfo(bcreated);
    if (arStream.m_BSStreamHeader.uiVersion < 6)
    {
        if (pi)
        {
            bhkConstraint* pc = (bhkConstraint*)arStream.GetObjectFromLinkID();
            if (pc)
            {
                hkConstraintCinfo ci;
                pc->bhkConstraint::GetCinfo(ci);
                pi->SetWrappedConstraint(&ci);
            }
            bhkSerializable::LinkObject(arStream);
        }
    }
    else
    {
        bhkConstraint::LinkObject(arStream);
        arStream.GetLinkCount();
        arStream.GetObjectFromLinkID();
        arStream.GetObjectFromLinkID();
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006BDED0 XB1.2.1 ? PC1.2 0x008DDE40 PC1.1 0x006B49D0 PC1.0 0x006B4840 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x007127E0 XB1.2.1 ? PC1.2 0x006CF160 PC1.1 INLINEE PC1.0 0x006EB760 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x008C1270 XB1.2.1 ? PC1.2 F0x0071ADF0 PC1.1 F0x00791B00 PC1.0 F0x0075A9D0 XB1.0 ?.
void bhkBreakableConstraint::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkConstraintCinfo* pkInfo = static_cast<hkConstraintCinfo*>(pInfo);
        if (pkInfo)
            delete pkInfo;
        pInfo = 0;
    }
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00790BF0 PC1.0 0x00790E80 XB1.0 ?.
