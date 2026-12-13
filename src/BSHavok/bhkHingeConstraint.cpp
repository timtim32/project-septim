// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkHingeConstraint.cpp).
#include "BSHavok/bhkHingeConstraint.h"
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A128A0 XB1.2.1 ? PC1.2 0x00A00A20 PC1.1 0x009E4520 PC1.0 0x009D2EF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA80E0 XB1.2.1 ? PC1.2 0x00B9CAE0 PC1.1 0x00B6570C PC1.0 0x00B4BA94 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkHingeConstraint, bhkConstraint);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008C2690 XB1.2.1 0x827D4B80 PC1.2 0x0071A940 PC1.1 0x00793890 PC1.0 0x00793AD0 XB1.0 ?.
NiObject* bhkHingeConstraint::CreateObject()
{
    return new bhkHingeConstraint;
}

// FUNCTION PC1.2.1 0x008C2800 XB1.2.1 ? PC1.2 0x0071AAB0 PC1.1 0x007939E0 PC1.0 0x00793C20 XB1.0 ?.

// GLOBAL PC1.2.1 0x00BA80DC XB1.2.1 ? PC1.2 0x00B9CADC PC1.1 0x00B65708 PC1.0 0x00B4BA90 XB1.0 ?. Name src: OR PDB
UInt32 bhkHingeConstraint::iCount;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C2560 XB1.2.1 0x827D49B8 PC1.2 0x0071A810 PC1.1 0x00793780 PC1.0 0x007939C0 XB1.0 ?.
void hkHingeConstraintCinfo::LoadBinary(NiStream& arStream)
{
    hkConstraintCinfo::LoadBinary(arStream);
    hkHingeConstraintData* pd = static_cast<hkHingeConstraintData*>(pData);
    arStream.Istr().BinaryRead(&pd->m_basisA, 0x30, 0, 0);
    arStream.Istr().BinaryRead(&pd->m_basisB, 0x20, 0, 0);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C2AC0 XB1.2.1 0x827D4F18 PC1.2 0x0071AD70 PC1.1 0x00793C50 PC1.0 0x00793E90 XB1.0 ?.
void hkHingeConstraintCinfo::SaveBinary(NiStream& arStream)
{
    hkConstraintCinfo::SaveBinary(arStream);
    hkHingeConstraintData* pd = static_cast<hkHingeConstraintData*>(pData);
    NiBinaryStreamSave(&arStream.Ostr(), &pd->m_basisA, 1);
    NiBinaryStreamSave(&arStream.Ostr(), &pd->m_basisB, 1);
}

// FUNCTION PC1.2.1 0x008C2620 XB1.2.1 ? PC1.2 0x0071A8D0 PC1.1 0x00793830 PC1.0 0x00793A70 XB1.0 ?.
bhkHingeConstraint::~bhkHingeConstraint()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C2720 XB1.2.1 0x827D4BC8 PC1.2 0x0071A9D0 PC1.1 0x00793910 PC1.0 0x00793B50 XB1.0 ?.
NiObject* bhkHingeConstraint::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkHingeConstraint* pobj = new bhkHingeConstraint;
    bhkConstraint::CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Old (pre-versioned) layout of the hinge constraint cinfo.
// Type location src: inferred.
struct oldhkHingeConstraintCinfo : public oldhkConstraintCinfo
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    oldhkHingeConstraintCinfo() {}
    UInt32 pad0C;                       // 0C. Name src: inferred
    bhkVector4 m_pivotInA;                // 10. Name src: OR PDB
    bhkVector4 m_pivotInB;                // 20. Name src: OR PDB
    bhkVector4 m_axleInB;                // 30. Name src: OR PDB
    bhkVector4 m_perpToAxleInA1;                // 40. Name src: OR PDB
    bhkVector4 m_perpToAxleInA2;                // 50. Name src: OR PDB
};

