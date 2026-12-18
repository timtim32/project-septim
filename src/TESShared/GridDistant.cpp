// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/GridDistant.cpp).
#include "BSShader/BSShaderManager.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Oblivion/BSFogProperty.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/GridCell.h"
#include "TESShared/GridDistant.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TES.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/TESObject.h"
#if OBLIVION_VERSION < OBLIVION_1_2_0214
#include "BSShared/BSArchive.h"
#include "TESShared/FileIO/BSFileLoader.h"
#include "TESShared/FileIO/FileFinder.h"
#endif
// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009DC550 XB1.2.1 ? PC1.2 0x009DC270 PC1.1 0x009A2D90 PC1.0 0x0099CBD0 XB1.0 ?.
// DEST PC1.2.1 0x00A18800 XB1.2.1 ? PC1.2 0x00A18520 PC1.1 0x009F0250 PC1.0 0x009DEC00 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06A90 XB1.2.1 0x82A704D4 PC1.2 0x00B06A90 PC1.1 0x00AEF274 PC1.0 0x00AD8544 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> uGridDistantCount("uGridDistantCount:General", (SInt32)0x00000019);
// INIT PC1.2.1 0x009DC5B0 XB1.2.1 ? PC1.2 0x009DC2D0 PC1.1 0x009A2DB0 PC1.0 0x0099CBF0 XB1.0 ?.
// DEST PC1.2.1 0x00A18830 XB1.2.1 ? PC1.2 0x00A18550 PC1.1 0x009F0260 PC1.0 0x009DEC10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06A98 XB1.2.1 ? PC1.2 0x00B06A98 PC1.1 0x00AEF284 PC1.0 0x00AD8554 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> uGridDistantTreeRange("uGridDistantTreeRange:General", (SInt32)0x0000000F);
// INIT PC1.2.1 0x009DC610 XB1.2.1 ? PC1.2 0x009DC330 PC1.1 0x009A2DD0 PC1.0 0x0099CC10 XB1.0 ?.
// DEST PC1.2.1 0x00A18860 XB1.2.1 ? PC1.2 0x00A18580 PC1.1 0x009F0270 PC1.0 0x009DEC20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06AA0 XB1.2.1 ? PC1.2 0x00B06AA0 PC1.1 0x00AEF298 PC1.0 0x00AD8568 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> uGridDistantCountCity("uGridDistantCountCity:General", (SInt32)0x00000004);
// INIT PC1.2.1 0x009DC670 XB1.2.1 ? PC1.2 0x009DC390 PC1.1 0x009A2DF0 PC1.0 0x0099CC30 XB1.0 ?.
// DEST PC1.2.1 0x00A18890 XB1.2.1 ? PC1.2 0x00A185B0 PC1.1 0x009F0280 PC1.0 0x009DEC30 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06AA8 XB1.2.1 ? PC1.2 0x00B06AA8 PC1.1 0x00AEF240 PC1.0 0x00AD8510 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> uGridDistantTreeRangeCity("uGridDistantTreeRangeCity:General", (SInt32)0x00000004);
// INIT PC1.2.1 0x009DC6D0 XB1.2.1 ? PC1.2 0x009DC3F0 PC1.1 0x009A2E10 PC1.0 0x0099CC50 XB1.0 ?.
// DEST PC1.2.1 0x00A188C0 XB1.2.1 ? PC1.2 0x00A185E0 PC1.1 0x009F0290 PC1.0 0x009DEC40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06AB0 XB1.2.1 ? PC1.2 0x00B06AB0 PC1.1 0x00AEF230 PC1.0 0x00AD8500 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fFadeDistance("fFadeDistance:DistantLOD", 12288.0f);
// INIT PC1.2.1 0x009DC730 XB1.2.1 ? PC1.2 0x009DC450 PC1.1 0x009A2E30 PC1.0 0x0099CC70 XB1.0 ?.
// DEST PC1.2.1 0x00A188F0 XB1.2.1 ? PC1.2 0x00A18610 PC1.1 0x009F02A0 PC1.0 0x009DEC50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06AB8 XB1.2.1 ? PC1.2 0x00B06AB8 PC1.1 0x00AEF27C PC1.0 0x00AD854C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bUseLODLandData("bUseLODLandData:DistantLOD", false);

extern SettingT<INISettingCollection> bDisplayLODTrees;

// Name src: inferred
// Type location src: inferred.
struct GridDistantSlot : public GridDistant
{
    // FUNCTION PC1.2.1 F0x006D73E0 XB1.2.1 ? PC1.2 F0x00973A80 PC1.1 F0x00777560 PC1.0 F0x007777F0 XB1.0 ?.
    GridDistantSlot();
    // FUNCTION PC1.2.1 0x00483600 XB1.2.1 ? PC1.2 0x00483420 PC1.1 0x00796780 PC1.0 0x0047C6A0 XB1.0 ?.
    ~GridDistantSlot();
};

