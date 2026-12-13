// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkBallAndSocketConstraint.cpp).
#include "BSHavok/bhkBallAndSocketConstraint.h"
#include "BSHavok/bhkConstraint.h"
#include "BSHavok/bhkConvert.h"
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <hkdynamics/constraint/bilateral/ballandsocket/hkBallAndSocketConstraintData.h>
#include "Types.h"

// INIT PC1.2.1 0x00A128C0 XB1.2.1 ? PC1.2 0x00A00A40 PC1.1 0x009E4540 PC1.0 0x009D2F10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA80EC XB1.2.1 ? PC1.2 0x00B9CAEC PC1.1 0x00B65718 PC1.0 0x00B4BAA0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkBallAndSocketConstraint, bhkConstraint);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008C2FB0 XB1.2.1 0x827D5668 PC1.2 0x0071B290 PC1.1 0x00794200 PC1.0 0x00794430 XB1.0 ?.
NiObject* bhkBallAndSocketConstraint::CreateObject()
{
    return new bhkBallAndSocketConstraint;
}

// FUNCTION PC1.2.1 0x008C3130 XB1.2.1 ? PC1.2 0x0071B410 PC1.1 0x00794360 PC1.0 0x00794590 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008C3120 XB1.2.1 ? PC1.2 F0x006F8D90 PC1.1 0x00794350 PC1.0 0x00794580 XB1.0 ?.
void bhkBallAndSocketConstraint::LoadBinary(NiStream& arStream)
{
    bhkConstraint::LoadBinary(arStream);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008C2F30 XB1.2.1 ? PC1.2 F0x00719A50 PC1.1 0x00794190 PC1.0 F0x00813230 XB1.0 ?.
void hkBallAndSocketConstraintCinfo::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    hkConstraintCinfo::GetViewerStrings(apStrings);
}

