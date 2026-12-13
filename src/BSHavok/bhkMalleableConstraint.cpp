// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkMalleableConstraint.cpp).
#include "BSHavok/bhkConstraintManager.h"
#include "BSHavok/bhkMalleableConstraint.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <intrin.h>

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkMalleableConstraintCinfo::SetTau(float afTau)
{
    if (pData) static_cast<hkMalleableConstraintData*>(pData)->m_tau = afTau;
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float hkMalleableConstraintCinfo::GetTau()
{
    return pData ? static_cast<hkMalleableConstraintData*>(pData)->m_tau : 0.0f;
}


// INIT PC1.2.1 0x00A127C0 XB1.2.1 ? PC1.2 0x00A00940 PC1.1 0x009E4440 PC1.0 0x009D2E10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA808C XB1.2.1 ? PC1.2 0x00B9CA8C PC1.1 0x00B656B8 PC1.0 0x00B4BA40 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkMalleableConstraint, bhkConstraint);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008BEFC0 XB1.2.1 0x827D0C48 PC1.2 0x007172C0 PC1.1 0x00790200 PC1.0 0x00790490 XB1.0 ?.
NiObject* bhkMalleableConstraint::CreateObject()
{
    return new bhkMalleableConstraint;
}

// FUNCTION PC1.2.1 0x008BF190 XB1.2.1 ? PC1.2 0x00717460 PC1.1 0x00790420 PC1.0 0x007906B0 XB1.0 ?.

// GLOBAL PC1.2.1 0x00BA8088 XB1.2.1 ? PC1.2 0x00B9CA88 PC1.1 0x00B656B4 PC1.0 0x00B4BA3C XB1.0 ?. Name src: OR PDB
UInt32 bhkMalleableConstraint::iCount;

// FUNCTION PC1.2.1 0x008BEF50 XB1.2.1 ? PC1.2 0x00717250 PC1.1 0x007901A0 PC1.0 0x00790430 XB1.0 ?.
bhkMalleableConstraint::~bhkMalleableConstraint()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BF050 XB1.2.1 0x827D0C90 PC1.2 0x00717350 PC1.1 0x00790280 PC1.0 0x00790510 XB1.0 ?.
NiObject* bhkMalleableConstraint::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkMalleableConstraint* pobj = new bhkMalleableConstraint;
    bhkConstraint::CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Old (pre-versioned) layout of the malleable constraint cinfo.
// Type location src: inferred.
struct oldhkMalleableConstraintCinfo : public oldhkConstraintCinfo
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    oldhkMalleableConstraintCinfo() {}  // 1.2 change: the read buffer was left uninitialised.
#else
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
    oldhkMalleableConstraintCinfo()
        : m_tau(0.01f), m_damping(0.001f), m_constraint(0) {}
#endif
    float m_tau;                       // 0C. Name src: OR PDB
    float m_damping;                   // 10. Name src: OR PDB
    hkConstraintInstance* m_constraint;                       // 14. Name src: OR PDB
};