// FUNCTION PC1.2.1 F0x006D73E0 XB1.2.1 ? PC1.2 F0x00973A80 PC1.1 F0x00777560 PC1.0 F0x007777F0 XB1.0 ?.
GridDistantSlot::GridDistantSlot()
{
}

// FUNCTION PC1.2.1 0x00483600 XB1.2.1 ? PC1.2 0x00483420 PC1.1 0x00796780 PC1.0 0x0047C6A0 XB1.0 ?.
GridDistantSlot::~GridDistantSlot()
{
}

// GLOBAL PC1.2.1 0x00B06A98 XB1.2.1 ? PC1.2 0x00B06A98 PC1.1 0x00AEF284 PC1.0 0x00AD8554 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> uGridDistantTreeRange;
// INIT PC1.2.1 0x009DC790 XB1.2.1 ? PC1.2 0x009DC4B0 PC1.1 0x009A2E50 PC1.0 0x0099CC90 XB1.0 ?.
// DEST PC1.2.1 0x00A187D0 XB1.2.1 ? PC1.2 0x00A184F0 PC1.1 0x009F0220 PC1.0 0x009DEBD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B34424 XB1.2.1 0x82AF1C28 PC1.2 0x00B34424 PC1.1 0x00AEF2A8 PC1.0 0x00AD8578 XB1.0 ?. Name src: OR PDB
NiPointer<NiNode> GridDistantArray::spDistant3DNode;
// GLOBAL PC1.2.1 0x00B06AB0 XB1.2.1 ? PC1.2 0x00B06AB0 PC1.1 0x00AEF230 PC1.0 0x00AD8500 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fFadeDistance;

// GLOBAL PC1.2.1 0x00B34410 XB1.2.1 ? PC1.2 0x00B34410 PC1.1 0x00AEF218 PC1.0 0x00AD84E8 XB1.0 ?. Name src: inferred
float GridDistantArray::fLODFadeNear;

// GLOBAL PC1.2.1 0x00B34414 XB1.2.1 ? PC1.2 0x00B34414 PC1.1 0x00AEF21C PC1.0 0x00AD84EC XB1.0 ?. Name src: inferred
float GridDistantArray::fLODFadeFar;

#ifdef XENON
// GLOBAL PC1.2.1 - XB1.2.1 0x82AF129B PC1.2 - PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
bool GridDistantArray::bLODUnloaded;
#endif

// Name src: inferred.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 0x821B0048 PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void GridDistantArray::UnloadAll()
{
#ifdef XENON
    if (tes->GetInterior())
    {
        DistantLODShaderProperty::RemoveAllDistantLOD();
        DetachAll();
        tes->GetWorldSpace()->GetTerrainLODManager()->DisplayLOD(false);
        bLODUnloaded = true;
    }
#endif
}

// FUNCTION PC1.2.1 0x004838F0 XB1.2.1 0x821AF170 PC1.2 0x00483710 PC1.1 0x0047C830 PC1.0 0x0047C9A0 XB1.0 ?.
GridDistantArray::GridDistantArray()
{
    GridCellArray::FixGridsToLoadINISetting();
    GridDistantArray::iGridDistantCount = uGridDistantCount.uValue.u;
    GridDistantArray::iGridDistantTreeRange = uGridDistantTreeRange.uValue.u;
    iDimension = uGridsToLoad.uValue.u + uGridDistantCount.uValue.u * 2;
    pGridDistantA = new GridDistantSlot[this->iDimension * this->iDimension];
    for (UInt32 x = 0; x < iDimension; x++)
    {
        for (UInt32 y = 0; y < iDimension; y++)
            ClearItem(x, y);
    }
    GridDistantArray::spDistant3DNode = 0;
#if (OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)) // Xbox: pre-1.2 float path
    fLODFadeFar = (float)(UInt32)(uGridsToLoad.uValue.u << 12) * 0.5f + (float)(UInt32)(GridDistantArray::iGridDistantCount << 12);
#else
    float fHalf = (float)(UInt32)(uGridsToLoad.uValue.u << 12) * 0.5;
    fLODFadeFar = fHalf + (float)(UInt32)(GridDistantArray::iGridDistantCount << 12);
#endif
    fLODFadeNear = fLODFadeFar - fFadeDistance.uValue.f;
    GridDistantArray::fFadeStart = fLODFadeNear;
    GridDistantArray::fFadeEnd = fFadeDistance.uValue.f;
}

