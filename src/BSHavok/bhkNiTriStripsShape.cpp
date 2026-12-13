// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkNiTriStripsShape.cpp).
#include "BSHavok/bhkNiTriStripsShape.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkSphereRepShape.h"
#include "BSHavok/bhkConvexShape.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/hkNiTriStripsShape.h"
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include <hkbase/error/hkError.h>
#include <hkbase/stream/hkOstream.h>
#include <hkcollide/shape/hkShape.h>
#include <math.h>
#include "Oblivion/AI/MobileObject.h"
#include "Port/PortLog.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "TESShared/DiskLayout.h"
#include "Types.h"
#include "BSHavok/bhkCharacterListener.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"

// INIT PC1.2.1 0x00A12980 XB1.2.1 ? PC1.2 0x00A00B00 PC1.1 0x009E4600 PC1.0 0x009D2FD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA8130 XB1.2.1 0x82AEC61C PC1.2 0x00B9CB30 PC1.1 0x00B6575C PC1.0 0x00B4BAE4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkNiTriStripsShape, bhkShapeCollection);
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008C62B0 XB1.2.1 0x827D9BE8 PC1.2 0x0071E590 PC1.1 0x007971C0 PC1.0 0x00797390 XB1.0 ?.
NiObject* bhkNiTriStripsShape::CreateObject()
{
    return new bhkNiTriStripsShape;
}

// FUNCTION PC1.2.1 0x008C65B0 XB1.2.1 0x827D9B00 PC1.2 0x0071E890 PC1.1 0x00797490 PC1.0 0x00797670 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C5430 XB1.2.1 0x827D9AC0 PC1.2 0x0071D710 PC1.1 0x007963B0 PC1.0 0x00797640 XB1.0 ?.
bool bhkNiTriStripsShape::CanShare(NiCloningProcess& arCloneData)
{
    return bhkShape::CanShare(arCloneData);
}

// GLOBAL PC1.2.1 0x00BA812C XB1.2.1 ? PC1.2 0x00B9CB2C PC1.1 0x00B65758 PC1.0 0x00B4BAE0 XB1.0 ?. Name src: OR PDB
UInt32 bhkNiTriStripsShape::iCount;

// Null part used by the retail conditional part lookup.
// INIT PC1.2.1 0x00A129A0 XB1.2.1 ? PC1.2 0x00A00B20 PC1.1 0x009E4620 PC1.0 0x009D2FF0 XB1.0 ?.
// DEST PC1.2.1 0x00A27B50 XB1.2.1 ? PC1.2 0x00A26620 PC1.1 0x009FA980 PC1.0 0x009E9310 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA8138 XB1.2.1 0x82AEC624 PC1.2 0x00B9CB38 PC1.1 0x00B65764 PC1.0 0x00B4BAEC XB1.0 ?. Name src: OR PDB
NiPointer<NiObject> bhkNiTriStripsShape::EmptySubpart;

// FUNCTION PC1.2.1 0x008C6240 XB1.2.1 0x827D9B00 PC1.2 0x0071E520 PC1.1 0x00797160 PC1.0 0x00797330 XB1.0 ?.
bhkNiTriStripsShape::~bhkNiTriStripsShape()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C6360 XB1.2.1 0x827D9C60 PC1.2 0x0071E640 PC1.1 0x00797250 PC1.0 0x00797420 XB1.0 ?.
NiObject* bhkNiTriStripsShape::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkNiTriStripsShape* pobj = new bhkNiTriStripsShape;
    CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C6450 XB1.2.1 0x827D9D20 PC1.2 0x0071E730 PC1.1 0x00797330 PC1.0 0x00797500 XB1.0 ?.