// GLOBAL PC1.2.1 0x00BA80E8 XB1.2.1 ? PC1.2 0x00B9CAE8 PC1.1 0x00B65714 PC1.0 0x00B4BA9C XB1.0 ?. Name src: OR PDB
UInt32 bhkBallAndSocketConstraint::iCount;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C2E70 XB1.2.1 0x827D5530 PC1.2 0x0071B160 PC1.1 0x007940E0 PC1.0 0x00794320 XB1.0 ?.
void hkBallAndSocketConstraintCinfo::LoadBinary(NiStream& arStream)
{
    hkConstraintCinfo::LoadBinary(arStream);
    hkBallAndSocketConstraintData* pd = static_cast<hkBallAndSocketConstraintData*>(pData);
    arStream.Istr().BinaryRead(&pd->m_pivotInA, 0x10, 0, 0);
    arStream.Istr().BinaryRead(&pd->m_pivotInB, 0x10, 0, 0);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C3230 XB1.2.1 0x827D5850 PC1.2 0x0071B510 PC1.1 0x00794380 PC1.0 0x007945B0 XB1.0 ?.
void hkBallAndSocketConstraintCinfo::SaveBinary(NiStream& arStream)
{
    hkConstraintCinfo::SaveBinary(arStream);
    hkBallAndSocketConstraintData* pd = static_cast<hkBallAndSocketConstraintData*>(pData);
    NiBinaryStreamSave(&arStream.Ostr(), &pd->m_pivotInA, 1);
    NiBinaryStreamSave(&arStream.Ostr(), &pd->m_pivotInB, 1);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008C2EC0 XB1.2.1 0x827D55F8 PC1.2 0x0071B1B0 PC1.1 0x00794130 PC1.0 0x00794370 XB1.0 ?.
UInt32 hkBallAndSocketConstraintCinfo::CreateData()
{
    if (!pData)
        pData = new hkBallAndSocketConstraintData;
    return 0x30;
}

// FUNCTION PC1.2.1 0x008C2F40 XB1.2.1 ? PC1.2 0x0071B220 PC1.1 0x007941A0 PC1.0 0x007943D0 XB1.0 ?.
bhkBallAndSocketConstraint::~bhkBallAndSocketConstraint()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C3040 XB1.2.1 0x827D56B0 PC1.2 0x0071B320 PC1.1 0x00794280 PC1.0 0x007944B0 XB1.0 ?.
NiObject* bhkBallAndSocketConstraint::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkBallAndSocketConstraint* pobj = new bhkBallAndSocketConstraint;
    bhkConstraint::CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C32B0 XB1.2.1 ? PC1.2 0x0071B590 PC1.1 0x007944D0 PC1.0 0x00794700 XB1.0 ?.
hkSerializableCinfo* bhkBallAndSocketConstraint::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkBallAndSocketConstraintCinfo* pNew = new hkBallAndSocketConstraintCinfo;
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

// Pre-hkpConstraintData stream layout of a ball and socket constraint.
// Type location src: inferred.
struct oldhkBallAndSocketConstraintCinfo : public oldhkConstraintCinfo
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    oldhkBallAndSocketConstraintCinfo() {}
    UInt32 pad0C;                       // 0C. Name src: inferred
    bhkVector4 m_pivotInA;         // 10. Name src: OR PDB
    bhkVector4 m_pivotInB;         // 20. Name src: OR PDB
};

#ifdef VIBLIVION
static const DiskField kOldCinfo64[] = {
    VIBLIVION_OLD_CONSTRAINT_HEAD(oldhkBallAndSocketConstraintCinfo),
    VIBLIVION_DISK_BLOCK(oldhkBallAndSocketConstraintCinfo, m_pivotInA, 0x10, 0x20),
};
static_assert(offsetof(oldhkBallAndSocketConstraintCinfo, m_pivotInB) - offsetof(oldhkBallAndSocketConstraintCinfo, m_pivotInA) == 0x10, "old cinfo tail");
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C2D80 XB1.2.1 0x827D5460 PC1.2 0x0071B070 PC1.1 0x00794000 PC1.0 0x00794240 XB1.0 ?.
void hkBallAndSocketConstraintCinfo::CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData)
{
    hkBallAndSocketConstraintData* pd = static_cast<hkBallAndSocketConstraintData*>(pData);
    hkBallAndSocketConstraintData* pnd = apData ? static_cast<hkBallAndSocketConstraintData*>(apData) : new hkBallAndSocketConstraintData;
    pnd->m_pivotInA = pd->m_pivotInA;
    pnd->m_pivotInB = pd->m_pivotInB;
    float fScale = static_cast<BSCloningProcess&>(arCloneData).Scale.x;
    if (fScale != 1.0f)
    {
        pnd->m_pivotInA.mul4(fScale);
        pnd->m_pivotInB.mul4(fScale);
    }
    hkConstraintCinfo::CloneData(pnd, arCloneData);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C3150 XB1.2.1 0x827D5748 PC1.2 0x0071B430 PC1.1 0x007943E0 PC1.0 0x00794610 XB1.0 ?.
void hkBallAndSocketConstraintCinfo::LoadOld(NiStream& arStream, oldhkConstraintCinfo* apInfo)
{
    oldhkBallAndSocketConstraintCinfo cinfo;
    if (!apInfo)
    {
        apInfo = (oldhkConstraintCinfo*)&cinfo;
#ifdef VIBLIVION
        bhkReadOldConstraintCinfo64(arStream, apInfo, 0x30, kOldCinfo64, VIBLIVION_DISK_COUNT(kOldCinfo64));
#else
        arStream.Istr().BinaryRead(apInfo, 0x30, 0, 0);
#endif
    }
    oldhkBallAndSocketConstraintCinfo* pi = (oldhkBallAndSocketConstraintCinfo*)apInfo;
    hkConstraintCinfo::LoadOld(arStream, (oldhkConstraintCinfo*)pi);
    hkVector4 hkva;
    hkVector4 hkvb;
    static_cast<hkBallAndSocketConstraintData*>(pData)->setInBodySpace(pi->m_pivotInA.ToHK(hkva), pi->m_pivotInB.ToHK(hkvb));
}

// FUNCTION PC1.2.1 0x00535AA0 XB1.2.1 ? PC1.2 0x005359B0 PC1.1 0x0052A480 PC1.0 0x0052A9D0 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x008C1270 XB1.2.1 ? PC1.2 F0x0071ADF0 PC1.1 F0x00791B00 PC1.0 F0x0075A9D0 XB1.0 ?.
void bhkBallAndSocketConstraint::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkConstraintCinfo* pkInfo = static_cast<hkConstraintCinfo*>(pInfo);
        if (pkInfo)
            delete pkInfo;
        pInfo = 0;
    }
}