// FUNCTION PC1.2.1 0x00483AA0 XB1.2.1 0x821AF3F8 PC1.2 0x004838C0 PC1.1 0x0047C9B0 PC1.0 0x0047CB20 XB1.0 ?.
GridDistantArray::~GridDistantArray()
{
    GridArray::KillAll();
    delete[] (GridDistantSlot*)pGridDistantA;
    GridDistantArray::spDistant3DNode = 0;
}

// FUNCTION PC1.2.1 0x004842B0 XB1.2.1 0x821AF398 PC1.2 0x004840D0 PC1.1 0x0047CA60 PC1.0 0x0047CBD0 XB1.0 ?.

// GLOBAL PC1.2.1 0x00B34420 XB1.2.1 ? PC1.2 0x00B34420 PC1.1 0x00AEF228 PC1.0 0x00AD84F8 XB1.0 ?. Name src: OR PDB
bool GridDistantArray::bIsCitySpace;

// GLOBAL PC1.2.1 0x00B3441C XB1.2.1 ? PC1.2 0x00B3441C PC1.1 0x00AEF224 PC1.0 0x00AD84F4 XB1.0 ?. Name src: OR PDB
UInt32 GridDistantArray::iGridDistantTreeRange;

// GLOBAL PC1.2.1 0x00B2C338 XB1.2.1 ? PC1.2 0x00B271A8 PC1.1 0x00AE758C PC1.0 0x00AD2048 XB1.0 ?. Name src: OR PDB
float GridDistantArray::fFadeEnd = 32768.0f;
// GLOBAL PC1.2.1 0x00B2C334 XB1.2.1 ? PC1.2 0x00B271A4 PC1.1 0x00AE7588 PC1.0 0x00AD2044 XB1.0 ?. Name src: OR PDB
float GridDistantArray::fFadeStart = 20480.0f;

