// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkLimitedHingeConstraint.cpp).
#include "BSHavok/bhkConstraint.h"
#include "BSHavok/bhkLimitedHingeConstraint.h"
#include "BSHavok/bhkConvert.h"
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Types.h"

// INIT PC1.2.1 0x00A125A0 XB1.2.1 ? PC1.2 0x00A00720 PC1.1 0x009DDC60 PC1.0 0x009CC610 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7FCC XB1.2.1 0x82AEC4A0 PC1.2 0x00B9C9CC PC1.1 0x00B634BC PC1.0 0x00B4983C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkLimitedHingeConstraint, bhkConstraint);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008B2BE0 XB1.2.1 0x827C0F58 PC1.2 0x0070B000 PC1.1 0x0075A3D0 PC1.0 0x0075A3D0 XB1.0 ?.
NiObject* bhkLimitedHingeConstraint::CreateObject()
{
    return new bhkLimitedHingeConstraint;
}

// FUNCTION PC1.2.1 0x00539A40 XB1.2.1 0x8228E4F0 PC1.2 0x00539A90 PC1.1 0x0052E400 PC1.0 0x0052E990 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008C16C0 XB1.2.1 0x8270AA68 PC1.2 0x007199D0 PC1.1 0x0052E3F0 PC1.0 0x0052E980 XB1.0 ?.
UInt32 bhkLimitedHingeConstraint::QCinfoSize()
{
    return 0x14;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B2D50 XB1.2.1 0x827C0E70 PC1.2 0x0070B170 PC1.1 0x0075A520 PC1.0 0x0075A520 XB1.0 ?.
void bhkLimitedHingeConstraint::SetEntityB(hkEntity* apEntity)
{
    bhkConstraint::SetEntityB(apEntity);
}

// GLOBAL PC1.2.1 0x00BA7FC8 XB1.2.1 ? PC1.2 0x00B9C9C8 PC1.1 0x00B634B8 PC1.0 0x00B49838 XB1.0 ?. Name src: OR PDB
UInt32 bhkLimitedHingeConstraint::iCount;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B2DD0 XB1.2.1 0x827C1038 PC1.2 0x0070B1F0 PC1.1 0x0075A530 PC1.0 0x0075A530 XB1.0 ?.
void hkLimitedHingeConstraintCinfo::CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData)
{
    hkLimitedHingeConstraintData* pd = static_cast<hkLimitedHingeConstraintData*>(pData);
    hkLimitedHingeConstraintData* pnd = static_cast<hkLimitedHingeConstraintData*>(apData);
    if (!pnd)
        pnd = new hkLimitedHingeConstraintData;
    pnd->m_basisA.m_pivot = pd->m_basisA.m_pivot;
    pnd->m_basisA.m_axle = pd->m_basisA.m_axle;
    pnd->m_basisA.m_perpToAxle1 = pd->m_basisA.m_perpToAxle1;
    pnd->m_basisA.m_perpToAxle2 = pd->m_basisA.m_perpToAxle2;
    pnd->m_basisB.m_pivot = pd->m_basisB.m_pivot;
    pnd->m_basisB.m_axle = pd->m_basisB.m_axle;
    pnd->m_basisB.m_perp2FreeAxis = pd->m_basisB.m_perp2FreeAxis;
    pnd->m_maxFrictionTorque = pd->m_maxFrictionTorque;
    pnd->m_minAngle = pd->m_minAngle;
    pnd->m_maxAngle = pd->m_maxAngle;
    float fScale = static_cast<BSCloningProcess&>(arCloneData).Scale.x;
    if (fScale != 1.0f)
    {
        pnd->m_basisA.m_pivot.mul4(fScale);
        pnd->m_basisB.m_pivot.mul4(fScale);
    }
    hkConstraintCinfo::CloneData(pnd, arCloneData);
}

// FUNCTION PC1.2.1 0x008B2B70 XB1.2.1 0x827C0E20 PC1.2 0x0070AF90 PC1.1 0x0075A370 PC1.0 0x0075A370 XB1.0 ?.
bhkLimitedHingeConstraint::~bhkLimitedHingeConstraint()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B2C70 XB1.2.1 0x827C0FA0 PC1.2 0x0070B090 PC1.1 0x0075A450 PC1.0 0x0075A450 XB1.0 ?.
NiObject* bhkLimitedHingeConstraint::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkLimitedHingeConstraint* pobj = new bhkLimitedHingeConstraint;
    bhkConstraint::CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B34B0 XB1.2.1 0x827C1B20 PC1.2 0x0070B8D0 PC1.1 0x0075AD10 PC1.0 0x0075AD50 XB1.0 ?.
