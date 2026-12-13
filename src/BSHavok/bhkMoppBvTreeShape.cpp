// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkMoppBvTreeShape.cpp).
#include "Gamebryo2.0/CORELIBS/NiSystem/NiEndian.h"
#include "BSHavok/bhkBvTreeShape.h"
#include "BSHavok/bhkMoppBvTreeShape.h"
#include "BSHavok/bhkStream.h"
#include "BSShared/BSCloningProcess.h"
#include "Port/PortLog.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkbase/error/hkError.h>
#include <hkbase/stream/hkOstream.h>
#include <hkcollide/shape/Mopp/hkMoppFitToleranceRequirements.h>
#include <hkcollide/shape/Mopp/hkMoppUtility.h>
#include "BSHavok/hkScaledMoppBvTreeShape.h"
#include <hkinternal/collide/mopp/code/hkMoppCode.h>
#include <intrin.h>
#include <stdio.h>
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const hkMoppCode* bhkMoppBvTreeShape::GethkMoppCode()
{
    return (this && phkObject) ? (**this)->getMoppCode() : 0;
}

// INIT PC1.2.1 0x00A128E0 XB1.2.1 ? PC1.2 0x00A00A60 PC1.1 0x009E4560 PC1.0 0x009D2F30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA80F8 XB1.2.1 0x82AEC528 PC1.2 0x00B9CAF8 PC1.1 0x00B65724 PC1.0 0x00B4BAAC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkMoppBvTreeShape, bhkBvTreeShape);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008C33C0 XB1.2.1 0x827CD880 PC1.2 0x0071B6A0 PC1.1 0x007945D0 PC1.0 0x00794800 XB1.0 ?.
NiObject* bhkMoppBvTreeShape::CreateObject()
{
    return new bhkMoppBvTreeShape;
}