#ifdef VIBLIVION
static const DiskField kOldCinfo64[] = {
    VIBLIVION_OLD_CONSTRAINT_HEAD(oldhkMalleableConstraintCinfo),
    VIBLIVION_DISK_FIELD(oldhkMalleableConstraintCinfo, m_tau, 0xC),
    VIBLIVION_DISK_FIELD(oldhkMalleableConstraintCinfo, m_damping, 0x10),
    VIBLIVION_DISK_FIELD(oldhkMalleableConstraintCinfo, m_constraint, 0x14),
};
#endif

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BEDE0 XB1.2.1 ? PC1.2 0x00717130 PC1.1 0x00790030 PC1.0 0x007902C0 XB1.0 ?.
void hkMalleableConstraintCinfo::SetDamping(float afDamping)
{
    hkMalleableConstraintData* pd = static_cast<hkMalleableConstraintData*>(pData);
    if (pd)
        pd->setDamping(afDamping);
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x008BEE00 XB1.2.1 ? PC1.2 0x00717150 PC1.1 0x00790050 PC1.0 0x007902E0 XB1.0 ?.
void hkMalleableConstraintCinfo::SetStrength(float afStrength)
{
    hkMalleableConstraintData* pkData = static_cast<hkMalleableConstraintData*>(pData);
    if (pkData)
        pkData->m_tau = afStrength;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008BEE20 XB1.2.1 0x827D0AA8 PC1.2 0x00717170 PC1.1 0x00790070 PC1.0 0x00790300 XB1.0 ?.
void hkMalleableConstraintCinfo::CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData)
{
    hkMalleableConstraintData* pOld = static_cast<hkMalleableConstraintData*>(pData);
    hkMalleableConstraintData* pNew = apData ? static_cast<hkMalleableConstraintData*>(apData) : new ahkMalleableConstraintData(0);
    if (pOld->m_constraintData)
    {
        hkConstraintData* pclone = bhkConstraintManager::Clone(pOld->m_constraintData, arCloneData);
        if (pclone)
        {
            ((hkWrapperConstraintData*)pNew)->SetWrapped(pclone);
            pclone->removeReference();
        }
    }
    pNew->m_tau = pOld->m_tau;
    pNew->m_damping = pOld->m_damping;
    hkConstraintCinfo::CloneData(pNew, arCloneData);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008BF230 XB1.2.1 0x827D0D28 PC1.2 0x00717500 PC1.1 0x00790490 PC1.0 0x007906D0 XB1.0 ?.
void hkMalleableConstraintCinfo::LoadBinary(NiStream& arStream)
{
    hkConstraintCinfo::LoadBinary(arStream);
    hkMalleableConstraintData* pkData = static_cast<hkMalleableConstraintData*>(pData);
    hkConstraintData* pcd = bhkConstraintManager::LoadBinary(arStream);
    ahkMalleableConstraintData* pd = (ahkMalleableConstraintData*)pkData;
    pd->SetChild(pcd);
    pcd->removeReference();
    NiStreamLoadBinary(arStream, pkData->m_tau);
    NiStreamLoadBinary(arStream, pkData->m_damping);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BF2F0 XB1.2.1 0x827D0DF0 PC1.2 0x007175C0 PC1.1 0x00790540 PC1.0 0x00790780 XB1.0 ?.
void hkMalleableConstraintCinfo::SaveBinary(NiStream& arStream)
{
    hkConstraintCinfo::SaveBinary(arStream);
    hkMalleableConstraintData* pd = static_cast<hkMalleableConstraintData*>(pData);
    bhkConstraintManager::SaveBinary(arStream, pd->m_constraintData);
    NiStreamSaveBinary(arStream, pd->m_tau);
    NiStreamSaveBinary(arStream, pd->m_damping);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008BF1B0 XB1.2.1 0x827D0E70 PC1.2 0x00717480 PC1.1 0x00790440 PC1.0 0x007907F0 XB1.0 ?.
void hkMalleableConstraintCinfo::LoadOld(NiStream& arStream, oldhkConstraintCinfo* apInfo)
{
    oldhkMalleableConstraintCinfo cinfo;
    if (!apInfo)
    {
        apInfo = (oldhkConstraintCinfo*)&cinfo;
#ifdef VIBLIVION
        bhkReadOldConstraintCinfo64(arStream, apInfo, 0x18, kOldCinfo64, VIBLIVION_DISK_COUNT(kOldCinfo64));
#else
        arStream.Istr().BinaryRead(apInfo, 0x18, 0, 0);
#endif
    }
    oldhkMalleableConstraintCinfo* pOld = (oldhkMalleableConstraintCinfo*)apInfo;
    CreateData();
    hkMalleableConstraintData* pd = static_cast<hkMalleableConstraintData*>(pData);
    pd->m_tau = pOld->m_tau;
    pd->m_damping = pOld->m_damping;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BEEC0 XB1.2.1 0x827D0BA8 PC1.2 0x00717210 PC1.1 0x00790110 PC1.0 0x007903A0 XB1.0 ?.
UInt32 hkMalleableConstraintCinfo::CreateData()
{
    if (!pData)
        pData = new ahkMalleableConstraintData(0);
    return 0x18;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BEF00 XB1.2.1 ? PC1.2 0x00717920 PC1.1 0x00790150 PC1.0 0x007903E0 XB1.0 ?.
void hkMalleableConstraintCinfo::SetWrappedConstraintData(hkConstraintData* apData)
{
    hkWrapperConstraintData* pd = (hkWrapperConstraintData*)pData;
    if (pd)
    {
        if (apData)
            apData->addReference();
        if (pd->m_pChild)
            pd->m_pChild->removeReference();
        pd->m_pChild = apData;
    }
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BF380 XB1.2.1 0x827D0F28 PC1.2 0x00717650 PC1.1 0x007906D0 PC1.0 0x00790960 XB1.0 ?.
void hkMalleableConstraintCinfo::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    hkConstraintCinfo::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString("DAMPING", GetDamping()));
    apStrings->Add(NiGetViewerString("Tau", GetTau()));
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
// FUNCTION PC1.2.1 0x008BF490 XB1.2.1 0x827D1090 PC1.2 0x00717760 PC1.1 0x007907E0 PC1.0 0x00790A70 XB1.0 ?.
hkSerializableCinfo* bhkMalleableConstraint::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkMalleableConstraintCinfo* pNew = new hkMalleableConstraintCinfo;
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

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x008C1270 XB1.2.1 ? PC1.2 F0x0071ADF0 PC1.1 F0x00791B00 PC1.0 F0x0075A9D0 XB1.0 ?.
void bhkMalleableConstraint::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkConstraintCinfo* pkInfo = static_cast<hkConstraintCinfo*>(pInfo);
        if (pkInfo)
            delete pkInfo;
        pInfo = 0;
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008BF130 XB1.2.1 0x827D1140 PC1.2 F0x00717B50 PC1.1 0x00790350 PC1.0 0x007905E0 XB1.0 ?.
void bhkMalleableConstraint::LoadBinary(NiStream& arStream)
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
// FUNCTION PC1.2.1 F0x008BFAA0 XB1.2.1 0x827D1A68 PC1.2 F0x00717DF0 PC1.1 0x007905D0 PC1.0 0x00790860 XB1.0 ?.
void bhkMalleableConstraint::LinkObject(NiStream& arStream)
{
    bool bcreated;
    hkSerializableCinfo* pSerializable = CreateCinfo(bcreated);
    hkConstraintCinfo* pkInfo = static_cast<hkConstraintCinfo*>(pSerializable);
    if (arStream.m_BSStreamHeader.uiVersion < 6)
    {
        if (pkInfo)
        {
            bhkSerializable* pOld = (bhkSerializable*)arStream.GetObjectFromLinkID();
            if (pOld)
            {
                hkConstraintCinfo ci;
                bhkConstraint* pc = (bhkConstraint*)pOld;
                pc->bhkConstraint::GetCinfo(ci);
                hkMalleableConstraintCinfo* pi = static_cast<hkMalleableConstraintCinfo*>(pkInfo);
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


// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x007903B0 PC1.0 0x00790640 XB1.0 ?.
