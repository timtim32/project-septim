// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkBlendController.cpp).
#include "Gamebryo2.0/CORELIBS/NiSystem/NiEndian.h"
#include "BSHavok/bhkConvert.h"
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkForceController.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldObject.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpScalar.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include <hkdynamics/entity/hkRigidBody.h>
#include <intrin.h>
#include "Oblivion/AI/MobileObject.h"

// INIT PC1.2.1 0x00A12400 XB1.2.1 ? PC1.2 0x00A00580 PC1.1 0x009DDAC0 PC1.0 0x009CC470 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7F3C XB1.2.1 0x82AEC3CC PC1.2 0x00B9C93C PC1.1 0x00B6342C PC1.0 0x00B497AC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkBlendController, NiTimeController);

// Per-layer get up times.
// Knock down blend time per collision layer.

// FUNCTION PC1.2.1 0x008AA6E0 XB1.2.1 ? PC1.2 0x00702AA0 PC1.1 0x007521F0 PC1.0 0x007521B0 XB1.0 ?.
template class NiTLargeArray<BLENDKEY >;

// FUNCTION PC1.2.1 0x008AA810 XB1.2.1 0x827B4470 PC1.2 0x00702BD0 PC1.1 0x00752310 PC1.0 0x007522D0 XB1.0 ?.
bhkBlendController::bhkBlendController()
    : pBlendKeyA(0, 1)
{
    iLastIndex = 0;
    iPriority = 0;
    fOriginalGain = -1.0f;
    fOriginalVelGain = -1.0f;
    pBlendKeyA.m_uiGrowBy = 4;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008AB710 XB1.2.1 0x827B5658 PC1.2 0x00703AD0 PC1.1 0x00753190 PC1.0 0x00753150 XB1.0 ?.
void bhkBlendController::CopyMembers(bhkBlendController* pDest, NiCloningProcess& arCloneData)
{
    NiTimeController::CopyMembers(pDest, arCloneData);
    pDest->iLastIndex = iLastIndex;
    pDest->pBlendKeyA.SetSize(pBlendKeyA.m_uiESize);
    for (UInt32 I = 0; I < NumKeys(); I++)
        pDest->AddKey(GetKey(I));
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008AB7B0 XB1.2.1 0x827B5780 PC1.2 0x00703B70 PC1.1 0x00753240 PC1.0 0x00753200 XB1.0 ?.
void bhkBlendController::LoadBinary(NiStream& arStream)
{
    NiTimeController::LoadBinary(arStream);
    BLENDKEY key(BLENDKEY::NO_INIT);
    UInt32 ikeys;
    NiStreamLoadBinary(arStream, ikeys);
    pBlendKeyA.SetSize(ikeys);
    for (UInt32 I = 0; I < ikeys; I++)
    {
        key.Reset();
        arStream.Istr().BinaryRead(&key, sizeof(key), 0, 0);
#ifdef XENON  // NIF data is little-endian
        NiEndian::Swap32((char*)&key.fTime, 1);
        NiEndian::Swap32((char*)&key.fGain, 1);
        NiEndian::Swap32((char*)&key.fVelGain, 1);
#endif
        AddKey(key);
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x008AA460 XB1.2.1 ? PC1.2 F0x00702820 PC1.1 F0x00751FA0 PC1.0 F0x00751F60 XB1.0 ?.
// FUNCTION PC1.2.1 0x008AA460 XB1.2.1 ? PC1.2 0x00702820 PC1.1 0x00751FA0 PC1.0 0x00751F60 XB1.0 ?.
void BLENDKEY::Reset()
{
    fTime = -1.0f;
    float fPercent = 0.0f;
    fVelGain = (float)(fPercent / 100.0);
    fGain = fVelGain;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008AA350 XB1.2.1 ? PC1.2 F0x00702760 PC1.1 F0x00538840 PC1.0 F0x00538EC0 XB1.0 ?.
bool BLENDKEY::operator==(const BLENDKEY& arOther) const
{
    return fTime == arOther.fTime && fGain == arOther.fGain && fVelGain == arOther.fVelGain;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008AA390 XB1.2.1 0x82141528 PC1.2 0x00544470 PC1.1 0x00751ED0 PC1.0 0x0042A1C0 XB1.0 ?.
bool BLENDKEY::operator!=(const BLENDKEY& arOther) const
{
    return !(*this == arOther);
}

// Name & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x008AA660 XB1.2.1 ? PC1.2 0x00702A20 PC1.1 0x00752190 PC1.0 0x00752150 XB1.0 ?.
template <>
void NiTLargeArray<BLENDKEY>::RemoveAll()
{
    for (UInt32 i = 0; i < m_uiSize; i++)
        m_pBase[i] = BLENDKEY();
    m_uiSize = 0;
    m_uiESize = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008AB000 XB1.2.1 0x827B4D80 PC1.2 0x007033C0 PC1.1 0x00752A90 PC1.0 0x00752A50 XB1.0 ?.
void bhkBlendController::AddKey(const BLENDKEY& arKey)
{
    NiTLargeArray<BLENDKEY>* pKeys = &pBlendKeyA;
    UInt32 uiIndex = pKeys->m_uiSize;
    if (uiIndex >= pKeys->m_uiMaxSize)
        pKeys->SetSize(pKeys->m_uiGrowBy + uiIndex);
    pKeys->SetAt(uiIndex, arKey);
    iLastIndex = 0;
    FixStartAndEndTimes();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008AABE0 XB1.2.1 ? PC1.2 0x00702FA0 PC1.1 0x007526A0 PC1.0 0x00752660 XB1.0 ?.
void bhkBlendController::FixStartAndEndTimes()
{
    bhkBlendController* apThis = this;
    float fstart = 0.0f;
    float fend = 0.0f;
    unsigned int inumKeys = apThis->pBlendKeyA.m_uiESize;
    if (inumKeys)
    {
        float ftime = apThis->GetKey(0).fTime;
        fstart = apThis->m_fLoKeyTime;
        fend = apThis->m_fHiKeyTime;
        if (fstart > ftime || fstart == NI_INFINITY)
            fstart = ftime;
        ftime = apThis->GetKey(inumKeys - 1).fTime;
        if (fend > ftime || fend == -NI_INFINITY)
            fend = ftime;
    }
    apThis->m_fLoKeyTime = fstart;
    apThis->m_fHiKeyTime = fend;
}

// Name & args src: Gamebryo 2.3.0.1. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x008AA480 XB1.2.1 0x827B41E8 PC1.2 0x00702840 PC1.1 0x00751FB0 PC1.0 0x00751F70 XB1.0 ?.
template <>
void NiTLargeArray<BLENDKEY>::SetSize(UInt32 uiMaxSize)
{
    if (uiMaxSize == m_uiMaxSize)
        return;
    UInt32 i;
    if (uiMaxSize < m_uiSize)
    {
        for (i = uiMaxSize; i < m_uiSize; i++)
        {
            if (m_pBase[i] != BLENDKEY())
            {
                m_pBase[i] = BLENDKEY();
                m_uiESize--;
            }
        }
        m_uiSize = uiMaxSize;
    }
    BLENDKEY* pSaveBase = m_pBase;
    m_uiMaxSize = uiMaxSize;
    if (uiMaxSize > 0)
    {
        m_pBase = new BLENDKEY[uiMaxSize];
        for (i = 0; i < m_uiSize; i++)
            m_pBase[i] = pSaveBase[i];
        for (i = m_uiSize; i < m_uiMaxSize; i++)
            m_pBase[i] = BLENDKEY();
    }
    else
        m_pBase = 0;
    operator delete(pSaveBase);
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x008AA710 XB1.2.1 ? PC1.2 0x00702AD0 PC1.1 0x00752220 PC1.0 0x007521E0 XB1.0 ?.
template <>
void NiTLargeArray<BLENDKEY>::SetAt(UInt32 index, const BLENDKEY& element)
{
    if (index >= m_uiSize)
    {
        m_uiSize = index + 1;
        if (element != BLENDKEY())
            m_uiESize++;
    }
    else if (element != BLENDKEY())
    {
        if (m_pBase[index] == BLENDKEY())
            m_uiESize++;
    }
    else if (m_pBase[index] != BLENDKEY())
        m_uiESize--;
    m_pBase[index] = element;
}

// FUNCTION PC1.2.1 0x008AAC90 XB1.2.1 0x827B44F8 PC1.2 0x00703050 PC1.1 0x00752740 PC1.0 0x00752700 XB1.0 ?.

// GLOBAL PC1.2.1 0x00B2EE68 XB1.2.1 ? PC1.2 0x00B24C80 PC1.1 0x00AE67D0 PC1.0 0x00AD11C0 XB1.0 ?. Name src: OR PDB
float bhkBlendController::pGetUpBlendA[32] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f };

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008AB240 XB1.2.1 0x827B5040 PC1.2 0x00703600 PC1.1 0x00752CD0 PC1.0 0x00752C90 XB1.0 ?.
void bhkBlendController::DoGetUpRecursive(NiAVObject* apObject, float afTime)
{
    if (!apObject)
        return;
    bhkBlendCollisionObject* pc = bhkBlendCollisionObject::GetbhkBlendCollisionObject(apObject);
    if (pc)
    {
        bhkWorldObject* pObject = pc->GetWorldObject();
        UInt32 ifilter = 0;
        if (pObject)
        {
            hkWorldObject* pHk = (hkWorldObject*)pObject->GethkObject();
            hkCollidable* pCollidable = pHk ? pHk->getCollidable() : 0;
            ifilter = pCollidable ? pCollidable->getCollisionFilterInfo() : 0;
            ifilter = (ifilter & 0xFFFFFFC8) | 8;
            pCollidable = pHk ? pHk->getCollidable() : 0;
            if (pCollidable)
                pCollidable->setCollisionFilterInfo(ifilter);
            pObject->UpdateCFilter();
        }
        UInt32 epart = CFilter(ifilter).GetPart();
        float fendTime = bhkBlendController::pGetUpBlendA[epart];
        bhkBlendController* pcon = (bhkBlendController*)apObject->GetController(&ms_RTTI);
        if (pcon && fendTime >= 0.0f)
        {
            NiPoint2 kBlend;
            kBlend.x = bhkBlendCollisionObject::pDefaultBlendA[epart][0];
            kBlend.y = bhkBlendCollisionObject::pDefaultBlendA[epart][1];
            pcon->ClearKeys();
            pcon->iPriority = 2;
            if (!pcon->pBlendKeyA.m_uiESize)
            {
                BLENDKEY keys[2];
                keys[0].fGain = 0.0f;
                keys[0].fVelGain = 0.0f;
                keys[0].fTime = 0.0f;
                keys[1].fGain = kBlend.x;
                keys[1].fVelGain = kBlend.y;
                keys[1].fTime = fendTime;
                pcon->SetNumKeys(2);
                for (int I = 0; I < 2; I++)
                    pcon->AddKey(keys[I]);
                pcon->m_uFlags = (pcon->m_uFlags & 0xFEF5) | 0xC5;
                pcon->m_fLoKeyTime = afTime;
                pcon->m_fHiKeyTime = fendTime;
                pcon->m_fPhase = 0.0f;
                pcon->m_fFrequency = 1.0f;
                pcon->Start(-NI_INFINITY);
            }
        }
    }
    else
    {
        bhkCollisionObject* pc1 = bhkCollisionObject::GetbhkCollisionObject(apObject);
        if (pc1)
        {
            bhkRigidBody* prb = static_cast<bhkRigidBody*>(pc1->GetWorldObject());
            if (prb && (prb->GetCollisionFilter().iFilter & 0x1F00) == 0x1600)
                prb->SetMotionType(hkMotion::MOTION_KEYFRAMED);
        }
    }
    NiNode* pnode = apObject->IsNode();
    if (pnode)
    {
        for (UInt32 I = 0; I < pnode->GetArrayCount(); I++)
            DoGetUpRecursive(pnode->GetAt(I), afTime);
    }
}

// Out-of-line hkRigidBody::applyForce copy in the game code.
// Type location src: inferred.
class bhkForceTargetBody : public hkRigidBody
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x005377B0 XB1.2.1 0x8228D5B8 PC1.2 0x005376D0 PC1.1 - PC1.0 - XB1.0 ?.
    void ApplyForce(float afDeltaTime, const hkVector4& arForce);
};

// GLOBAL PC1.2.1 0x00B2EC54 XB1.2.1 ? PC1.2 0x00B24A6C PC1.1 0x00AE65C0 PC1.0 0x00AD0FB0 XB1.0 ?. Name src: OR PDB
float bhkBlendController::fMinHeirGainS = 0.2f;

// GLOBAL PC1.2.1 0x00B2EC58 XB1.2.1 ? PC1.2 0x00B24A70 PC1.1 0x00AE65C4 PC1.0 0x00AD0FB4 XB1.0 ?. Name src: OR PDB
float bhkBlendController::fMinVelGainS = 0.9f;

// GLOBAL PC1.2.1 0x00B2EC5C XB1.2.1 ? PC1.2 0x00B24A74 PC1.1 0x00AE65C8 PC1.0 0x00AD0FB8 XB1.0 ?. Name src: OR PDB
float bhkBlendController::fPassOutForce = 20000.0f;

// GLOBAL PC1.2.1 0x00B2EC60 XB1.2.1 ? PC1.2 0x00B24A78 PC1.1 0x00AE65CC PC1.0 0x00AD0FBC XB1.0 ?. Name src: OR PDB
float bhkBlendController::fPassOutTime = 1.2f;

// GLOBAL PC1.2.1 0x00B2EEE8 XB1.2.1 ? PC1.2 0x00B24D00 PC1.1 0x00AE6850 PC1.0 0x00AD1240 XB1.0 ?. Name src: OR PDB
float bhkBlendController::pKnockDownBlendA[32] = { 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f };

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008AB440 XB1.2.1 0x827B52D8 PC1.2 0x00703800 PC1.1 0x00752ED0 PC1.0 0x00752E90 XB1.0 ?.
void bhkBlendController::DoKnockDown(NiAVObject* apObject, const NiPoint3& arDirection, bool abKill, float afTime, bool abNoForce)
{
    if (!apObject)
        return;
    bhkBlendCollisionObject* pc = bhkBlendCollisionObject::GetbhkBlendCollisionObject(apObject);
    if (pc)
    {
        pc->SynchronizeMotionType();
        UInt32 I = 0;
        bhkWorldObject* pObject = pc->spWorldObject;
        if (pObject)
        {
            I = pObject->GetCollisionFilter().iFilter;
        }
        float fendTime = bhkBlendController::pKnockDownBlendA[(I >> 8) & 0x1F];
        bhkBlendController* pcon = (bhkBlendController*)apObject->GetController(&ms_RTTI);
        if (pcon && fendTime >= 0.0f)
        {
            if (!abNoForce)
            {
                float fCurrentA = pc->fHeirGain;
                float fCurrentB = pc->fVelGain;
                pcon->ClearKeys();
                pcon->iPriority = 2;
                if (!pcon->pBlendKeyA.m_uiESize)
                {
                    BLENDKEY keys[2];
                    keys[0].fGain = fCurrentA;
                    keys[0].fVelGain = fCurrentB;
                    keys[0].fTime = 0.0f;
                    keys[1].fGain = 0.0f;
                    keys[1].fVelGain = 0.0f;
                    keys[1].fTime = fendTime;
                    pcon->SetNumKeys(2);
                    for (int i = 0; i < 2; i++)
                        pcon->AddKey(keys[i]);
                    pcon->m_fLoKeyTime = afTime;
                    pcon->m_fHiKeyTime = fendTime;
                    pcon->m_fPhase = 0.0f;
                    pcon->m_uFlags = (pcon->m_uFlags & 0xFEF5) | 0xC5;
                    pcon->m_fFrequency = 1.0f;
                    pcon->Start(-NI_INFINITY);
                }
                if (!apObject->GetController(&bhkForceController::ms_RTTI))
                {
                    NiPoint3 frc = (arDirection * bhkBlendController::fPassOutForce);
                    hkVector4 hkforce;
                    bhkForceController::TestForce2(apObject, *NI2HK(&hkforce, &frc), bhkBlendController::fPassOutTime);
                }
            }
            else
            {
                pc->SetMotionType(hkMotion::MOTION_DYNAMIC, 0);
            }
        }
    }
    else
    {
        bhkCollisionObject* pc1 = bhkCollisionObject::GetbhkCollisionObject(apObject);
        if (pc1)
        {
            bhkWorldObject* pObject = pc1->spWorldObject;
            if (pObject && (pObject->GetCollisionFilter().iFilter & 0x1F00) == 0x1600)
            {
                static_cast<bhkRigidBody*>(pObject)->SetMotionType(hkMotion::MOTION_DYNAMIC);
                if (!abNoForce)
                {
                    hkVector4 hkforce;
                    ((bhkForceTargetBody*)pObject->phkObject)->ApplyForce(bhkWorld::fDeltaTime, *NI2HK(&hkforce, &(arDirection * bhkBlendController::fPassOutForce)));
                }
            }
        }
    }
    NiNode* pnode = apObject->IsNode();
    if (pnode)
    {
        for (UInt32 i = 0; i < pnode->GetArrayCount(); i++)
            DoKnockDown(pnode->GetAt(i), arDirection, abKill, afTime, abNoForce);
    }
}

// Per-layer blend targets, picked by the bool argument.

// GLOBAL PC1.2.1 0x00B2ED68 XB1.2.1 ? PC1.2 0x00B24B80 PC1.1 0x00AE66D0 PC1.0 0x00AD10C0 XB1.0 ?. Name src: OR PDB
NiPoint2 bhkBlendController::pHitBlendQuadA[32] = {
    NiPoint2(0.2f, 0.9f), NiPoint2(0.3f, 0.9f), NiPoint2(1.0f, 1.0f), NiPoint2(1.0f, 1.0f),
    NiPoint2(1.0f, 1.0f), NiPoint2(1.0f, 1.0f), NiPoint2(1.0f, 1.0f), NiPoint2(1.0f, 1.0f),
    NiPoint2(1.0f, 1.0f), NiPoint2(1.0f, 1.0f), NiPoint2(1.0f, 1.0f), NiPoint2(1.0f, 1.0f),
    NiPoint2(1.0f, 1.0f), NiPoint2(1.0f, 1.0f), NiPoint2(1.0f, 1.0f), NiPoint2(1.0f, 1.0f),
    NiPoint2(1.0f, 1.0f), NiPoint2(0.2f, 0.9f), NiPoint2(0.2f, 0.9f), NiPoint2(0.2f, 0.9f),
    NiPoint2(0.2f, 0.9f), NiPoint2(0.2f, 0.9f), NiPoint2(1.0f, 1.0f), NiPoint2(0.2f, 0.9f),
    NiPoint2(0.2f, 0.9f), NiPoint2(0.2f, 0.9f), NiPoint2(0.2f, 0.9f), NiPoint2(0.2f, 0.9f),
    NiPoint2(0.2f, 0.9f), NiPoint2(0.2f, 0.9f), NiPoint2(0.2f, 0.9f), NiPoint2(0.2f, 0.9f)
};

// GLOBAL PC1.2.1 0x00B2EC68 XB1.2.1 ? PC1.2 0x00B24A80 PC1.1 0x00AE65D0 PC1.0 0x00AD0FC0 XB1.0 ?. Name src: OR PDB
NiPoint2 bhkBlendController::pHitBlendA[32] = {
    NiPoint2(0.2f, 0.9f), NiPoint2(0.3f, 0.9f), NiPoint2(0.2f, 0.8f), NiPoint2(0.2f, 0.8f),
    NiPoint2(0.2f, 0.8f), NiPoint2(0.4f, 0.9f), NiPoint2(0.4f, 0.9f), NiPoint2(0.4f, 0.9f),
    NiPoint2(0.2f, 0.9f), NiPoint2(0.2f, 0.9f), NiPoint2(0.2f, 0.9f), NiPoint2(0.4f, 0.9f),
    NiPoint2(0.4f, 0.9f), NiPoint2(0.4f, 0.9f), NiPoint2(0.2f, 0.9f), NiPoint2(0.2f, 0.9f),
    NiPoint2(0.2f, 0.9f), NiPoint2(0.2f, 0.9f), NiPoint2(0.2f, 0.9f), NiPoint2(0.2f, 0.9f),
    NiPoint2(0.2f, 0.9f), NiPoint2(0.2f, 0.9f), NiPoint2(1.0f, 1.0f), NiPoint2(0.2f, 0.9f),
    NiPoint2(0.2f, 0.9f), NiPoint2(0.2f, 0.9f), NiPoint2(0.2f, 0.9f), NiPoint2(0.2f, 0.9f),
    NiPoint2(0.2f, 0.9f), NiPoint2(0.2f, 0.9f), NiPoint2(0.2f, 0.9f), NiPoint2(0.2f, 0.9f)
};

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008AB9B0 XB1.2.1 0x827B5A38 PC1.2 0x00703D70 PC1.1 0x00753410 PC1.0 0x007533D0 XB1.0 ?.
NiObject* bhkBlendController::CreateClone(NiCloningProcess& arCloneData)
{
    bhkBlendController* pobj = new bhkBlendController;
    CopyMembers(pobj, arCloneData);
    return pobj;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x00754E90 XB1.2.1 ? PC1.2 F0x0091A450 PC1.1 F0x0072A010 PC1.0 F0x0072A250 XB1.0 ?.
void bhkBlendController::LinkObject(NiStream& arStream)
{
    NiTimeController::LinkObject(arStream);

    if (arStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        return;
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x00754EA0 XB1.2.1 ? PC1.2 F0x0097D400 PC1.1 F0x0072A020 PC1.0 F0x00780D70 XB1.0 ?.
bool bhkBlendController::RegisterStreamables(NiStream& arStream)
{
    return NiTimeController::RegisterStreamables(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008AACD0 XB1.2.1 0x827B4960 PC1.2 0x00703090 PC1.1 0x00752760 PC1.0 0x00752720 XB1.0 ?.
void bhkBlendController::SaveBinary(NiStream& arStream)
{
    NiTimeController::SaveBinary(arStream);
    UInt32 ikeys = NumKeys();
    NiStreamSaveBinary(arStream, ikeys);
    for (UInt32 I = 0; I < ikeys; ++I)
        NiStreamSaveBinary(arStream, &GetKey(I), 1);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008AA8A0 XB1.2.1 0x827B4570 PC1.2 0x00702C60 PC1.1 0x007523C0 PC1.0 0x00752380 XB1.0 ?.
bool bhkBlendController::IsEqual(NiObject* apObject)
{
    bool bres = NiTimeController::IsEqual(apObject);
    if (bres)
    {
        bhkBlendController* pOther = (bhkBlendController*)apObject;
        bres = NumKeys() == pOther->pBlendKeyA.m_uiESize;
        for (UInt32 I = 0; bres && I < NumKeys(); I++)
            bres = GetKey(I) == pOther->GetKey(I);
    }
    return bres;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008AA920 XB1.2.1 0x827B4640 PC1.2 0x00702CE0 PC1.1 0x00752440 PC1.0 0x00752400 XB1.0 ?.
NiObject* bhkBlendController::CreateObject()
{
    return new bhkBlendController;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008AAE50 XB1.2.1 0x827B4A08 PC1.2 0x00703210 PC1.1 0x007528E0 PC1.0 0x007528A0 XB1.0 ?.
void bhkBlendController::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    NiTimeController::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    apStrings->Add(NiGetViewerString("iKeys", NumKeys()));
    for (UInt32 I = 0; I < NumKeys(); I++)
    {
        char pstr[64];
        const BLENDKEY& rKey = GetKey(I);
        sprintf(pstr, "Key%d: %.4f, %.4f, %.4f", I, rKey.fTime, rKey.fGain, rKey.fVelGain);
        char* pstring = (char*)NiMalloc(strlen(pstr) + 1);
        strcpy(pstring, pstr);
        apStrings->Add(pstring);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008AAD60 XB1.2.1 0x827B4C00 PC1.2 0x00703120 PC1.1 0x007527F0 PC1.0 0x007527B0 XB1.0 ?.
void bhkBlendController::Update(float afTime)
{
    if (!m_pTarget || !(((m_uFlags & 0x8) ? true : false)) || !pBlendKeyA.m_uiESize)
        return;
    bhkBlendCollisionObject* pcol = bhkBlendCollisionObject::GetbhkBlendCollisionObject((NiAVObject*)m_pTarget);
    if (pcol)
    {
        float fscaledTime = ComputeScaledTime(afTime);
        float fgain, fvelGain;
        if (CalculateGain(fscaledTime, fgain, fvelGain))
        {
            if (fOriginalGain < 0.0f)
            {
                fOriginalGain = pcol->QHeirGain();
                fOriginalVelGain = pcol->QVelGain();
            }
            pcol->SetHeirGain(fgain);
            pcol->SetVelGain(fvelGain);
        }
        if (fscaledTime == m_fHiKeyTime && (m_uFlags & 6) == 4)
        {
            if (((m_uFlags & 0x40) ? true : false))
                ClearKeys();
            ClearForceController();
            RestoreOriginalGains(pcol);
            Stop();
        }
    }
    else
        m_fLastTime = afTime;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008AA990 XB1.2.1 0x827B4688 PC1.2 0x00702D50 PC1.1 0x007524A0 PC1.0 0x00752460 XB1.0 ?.
bool bhkBlendController::CalculateGain(float afTime, float& arGain, float& arVelGain)
{
    UInt32 inumKeys = NumKeys();
    if (inumKeys)
    {
        if (inumKeys == 1)
        {
            arGain = GetKey(0).fGain;
            arVelGain = GetKey(0).fVelGain;
            return true;
        }
        UInt32 inumKeysM1 = inumKeys - 1;
        float flastTime = GetKey(iLastIndex).fTime;
        if (afTime < flastTime)
        {
            iLastIndex = 0;
            flastTime = GetKey(0).fTime;
        }
        float fnextTime = flastTime;
        UInt32 inext;
        for (inext = iLastIndex + 1; inext <= inumKeysM1; inext++)
        {
            fnextTime = GetKey(inext).fTime;
            if (afTime <= fnextTime)
                break;
            iLastIndex++;
            flastTime = fnextTime;
        }
        float fdiff = fnextTime - flastTime;
        const BLENDKEY& kKey = GetKey(iLastIndex);
        float fgain1 = kKey.fGain;
        float fvel1 = kKey.fVelGain;
        if (fdiff != 0.0f)
        {
            float fnormTime = (afTime - flastTime) / fdiff;
            float fNextGain = GetKey(inext).fGain;
            arGain = NiInterpScalar::Linear(fnormTime, fgain1, fNextGain);
            float fNextVel = GetKey(inext).fVelGain;
            arVelGain = NiInterpScalar::Linear(fnormTime, fvel1, fNextVel);
            return true;
        }
        arGain = fgain1;
        arVelGain = fvel1;
        return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008AA3E0 XB1.2.1 0x827B3F98 PC1.2 0x007027A0 PC1.1 0x00751F20 PC1.0 0x00751EE0 XB1.0 ?.
bool bhkBlendController::ClearForceController()
{
    bool bResult = false;
    if (QClearForce())
    {
        NiObjectNET* pav = m_pTarget;
        NiTimeController* pcon = pav->GetController(&bhkForceController::ms_RTTI);
        if (pcon)
        {
            pav->RemoveController(pcon);
            bResult = true;
        }
    }
    return bResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008AA420 XB1.2.1 ? PC1.2 0x007027E0 PC1.1 0x00751F60 PC1.0 0x00751F20 XB1.0 ?.
void bhkBlendController::RestoreOriginalGains(bhkBlendCollisionObject* apCol)
{
    if ((m_uFlags >> 8) & 1)
    {
        if (fOriginalGain >= 0.0f)
        {
            apCol->SetHeirGain(fOriginalGain);
            apCol->SetVelGain(fOriginalVelGain);
            fOriginalVelGain = -1.0f;
            fOriginalGain = -1.0f;
        }
    }
}

// Starts a three-key blend towards the per-layer targets on every blend body below apObject.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008AB040 XB1.2.1 0x827B4DE0 PC1.2 0x00703400 PC1.1 0x00752AD0 PC1.0 0x00752A90 XB1.0 ?.
void bhkBlendController::DoHit(NiAVObject* apObject, float afTime, bool abQuad)
{
    if (!apObject)
        return;
    bhkBlendCollisionObject* pc = bhkBlendCollisionObject::GetbhkBlendCollisionObject(apObject);
    if (pc)
    {
        bhkWorldObject* pObject = pc->spWorldObject;
        UInt32 ifilter = 0;
        if (pObject)
        {
            hkWorldObject* pHk = (hkWorldObject*)pObject->phkObject;
            hkCollidable* pCollidable = pHk ? pHk->getCollidable() : 0;
            ifilter = pCollidable ? pCollidable->getCollisionFilterInfo() : 0;
        }
        BIPED_PART epart = (BIPED_PART)CFilter(ifilter).GetPart();
        float fTargetA;
        float fTargetB;
        if (abQuad)
        {
            fTargetA = bhkBlendController::pHitBlendQuadA[epart].x;
            fTargetB = bhkBlendController::pHitBlendQuadA[epart].y;
        }
        else
        {
            fTargetA = bhkBlendController::pHitBlendA[epart].x;
            fTargetB = bhkBlendController::pHitBlendA[epart].y;
        }
        float fStartA = pc->fHeirGain < fTargetA ? pc->fHeirGain : fTargetA;
        float fminVelGain = pc->fVelGain < fTargetB ? pc->fVelGain : fTargetB;
        bhkBlendController* pcon = (bhkBlendController*)apObject->GetController(&ms_RTTI);
        if (pcon && pcon->iPriority <= 1)
        {
            pcon->ClearKeys();
            pcon->iPriority = 1;
            if (!pcon->pBlendKeyA.m_uiESize)
            {
                BLENDKEY keys[3];
                keys[0].fGain = fStartA;
                keys[0].fVelGain = fminVelGain;
                keys[0].fTime = 0.0f;
                keys[1].fGain = fTargetA;
                keys[1].fVelGain = fTargetB;
                keys[1].fTime = 0.15f;
                keys[2].fGain = 1.0f;
                keys[2].fVelGain = 1.0f;
                keys[2].fTime = 0.5f;
                pcon->SetNumKeys(3);
                for (int I = 0; I < 3; I++)
                    pcon->AddKey(keys[I]);
                pcon->m_uFlags = (pcon->m_uFlags & 0xFFF5) | 0x1C5;
                pcon->m_fLoKeyTime = 0.0f;
                pcon->m_fHiKeyTime = 1.0f;
                pcon->m_fFrequency = 1.0f;
                pcon->m_fPhase = 0.0f;
                pcon->Start(-NI_INFINITY);
            }
        }
    }
    NiNode* pnode = apObject->IsNode();
    if (pnode)
    {
        for (UInt32 I = 0; I < pnode->GetArrayCount(); I++)
            DoHit(pnode->GetAt(I), afTime, abQuad);
    }
}

// Game feel: see the header. Same key layout as DoHit, with the targets and times given by the caller.
void bhkBlendController::DoLocalHit(NiAVObject* apObject, float afGain, float afVelGain, float afDip, float afHold, float afRecover)
{
    bhkBlendCollisionObject* pc = apObject ? bhkBlendCollisionObject::GetbhkBlendCollisionObject(apObject) : 0;
    bhkBlendController* pcon = apObject ? (bhkBlendController*)apObject->GetController(&ms_RTTI) : 0;
    if (!pc || !pcon || pcon->iPriority > 1)
        return;
    float fstartGain = pc->fHeirGain < afGain ? pc->fHeirGain : afGain;
    float fstartVel = pc->fVelGain < afVelGain ? pc->fVelGain : afVelGain;
    pcon->ClearKeys();
    pcon->iPriority = 1;
    BLENDKEY keys[4];
    keys[0].fTime = 0.0f, keys[0].fGain = fstartGain, keys[0].fVelGain = fstartVel;
    keys[1].fTime = afDip, keys[1].fGain = afGain, keys[1].fVelGain = afVelGain;
    keys[2].fTime = afDip + afHold, keys[2].fGain = afGain, keys[2].fVelGain = afVelGain;
    keys[3].fTime = afDip + afHold + afRecover, keys[3].fGain = 1.0f, keys[3].fVelGain = 1.0f;
    pcon->SetNumKeys(4);
    for (int I = 0; I < 4; I++)
        pcon->AddKey(keys[I]);
    pcon->m_uFlags = (pcon->m_uFlags & 0xFFF5) | 0x1C5;
    pcon->m_fLoKeyTime = 0.0f;
    pcon->m_fHiKeyTime = keys[3].fTime;
    pcon->m_fFrequency = 1.0f;
    pcon->m_fPhase = 0.0f;
    pcon->Start(-NI_INFINITY);
}

// Puts the first body of a ragdoll back under keyframed control, then starts the get-up blend.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008AB8A0 XB1.2.1 0x827B5918 PC1.2 0x00703C60 PC1.1 0x00753310 PC1.0 0x007532D0 XB1.0 ?.
void bhkBlendController::DoGetUp(NiAVObject* apObject, float afTime)
{
    if (NiIsKindOf(NiNode, apObject) && ((NiNode*)apObject)->GetArrayCount() > 0)
    {
        NiAVObject* pbip = ((NiNode*)apObject)->m_kChildren.m_pBase[0].m_pObject;
        if (NiIsKindOf(NiNode, pbip) && ((NiNode*)pbip)->GetArrayCount() > 0)
        {
            NiAVObject* pnonAccum = ((NiNode*)pbip)->m_kChildren.m_pBase[0].m_pObject;
            if (pnonAccum)
            {
                bhkCollisionObject* pcol = NiDynamicCast(bhkCollisionObject, pnonAccum->GetCollisionObject());
                if (pcol)
                {
                    bhkRigidBody* pbody = (bhkRigidBody*)(bhkWorldObject*)pcol->GetWorldObject();
                    if (pbody)
                    {
                        pbody->SetMotionType(hkMotion::MOTION_KEYFRAMED);
                        pbody->SetLinearVelocity(hkVector4Zero);
                        pbody->SetAngularVelocity(hkVector4Zero);
                    }
                }
            }
        }
    }
    bhkBlendController::DoGetUpRecursive(apObject, afTime);
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00752390 PC1.0 0x00752350 XB1.0 ?.
bhkBlendController::~bhkBlendController()
{}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 bhkBlendController::NumKeys()
{
    return pBlendKeyA.m_uiESize;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool bhkBlendController::QClearForce()
{
    return GetBit(CLEARFORCE_POS);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool bhkBlendController::IsTransformController() const
{
    return true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x008B8350 XB1.2.1 ? PC1.2 F0x0097C950 PC1.1 F0x00729940 PC1.0 F0x007796E0 XB1.0 ?.
bool bhkBlendController::TargetIsRequiredType() const
{
    NiObjectNET* target = m_pTarget;
    if (!target)
        return false;
    const NiRTTI* rtti = target->GetRTTI();
    while (rtti)
    {
        if (rtti == &NiAVObject::ms_RTTI)
            return true;
        rtti = rtti->GetBaseRTTI();
    }
    return false;
}

