// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkPointToPathConstraint.cpp).
#include "BSHavok/bhkPointToPathConstraint.h"
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Types.h"

// INIT PC1.2.1 0x00A13E20 XB1.2.1 ? PC1.2 0x00A01FA0 PC1.1 0x009EBD40 PC1.0 0x009DA6F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA8510 XB1.2.1 ? PC1.2 0x00B9CF10 PC1.1 0x00B67774 PC1.0 0x00B4DAF4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkPointToPathConstraint, bhkConstraint);

// Old on-disk layout of the constraint data (0xA0 bytes).
struct __declspec(align(16)) oldhkPointToPathConstraintCinfo : public oldhkConstraintCinfo
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline oldhkPointToPathConstraintCinfo() {}
    UInt8 m_ucOrientation;              // 0C
#if OBLIVION_VERSION < OBLIVION_1_2_0214  // 1.0/1.1 LoadOld have no /GS cookie: no char array here
    UInt8 pad0D, pad0E, pad0F;          // 0D
    UInt32 pad10;                       // 10
    float m_fMaxFriction;               // 14
    UInt32 pad18, pad1C;                // 18
#else
    UInt8 pad0D[7];                     // 0D
    float m_fMaxFriction;               // 14
    UInt8 pad18[8];                     // 18
#endif
    hkTransform m_transforms[2];        // 20
};

#ifdef VIBLIVION
static const DiskField kOldCinfo64[] = {
    VIBLIVION_OLD_CONSTRAINT_HEAD(oldhkPointToPathConstraintCinfo),
    VIBLIVION_DISK_FIELD(oldhkPointToPathConstraintCinfo, m_ucOrientation, 0xC),
    VIBLIVION_DISK_FIELD(oldhkPointToPathConstraintCinfo, m_fMaxFriction, 0x14),
    VIBLIVION_DISK_BLOCK(oldhkPointToPathConstraintCinfo, m_transforms, 0x20, 0x80),
};
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00926720 XB1.2.1 0x8284E370 PC1.2 0x0077EA10 PC1.1 0x008132E0 PC1.0 0x00813240 XB1.0 ?.
void hkPointToPathConstraintCinfo::CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData)
{
    hkPointToPathConstraintData* pd = static_cast<hkPointToPathConstraintData*>(pData);
    hkPointToPathConstraintData* pnd = static_cast<hkPointToPathConstraintData*>(apData);
    if (!pnd)
        pnd = new hkPointToPathConstraintData;
    pnd->m_maxFrictionForce = pd->m_maxFrictionForce;
    pnd->m_angularConstrainedDOF = pd->m_angularConstrainedDOF;
    pnd->m_transform_OS_KS[0] = pd->m_transform_OS_KS[0];
    pnd->m_transform_OS_KS[1] = pd->m_transform_OS_KS[1];
    float fscale = static_cast<BSCloningProcess&>(arCloneData).Scale.x;
    if (fscale != 1.0f)
    {
        pnd->m_transform_OS_KS[0].getTranslation().mul4(fscale);
        pnd->m_transform_OS_KS[1].getTranslation().mul4(fscale);
    }
    hkConstraintCinfo::CloneData(pnd, arCloneData);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00926860 XB1.2.1 0x8284E4B8 PC1.2 0x0077EB50 PC1.1 0x00813410 PC1.0 0x00813370 XB1.0 ?.
void hkPointToPathConstraintCinfo::LoadBinary(NiStream& arStream)
{
    hkConstraintCinfo::LoadBinary(arStream);
    hkPointToPathConstraintData* pd = static_cast<hkPointToPathConstraintData*>(pData);
    NiStreamLoadBinary(arStream, pd->m_maxFrictionForce);
    NiStreamLoadBinary(arStream, pd->m_angularConstrainedDOF);
    arStream.Istr().BinaryRead(&pd->m_transform_OS_KS[0], 0x40, 0, 0);
    arStream.Istr().BinaryRead(&pd->m_transform_OS_KS[1], 0x40, 0, 0);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x009268F0 XB1.2.1 0x8284E5E8 PC1.2 0x0077EBE0 PC1.1 0x00813490 PC1.0 0x008133F0 XB1.0 ?.
void hkPointToPathConstraintCinfo::SaveBinary(NiStream& arStream)
{
    hkConstraintCinfo::SaveBinary(arStream);
    hkPointToPathConstraintData* pd = static_cast<hkPointToPathConstraintData*>(pData);
    NiStreamSaveBinary(arStream, pd->m_maxFrictionForce);
    NiStreamSaveBinary(arStream, pd->m_angularConstrainedDOF);
    NiBinaryStreamSave(&arStream.Ostr(), &pd->m_transform_OS_KS[0], 1);
    NiBinaryStreamSave(&arStream.Ostr(), &pd->m_transform_OS_KS[1], 1);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00926990 XB1.2.1 0x8284E6A8 PC1.2 0x0077EC80 PC1.1 0x00813530 PC1.0 0x00813490 XB1.0 ?.
void hkPointToPathConstraintCinfo::LoadOld(NiStream& arStream, oldhkConstraintCinfo* apInfo)
{
    oldhkPointToPathConstraintCinfo cinfo;
    if (!apInfo)
    {
        apInfo = (oldhkConstraintCinfo*)&cinfo;
#ifdef VIBLIVION
        bhkReadOldConstraintCinfo64(arStream, apInfo, 0xA0, kOldCinfo64, VIBLIVION_DISK_COUNT(kOldCinfo64));
#else
        arStream.Istr().BinaryRead(apInfo, 0xA0, 0, 0);
#endif
    }
    oldhkPointToPathConstraintCinfo* pi = (oldhkPointToPathConstraintCinfo*)apInfo;
    hkConstraintCinfo::LoadOld(arStream, (oldhkConstraintCinfo*)pi);
    hkPointToPathConstraintData* pd = static_cast<hkPointToPathConstraintData*>(pData);
    pd->m_maxFrictionForce = pi->m_fMaxFriction;
    pd->m_angularConstrainedDOF = (hkPointToPathConstraintData::OrientationConstraintType)pi->m_ucOrientation;
    pd->m_transform_OS_KS[0] = pi->m_transforms[0];
    pd->m_transform_OS_KS[1] = pi->m_transforms[1];
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009266B0 XB1.2.1 0x8284E300 PC1.2 0x0077E9A0 PC1.1 0x00813270 PC1.0 0x008131C0 XB1.0 ?.
UInt32 hkPointToPathConstraintCinfo::CreateData()
{
    if (!pData)
        pData = new hkPointToPathConstraintData;
    return 0xA0;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x008C2F30 XB1.2.1 ? PC1.2 F0x00719A50 PC1.1 F0x00794190 PC1.0 0x00813230 XB1.0 ?.
void hkPointToPathConstraintCinfo::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    hkConstraintCinfo::GetViewerStrings(apStrings);
}