hkSerializableCinfo* bhkLimitedHingeConstraint::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkLimitedHingeConstraintCinfo* pNew = new hkLimitedHingeConstraintCinfo;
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

// Old (pre-versioned) layout of the limited hinge constraint cinfo.
// Type location src: OR PDB.
// CLASS oldhkLimitedHingeConstraintCinfo. Name src: OR PDB
struct oldhkLimitedHingeConstraintCinfo : public oldhkConstraintCinfo
{
    // FUNCTION PC1.2.1 0x008B2D60 XB1.2.1 ? PC1.2 0x0070B180 PC1.1 - PC1.0 - XB1.0 ?.
    oldhkLimitedHingeConstraintCinfo() {}
    UInt32 pad0C;                       // 0C. Name src: inferred
    bhkVector4 m_pivotInA;          // 10. Name src: OR PDB
    bhkVector4 m_pivotInB;          // 20. Name src: OR PDB
    bhkVector4 m_axleInA;          // 30. Name src: OR PDB
    bhkVector4 m_axleInB;          // 40. Name src: OR PDB
    bhkVector4 m_perpToAxleInA1;          // 50. Name src: OR PDB
    bhkVector4 m_perpToAxleInA2;          // 60. Name src: OR PDB
    bhkVector4 m_perpToFreeAxisInB;          // 70. Name src: OR PDB
    float m_minAngle;                   // 80. Name src: OR PDB
    float m_maxAngle;                   // 84. Name src: OR PDB
    float m_maxFrictionTorque;          // 88. Name src: OR PDB
    UInt32 pad8C;                       // 8C. Name src: inferred
};