// FUNCTION PC1.2.1 0x008C37F0 XB1.2.1 0x827CD720 PC1.2 0x0071BAD0 PC1.1 0x007949D0 PC1.0 0x00794C00 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008C36C0 XB1.2.1 0x827CD690 PC1.2 0x0071B9A0 PC1.1 0x007948A0 PC1.0 0x00794AD0 XB1.0 ?.
void bhkMoppBvTreeShape::LinkObject(NiStream& arStream)
{
    bhkBvTreeShape::LinkObject(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008C36D0 XB1.2.1 0x827CD698 PC1.2 0x0071B9B0 PC1.1 0x007948B0 PC1.0 0x00794AE0 XB1.0 ?.
bool bhkMoppBvTreeShape::RegisterStreamables(NiStream& arStream)
{
    return bhkBvTreeShape::RegisterStreamables(arStream);
}

// GLOBAL PC1.2.1 0x00BA80F4 XB1.2.1 ? PC1.2 0x00B9CAF4 PC1.1 0x00B65720 PC1.0 0x00B4BAA8 XB1.0 ?. Name src: OR PDB
UInt32 bhkMoppBvTreeShape::iCount;

// FUNCTION PC1.2.1 0x008C3350 XB1.2.1 0x827CD720 PC1.2 0x0071B630 PC1.1 0x00794570 PC1.0 0x007947A0 XB1.0 ?.
bhkMoppBvTreeShape::~bhkMoppBvTreeShape()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x827CD820 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void bhkMoppBvTreeShape::GetCinfo(hkMoppBvTreeShapeCinfo& arInfo)
{
    bhkBvTreeShape::GetCinfo(arInfo);
    arInfo.m_code = GethkMoppCode();
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C3470 XB1.2.1 0x827CD8F8 PC1.2 0x0071B750 PC1.1 0x00794660 PC1.0 0x00794890 XB1.0 ?.
NiObject* bhkMoppBvTreeShape::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkMoppBvTreeShape* pobj = new bhkMoppBvTreeShape;
    CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C3560 XB1.2.1 0x827CD9B8 PC1.2 0x0071B840 PC1.1 0x00794740 PC1.0 0x00794970 XB1.0 ?.
void bhkMoppBvTreeShape::CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData)
{
    hkMoppBvTreeShapeCinfo* pi = QCinfoPtr();
    if (pi)
    {
        pi->fScale = static_cast<BSCloningProcess&>(arCloneData).Scale.x;
        if (pi->m_code)
            pi->m_code->addReference();
    }
    bhkBvTreeShape::CopyMembers(apDest, arCloneData);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C35B0 XB1.2.1 0x827CDA30 PC1.2 0x0071B890 PC1.1 0x00794790 PC1.0 0x007949C0 XB1.0 ?.
hkSerializableCinfo* bhkMoppBvTreeShape::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkMoppBvTreeShapeCinfo* pkInfo = new hkMoppBvTreeShapeCinfo;
        pInfo = pkInfo;
        if (phkObject)
            GetCinfo(*pkInfo);
        arCreated = true;
    }
    else
    {
        arCreated = false;
    }
    return (hkSerializableCinfo*)pInfo;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x008B6950 XB1.2.1 ? PC1.2 F0x00707970 PC1.1 F0x00757FB0 PC1.0 F0x0079AC60 XB1.0 ?.
void bhkMoppBvTreeShape::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        operator delete(pInfo);
        pInfo = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C38B0 XB1.2.1 0x827CDAD8 PC1.2 0x0071BB90 PC1.1 0x00794AA0 PC1.0 0x00794CD0 XB1.0 ?.
SInt32 bhkMoppBvTreeShape::LoadCInfo(NiStream& arStream)
{
    UInt32 uiSize = QCinfoSize();
    bool bCreated;
    hkSerializableCinfo* pi = CreateCinfo(bCreated);
    if (arStream.m_BSStreamHeader.uiVersion < 6)
    {
        uiSize -= 4;
#ifdef VIBLIVION
        bhkReadCinfoImage64(arStream, "bhkMoppBvTreeShape", pi, uiSize);
        PortLog("x64: old bhkMoppBvTreeShape in %s\n", arStream.GetFileName());
#else
        arStream.Istr().BinaryRead(pi, uiSize, 0, 0);
#endif
        const char* pname = arStream.GetFileName();
        const char* pdude = arStream.m_BSStreamHeader.pAuthor;
        if (!*pdude)
            pdude = "Please";
        char assertBuf[0x200];
        hkOstream ostr(assertBuf, 0x200, true);
        ostr << "File " << pname << " contains an old bhkMoppBvTreeShape! " << pdude << " re-export\n";
        hkError::getInstance().message(hkError::MESSAGE_WARNING, 0x234f2250, assertBuf, ".\\bhkMoppBvTreeShape.cpp", 0xd7);
    }
    else
    {
        bhkSerializable::LoadCInfo(arStream);
#ifdef XENON  // NIF data is little-endian
        NiEndian::Swap32((char*)&((hkMoppBvTreeShapeCinfo*)pi)->fScale, 1);
#endif
    }
    return uiSize;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C3640 XB1.2.1 0x827CDC38 PC1.2 0x0071B920 PC1.1 0x00794820 PC1.0 0x00794A50 XB1.0 ?.
void bhkMoppBvTreeShape::LoadBinary(NiStream& arStream)
{
    bhkBvTreeShape::LoadBinary(arStream);
    hkMoppBvTreeShapeCinfo* pi = QCinfoPtr();
    if (pi)
    {
        hkMoppCode* pc = 0;
        bhkStream::LoadBinary(arStream, pc);
        if (arStream.m_BSStreamHeader.uiVersion < 2)
        {
            pi->m_code = 0;
            pc->removeReference();
        }
        else
        {
            pi->m_code = pc;
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C36E0 XB1.2.1 0x827CD6A0 PC1.2 0x0071B9C0 PC1.1 0x007948C0 PC1.0 0x00794AF0 XB1.0 ?.
void bhkMoppBvTreeShape::SaveBinary(NiStream& arStream)
{
    bool bcreated;
    hkMoppBvTreeShapeCinfo* pi = (hkMoppBvTreeShapeCinfo*)CreateCinfo(bcreated);
    bhkBvTreeShape::SaveBinary(arStream);
    if (pi)
    {
        bhkStream::SaveBinary(arStream, pi->m_code);
        KillCinfo(bcreated);
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C3730 XB1.2.1 0x827CDCF0 PC1.2 0x0071BA10 PC1.1 0x00794910 PC1.0 0x00794B40 XB1.0 ?.
bool bhkMoppBvTreeShape::IsEqual(NiObject* apObject)
{
    bool bres = bhkBvTreeShape::IsEqual(apObject);
    if (bres)
    {
        hkMoppBvTreeShapeCinfo srcInfo;
        hkMoppBvTreeShapeCinfo dstInfo;
        GetCinfo(srcInfo);
        ((bhkMoppBvTreeShape*)apObject)->GetCinfo(dstInfo);
    }
    return bres;
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C3B30 XB1.2.1 0x827CDFE8 PC1.2 0x0071BE10 PC1.1 0x00794CD0 PC1.0 0x00794F00 XB1.0 ?.
void bhkMoppBvTreeShape::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkBvTreeShape::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    char pstr[32];
    sprintf(pstr, "0x%8X", (const_cast<hkMoppCode*>(GethkMoppCode())));
    apStrings->Add(NiGetViewerString("MoppCode", pstr));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C37B0 XB1.2.1 0x827CDD88 PC1.2 0x0071BA90 PC1.1 0x00794990 PC1.0 0x00794BC0 XB1.0 ?.
void bhkMoppBvTreeShape::PostInit(hkSerializableCinfo* apInfo)
{
    hkMoppBvTreeShapeCinfo* pkInfo = (hkMoppBvTreeShapeCinfo*)apInfo;
    if (pkInfo->m_code)
        pkInfo->m_code->removeReference();
    bhkSerializable::PostInit(apInfo);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C3A10 XB1.2.1 0x827CDEE8 PC1.2 0x0071BCF0 PC1.1 0x00794BE0 PC1.0 0x00794E10 XB1.0 ?.
void bhkMoppBvTreeShape::Init(hkSerializableCinfo* arInfo)
{
    if (arInfo)
    {
        hkMoppBvTreeShapeCinfo* ci = (hkMoppBvTreeShapeCinfo*)arInfo;
        if (!ci->m_code)
        {
            hkMoppFitToleranceRequirements req;
            ci->m_code = hkMoppUtility::buildCode(ci->m_shapeCollection, req);
        }
        hkScaledMoppBvTreeShape* po = new hkScaledMoppBvTreeShape(ci->m_shapeCollection, ci->m_code, ci->fScale);
        SethkObject(po);
        po->removeReference();
        PostInit(arInfo);
    }
}
