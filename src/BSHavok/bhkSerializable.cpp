// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkSerializable.cpp).
#include "BSHavok/bhkConstraint.h"
#include "BSHavok/bhkSerializable.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkbase/memory/hkMemory.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <intrin.h>
#include "TESShared/GlobalFunc.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"
#include <xmmintrin.h>
#include "BSHavok/bhkRefObject.h"
#include <stdio.h>
#include "TESShared/DiskLayout.h"
#include "Port/PortLog.h"

// INIT PC1.2.1 0x00A12160 XB1.2.1 ? PC1.2 0x00A002E0 PC1.1 0x009DCE10 PC1.0 0x009CB7C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7C00 XB1.2.1 0x82AEC100 PC1.2 0x00B9C600 PC1.1 0x00B62900 PC1.0 0x00B48C80 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkSerializable, bhkRefObject);

// Name src: EXE.
// FUNCTION PC1.2.1 0x0047DC70 XB1.2.1 0x821AD0F8 PC1.2 0x0047DAA0 PC1.1 0x00478480 PC1.0 0x00478580 XB1.0 ?.
template class NiTMapBase<DFALL<VertexDist>,unsigned int,VertexDist>;

// INIT PC1.2.1 0x00A12180 XB1.2.1 ? PC1.2 0x00A00300 PC1.1 0x009DCE30 PC1.0 0x009CB7E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7C80 XB1.2.1 ? PC1.2 0x00B9C680 PC1.1 0x00B62980 PC1.0 0x00B48D00 XB1.0 ?. Name src: OR PDB
NiCriticalSection bhkSerializable::CloneCrit;