#ifdef VIBLIVION
static const DiskField kOldCinfo64[] = {
    VIBLIVION_OLD_CONSTRAINT_HEAD(oldhkLimitedHingeConstraintCinfo),
    VIBLIVION_DISK_BLOCK(oldhkLimitedHingeConstraintCinfo, m_pivotInA, 0x10, 0x7C),
};
static_assert(offsetof(oldhkLimitedHingeConstraintCinfo, m_maxFrictionTorque) - offsetof(oldhkLimitedHingeConstraintCinfo, m_pivotInA) == 0x78, "old cinfo tail");
#endif

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B30D0 XB1.2.1 0x827C1170 PC1.2 0x0070B4F0 PC1.1 0x0075A650 PC1.0 0x0075A650 XB1.0 ?.
void hkLimitedHingeConstraintCinfo::LoadBinary(NiStream& arStream)
{
    hkConstraintCinfo::LoadBinary(arStream);
    hkLimitedHingeConstraintData* pd = static_cast<hkLimitedHingeConstraintData*>(pData);
    arStream.Istr().BinaryRead(&pd->m_basisA, 0x40, 0, 0);
    arStream.Istr().BinaryRead(&pd->m_basisB, 0x30, 0, 0);
    NiStreamLoadBinary(arStream, pd->m_minAngle);
    NiStreamLoadBinary(arStream, pd->m_maxAngle);
    NiStreamLoadBinary(arStream, pd->m_maxFrictionTorque);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B3180 XB1.2.1 0x827C15E8 PC1.2 0x0070B5A0 PC1.1 0x0075A700 PC1.0 0x0075A700 XB1.0 ?.
void hkLimitedHingeConstraintCinfo::SaveBinary(NiStream& arStream)
{
    hkConstraintCinfo::SaveBinary(arStream);
    hkLimitedHingeConstraintData* pd = static_cast<hkLimitedHingeConstraintData*>(pData);
    NiBinaryStreamSave(&arStream.Ostr(), &pd->m_basisA, 1);
    NiBinaryStreamSave(&arStream.Ostr(), &pd->m_basisB, 1);
    NiStreamSaveBinary(arStream, pd->m_minAngle);
    NiStreamSaveBinary(arStream, pd->m_maxAngle);
    NiStreamSaveBinary(arStream, pd->m_maxFrictionTorque);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B2F00 XB1.2.1 0x827C1398 PC1.2 0x0070B320 PC1.1 0x0075A7C0 PC1.0 0x0075A7C0 XB1.0 ?.
void hkLimitedHingeConstraintCinfo::LoadOld(NiStream& arStream, oldhkConstraintCinfo* apInfo)
{
    oldhkLimitedHingeConstraintCinfo cinfo;
    if (!apInfo)
    {
        apInfo = (oldhkConstraintCinfo*)&cinfo;
#ifdef VIBLIVION
        bhkReadOldConstraintCinfo64(arStream, apInfo, 0x90, kOldCinfo64, VIBLIVION_DISK_COUNT(kOldCinfo64));
#else
        arStream.Istr().BinaryRead(apInfo, 0x90, 0, 0);
#endif
    }
    oldhkLimitedHingeConstraintCinfo* pOld = (oldhkLimitedHingeConstraintCinfo*)apInfo;
    hkConstraintCinfo::LoadOld(arStream, (oldhkConstraintCinfo*)pOld);
    hkLimitedHingeConstraintData* pd = static_cast<hkLimitedHingeConstraintData*>(pData);
    pOld->m_pivotInA.ToHK(pd->m_basisA.m_pivot);
    pOld->m_axleInA.ToHK(pd->m_basisA.m_axle);
    pOld->m_perpToAxleInA1.ToHK(pd->m_basisA.m_perpToAxle1);
    pOld->m_perpToAxleInA2.ToHK(pd->m_basisA.m_perpToAxle2);
    pOld->m_pivotInB.ToHK(pd->m_basisB.m_pivot);
    pOld->m_axleInB.ToHK(pd->m_basisB.m_axle);
    pOld->m_perpToFreeAxisInB.ToHK(pd->m_basisB.m_perp2FreeAxis);
    pd->m_minAngle = pOld->m_minAngle;
    pd->m_maxAngle = pOld->m_maxAngle;
    pd->m_maxFrictionTorque = pOld->m_maxFrictionTorque;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B2B00 XB1.2.1 0x827C0EE8 PC1.2 0x0070AF20 PC1.1 0x0075A300 PC1.0 0x0075A300 XB1.0 ?.
UInt32 hkLimitedHingeConstraintCinfo::CreateData()
{
    if (!pData)
        pData = new hkLimitedHingeConstraintData;
    return 0x90;
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B3250 XB1.2.1 0x827C16D0 PC1.2 0x0070B670 PC1.1 0x0075A9D0 PC1.0 0x0075AA10 XB1.0 ?.
void hkLimitedHingeConstraintCinfo::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    hkConstraintCinfo::GetViewerStrings(apStrings);
    hkLimitedHingeConstraintData* pd = static_cast<hkLimitedHingeConstraintData*>(pData);
    if (pd)
    {
        NiPoint3 pnt;
        HK2NINS(&pnt, &pd->m_basisA.m_pivot);
        apStrings->Add(pnt.GetViewerString("PivotInA"));
        HK2NINS(&pnt, &pd->m_basisB.m_pivot);
        apStrings->Add(pnt.GetViewerString("PivotInB"));
        HK2NINS(&pnt, &pd->m_basisB.m_axle);
        apStrings->Add(pnt.GetViewerString("AxleInB"));
        HK2NINS(&pnt, &pd->m_basisA.m_perpToAxle1);
        apStrings->Add(pnt.GetViewerString("Perp2AxleInA1"));
        HK2NINS(&pnt, &pd->m_basisA.m_perpToAxle2);
        apStrings->Add(pnt.GetViewerString("Perp2AxleInA2"));
        apStrings->Add(NiGetViewerString("MinAngle", pd->m_minAngle));
        apStrings->Add(NiGetViewerString("MaxAngle", pd->m_maxAngle));
        apStrings->Add(NiGetViewerString("MaxFrictionTrq", pd->m_maxFrictionTorque));
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x008C1270 XB1.2.1 ? PC1.2 F0x0071ADF0 PC1.1 F0x00791B00 PC1.0 0x0075A9D0 XB1.0 ?.
void bhkLimitedHingeConstraint::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkConstraintCinfo* pkInfo = static_cast<hkConstraintCinfo*>(pInfo);
        if (pkInfo)
            delete pkInfo;
        pInfo = 0;
    }
}