void bhkNiTriStripsShape::CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData)
{
    bool bcreated;
    hkNiTriStripsShapeCinfo* pi = (hkNiTriStripsShapeCinfo*)CreateCinfo(bcreated);
    if (pi)
    {
        BSCloningProcess& rScale = static_cast<BSCloningProcess&>(arCloneData);
        pi->Scale(0) = rScale.Scale.x;
        pi->Scale(1) = rScale.Scale.y;
        pi->Scale(2) = rScale.Scale.z;
        pi->Scale(3) = 0.0f;
    }
    bhkShape::CopyMembers(apDest, arCloneData);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C64A0 XB1.2.1 0x827D9D90 PC1.2 0x0071E780 PC1.1 0x00797380 PC1.0 0x00797550 XB1.0 ?.
void bhkNiTriStripsShape::Init(hkSerializableCinfo* apInfo)
{
    if (apInfo)
    {
        hkNiTriStripsShape* po = new hkNiTriStripsShape(*(hkNiTriStripsShapeCinfo*)apInfo);
        SethkObject(po);
        po->removeReference();
        PostInit(apInfo);
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008C65D0 XB1.2.1 0x827D9F20 PC1.2 0x0071E8B0 PC1.1 0x007974B0 PC1.0 0x00797690 XB1.0 ?.
bool bhkNiTriStripsShape::RegisterStreamables(NiStream& arStream)
{
    int iparts = GetNumSubparts();
    for (int I = 0; I < iparts; ++I)
    {
        hkNiTriStripsData& rdata = GetSubpartAt(I);
        if (rdata.spGeom)
            rdata.spGeom->RegisterStreamables(arStream);
    }
    return bhkShapeCollection::RegisterStreamables(arStream);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C7D60 XB1.2.1 0x827DB898 PC1.2 0x00720040 PC1.1 0x00798BE0 PC1.0 0x00798DC0 XB1.0 ?.
void bhkNiTriStripsShape::SaveBinary(NiStream& arStream)
{
    bool bcreated;
    hkNiTriStripsShapeCinfo* pi = (hkNiTriStripsShapeCinfo*)CreateCinfo(bcreated);
    NiTLargeArray<hkNiTriStripsData> arrayCopy(0, 1);
    int iparts = 0;
    if (pi)
    {
        iparts = pi->pShapesA.m_uiSize;
        for (int I = 0; I < iparts; I++)
        {
            const hkNiTriStripsData& kData = pi->getAt(I);
            arrayCopy.Add(kData);
        }
        ((bhkNiTriStripsPartArray*)&pi->pShapesA)->RemoveAll();
        pi->pShapesA.SetSize(0);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        pi->m_radius = hkConvexShapeDefaultRadius; // 1.0/1.1 read the default radius global
#else
        pi->m_radius = 0.1f;
#endif
    }
    bhkShape::SaveBinary(arStream);
    NiStreamSaveBinary(arStream.Ostr(), iparts);
    for (int I = 0; I < iparts; I++)
        arStream.SaveLinkID(arrayCopy.m_pBase[I].spGeom);
    NiStreamSaveBinary(arStream.Ostr(), iparts);
    for (int I = 0; I < iparts; I++)
    {
        UInt32 ifilter = arrayCopy.m_pBase[I].iFilter;
        NiStreamSaveBinary(arStream.Ostr(), ifilter);
    }
    KillCinfo(bcreated);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008C6880 XB1.2.1 ? PC1.2 0x0071EB60 PC1.1 0x00797770 PC1.0 0x00797950 XB1.0 ?.
hkNiTriStripsData& hkNiTriStripsData::operator=(const hkNiTriStripsData& rkOther)
{
    spGeom = rkOther.spGeom;
    iFilter = rkOther.iFilter;
    return *this;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008C6630 XB1.2.1 0x827D9FD8 PC1.2 0x0071E910 PC1.1 0x00797510 PC1.0 0x007976F0 XB1.0 ?.
bool bhkNiTriStripsShape::IsEqual(NiObject* apObject)
{
    bhkNiTriStripsShape* pOther = (bhkNiTriStripsShape*)apObject;
    bool bres = bhkShape::IsEqual(apObject);
    if (bres)
    {
        bres = GetNumSubparts() == pOther->GetNumSubparts();
    }
    return bres;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C6680 XB1.2.1 0x827DA070 PC1.2 0x0071E960 PC1.1 0x00797560 PC1.0 0x00797740 XB1.0 ?.
void bhkNiTriStripsShape::BuildDisplayGeometry(NiNode* apNode)
{
    int iparts = GetNumSubparts();
    for (int I = 0; I < iparts; I++)
    {
        const hkNiTriStripsData& rdata = GetSubpartAt(I);
        NiTriStripsData* ptsd = rdata.spGeom;
        if (ptsd)
            ptsd = ptsd->IsKindOf(&NiTriStripsData::ms_RTTI) ? ptsd : 0;
        if (!ptsd)
            continue;
        NiTriStrips* ptri = new NiTriStrips(ptsd);
        ptri->SetName("bhkNiTriStripsShape");
        ptri->SetScale(GetScale());
        SetupColor(ptri);
        NiMaterialProperty* pmat = (NiMaterialProperty*)ptri->GetProperty(NiProperty::MATERIAL);
        if (pmat)
        {
            UInt32 imat = rdata.GetMaterial();
            NiColor clr(0.0f, 0.0f, 0.0f);
            GetMaterialColor((MATERIAL_TYPE)imat, clr);
            pmat->SetEmissiveColor(clr);
        }
        apNode->AttachChild(ptri, false);
    }
}

// FUNCTION PC1.2.1 0x008C6990 XB1.2.1 ? PC1.2 0x0071EC70 PC1.1 0x00797880 PC1.0 0x00797A60 XB1.0 ?.
template NiTLargeArray<hkNiTriStripsData>::~NiTLargeArray();

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008C68D0 XB1.2.1 0x827DA280 PC1.2 0x0071EBB0 PC1.1 0x007977C0 PC1.0 0x007979A0 XB1.0 ?.
template <>
void NiTLargeArray<hkNiTriStripsData>::SetAt(UInt32 index, const hkNiTriStripsData& element)
{
    if (index >= m_uiSize)
    {
        m_uiSize = index + 1;
        if (element != 0)
            m_uiESize++;
    }
    else
    {
        if (element != 0)
        {
            if (m_pBase[index] == 0)
                m_uiESize++;
        }
        else if (m_pBase[index] != 0)
        {
            m_uiESize--;
        }
    }
    m_pBase[index] = element;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x008C6BE0 XB1.2.1 0x827DAF60 PC1.2 0x0071EEC0 PC1.1 0x00797AB0 PC1.0 0x00797C90 XB1.0 ?.
void bhkNiTriStripsPartArray::RemoveAll()
{
    for (UInt32 i = 0; i < m_uiSize; ++i)
    {
        hkNiTriStripsData kEmpty;
        hkNiTriStripsData* pPart = &m_pBase[i];
        pPart->spGeom = kEmpty.spGeom;
        pPart->iFilter = kEmpty.iFilter;
    }
    m_uiSize = 0;
    m_uiESize = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkNiTriStripsShape::GetCinfo(hkNiTriStripsShapeCinfo& arInfo)
{
    bhkShapeCollection::GetCinfo(arInfo);
    if (phkObject)
        static_cast<hkNiTriStripsShape*>(phkObject)->getCinfo(arInfo);
    else
        arInfo.Scale(2) = arInfo.Scale(1) = arInfo.Scale(0) = 1.0f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C6CE0 XB1.2.1 0x827DAFD0 PC1.2 0x0071EFC0 PC1.1 0x00797B90 PC1.0 0x00797D70 XB1.0 ?.
hkSerializableCinfo* bhkNiTriStripsShape::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkNiTriStripsShapeCinfo* pkInfo = new hkNiTriStripsShapeCinfo;
        pInfo = pkInfo;
        if (phkObject)
            GetCinfo(*pkInfo);
        arCreated = true;
    }
    else
        arCreated = false;
    return (hkSerializableCinfo*)pInfo;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C6560 XB1.2.1 0x827D9E58 PC1.2 0x0071E840 PC1.1 0x00797420 PC1.0 0x007975F0 XB1.0 ?.
SInt32 bhkNiTriStripsShape::LoadCInfo(NiStream& arStream)
{
    bool bCreated;
    hkSerializableCinfo* pi = CreateCinfo(bCreated);
    SInt32 isize = 0;
    if (pi)
    {
        isize = QCinfoSize();
        if (arStream.m_BSStreamHeader.uiVersion < 4)
            isize -= 0x10;
#ifdef VIBLIVION
        bhkReadCinfoImage64(arStream, "bhkNiTriStripsShape", pi, isize);
#else
        arStream.Istr().BinaryRead(pi, isize, 0, 0);
#endif
    }
    return isize;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008C69C0 XB1.2.1 0x827DAD68 PC1.2 0x0071ECA0 PC1.1 0x007978B0 PC1.0 0x00797A90 XB1.0 ?.
template void NiTLargeArray<hkNiTriStripsData>::SetSize(UInt32 size);

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008C7C20 XB1.2.1 0x827DB7A0 PC1.2 0x0071FF00 PC1.1 0x00798AB0 PC1.0 0x00798C90 XB1.0 ?.
void bhkNiTriStripsShape::LinkObject(NiStream& arStream)
{
    hkNiTriStripsShapeCinfo* pi = QCinfoPtr();
    if (pi)
    {
        UInt32 ilinks = arStream.GetNumberOfLinkIDs();
        if (arStream.m_BSStreamHeader.uiVersion < 2)
        {
            bhkNiTriStripsPartArray* pParts = (bhkNiTriStripsPartArray*)&pi->pShapesA;
            pParts->SetSize(ilinks);
            for (UInt32 i = 0; i < ilinks; i++)
            {
                hkNiTriStripsData data;
                UInt32 uiIndex = pParts->m_uiSize;
                if (uiIndex >= pParts->m_uiMaxSize)
                    pParts->SetSize(pParts->m_uiGrowBy + uiIndex);
                pParts->SetAt(uiIndex, data);
            }
        }
        for (UInt32 i = 0; i < ilinks; ++i)
        {
            NiObject* pStrips = arStream.GetObjectFromLinkID();
            pi->pShapesA.m_pBase[i].spGeom = (NiTriStripsData*)pStrips;
        }
    }
    bhkShape::LinkObject(arStream);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C6820 XB1.2.1 0x827DA220 PC1.2 0x0071EB00 PC1.1 0x00797710 PC1.0 0x007978F0 XB1.0 ?.
MATERIAL_TYPE bhkNiTriStripsShape::QSubMaterial(UInt32 aiKey)
{
    if (aiKey == 0xFFFFFFFF)
        return (MATERIAL_TYPE)eMaterial;
    const hkNiTriStripsData& rdata = GetSubpart(aiKey);
    return (MATERIAL_TYPE)rdata.GetMaterial();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C7F50 XB1.2.1 0x827DBAB0 PC1.2 0x00720230 PC1.1 0x00798DB0 PC1.0 0x00798F90 XB1.0 ?.
void bhkNiTriStripsShape::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkNiTriStripsShapeCinfo* pi = (hkNiTriStripsShapeCinfo*)pInfo;
        if (pi)
        {
            pi->~hkNiTriStripsShapeCinfo();
            hkNiTriStripsShapeCinfo::operator delete(pi);
        }
        pInfo = 0;
    }
}

// Display names of the shape materials.

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int bhkNiTriStripsShape::GetNumSubparts()
{
    hkNiTriStripsShape* pm = **this;
    if (pm)
        return pm->getNumSubparts();
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkNiTriStripsData& bhkNiTriStripsShape::GetSubpartAt(int aiAt)
{
    hkNiTriStripsShape* pm = **this;
    if (pm)
        return pm->getSubpartAt(aiAt);
    return *(hkNiTriStripsData*)&EmptySubpart;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const hkNiTriStripsData& bhkNiTriStripsShape::GetSubpart(UInt32 aiKey)
{
    hkNiTriStripsShape* pm = **this;
    if (pm)
        return pm->getSubPart(aiKey);
    return *(hkNiTriStripsData*)&EmptySubpart;
}

// FUNCTION PC1.2.1 F0x00536DD0 XB1.2.1 ? PC1.2 F0x006E41B0 PC1.1 F0x007A2680 PC1.0 F0x007058B0 XB1.0 ?.
// FUNCTION PC1.2.1 F0x00536DD0 XB1.2.1 ? PC1.2 F0x006E41B0 PC1.1 F0x007A2680 PC1.0 F0x007058B0 XB1.0 ?.
// FUNCTION PC1.2.1 F0x00536DD0 XB1.2.1 ? PC1.2 F0x006E41B0 PC1.1 F0x007A2680 PC1.0 F0x007058B0 XB1.0 ?.
// FUNCTION PC1.2.1 F0x00536DD0 XB1.2.1 ? PC1.2 F0x006E41B0 PC1.1 F0x007A2680 PC1.0 F0x007058B0 XB1.0 ?.
// FUNCTION PC1.2.1 F0x008BAD10 XB1.2.1 ? PC1.2 F0x007130A0 PC1.1 F0x007A2680 PC1.0 F0x007058B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x008C6E80 XB1.2.1 0x827DA588 PC1.2 0x0071F160 PC1.1 0x00797D30 PC1.0 0x00797F10 XB1.0 ?.

#ifdef VIBLIVION
// Old bhkMeshShape block, 32-bit image (0xC0 bytes); arrays at +0x24 skipped so their disk pointers are never freed.
static const DiskField kOldMeshShapeCinfo64[] = {
    VIBLIVION_DISK_FIELD(hkMeshShapeCinfo, m_userData, 0x0),
    VIBLIVION_DISK_FIELD(hkMeshShapeCinfo, m_radius, 0x4),
    VIBLIVION_DISK_FIELD(hkMeshShapeCinfo, m_scaling, 0x10),
    VIBLIVION_DISK_FIELD(hkMeshShapeCinfo, m_numBitsForSubpartIndex, 0x20),
};
#endif

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C74F0 XB1.2.1 0x827DB0B0 PC1.2 0x0071F7D0 PC1.1 0x007983A0 PC1.0 0x00798580 XB1.0 ?.
void bhkNiTriStripsShape::LoadBinary(NiStream& arStream)
{
    hkNiTriStripsShapeCinfo* pi = QCinfoPtr();
    if (arStream.m_BSStreamHeader.uiVersion < 2)
    {
        // Old files stored a bhkMeshShape build block: warn, read it raw and keep only its material.
        const char* pcFile = arStream.GetFileName();
        const char* pdude = arStream.m_BSStreamHeader.pAuthor;
        if (!*pdude)
            pdude = "Please";
        {
            char assertBuf[0x200];
            hkOstream ostr(assertBuf, 0x200, true);
            ostr << "File " << pcFile << " contains an old bhkMeshShape! " << pdude << " re-export\n";
            hkError::getInstance().message(hkError::MESSAGE_WARNING, 0x234f2250, assertBuf, ".\\bhkNiTriStripsShape.cpp", 0x113);
        }
        NiObject::LoadBinary(arStream);
        hkMeshShapeCinfo cmi;
#ifdef VIBLIVION
        UInt8 aucImage[0xC0];
        arStream.Istr().BinaryRead(aucImage, sizeof(aucImage), 0, 0);
        DiskToMem(&cmi, aucImage, sizeof(aucImage), kOldMeshShapeCinfo64, VIBLIVION_DISK_COUNT(kOldMeshShapeCinfo64));
        PortLog("x64: old bhkMeshShape in %s\n", arStream.GetFileName());
#else
        arStream.Istr().BinaryRead(&cmi, 0xC0, 0, 0);
#endif
        if (pi)
        {
            cmi.RebuildFrom();
            pi->m_radius = cmi.m_radius;
            if (cmi.m_userData >= 0x1F)
                cmi.m_userData = 0;
            eMaterial = cmi.m_userData;
            pi->m_userData = 0;
            pi->m_radius = hkConvexShapeCinfo::fDefaultRadius;
        }
        arStream.ReadMultipleLinkIDs();
        return;
    }
    bhkShapeCollection::LoadBinary(arStream);
    arStream.ReadMultipleLinkIDs();
    int iparts = 0;
    NiStreamLoadBinary(arStream, iparts);
    if (!pi)
        return;
    for (int I = 0; I < iparts; I++)
    {
        hkNiTriStripsData data;
        NiStreamLoadBinary(arStream, data.iFilter);
        if (arStream.m_BSStreamHeader.uiVersion < 9 && (data.iFilter & 0x20))
            data.iFilter = (data.iFilter & ~0x20u) | 0x8000;
        pi->pShapesA.Add(data);
    }
}

// Lists the part count and the first five and last three parts with their material and filter info.
// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008C7160 XB1.2.1 0x827DA860 PC1.2 0x0071F440 PC1.1 0x00797FF0 PC1.0 0x007981D0 XB1.0 ?.
void bhkNiTriStripsShape::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkShapeCollection::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    SInt32 iHead = GetNumSubparts();
    UInt32 iparts = iHead;
    apStrings->Add(NiGetViewerString("Subparts", iparts));
    UInt32 uiTail = 0;
    if (iparts > 5)
    {
        iHead = 5;
        uiTail = iparts - iHead;
        if (uiTail > 3)
            uiTail = 3;
    }
    for (UInt32 I = 0; I < iHead; ++I)
    {
        apStrings->Add(NiGetViewerString("Part", I));
        hkNiTriStripsData& rpart = GetSubpartAt(I);
        const char* pcMaterial = bhkShape::pMaterialNameA[rpart.GetMaterial()];
        apStrings->Add(NiGetViewerString("MATERIAL", pcMaterial));
        CFilter cf(rpart.iFilter);
        cf.GetViewerStrings(apStrings);
    }
    for (UInt32 I = 0; I < uiTail; ++I)
    {
        UInt32 uiIndex = iparts - I - 1;
        apStrings->Add(NiGetViewerString("Part", uiIndex));
        hkNiTriStripsData& rpart = GetSubpartAt(uiIndex);
        const char* pcMaterial = bhkShape::pMaterialNameA[rpart.GetMaterial()];
        apStrings->Add(NiGetViewerString("MATERIAL", pcMaterial));
        CFilter cf(rpart.iFilter);
        cf.GetViewerStrings(apStrings);
    }
}

// FUNCTION PC1.2.1 0x008C6C90 XB1.2.1 ? PC1.2 0x0071EF70 PC1.1 0x00797B40 PC1.0 0x00797D20 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void bhkNiTriStripsShape::AddSubpart(const hkNiTriStripsData& arPart)
{
    ((hkNiTriStripsShape*)phkObject)->addSubpart(arPart);
}

// FUNCTION PC1.2.1 0x008C5460 XB1.2.1 ? PC1.2 0x0071D740 PC1.1 0x007963E0 PC1.0 0x007965E0 XB1.0 ?.
template class NiTArray<unsigned short >;

// FUNCTION PC1.2.1 0x008C5440 XB1.2.1 ? PC1.2 0x0071D720 PC1.1 0x007963C0 PC1.0 0x007965C0 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008C5490 XB1.2.1 0x827D8638 PC1.2 0x0071D770 PC1.1 0x00796410 PC1.0 0x00796610 XB1.0 ?.