#ifdef VIBLIVION
static const DiskField kOldCinfo64[] = {
    VIBLIVION_OLD_CONSTRAINT_HEAD(oldhkHingeConstraintCinfo),
    VIBLIVION_DISK_BLOCK(oldhkHingeConstraintCinfo, m_pivotInA, 0x10, 0x50),
};
static_assert(offsetof(oldhkHingeConstraintCinfo, m_perpToAxleInA2) - offsetof(oldhkHingeConstraintCinfo, m_pivotInA) == 0x40, "old cinfo tail");
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C2820 XB1.2.1 0x827D4C60 PC1.2 0x0071AAD0 PC1.1 0x00793A00 PC1.0 0x00793C40 XB1.0 ?.
void hkHingeConstraintCinfo::CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData)
{
    hkHingeConstraintData* pd = static_cast<hkHingeConstraintData*>(pData);
    hkHingeConstraintData* pnd = static_cast<hkHingeConstraintData*>(apData);
    if (!pnd)
        pnd = new hkHingeConstraintData;
    pnd->m_basisA.m_pivot = pd->m_basisA.m_pivot;
    pnd->m_basisA.m_perpToAxle1 = pd->m_basisA.m_perpToAxle1;
    pnd->m_basisA.m_perpToAxle2 = pd->m_basisA.m_perpToAxle2;
    pnd->m_basisB.m_pivot = pd->m_basisB.m_pivot;
    pnd->m_basisB.m_axle = pd->m_basisB.m_axle;
    float fScale = static_cast<BSCloningProcess&>(arCloneData).Scale.x;
    if (fScale != 1.0f)
    {
        pnd->m_basisA.m_pivot.mul4(fScale);
        pnd->m_basisB.m_pivot.mul4(fScale);
    }
    hkConstraintCinfo::CloneData(pnd, arCloneData);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C2920 XB1.2.1 0x827D4D60 PC1.2 0x0071ABD0 PC1.1 0x00793AF0 PC1.0 0x00793D30 XB1.0 ?.
void hkHingeConstraintCinfo::LoadOld(NiStream& arStream, oldhkConstraintCinfo* apInfo)
{
    oldhkHingeConstraintCinfo cinfo;
    if (!apInfo)
    {
        apInfo = (oldhkConstraintCinfo*)&cinfo;
#ifdef VIBLIVION
        bhkReadOldConstraintCinfo64(arStream, apInfo, 0x60, kOldCinfo64, VIBLIVION_DISK_COUNT(kOldCinfo64));
#else
        arStream.Istr().BinaryRead(apInfo, 0x60, 0, 0);
#endif
    }
    oldhkHingeConstraintCinfo* pOld = (oldhkHingeConstraintCinfo*)apInfo;
    hkConstraintCinfo::LoadOld(arStream, (oldhkConstraintCinfo*)pOld);
    hkHingeConstraintData* pd = static_cast<hkHingeConstraintData*>(pData);
    pOld->m_pivotInA.ToHK(pd->m_basisA.m_pivot);
    pOld->m_perpToAxleInA1.ToHK(pd->m_basisA.m_perpToAxle1);
    pOld->m_perpToAxleInA2.ToHK(pd->m_basisA.m_perpToAxle2);
    pOld->m_pivotInB.ToHK(pd->m_basisB.m_pivot);
    pOld->m_axleInB.ToHK(pd->m_basisB.m_axle);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008C25B0 XB1.2.1 0x827D4B10 PC1.2 0x0071A860 PC1.1 0x007937D0 PC1.0 0x00793A10 XB1.0 ?.
UInt32 hkHingeConstraintCinfo::CreateData()
{
    if (!pData)
        pData = new hkHingeConstraintData;
    return 0x60;
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C2B40 XB1.2.1 0x827D4FA8 PC1.2 0x0071AE30 PC1.1 0x00793CD0 PC1.0 0x00793F10 XB1.0 ?.
void hkHingeConstraintCinfo::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    hkConstraintCinfo::GetViewerStrings(apStrings);
    hkHingeConstraintData* pd = static_cast<hkHingeConstraintData*>(pData);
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
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C2CE0 XB1.2.1 0x827D52B0 PC1.2 0x0071AFD0 PC1.1 0x00793F60 PC1.0 0x007941A0 XB1.0 ?.
hkSerializableCinfo* bhkHingeConstraint::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkHingeConstraintCinfo* pNew = new hkHingeConstraintCinfo;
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
// FUNCTION PC1.2.1 F0x008C1270 XB1.2.1 ? PC1.2 0x0071ADF0 PC1.1 F0x00791B00 PC1.0 F0x0075A9D0 XB1.0 ?.
void bhkHingeConstraint::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkConstraintCinfo* pkInfo = static_cast<hkConstraintCinfo*>(pInfo);
        if (pkInfo)
            delete pkInfo;
        pInfo = 0;
    }
}
