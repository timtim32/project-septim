// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegionPointList.cpp).
#include "BSShared/BSAssert.h"
#include "BSShared/BSUtilities.h"
#include <float.h>
#include <malloc.h>
#include <math.h>
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdlib.h>
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataManager.h"
#include "TESShared/RegionSystem/TESRegionPointList.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESWorldSpace.h"
#include <time.h>

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x004A6DE0 XB1.2.1 ? PC1.2 0x004A6C20 PC1.1 0x0049F680 PC1.0 0x0049F7B0 XB1.0 ?.
TESRegionPointList::TESRegionPointList(bool abOwnsPointMemory)
{
    uiHeadPoint = 0;
    uiHeadNext = 0;
    bOwnsPointMemory = abOwnsPointMemory;
    Minimums.x = Minimums.y = FLT_MAX;
    iDistanceInsideAtMax = 0x400;
    iCount = 0;
    Maximums.x = Maximums.y = -FLT_MAX;
    pLastScaleResult = 0;
}

// FUNCTION PC1.2.1 0x004A76F0 XB1.2.1 0x821D6178 PC1.2 0x004A7530 PC1.1 0x0049FF70 PC1.0 0x004A00D0 XB1.0 ?.
TESRegionPointList::~TESRegionPointList()
{
    Clear();
    if (pLastScaleResult)
        delete pLastScaleResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A70B0 XB1.2.1 ? PC1.2 0x004A6EF0 PC1.1 0x0049F9B0 PC1.0 0x0049FAE0 XB1.0 ?.
void TESRegionPointList::Clear()
{
    BSSimpleList<TESRegionPoint*>* list = (BSSimpleList<TESRegionPoint*>*)this;
    while (iCount > 0)
    {
        TESRegionPoint* point = list->m_item;
        list->RemoveHead();
        iCount--;
        if (point && bOwnsPointMemory)
            delete point;
    }
    iCount = 0;
    Minimums.x = Minimums.y = FLT_MAX;
    Maximums.x = Maximums.y = -FLT_MAX;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A6F40 XB1.2.1 0x821D63D0 PC1.2 0x004A6D80 PC1.1 0x0049F810 PC1.0 0x0049F940 XB1.0 ?.
bool TESRegionPointList::LoadPoints(TESFile* apFile)
{
    if (!apFile || apFile->GetTESChunk() != 'DLPR')
        return false;
    UInt32 iSize = apFile->GetChunkSize();
    UInt32 iPtCount = iSize >> 3;
    if (iSize & 7)
    {
        Warning("Invalid Region Point List data in file \"%s\".", apFile->GetFilename());
        return false;
    }
    if (!iSize || !iPtCount)
        return false;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    TESRegionPoint* pPtArray = new TESRegionPoint[iPtCount];
#else
    TESRegionPoint* pPtArray = (TESRegionPoint*)new unsigned __int64[iPtCount];
#endif
    apFile->GetChunkData(pPtArray, iSize);
    iCount = 0;
    for (UInt32 i = 0; i < iPtCount; i++)
    {
        TESRegionPoint* pPt = new TESRegionPoint(pPtArray[i]);
        if (pPt->Point.x < Minimums.x)
            Minimums.x = pPt->Point.x;
        if (pPt->Point.y < Minimums.y)
            Minimums.y = pPt->Point.y;
        if (pPt->Point.x > Maximums.x)
            Maximums.x = pPt->Point.x;
        if (pPt->Point.y > Maximums.y)
            Maximums.y = pPt->Point.y;
        ((BSSimpleList<TESRegionPoint*>*)this)->AddHead(pPt);
        iCount++;
    }
    delete[] (unsigned __int64*)pPtArray;
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A77F0 XB1.2.1 0x821D6698 PC1.2 0x004A7630 PC1.1 0x004A0060 PC1.0 0x004A01C0 XB1.0 ?.
TESRegionPointList* TESRegionPointList::Copy(TESRegionPointList* apCopyInto)
{
    TESRegionPointList* pcopy = apCopyInto ? apCopyInto : new TESRegionPointList(bOwnsPointMemory);
    if (!this)
        return pcopy;
    for (BSSimpleList<TESRegionPoint*>* pcurrent = (BSSimpleList<TESRegionPoint*>*)this; pcurrent; pcurrent = pcurrent->m_pkNext)
    {
        if (pcopy->bOwnsPointMemory)
        {
            TESRegionPoint* ppointCopy = pcurrent->m_item->Copy(0);
            if (!pcopy->Add(ppointCopy, 0.0f))
                delete ppointCopy;
        }
        else
            pcopy->Add(pcurrent->m_item, 0.0f);
    }
    return pcopy;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A78A0 XB1.2.1 ? PC1.2 0x004A76E0 PC1.1 0x004A0100 PC1.0 0x004A0260 XB1.0 ?.
bool TESRegionPointList::Validate(bool abMinPointsTest)
{
    if ((abMinPointsTest && iCount < 3) || SelfIntersects(true))
        return false;
    return true;
}

// Layout of the singly linked point list embedded at the start of the area.
// Type location src: inferred.
struct RegionPointNode
{
    TESRegionPoint* pPoint;     // 00. Name src: inferred
    RegionPointNode* pNext;     // 04. Name src: inferred
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A7130 XB1.2.1 ? PC1.2 0x004A6F70 PC1.1 0x0049FA30 PC1.0 0x0049FB60 XB1.0 ?.
float TESRegionPointList::GetMinX()
{
    float fResult = FLT_MAX;
    if (Minimums.x < FLT_MAX)
        return Minimums.x;
    for (RegionPointNode* pNode = (RegionPointNode*)this; pNode; pNode = pNode->pNext)
    {
        TESRegionPoint* pPoint = pNode->pPoint;
        if (!pPoint)
            break;
        if (pPoint->Point.x < fResult)
            fResult = pPoint->Point.x;
    }
    return fResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A7180 XB1.2.1 ? PC1.2 0x004A6FC0 PC1.1 0x0049FA70 PC1.0 0x0049FBA0 XB1.0 ?.
float TESRegionPointList::GetMaxX()
{
    float fResult = -FLT_MAX;
    if (Maximums.x > -FLT_MAX)
        return Maximums.x;
    for (RegionPointNode* pNode = (RegionPointNode*)this; pNode; pNode = pNode->pNext)
    {
        TESRegionPoint* pPoint = pNode->pPoint;
        if (!pPoint)
            break;
        if (pPoint->Point.x > fResult)
            fResult = pPoint->Point.x;
    }
    return fResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A71D0 XB1.2.1 ? PC1.2 0x004A7010 PC1.1 0x0049FAB0 PC1.0 0x0049FBE0 XB1.0 ?.
float TESRegionPointList::GetMinY()
{
    float fResult = FLT_MAX;
    if (Minimums.y < FLT_MAX)
        return Minimums.y;
    for (RegionPointNode* pNode = (RegionPointNode*)this; pNode; pNode = pNode->pNext)
    {
        TESRegionPoint* pPoint = pNode->pPoint;
        if (!pPoint)
            break;
        if (pPoint->Point.y < fResult)
            fResult = pPoint->Point.y;
    }
    return fResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A7220 XB1.2.1 ? PC1.2 0x004A7060 PC1.1 0x0049FAF0 PC1.0 0x0049FC20 XB1.0 ?.
float TESRegionPointList::GetMaxY()
{
    float fResult = -FLT_MAX;
    if (Maximums.y > -FLT_MAX)
        return Maximums.y;
    for (RegionPointNode* pNode = (RegionPointNode*)this; pNode; pNode = pNode->pNext)
    {
        TESRegionPoint* pPoint = pNode->pPoint;
        if (!pPoint)
            break;
        if (pPoint->Point.y > fResult)
            fResult = pPoint->Point.y;
    }
    return fResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A7330 XB1.2.1 0x821D68D0 PC1.2 0x004A7170 PC1.1 0x0049FBF0 PC1.0 0x0049FD20 XB1.0 ?.
bool TESRegionPointList::IsInsideRegion(TESRegionPoint* apTest)
{
    SInt32 icrossings = 0;
    if (!apTest || iCount < 3)
        return false;
    float fxtest = apTest->GetX();
    float fytest = apTest->GetY();
    if (fxtest < GetMinX() || fxtest > GetMaxX() || fytest < GetMinY() || fytest > GetMaxY())
        return false;
    RegionPointNode* pHead = (RegionPointNode*)this;
    RegionPointNode* pcurrent = pHead;
    do
    {
        RegionPointNode* pnext = pcurrent->pNext;
        if (!pnext)
            pnext = pHead;
        BS_ASSERT_LINE(pcurrent != pnext, "C:\\Projects\\tes4\\TES Shared\\Region System\\TESRegionPointList.cpp", 801);
        TESRegionPoint* pcurrentItem = pcurrent->pPoint;
        TESRegionPoint* pnextItem = pnext->pPoint;
        BS_ASSERT_LINE(pcurrentItem != pnextItem, "C:\\Projects\\tes4\\TES Shared\\Region System\\TESRegionPointList.cpp", 803);
        float fxcurrent = pcurrentItem->GetX();
        float fxnext = pnextItem->GetX();
        if ((fxcurrent > fxtest && fxnext > fxtest) || ((fxcurrent > fxtest || fxnext > fxtest) && TESRegionPoint::XIntercept(pcurrentItem, pnextItem, fytest) > fxtest))
        {
            float fycurrent = pcurrentItem->GetY();
            float fynext = pnextItem->GetY();
            if ((fycurrent > fytest && fytest >= fynext) || (fycurrent <= fytest && fytest < fynext))
                icrossings++;
        }
        pcurrent = pnext;
    } while (pcurrent != pHead);
    return icrossings % 2;
}

// Last queried location with its falloff and scale.
// CLASS TESRegionPointList::ScaleResult. Name src: OR PDB
struct TESRegionPointList::ScaleResult
{
    TESRegionPoint point;   // 00. Name src: OR PDB
    float fdist;            // 08. Name src: OR PDB
    float fscale;           // 0C. Name src: OR PDB

    bool Matches(TESRegionPoint* apPoint, float afFalloff);
};

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004A6D80 XB1.2.1 ? PC1.2 0x004A6BC0 PC1.1 0x0049F620 PC1.0 0x0049F740 XB1.0 ?.
bool TESRegionPointList::ScaleResult::Matches(TESRegionPoint* apPoint, float afDistance)
{
    if (apPoint && FloatEQ(afDistance, fdist, 0.001f) && *apPoint == point)
        return true;
    return false;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A6E20 XB1.2.1 0x821D6248 PC1.2 0x004A6C60 PC1.1 0x0049F6C0 PC1.0 0x0049F7F0 XB1.0 ?.
void TESRegionPointList::Save()
{
    TESForm::AddChunk(RPLI_ID, &iDistanceInsideAtMax, 4);
    BSSimpleList<TESRegionPoint*>* pList = (BSSimpleList<TESRegionPoint*>*)this;
    if (pList->IsEmpty())
        return;
    UInt32 iCnt = 0;
    UInt32 iResizes = 0;
    UInt32 iCurrSize = 0x400;
    NiPoint2* pPoints = new NiPoint2[iCurrSize * sizeof(NiPoint2)];
    for (; pList && !pList->IsEmpty(); pList = pList->GetNext())
    {
        pPoints[iCnt] = pList->GetItem()->Point;
        iCnt++;
        if (iCnt >= iCurrSize)
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            // 1.0/1.1 grow by a fixed step and take the new block raw, without constructing the points.
            iCurrSize += 0x400;
            NiPoint2* pTemp = pPoints;
            pPoints = (NiPoint2*)FormHeap_Allocate(iCurrSize * sizeof(NiPoint2) * sizeof(NiPoint2));
#else
            iResizes++;
            iCurrSize = (iResizes + 1) << 10;
            NiPoint2* pTemp = pPoints;
            pPoints = new NiPoint2[iCurrSize * sizeof(NiPoint2)];
#endif
            memcpy(pPoints, pTemp, iCnt * sizeof(NiPoint2));
            delete[] pTemp;
        }
    }
    if (iCnt)
        TESForm::AddChunk(RPLD_ID, pPoints, iCnt * sizeof(NiPoint2));
    delete[] pPoints;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004B2360 XB1.2.1 ? PC1.2 F0x004A6BB0 PC1.1 F0x00771C90 PC1.0 0x0049F7A0 XB1.0 ?.
UInt32 TESRegionPointList::GetDistanceInsideAtMax() const
{
    return iDistanceInsideAtMax;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004A6D70 XB1.2.1 ? PC1.2 F0x006A2B90 PC1.1 F0x0068B340 PC1.0 F0x0066ACA0 XB1.0 ?.
void TESRegionPointList::SetDistanceInsideAtMax(UInt32 aiDistance)
{
    iDistanceInsideAtMax = aiDistance;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A7710 XB1.2.1 0x821D6558 PC1.2 0x004A7550 PC1.1 0x0049FF90 PC1.0 0x004A00F0 XB1.0 ?.
bool TESRegionPointList::Add(TESRegionPoint* apPoint, float afMaxDelta)
{
    if (!apPoint)
        return false;
    TESRegionPoint* pHeadPoint = *(TESRegionPoint**)this;
    if (pHeadPoint && pHeadPoint->GetDistanceSquared(apPoint) < afMaxDelta * afMaxDelta)
        return false;
    ((BSSimpleList<TESRegionPoint*>*)this)->AddHead(apPoint);
    if (SelfIntersects(false))
    {
        RegionPointNode* pNext = ((RegionPointNode*)this)->pNext;
        if (pNext)
        {
#ifdef VIBLIVION
            uiHeadNext = (uintptr_t)pNext->pNext;
            uiHeadPoint = (uintptr_t)pNext->pPoint;
#else
            uiHeadNext = (UInt32)(uintptr_t)pNext->pNext;
            uiHeadPoint = (UInt32)(uintptr_t)pNext->pPoint;
#endif
            delete pNext;
        }
        else
            uiHeadPoint = 0;
        return false;
    }
    iCount++;
    if (apPoint->Point.x < Minimums.x)
        Minimums.x = apPoint->Point.x;
    if (apPoint->Point.y < Minimums.y)
        Minimums.y = apPoint->Point.y;
    if (apPoint->Point.x > Maximums.x)
        Maximums.x = apPoint->Point.x;
    if (apPoint->Point.y > Maximums.y)
        Maximums.y = apPoint->Point.y;
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A74E0 XB1.2.1 0x821D6B10 PC1.2 0x004A7320 PC1.1 0x0049FD60 PC1.0 0x0049FEC0 XB1.0 ?.
float TESRegionPointList::GetScaleBasedOnLocation(TESRegionPoint* apTest, float afDistInsideAtMax)
{
    bool bQuit = false;
    if (pLastScaleResult && pLastScaleResult->Matches(apTest, afDistInsideAtMax))
        return pLastScaleResult->fscale;
    bool bisInsideRegion = IsInsideRegion(apTest);
    if (!apTest || !bisInsideRegion)
        return 0.0f;
    if (afDistInsideAtMax < 1.0f)
        return 1.0f;
    float fminDistPI = FLT_MAX;
    BSSimpleList<TESRegionPoint*>* pcurrent = (BSSimpleList<TESRegionPoint*>*)this;
    do
    {
        BSSimpleList<TESRegionPoint*>* pnext = pcurrent->GetNext();
        if (!pnext)
        {
            pnext = (BSSimpleList<TESRegionPoint*>*)this;
            bQuit = true;
        }
        float fdistsqPV1 = apTest->GetDistanceSquared(pcurrent->GetItem());
        float fdistsqPV2 = apTest->GetDistanceSquared(pnext->GetItem());
        float fdistV1V2 = pcurrent->GetItem()->GetDistance(pnext->GetItem());
        float fdistsqV1V2 = pcurrent->GetItem()->GetDistanceSquared(pnext->GetItem());
        float fdistV1I = fdistsqV1V2 - fdistsqPV2 + fdistsqPV1;
        fdistV1I = fdistV1I / (2.0f * fdistV1V2);
        float fdistPI;
        if (fdistV1I >= fdistV1V2)
            fdistPI = fdistsqPV2;
        else if (fdistV1I <= 0.0f)
            fdistPI = fdistsqPV1;
        else
            fdistPI = fdistsqPV1 - fdistV1I * fdistV1I;
        if (fdistPI < fminDistPI)
            fminDistPI = fdistPI;
        pcurrent = pnext;
    } while (!bQuit);
    fminDistPI = (float)sqrt(fminDistPI);
    float freturn;
    if (fminDistPI >= afDistInsideAtMax)
        freturn = 1.0f;
    else
        freturn = fminDistPI / afDistInsideAtMax;
    if (pLastScaleResult)
        delete pLastScaleResult;
    pLastScaleResult = new ScaleResult;
    apTest->Copy(&pLastScaleResult->point);
    pLastScaleResult->fdist = afDistInsideAtMax;
    pLastScaleResult->fscale = freturn;
    return freturn;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004A7270 XB1.2.1 0x821D67D8 PC1.2 0x004A70B0 PC1.1 0x0049FB30 PC1.0 0x0049FC60 XB1.0 ?.
bool TESRegionPointList::SelfIntersects(bool abClosePolygon)
{
    if (iCount < 4)
        return false;
    RegionPointNode* pHead = (RegionPointNode*)this;
    RegionPointNode* pFirst = pHead;
    RegionPointNode* pSecond = pHead->pNext;
    while (pSecond->pNext)
    {
        RegionPointNode* pStart = pSecond->pNext;
        RegionPointNode* pEnd = pStart ? pStart->pNext : 0;
        bool bLast = false;
        for (;;)
        {
            if (!pEnd)
            {
                if (abClosePolygon && pFirst != pHead)
                    pEnd = pHead;
                bLast = true;
            }
            if (pFirst && pStart && pEnd)
            {
                TESRegionPoint* d = pEnd->pPoint;
                TESRegionPoint* c = pStart->pPoint;
                TESRegionPoint* b = pSecond->pPoint;
                TESRegionPoint* a = pFirst->pPoint;
                if (TESRegionPoint::LineSegmentsIntersect(a, b, c, d))
                    return true;
            }
            pStart = pEnd;
            if (pEnd)
                pEnd = pEnd->pNext;
            if (bLast)
                break;
        }
        pFirst = pSecond;
        pSecond = pSecond->pNext;
    }
    return false;
}