// GLOBAL PC1.2.1 0x00B34418 XB1.2.1 ? PC1.2 0x00B34418 PC1.1 0x00AEF220 PC1.0 0x00AD84F0 XB1.0 ?. Name src: OR PDB
UInt32 GridDistantArray::iGridDistantCount;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00483590 XB1.2.1 ? PC1.2 0x004833B0 PC1.1 0x0047C470 PC1.0 0x0047C5B0 XB1.0 ?.
void GridDistantArray::InitLODFadeNodeRange(BSFadeNode* apNode)
{
    if (apNode)
    {
        apNode->SetLODMultType(NiBSLODNode::LOD_MULT_DISTANTLOD);
        apNode->SetRange(fLODFadeNear, fLODFadeFar);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00483850 XB1.2.1 ? PC1.2 0x00483670 PC1.1 0x0047C4D0 PC1.0 0x0047C610 XB1.0 ?.
UInt32 GridDistantArray::GetCurrentGridCount()
{
    return bIsCitySpace ? uGridDistantCountCity.uValue.u : uGridDistantCount.uValue.u;
}

// Unpacks grid coordinates into a map key.
// Defined in DistantLODShaderProperty.cpp.
void RemoveCachedTerrainChunk(UInt32 uiKey);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00483B60 XB1.2.1 0x821AF4F8 PC1.2 0x00483980 PC1.1 0x0047C560 PC1.0 0x0047C6D0 XB1.0 ?.
bool GridDistantArray::SetCenter(SInt32 aiX, SInt32 aiY)
{
    bool bResult = false;
    if (GridArray::SetCenter(aiX, aiY))
    {
        UpdateEmptyIndexes();
        bResult = true;
    }
    return bResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00483630 XB1.2.1 0x821AF550 PC1.2 0x00483450 PC1.1 0x0047C320 PC1.0 0x0047C460 XB1.0 ?.
void GridDistantArray::Detach(UInt32 aiX, UInt32 aiY)
{
    GridDistant* pItem = Get(aiX, aiY);
    RemoveCachedTerrainChunk(TESWorldSpace::GetKeyForCellCoord((UInt16)pItem->iX, (UInt16)pItem->iY));
    ClearItem(aiX, aiY);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00483680 XB1.2.1 0x821AF5C0 PC1.2 0x004834A0 PC1.1 0x0047C590 PC1.0 0x0047C700 XB1.0 ?.
void GridDistantArray::ClearItem(UInt32 aiX, UInt32 aiY)
{
    GridDistant* pgrid = Get(aiX, aiY);
    if (pgrid->spNode)
    {
        NiNode* pparent = pgrid->spNode->GetParent();
        if (pparent)
            pparent->DetachChild(pgrid->spNode);
        pgrid->spNode = 0;
        TESBoundObject::ReleaseBaseDistantData(TESWorldSpace::GetKeyForCellCoord((UInt16)pgrid->iX, (UInt16)pgrid->iY));
    }
    if (pDistantLODLoader)
        pDistantLODLoader->CancelCellLoad(pgrid->iX, pgrid->iY);
    pgrid->bAttached = 0;
    pgrid->iX = 0;
    pgrid->iY = 0;
    pgrid->bHasTrees = 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00483870 XB1.2.1 0x821B00D8 PC1.2 0x00483690 PC1.1 0x0047C4F0 PC1.0 0x0047C630 XB1.0 ?.
void GridDistantArray::Set(UInt32 aiX, UInt32 aiY, GridDistant* apItem)
{
    if (apItem)
    {
        UInt32 uiIndex = iDimension * aiX + aiY;
        pGridDistantA[uiIndex].bAttached = apItem->bAttached;
        pGridDistantA[uiIndex].iX = apItem->iX;
        pGridDistantA[uiIndex].iY = apItem->iY;
        pGridDistantA[uiIndex].spNode = apItem->spNode;
        pGridDistantA[uiIndex].bHasTrees = apItem->bHasTrees;
    }
    else
    {
        ClearItem(aiX, aiY);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00483B90 XB1.2.1 0x821AF6E8 PC1.2 0x004839B0 PC1.1 0x0047C660 PC1.0 0x0047C7D0 XB1.0 ?.
void GridDistantArray::MoveItem(UInt32 aiX1, UInt32 aiY1, UInt32 aiX2, UInt32 aiY2)
{
    GridDistant* pgrid = Get(aiX1, aiY1);
    Set(aiX2, aiY2, pgrid);
    pgrid->spNode = 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00483BF0 XB1.2.1 0x821AF758 PC1.2 0x00483A10 PC1.1 0x0047C6C0 PC1.0 0x0047C830 XB1.0 ?.
void GridDistantArray::SwapItem(UInt32 aiX1, UInt32 aiY1, UInt32 aiX2, UInt32 aiY2)
{
    GridDistant temp;
    GridDistant* pmove = Get(aiX1, aiY1);
    temp.bAttached = pmove->bAttached;
    temp.iX = pmove->iX;
    temp.iY = pmove->iY;
    temp.spNode = pmove->spNode;
    pmove = Get(aiX2, aiY2);
    Set(aiX1, aiY1, pmove);
    Set(aiX2, aiY2, &temp);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00483750 XB1.2.1 0x821AF810 PC1.2 0x00483570 PC1.1 0x0047C370 PC1.0 0x0047C4B0 XB1.0 ?.
void GridDistantArray::UpdateEmptyIndexes()
{
    SInt32 ihalfdim = iDimension >> 1;
    for (UInt32 x = 0; x < this->iDimension; x++)
    {
        SInt32 idx = x - ihalfdim;
        for (UInt32 y = 0; y < iDimension; y++)
        {
            SInt32 dy = y - ihalfdim;
            GridDistant* pgrid = Get(x, y);
            if (pgrid->iX == 0 && pgrid->iY == 0)
            {
                pgrid->iX = iCenterX + idx;
                pgrid->iY = iCenterY + dy;
            }
        }
    }
}

// Picks the grid count for a worldspace: child worldspaces use the other set.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004835D0 XB1.2.1 ? PC1.2 0x004833F0 PC1.1 0x0047C4A0 PC1.0 0x0047C5E0 XB1.0 ?.
void GridDistantArray::UpdateCityFlag(TESWorldSpace* apSourceWorld, TESWorldSpace* apTargetWorld)
{
    if (apTargetWorld)
    {
        if (apTargetWorld->GetParent())
            GridDistantArray::bIsCitySpace = true;
        if (!apTargetWorld->GetParent())
            GridDistantArray::bIsCitySpace = false;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004837C0 XB1.2.1 ? PC1.2 0x004835E0 PC1.1 0x0047C3E0 PC1.0 0x0047C520 XB1.0 ?.
bool GridDistantArray::IsGridCoordWithinTreeRange(UInt32 aiX, UInt32 aiY)
{
    bool bResult = true;
    GridDistant* pItem = Get(aiX, aiY);
    float fRange = (float)(GridDistantArray::iGridDistantTreeRange + (uGridsToLoad.uValue.u >> 1));
    if ((float)abs(pItem->iX - iCenterX) > fRange || (float)abs(pItem->iY - iCenterY) > fRange)
        bResult = false;
    return bResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00483CD0 XB1.2.1 0x821AF8A8 PC1.2 0x00483AF0 PC1.1 0x0047C7A0 PC1.0 0x0047C910 XB1.0 ?.
void GridDistantArray::SetLocalDLODCellsCulled(bool abCulled)
{
    UInt32 uiStart = uGridDistantCount.uValue.u;
    UInt32 uiEnd = uGridsToLoad.uValue.u + uGridDistantCount.uValue.u;
    UInt32 uiY = uiStart;
    UInt32 uiX = uiStart;
    if (uiY >= uiEnd)
        return;
    do
    {
        uiY = uiStart;
        do
        {
            GridDistant* pItem = Get(uiX, uiY);
            if (pItem && pItem->spNode)
            {
                if (uiX >= uGridDistantCount.uValue.u && uiX < uGridDistantCount.uValue.u + uGridsToLoad.uValue.u
                    && uiY >= uGridDistantCount.uValue.u && uiY < uGridDistantCount.uValue.u + uGridsToLoad.uValue.u)
                    pItem->spNode->SetAppCulled(abCulled);
            }
            uiY++;
        } while (uiY < uiEnd);
    } while (++uiX < uiEnd);
}

// GLOBAL PC1.2.1 0x00B06AA8 XB1.2.1 ? PC1.2 0x00B06AA8 PC1.1 0x00AEF240 PC1.0 0x00AD8510 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> uGridDistantTreeRangeCity;
extern SettingT<INISettingCollection> bDisplayLODBuildings;

// Name & args src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void UnloadGridDistant(GridDistant* apItem)
{
    RemoveCachedTerrainChunk(TESWorldSpace::GetKeyForCellCoord((UInt16)apItem->iX, (UInt16)apItem->iY));
    apItem->bHasTrees = 0;
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool GridDistantArray::IsGridCoordDistant(UInt32 auiX, UInt32 auiY)
{
    return !(auiX >= uGridDistantCount.uValue.u && auiX < uGridsToLoad.uValue.u + uGridDistantCount.uValue.u && auiY >= uGridDistantCount.uValue.u
        && auiY < uGridsToLoad.uValue.u + uGridDistantCount.uValue.u);
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0047CA80 PC1.0 0x0047CBF0 XB1.0 ?.
void GridDistantArray::RequestDistantLODEntry(TESWorldSpace* apWorld, SInt32 aiX, SInt32 aiY)
{
    if (apWorld->GetParent())
    {
        RequestDistantLODEntry(apWorld->GetParent(), aiX, aiY);
        return;
    }
    if (!FileFinder::pFinder)
        return;
    BSFileLoader* pLoader = FileFinder::pFinder->GetFileLoader();
    if (!pLoader)
        return;
    BSStringT<char> fileName;
    fileName.SPrintF("DistantLOD\\%s_%i_%i.lod", apWorld->GetFormEditorID(), aiX, aiY);
    if (pLoader->bRequestsEnabled)
    {
        BSHash kDirectoryHash(fileName.m_data, BSHash::HASH_DIRECTORY);
        BSHash kFileHash(fileName.m_data, BSHash::HASH_FILENAME);
        BSFileEntry* pEntry = ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX_MESHES, kDirectoryHash, kFileHash, 0);
        if (pEntry)
            pLoader->RequestEntry(ARCHIVE_TYPE_INDEX_MESHES, pEntry);
    }
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00483D60 XB1.2.1 0x821AF988 PC1.2 0x00483B80 PC1.1 0x0047CBA0 PC1.0 0x0047CD10 XB1.0 ?.
void GridDistantArray::UpdateDistant3DForWorld(TESWorldSpace* apWorld)
{
    if (bIsCitySpace)
    {
        GridDistantArray::iGridDistantCount = uGridDistantCountCity.uValue.u;
        GridDistantArray::iGridDistantTreeRange = uGridDistantTreeRangeCity.uValue.u;
    }
    else
    {
        GridDistantArray::iGridDistantTreeRange = uGridDistantTreeRange.uValue.u;
        GridDistantArray::iGridDistantCount = uGridDistantCount.uValue.u;
    }
    if (!BSShaderManager::bDisplayLODLand || !GridDistantArray::iGridDistantCount)
        return;
    if (!bDisplayLODBuildings.uValue.b && !bDisplayLODTrees.uValue.b)
        return;
    if (!apWorld)
        return;
    SetCenter(tes->GetCurrentGridX(), tes->GetCurrentGridY());
    UpdateEmptyIndexes();
    if (!GridDistantArray::spDistant3DNode)
    {
        NiAVObject* pchild = tes->GetLandRoot()->GetParent()->GetAt(1);
        if (pchild)
            GridDistantArray::spDistant3DNode = pchild->IsNode();
        else
            GridDistantArray::spDistant3DNode = 0;
    }
    UInt32 iloadedareadim = uGridsToLoad.uValue.u >> 1;
    UInt32 idistantareadim = GridDistantArray::iGridDistantCount + iloadedareadim;
    for (UInt32 y = 0; y < iDimension; y++)
    {
        SInt32 iDY = idistantareadim - y;
        for (UInt32 x = 0; x < this->iDimension; x++)
        {
            SInt32 iDX = idistantareadim - x;
            GridDistant* pItem = &pGridDistantA[y * iDimension + x];
            if (!IsGridCoordDistant(y, x) && pItem->bAttached)
            {
                if (pItem->spNode)
                    pItem->spNode->m_uFlags |= 1;
                UnloadGridDistant(pItem);
                continue;
            }
            if (pItem->spNode)
                pItem->spNode->m_uFlags &= ~1;
            bool bIn = IsGridCoordWithinTreeRange(y, x);
            UInt32 eType;
            if (pItem->spNode)
            {
                if (!bIn && pItem->bHasTrees)
                {
                    UnloadGridDistant(pItem);
                    continue;
                }
                if (pItem->bHasTrees || !bIn)
                    continue;
            }
            if (!bIn)
            {
                if (pItem->bHasTrees)
                    UnloadGridDistant(pItem);
                eType = 2;
            }
            else
            {
                eType = pItem->spNode ? 1 : 4;
                pItem->bHasTrees = 1;
            }
            if (!apWorld->GetDistantLODFlag(DLOD_HAS_TREES) && !apWorld->GetDistantLODFlag(DLOD_HAS_OBJECTS))
                continue;
            if (!apWorld->GetDistantLODFlag(DLOD_HAS_TREES) && eType == 1)
                continue;
            if (!apWorld->GetDistantLODFlag(DLOD_HAS_OBJECTS) && eType == 2)
                continue;
            if (!apWorld->GetDistantLODFlag(DLOD_HAS_TREES) && eType == 4)
                eType = 2;
            if (!apWorld->GetDistantLODFlag(DLOD_HAS_OBJECTS) && eType == 4)
            {
                eType = 1;
                if (!bDisplayLODTrees.uValue.b)
                    continue;
            }
            else if (eType == 2)
            {
                if (!apWorld->GetCellHasLODObjects(pItem->iX, pItem->iY) || !bDisplayLODBuildings.uValue.b)
                    continue;
            }
            else if (eType == 1)
            {
                if (!bDisplayLODTrees.uValue.b)
                    continue;
            }
            else if (eType == 4)
            {
                if (!bDisplayLODBuildings.uValue.b)
                    eType = 1;
                else if (!bDisplayLODTrees.uValue.b)
                    eType = 2;
            }
            if (y >= uGridDistantCount.uValue.u && y < uGridsToLoad.uValue.u + uGridDistantCount.uValue.u && x >= uGridDistantCount.uValue.u
                && x < uGridsToLoad.uValue.u + uGridDistantCount.uValue.u && eType == 1)
                continue;
            if (!pItem->spNode)
                pItem->spNode = new NiNode(0);
            else
                pItem->spNode->m_uFlags &= ~1;
            if (y >= uGridDistantCount.uValue.u && y < uGridsToLoad.uValue.u + uGridDistantCount.uValue.u && x >= uGridDistantCount.uValue.u
                && x < uGridsToLoad.uValue.u + uGridDistantCount.uValue.u)
            {
                pItem->spNode->m_uFlags |= 1;
                eType = 2;
            }
            UInt32 uiDY = abs(iDY);
            UInt32 idist = abs(iDX);
            if (uiDY > idist)
                idist = uiDY;
            UInt32 uiLevel;
            if (idist <= iloadedareadim + 2)
                uiLevel = 0;
            else
                uiLevel = (iloadedareadim + 4 < idist) ? 2 : 1;
            if (eType == 2 || (eType == 4 && apWorld->GetCellHasLODObjects(pItem->iX, pItem->iY)))
                uiLevel = 0;
            pDistantLODLoader->QueueCellLoad(apWorld, pItem->iX, pItem->iY, GridDistantArray::spDistant3DNode,
                (NiNode*)(NiAVObject*)pItem->spNode, (DistantLODLoader::DISTANT_LOD_PRIORITY)uiLevel, (GridDistant::LoadType)eType);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            RequestDistantLODEntry(apWorld, pItem->iX, pItem->iY);
#endif
            pItem->bAttached = 1;
        }
    }
    GridDistantArray::spDistant3DNode->Update(0.0f, true);
    GridDistantArray::spDistant3DNode->UpdateProperties();
    NiProperty* pprop = GridDistantArray::spDistant3DNode->GetParent()->GetProperty(NiProperty::FOG);
    BSFogProperty* pFog = NiDynamicCast(BSFogProperty, pprop);
    if (pFog)
    {
        float fNear = pFog->Start;
        float fFar = pFog->End;
        double dMid = (fFar - fNear) * 0.5 + fNear;
        float fStart = dMid > fLODFadeNear ? fLODFadeNear : dMid;
        float fEnd = fLODFadeFar < fFar ? fLODFadeFar : fFar;
        GridDistantArray::fFadeStart = fStart;
        GridDistantArray::fFadeEnd = fEnd - fStart;
    }
}

#ifdef VIBLIVION
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESObjectREFR.h"
#include <math.h>
#include <stdio.h>

namespace
{
// Culled here or by an ancestor: what the culling process skips.
bool EffectivelyCulled(NiAVObject* apObj)
{
    for (NiAVObject* p = apObj; p; p = p->GetParent())
        if (p->GetAppCulled())
            return true;
    return false;
}

float Dist2D(const NiPoint3& a, const NiPoint3& b)
{
    float dx = a.x - b.x, dy = a.y - b.y;
    return sqrtf(dx * dx + dy * dy);
}

struct NearRef
{
    float fDist;
    TESObjectREFR* pRef;
};
}  // namespace

void GridDistantArray::HarnessDump(float afRadius, void (*apLog)(const char*))
{
    char acLine[400];
    if (!pPlayer || !tes)
        return;
    const NiPoint3 kP = pPlayer->GetLocationOnReference();
    SInt32 iPCX = (SInt32)floorf(kP.x / 4096.0f), iPCY = (SInt32)floorf(kP.y / 4096.0f);
    _snprintf(acLine, sizeof(acLine) - 1, "lod: player %.0f %.0f %.0f cell %d,%d; grid center %d,%d dim %u, loaded %u, distant ring %u",
              kP.x, kP.y, kP.z, iPCX, iPCY, iCenterX, iCenterY, iDimension, uGridsToLoad.uValue.u, uGridDistantCount.uValue.u);
    acLine[sizeof(acLine) - 1] = 0;
    apLog(acLine);

    // 1. The distant LOD node of every slot inside the loaded area: it must be culled (or empty).
    UInt32 uiNearShown = 0;
    for (UInt32 x = 0; x < iDimension; x++)
        for (UInt32 y = 0; y < iDimension; y++)
        {
            if (IsGridCoordDistant(x, y))
                continue;
            GridDistant* pItem = Get(x, y);
            NiNode* pNode = pItem->spNode;
            UInt32 uiKids = pNode ? pNode->GetChildCount() : 0;
            bool bCulled = pNode ? EffectivelyCulled(pNode) : true;
            bool bInTree = pNode && pNode->GetParent();
            if (pNode && !bCulled && uiKids)
                uiNearShown++;
            _snprintf(acLine, sizeof(acLine) - 1, "lod: loaded slot %u,%u cell %d,%d attached %d node %d in-scene %d culled %d far-models %u%s",
                      x, y, pItem->iX, pItem->iY, pItem->bAttached, pNode != 0, bInTree, bCulled, uiKids,
                      (pNode && !bCulled && uiKids) ? "  <-- DRAWN INSIDE LOADED AREA" : "");
            acLine[sizeof(acLine) - 1] = 0;
            apLog(acLine);
        }

    // 2. Every far model drawn within the radius (children of the per-cell nodes under the distant root).
    UInt32 uiFarNear = 0, uiFarListed = 0, uiOrphans = 0;
    float fNearestFar = 1e30f;
    NiNode* pRoot = spDistant3DNode;
    for (UInt32 i = 0; pRoot && i < pRoot->GetArrayCount(); i++)
    {
        NiAVObject* pCellObj = pRoot->GetAt(i);
        NiNode* pCellNode = pCellObj ? pCellObj->IsNode() : 0;
        if (!pCellNode)
            continue;
        // the grid slot that owns this node, if any: a node no slot points at is never culled or detached again
        SInt32 iOwnX = -1, iOwnY = -1;
        for (UInt32 x = 0; x < iDimension && iOwnX < 0; x++)
            for (UInt32 y = 0; y < iDimension; y++)
                if ((NiNode*)Get(x, y)->spNode == pCellNode)
                {
                    iOwnX = (SInt32)x;
                    iOwnY = (SInt32)y;
                    break;
                }
        if (iOwnX < 0)
            uiOrphans++;
        char acOwner[96];
        if (iOwnX < 0)
            _snprintf(acOwner, sizeof(acOwner) - 1, "ORPHAN node #%u (no grid slot)", i);
        else
            _snprintf(acOwner, sizeof(acOwner) - 1, "node #%u slot %d,%d cell %d,%d %s", i, iOwnX, iOwnY, Get(iOwnX, iOwnY)->iX,
                      Get(iOwnX, iOwnY)->iY, IsGridCoordDistant(iOwnX, iOwnY) ? "distant" : "LOADED");
        acOwner[sizeof(acOwner) - 1] = 0;
        for (UInt32 k = 0; k < pCellNode->GetArrayCount(); k++)
        {
            NiAVObject* pFar = pCellNode->GetAt(k);
            if (!pFar || EffectivelyCulled(pFar))
                continue;
            const NiPoint3& kW = pFar->GetWorldTranslate();
            float fD = Dist2D(kW, kP);
            if (fD < fNearestFar)
                fNearestFar = fD;
            if (fD > afRadius)
                continue;
            uiFarNear++;
            if (uiFarListed++ < 30)
            {
                _snprintf(acLine, sizeof(acLine) - 1, "lod: FAR MODEL DRAWN '%s' at %.0f %.0f %.0f (cell %d,%d) dist %.0f; %s",
                          pFar->GetName() ? pFar->GetName() : "?", kW.x, kW.y, kW.z,
                          (SInt32)floorf(kW.x / 4096.0f), (SInt32)floorf(kW.y / 4096.0f), fD, acOwner);
                acLine[sizeof(acLine) - 1] = 0;
                apLog(acLine);
            }
        }
    }

    // 3. The full models of the loaded cells within the radius: with or without their 3D.
    UInt32 uiFull = 0, uiFullNo3D = 0;
    NearRef akNear[8];
    UInt32 uiNear = 0;
    GridCellArray* pCells = tes->GetGridCellA();
    for (UInt32 x = 0; pCells && x < pCells->GetDimension(); x++)
        for (UInt32 y = 0; y < pCells->GetDimension(); y++)
        {
            GridCell* pGC = pCells->Get(x, y);
            TESObjectCELL* pCell = pGC ? pGC->pCell : 0;
            if (!pCell)
                continue;
            for (const BSSimpleList<TESObjectREFR*>* pL = pCell->HarnessReferences(); pL; pL = pL->GetNext())
            {
                TESObjectREFR* pRef = pL->GetItem();
                if (!pRef || pRef->IsActor() || !pRef->GetObjectReference() || pRef->GetObjectReference()->GetFormType() != STAT_ID)
                    continue;
                float fD = Dist2D(pRef->GetLocationOnReference(), kP);
                if (fD > afRadius)
                    continue;
                uiFull++;
                if (!pRef->Get3D())
                    uiFullNo3D++;
                // keep the 8 nearest
                UInt32 j;
                if (uiNear < 8)
                    j = uiNear++;
                else if (akNear[7].fDist > fD)
                    j = 7;
                else
                    continue;
                akNear[j].fDist = fD;
                akNear[j].pRef = pRef;
                while (j > 0 && akNear[j - 1].fDist > akNear[j].fDist)
                {
                    NearRef t = akNear[j - 1]; akNear[j - 1] = akNear[j]; akNear[j] = t;
                    j--;
                }
            }
        }
    for (UInt32 j = 0; j < uiNear; j++)
    {
        TESObjectREFR* pRef = akNear[j].pRef;
        // TESObject::GetModelFileName's two steps: it is inline in TESObject.cpp, so clang emits no symbol for it.
        TESForm* pBase = pRef->GetObjectReference();
        const char* pModel = TESBipedModelForm::GetWorldModel(pBase, pRef);
        if (!pModel)
            pModel = TESModel::GetModel(pBase);
        NiAVObject* p3D = pRef->Get3D();
        _snprintf(acLine, sizeof(acLine) - 1, "lod: full model %08X '%s' dist %.0f 3D %s%s", pRef->GetFormID(), pModel ? pModel : "?",
                  akNear[j].fDist, p3D ? "loaded" : "MISSING", p3D && EffectivelyCulled(p3D) ? " (culled)" : "");
        acLine[sizeof(acLine) - 1] = 0;
        apLog(acLine);
    }
    _snprintf(acLine, sizeof(acLine) - 1,
              "lod: summary: loaded slots with LOD drawn %u; far models drawn within %.0f: %u (nearest drawn far model %.0f); "
              "full statics within %.0f: %u, without 3D %u; LOD cell nodes %u, orphans %u",
              uiNearShown, afRadius, uiFarNear, fNearestFar > 1e29f ? -1.0f : fNearestFar, afRadius, uiFull, uiFullNo3D,
              pRoot ? pRoot->GetArrayCount() : 0, uiOrphans);
    acLine[sizeof(acLine) - 1] = 0;
    apLog(acLine);
}
#endif