// FUNCTION PC1.2.1 0x0089D780 XB1.2.1 0x827AA290 PC1.2 0x006F5BC0 PC1.1 0x0072A930 PC1.0 0x0072ABE0 XB1.0 ?.
bhkSerializable::~bhkSerializable()
{
    operator delete(pInfo);
    pInfo = 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0089D610 XB1.2.1 0x827AA0F8 PC1.2 0x006F5A60 PC1.1 0x0072A7E0 PC1.0 0x0072AA70 XB1.0 ?.
void bhkSerializable::CopyMembers(bhkSerializable* pDest, NiCloningProcess& arCloneData)
{
    NiObject::CopyMembers(pDest, arCloneData);
    bool bcreated;
    hkSerializableCinfo* pinfo = CreateCinfo(bcreated);
    pDest->Init(pinfo);
    KillCinfo(true);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0089D650 XB1.2.1 0x827AA178 PC1.2 0x006F5AA0 PC1.1 0x0072A820 PC1.0 0x0072AAB0 XB1.0 ?.
void bhkSerializable::LoadBinary(NiStream& arStream)
{
    NiObject::LoadBinary(arStream);
    LoadCInfo(arStream);
}

#ifdef VIBLIVION
// .nif files hold the 32-bit image of each cinfo struct; bhkCinfoLayout64.inl maps it onto the 64-bit layout.
struct bhkCinfoLayout64
{
    const char* pClassName;
    UInt32 uiSize;
    const DiskField* pFields;
    UInt32 uiCount;
};
#include "BSHavok/bhkCinfoLayout64.inl"

static const bhkCinfoLayout64* FindCinfoLayout64(const char* apClassName)
{
    for (UInt32 i = 0; i < VIBLIVION_DISK_COUNT(kCinfoLayouts64); i++)
    {
        if (!strcmp(kCinfoLayouts64[i].pClassName, apClassName))
            return &kCinfoLayouts64[i];
    }
    return 0;
}

void bhkReadCinfoImage64(NiStream& arStream, const char* pName, void* apInfo, SInt32 isize)
{
    UInt8 aucImage[0x100];
    if (isize > (SInt32)sizeof(aucImage))
        isize = sizeof(aucImage);
    arStream.Istr().BinaryRead(aucImage, isize, 0, 0);
    const bhkCinfoLayout64* pLayout = FindCinfoLayout64(pName);
    if (pLayout && (UInt32)isize <= pLayout->uiSize)
        DiskToMem(apInfo, aucImage, isize, pLayout->pFields, pLayout->uiCount);
    else
    {
        static bool bWarned = false;
        if (!bWarned)
        {
            bWarned = true;
            PortLog("x64: no cinfo layout for %s (%d bytes); copied raw\n", pName, (int)isize);
        }
        memcpy(apInfo, aucImage, isize);
    }
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0089D670 XB1.2.1 0x827AA2E0 PC1.2 0x006F5AC0 PC1.1 0x0072A840 PC1.0 0x0072AAD0 XB1.0 ?.
SInt32 bhkSerializable::LoadCInfo(NiStream& arStream)
{
    bool bCreated;
    hkSerializableCinfo* pi = CreateCinfo(bCreated);
    SInt32 isize = 0;
    if (pi)
    {
        isize = QCinfoSize();
#ifdef VIBLIVION
        bhkReadCinfoImage64(arStream, GetRTTI()->GetName(), pi, isize);
#else
        arStream.Istr().BinaryRead(pi, isize, 0, 0);
#endif
    }
    return isize;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0089D6C0 XB1.2.1 0x827AA1C8 PC1.2 0x006F5B10 PC1.1 0x0072A890 PC1.0 0x0072AB20 XB1.0 ?.
void bhkSerializable::LinkObject(NiStream& arStream)
{
    NiObject::LinkObject(arStream);
    if (pInfo)
        Init((hkSerializableCinfo*)pInfo);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0089D7B0 XB1.2.1 0x827AA400 PC1.2 0x006F5BF0 PC1.1 0x0072A960 PC1.0 0x0072AC10 XB1.0 ?.
void bhkSerializable::SaveBinary(NiStream& arStream)
{
    bool bcreated;
    hkSerializableCinfo* pi = CreateCinfo(bcreated);
    NiObject::SaveBinary(arStream);
    if (pi)
    {
        SInt32 isize = QCinfoSize();
        arStream.Ostr().NiBinaryStream::Write(pi, isize);
        KillCinfo(bcreated);
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0089D6F0 XB1.2.1 ? PC1.2 F0x009744E0 PC1.1 F0x00777F10 PC1.0 0x0072AB50 XB1.0 ?.
bool bhkSerializable::IsEqual(NiObject* apObject)
{
    return bhkRefObject::IsEqual(apObject);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0089D820 XB1.2.1 0x827AA4A0 PC1.2 0x006F5C60 PC1.1 0x0072A9C0 PC1.0 0x0072AC70 XB1.0 ?.
void bhkSerializable::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkRefObject::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089D700 XB1.2.1 0x827AA218 PC1.2 0x006F5B40 PC1.1 0x0072A8B0 PC1.0 0x0072AB60 XB1.0 ?.
void bhkSerializable::Kill()
{
    if (phkObject)
        SethkObject(0);
    KillCinfo(true);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0089D720 XB1.2.1 0x827AA278 PC1.2 0x006F5B60 PC1.1 0x0072A8D0 PC1.0 0x0072AB80 XB1.0 ?.
void bhkSerializable::PostInit(hkSerializableCinfo* apInfo)
{
    KillCinfo(true);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0089D730 XB1.2.1 0x827AA360 PC1.2 0x006F5B70 PC1.1 0x0072A8E0 PC1.0 0x0072AB90 XB1.0 ?.
void bhkSerializable::SethkObject(hkReferencedObject* aphkObject)
{
    hkReferencedObject* ps = this ? phkObject : 0;
    if (aphkObject == ps)
        return;
    if (ps)
    {
        ahkWorld* pWorld = (ahkWorld*)GethkWorld();
        if (pWorld && pWorld->getUserData())
            Remove();
    }
    bhkRefObject::SethkObject(aphkObject);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x008B6950 XB1.2.1 0x827C1C20 PC1.2 F0x00707970 PC1.1 F0x00757FB0 PC1.0 F0x0079AC60 XB1.0 ?.
void bhkSerializable::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        operator delete(pInfo);
        pInfo = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00A27B40 XB1.2.1 ? PC1.2 0x00A26610 PC1.1 0x009FA830 PC1.0 0x009E91C0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0047DD50 XB1.2.1 ? PC1.2 0x0047DB80 PC1.1 0x00476400 PC1.0 0x004764E0 XB1.0 ?.
bhkVector4& bhkVector4::NI2HK(const NiPoint3& arSrc)
{
    float dScale = 0.1428767293691635f;
    fX = arSrc.x * dScale;
    fY = arSrc.y * dScale;
    fZ = arSrc.z * dScale;
    fW = 0.0f;
    return *this;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x0047DCD0 XB1.2.1 0x82286EB8 PC1.2 0x0047DB00 PC1.1 0x00476390 PC1.0 0x00476470 XB1.0 ?.
bhkVector4& bhkVector4::FromHK(const hkVector4* apSrc)
{
    fX = apSrc->getSimdAt(0);
    fY = apSrc->getSimdAt(1);
    fZ = apSrc->getSimdAt(2);
    fW = apSrc->getSimdAt(3);
    return *this;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006E7270 XB1.2.1 0x826910B0 PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 0x0072AB40 XB1.0 ?.
bool bhkSerializable::RegisterStreamables(NiStream& arStream)
{
    return NiObject::RegisterStreamables(arStream);
}
