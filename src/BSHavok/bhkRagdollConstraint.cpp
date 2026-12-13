// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkRagdollConstraint.cpp).
#include "BSHavok/bhkRagdollConstraint.h"
#include "BSHavok/bhkConvert.h"
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkinternal/dynamics/constraint/bilateral/ragdoll/hkRagdollConstraintData.h>
#include <math.h>

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkRagdollConstraintCinfo::SetInWorldSpace(hkRigidBody* apBodyA, hkRigidBody* apBodyB, const hkVector4& arPivot, const hkVector4& arTwistAxisW, const hkVector4& arPlaneAxisW)
{
    if (pData)
        GetRagdollData()->setInWorldSpace(apBodyA->getTransform(), apBodyB->getTransform(), arPivot, arTwistAxisW, arPlaneAxisW);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkRagdollConstraintCinfo::SetInBodySpace(hkVector4& arPivotInA, hkVector4& arPivotInB, hkVector4& arPlaneInA, hkVector4& arPlaneInB, hkVector4& arTwistInA, hkVector4& arTwistInB)
{
    if (pData)
        GetRagdollData()->setInBodySpace(arPivotInA, arPivotInB, arPlaneInA, arPlaneInB, arTwistInA, arTwistInB);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkRagdollConstraintCinfo::SetConeMinAngle(float afVal)
{
    if (pData) GetRagdollData()->m_coneMinAngle = afVal;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkRagdollConstraintCinfo::SetPlaneMinAngle(float afVal)
{
    if (pData) GetRagdollData()->m_planeMinAngle = afVal;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkRagdollConstraintCinfo::SetPlaneMaxAngle(float afVal)
{
    if (pData) GetRagdollData()->m_planeMaxAngle = afVal;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkRagdollConstraintCinfo::SetTwistMinAngle(float afVal)
{
    if (pData) GetRagdollData()->m_twistMinAngle = afVal;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkRagdollConstraintCinfo::SetTwistMaxAngle(float afVal)
{
    if (pData) GetRagdollData()->m_twistMaxAngle = afVal;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkRagdollConstraintCinfo::SetMaxFrictionTorque(float afVal)
{
    if (pData) GetRagdollData()->setMaxFrictionTorque(afVal);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkRagdollConstraintCinfo::SetPivotInB(hkVector4& arPivot)
{
    if (pData) GetRagdollData()->m_basisB.m_pivot = arPivot;
}


// INIT PC1.2.1 0x00A12840 XB1.2.1 ? PC1.2 0x00A009C0 PC1.1 0x009E44C0 PC1.0 0x009D2E90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA80BC XB1.2.1 ? PC1.2 0x00B9CABC PC1.1 0x00B656E8 PC1.0 0x00B4BA70 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkRagdollConstraint, bhkConstraint);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008C09E0 XB1.2.1 0x827D2AC0 PC1.2 0x00718D30 PC1.1 0x00791CB0 PC1.0 0x00791EF0 XB1.0 ?.
NiObject* bhkRagdollConstraint::CreateObject()
{
    return new bhkRagdollConstraint;
}

// FUNCTION PC1.2.1 0x008C0B50 XB1.2.1 ? PC1.2 0x00718EA0 PC1.1 0x00791E00 PC1.0 0x00792040 XB1.0 ?.

// GLOBAL PC1.2.1 0x00BA80B8 XB1.2.1 ? PC1.2 0x00B9CAB8 PC1.1 0x00B656E4 PC1.0 0x00B4BA6C XB1.0 ?. Name src: OR PDB
UInt32 bhkRagdollConstraint::iCount;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C0CB0 XB1.2.1 0x827D2CE0 PC1.2 0x00719000 PC1.1 0x00791F50 PC1.0 0x00792190 XB1.0 ?.
void hkRagdollConstraintCinfo::LoadBinary(NiStream& arStream)
{
    hkConstraintCinfo::LoadBinary(arStream);
    hkRagdollConstraintData* pd = static_cast<hkRagdollConstraintData*>(pData);
    arStream.Istr().BinaryRead(&pd->m_basisA, 0x30, 0, 0);
    arStream.Istr().BinaryRead(&pd->m_basisB, 0x30, 0, 0);
    NiStreamLoadBinary(arStream, pd->m_coneMinAngle);
    NiStreamLoadBinary(arStream, pd->m_planeMinAngle);
    NiStreamLoadBinary(arStream, pd->m_planeMaxAngle);
    NiStreamLoadBinary(arStream, pd->m_twistMinAngle);
    NiStreamLoadBinary(arStream, pd->m_twistMaxAngle);
    NiStreamLoadBinary(arStream, pd->m_maxFrictionTorque);
    if (!(pd->m_maxFrictionTorque != 0.0f))
        pd->m_maxFrictionTorque = 10.0f;
    pd->m_basisA.m_planeAxis.normalize3();
    pd->m_basisA.m_twistAxis.normalize3();
    pd->m_basisB.m_planeAxis.normalize3();
    pd->m_basisB.m_twistAxis.normalize3();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C0F20 XB1.2.1 0x827D3040 PC1.2 0x00719270 PC1.1 0x00792200 PC1.0 0x00792440 XB1.0 ?.
void hkRagdollConstraintCinfo::SaveBinary(NiStream& arStream)
{
    hkConstraintCinfo::SaveBinary(arStream);
    hkRagdollConstraintData* pd = static_cast<hkRagdollConstraintData*>(pData);
    NiBinaryStreamSave(&arStream.Ostr(), &pd->m_basisA, 1);
    NiBinaryStreamSave(&arStream.Ostr(), &pd->m_basisB, 1);
    NiStreamSaveBinary(arStream, pd->m_coneMinAngle);
    NiStreamSaveBinary(arStream, pd->m_planeMinAngle);
    NiStreamSaveBinary(arStream, pd->m_planeMaxAngle);
    NiStreamSaveBinary(arStream, pd->m_twistMinAngle);
    NiStreamSaveBinary(arStream, pd->m_twistMaxAngle);
    NiStreamSaveBinary(arStream, pd->m_maxFrictionTorque);
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C12B0 XB1.2.1 0x827D33B8 PC1.2 0x007195C0 PC1.1 0x007924F0 PC1.0 0x00792730 XB1.0 ?.
void hkRagdollConstraintCinfo::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    hkConstraintCinfo::GetViewerStrings(apStrings);
    hkRagdollConstraintData* pd = static_cast<hkRagdollConstraintData*>(pData);
    if (pd)
    {
        NiPoint3 pnt;
        HK2NINS(&pnt, &pd->m_basisA.m_pivot);
        apStrings->Add(pnt.GetViewerString("PivotInA"));
        HK2NINS(&pnt, &pd->m_basisA.m_planeAxis);
        apStrings->Add(pnt.GetViewerString("planeAxisA"));
        HK2NINS(&pnt, &pd->m_basisA.m_twistAxis);
        apStrings->Add(pnt.GetViewerString("twistAxisA"));
        HK2NINS(&pnt, &pd->m_basisB.m_pivot);
        apStrings->Add(pnt.GetViewerString("PivotInB"));
        HK2NINS(&pnt, &pd->m_basisB.m_planeAxis);
        apStrings->Add(pnt.GetViewerString("planeAxisB"));
        HK2NINS(&pnt, &pd->m_basisB.m_twistAxis);
        apStrings->Add(pnt.GetViewerString("twistAxisB"));
        apStrings->Add(NiGetViewerString("ConeMinAngle", pd->m_coneMinAngle));
        apStrings->Add(NiGetViewerString("PlaneMinAngle", pd->m_planeMinAngle));
        apStrings->Add(NiGetViewerString("PlaneMaxAngle", pd->m_planeMaxAngle));
        apStrings->Add(NiGetViewerString("TwistMinAngle", pd->m_twistMinAngle));
        apStrings->Add(NiGetViewerString("TwistMaxAngle", pd->m_twistMaxAngle));
        apStrings->Add(NiGetViewerString("MaxFrictionTrq", pd->m_maxFrictionTorque));
    }
}

// FUNCTION PC1.2.1 0x008C0970 XB1.2.1 0x827D29D8 PC1.2 0x00718CC0 PC1.1 0x00791C50 PC1.0 0x00791E90 XB1.0 ?.
bhkRagdollConstraint::~bhkRagdollConstraint()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C0A70 XB1.2.1 0x827D2B08 PC1.2 0x00718DC0 PC1.1 0x00791D30 PC1.0 0x00791F70 XB1.0 ?.
NiObject* bhkRagdollConstraint::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkRagdollConstraint* pobj = new bhkRagdollConstraint;
    bhkConstraint::CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Old (pre-versioned) layout of the ragdoll constraint cinfo.
// Type location src: OR PDB.
struct oldhkRagdollConstraintCinfo : public oldhkConstraintCinfo
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline oldhkRagdollConstraintCinfo() {}
    UInt32 pad0C;                       // 0C. Name src: inferred
    bhkVector4 m_pivotInA;           // 10. Name src: OR PDB
    bhkVector4 m_pivotInB;           // 20. Name src: OR PDB
    bhkVector4 m_planeAxisInA;       // 30. Name src: OR PDB
    bhkVector4 m_planeAxisInB;       // 40. Name src: OR PDB
    bhkVector4 m_twistAxisInA;       // 50. Name src: OR PDB
    bhkVector4 m_twistAxisInB;       // 60. Name src: OR PDB
    float m_coneMinAngle;               // 70. Name src: OR PDB
    float m_planeMinAngle;              // 74. Name src: OR PDB
    float m_planeMaxAngle;              // 78. Name src: OR PDB
    float m_twistMinAngle;              // 7C. Name src: OR PDB
    float m_twistMaxAngle;              // 80. Name src: OR PDB
    float m_maxFrictionTorque;          // 84. Name src: OR PDB
};

#ifdef VIBLIVION
static const DiskField kOldCinfo64[] = {
    VIBLIVION_OLD_CONSTRAINT_HEAD(oldhkRagdollConstraintCinfo),
    VIBLIVION_DISK_BLOCK(oldhkRagdollConstraintCinfo, m_pivotInA, 0x10, 0x78),
};
static_assert(offsetof(oldhkRagdollConstraintCinfo, m_maxFrictionTorque) - offsetof(oldhkRagdollConstraintCinfo, m_pivotInA) == 0x74, "old cinfo tail");
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C0B70 XB1.2.1 0x827D2BA0 PC1.2 0x00718EC0 PC1.1 0x00791E20 PC1.0 0x00792060 XB1.0 ?.
void hkRagdollConstraintCinfo::CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData)
{
    hkRagdollConstraintData* pd = static_cast<hkRagdollConstraintData*>(pData);
    hkRagdollConstraintData* pnd = static_cast<hkRagdollConstraintData*>(apData);
    if (!pnd)
        pnd = new hkRagdollConstraintData;
    pnd->m_basisA.m_pivot = pd->m_basisA.m_pivot;
    pnd->m_basisA.m_planeAxis = pd->m_basisA.m_planeAxis;
    pnd->m_basisA.m_twistAxis = pd->m_basisA.m_twistAxis;
    pnd->m_basisB.m_pivot = pd->m_basisB.m_pivot;
    pnd->m_basisB.m_planeAxis = pd->m_basisB.m_planeAxis;
    pnd->m_basisB.m_twistAxis = pd->m_basisB.m_twistAxis;
    pnd->m_coneMinAngle = pd->m_coneMinAngle;
    pnd->m_planeMinAngle = pd->m_planeMinAngle;
    pnd->m_planeMaxAngle = pd->m_planeMaxAngle;
    pnd->m_twistMinAngle = pd->m_twistMinAngle;
    pnd->m_twistMaxAngle = pd->m_twistMaxAngle;
    pnd->m_maxFrictionTorque = pd->m_maxFrictionTorque;
    float fScale = static_cast<BSCloningProcess&>(arCloneData).Scale.x;
    if (fScale != 1.0f)
    {
        pnd->m_basisA.m_pivot.mul4(fScale);
        pnd->m_basisB.m_pivot.mul4(fScale);
    }
    hkConstraintCinfo::CloneData(pnd, arCloneData);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C1030 XB1.2.1 0x827D3190 PC1.2 0x00719380 PC1.1 0x00792300 PC1.0 0x00792540 XB1.0 ?.
void hkRagdollConstraintCinfo::LoadOld(NiStream& arStream, oldhkConstraintCinfo* apInfo)
{
    oldhkRagdollConstraintCinfo cinfo;
    if (!apInfo)
    {
        apInfo = (oldhkConstraintCinfo*)&cinfo;
#ifdef VIBLIVION
        bhkReadOldConstraintCinfo64(arStream, apInfo, 0x90, kOldCinfo64, VIBLIVION_DISK_COUNT(kOldCinfo64));
#else
        arStream.Istr().BinaryRead(apInfo, 0x90, 0, 0);
#endif
    }
    oldhkRagdollConstraintCinfo* pOld = (oldhkRagdollConstraintCinfo*)apInfo;
    hkConstraintCinfo::LoadOld(arStream, (oldhkConstraintCinfo*)pOld);
    hkRagdollConstraintData* pd = static_cast<hkRagdollConstraintData*>(pData);
    pOld->m_pivotInA.ToHK(pd->m_basisA.m_pivot);
    pOld->m_planeAxisInA.ToHK(pd->m_basisA.m_planeAxis);
    pOld->m_twistAxisInA.ToHK(pd->m_basisA.m_twistAxis);
    pOld->m_pivotInB.ToHK(pd->m_basisB.m_pivot);
    pOld->m_planeAxisInB.ToHK(pd->m_basisB.m_planeAxis);
    pOld->m_twistAxisInB.ToHK(pd->m_basisB.m_twistAxis);
    pd->m_coneMinAngle = pOld->m_coneMinAngle;
    pd->m_planeMinAngle = pOld->m_planeMinAngle;
    pd->m_planeMaxAngle = pOld->m_planeMaxAngle;
    pd->m_twistMinAngle = pOld->m_twistMinAngle;
    pd->m_twistMaxAngle = pOld->m_twistMaxAngle;
    pd->m_maxFrictionTorque = pOld->m_maxFrictionTorque;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008C0900 XB1.2.1 ? PC1.2 0x00718C50 PC1.1 0x00791BE0 PC1.0 0x00791E20 XB1.0 ?.
UInt32 hkRagdollConstraintCinfo::CreateData()
{
    if (!pData)
        pData = new hkRagdollConstraintData;
    return 0x90;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C1620 XB1.2.1 ? PC1.2 F0x0098A6E5 PC1.1 0x00792960 PC1.0 0x00792BA0 XB1.0 ?.
hkSerializableCinfo* bhkRagdollConstraint::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkRagdollConstraintCinfo* pNew = new hkRagdollConstraintCinfo;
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
// FUNCTION PC1.2.1 0x008C1270 XB1.2.1 0x827C1AA0 PC1.2 F0x0071ADF0 PC1.1 F0x00791B00 PC1.0 F0x0075A9D0 XB1.0 ?.
void bhkRagdollConstraint::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkRagdollConstraintCinfo* pkInfo = static_cast<hkRagdollConstraintCinfo*>(pInfo);
        if (pkInfo)
            delete pkInfo;
        pInfo = 0;
    }
}
