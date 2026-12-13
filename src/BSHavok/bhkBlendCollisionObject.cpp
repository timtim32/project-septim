// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkBlendCollisionObject.cpp).
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSShader/ShadowSceneNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkbase/error/hkError.h>
#include <hkbase/stream/hkOstream.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/hkMotion.h>
#include <hkmath/linear/hkQuaternion.h>
#include <hkmath/linear/hkRotation.h>
#include <math.h>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/Menu.h"
#include "Oblivion/Interface/Menus/BreathMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include <stdio.h>
#include <string.h>
#include "TESShared/Animation.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/Package.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TempEffects/BSTempEffect.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESWaterForm.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkConvert.h"
#include "BSShared/BSFurnitureMarker.h"
#include "BSShared/BSWindModifier.h"
#include "BSShared/NiBSBoneLODController.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <mbstring.h>
#include <new>
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Magic/DetectLifeEffect.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdexcept>
#include <stdlib.h>
#include <string>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/Havok/SpecificItemCollector.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>

// INIT PC1.2.1 0x00A120C0 XB1.2.1 ? PC1.2 0x00A00240 PC1.1 0x009DBF00 PC1.0 0x009CA8B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7A20 XB1.2.1 0x82AEBF14 PC1.2 0x00B9C420 PC1.1 0x00B62310 PC1.0 0x00B48690 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkBlendCollisionObject, bhkCollisionObject);

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0088F370 XB1.2.1 0x827971B8 PC1.2 0x006E7770 PC1.1 0x00710C70 PC1.0 0x00710EC0 XB1.0 ?.
void bhkBlendCollisionObject::SaveBinary(NiStream& arStream)
{
    bhkCollisionObject::SaveBinary(arStream);
    NiStreamSaveBinary(arStream, fHeirGain);
    NiStreamSaveBinary(arStream, fVelGain);
}

// GLOBAL PC1.2.1 0x00BA7A1C XB1.2.1 ? PC1.2 0x00B9C41C PC1.1 0x00B6230C PC1.0 0x00B4868C XB1.0 ?. Name src: OR PDB
SInt32 bhkBlendCollisionObject::iCount;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088EA90 XB1.2.1 0x82796D10 PC1.2 0x006E6E90 PC1.1 0x007103D0 PC1.0 0x00710630 XB1.0 ?.
void bhkBlendCollisionObject::CopyMembers(bhkBlendCollisionObject* apDest, NiCloningProcess& arCloneData)
{
    bhkCollisionObject::CopyMembers(apDest, arCloneData);
    apDest->fVelGain = fVelGain;
    apDest->fHeirGain = fHeirGain;
    apDest->pStoredWorld = pStoredWorld;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0088ED20 XB1.2.1 ? PC1.2 0x006E7120 PC1.1 0x00710660 PC1.0 0x007108B0 XB1.0 ?.
NiObject* bhkBlendCollisionObject::CreateObject()
{
    return new bhkBlendCollisionObject;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0088EBD0 XB1.2.1 0x82796F78 PC1.2 0x006E6FD0 PC1.1 0x00710510 PC1.0 0x00710760 XB1.0 ?.
bhkBlendCollisionObject::bhkBlendCollisionObject(NiAVObject* apObject)
    : bhkCollisionObject(apObject)
{
    ++iCount;
    Init();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkBlendCollisionObject::Init()
{
    m_uFlags &= 0xFEFF;
    fHeirGain = 0.0f;
    fVelGain = 1.0f;
    ePrevType = hkMotion::MOTION_MAX_ID;
    pStoredWorld = 0;
    iForceAddCount = 0;
}

// FUNCTION PC1.2.1 0x0088EB60 XB1.2.1 0x82796E80 PC1.2 0x006E6F60 PC1.1 0x007104B0 PC1.0 0x00710700 XB1.0 ?.
bhkBlendCollisionObject::bhkBlendCollisionObject()
{
    ++iCount;
    Init();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0088F040 XB1.2.1 0x82797588 PC1.2 0x006E7440 PC1.1 0x00710960 PC1.0 0x00710BB0 XB1.0 ?.
void bhkBlendCollisionObject::SynchronizeMotionType()
{
    bhkWorldObject* pBody = spWorldObject;
    if (!pBody)
        return;
    hkRigidBody* pRigid;
    if (ePrevType == hkMotion::MOTION_KEYFRAMED
        && (!(pRigid = (hkRigidBody*)pBody->GethkObject()) || pRigid->m_motion->getType() != 6))
        ;
    else if (ePrevType != hkMotion::MOTION_DYNAMIC)
        return;
    else if ((pRigid = (hkRigidBody*)pBody->GethkObject()) && pRigid->m_motion->getType() < 6)
        return;
    bhkRigidBody* prb = (bhkRigidBody*)pBody;
    prb->SetMotionType(ePrevType);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088F1B0 XB1.2.1 0x82797718 PC1.2 0x006E75B0 PC1.1 0x00710AB0 PC1.0 0x00710D00 XB1.0 ?.
float bhkBlendCollisionObject::GetBlendValue(NiAVObject* apRoot, const char* apName)
{
    float fValue = 1.0f;
    if (apRoot)
    {
        NiAVObject* pav;
        if (apName)
        {
            pav = apRoot->GetObjectByName(apName);
            if (!pav)
                pav = apRoot;
        }
        else
            pav = apRoot;
        bhkBlendCollisionObject* pc = GetbhkBlendCollisionObject(pav);
        if (pc)
            fValue = pc->fHeirGain;
    }
    return fValue;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088F200 XB1.2.1 0x82797798 PC1.2 0x006E7600 PC1.1 0x00710B00 PC1.0 0x00710D50 XB1.0 ?.
bhkBlendCollisionObject* bhkBlendCollisionObject::GetFirstCollisionObject(NiNode* apBip)
{
    bhkBlendCollisionObject* pc = 0;
    if (apBip)
    {
        pc = GetbhkBlendCollisionObject(apBip);
        if (!pc)
        {
            NiAVObject* pChild = ((NiNode*)apBip)->GetAt(0);
            pc = GetbhkBlendCollisionObject(pChild);
            if (!pc)
            {
                NiNode* pChildNode = (NiNode*)pChild;
                NiAVObject* pGrandChild = pChildNode->GetAt(pChildNode->GetChildCount() != 1);
                if (pGrandChild)
                {
                    pc = GetbhkBlendCollisionObject(pGrandChild);
                    if (!pc)
                    {
                        NiNode* pInner = pGrandChild->IsNode();
                        if (pInner)
                        {
                            for (UInt32 I = 0; pInner->GetArrayCount() > I; I++)
                            {
                                pc = GetbhkBlendCollisionObject(pInner->GetAt(I));
                                if (pc)
                                    break;
                            }
                        }
                    }
                }
            }
        }
    }
    return pc;
}


// FUNCTION PC1.2.1 0x0088EA60 XB1.2.1 0x82796CE0 PC1.2 0x006E6E60 PC1.1 0x007103A0 PC1.0 0x00710600 XB1.0 ?.
bhkBlendCollisionObject::~bhkBlendCollisionObject()
{
    --iCount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0088EB20 XB1.2.1 0x82796DE8 PC1.2 0x006E6F20 PC1.1 0x00710470 PC1.0 0x007106C0 XB1.0 ?.
void bhkBlendCollisionObject::ForceUpdateWorldData()
{
    if (bhkNiCollisionObject::eSyncMode == bhkNiCollisionObject::SYNC_NONE)
        return;
    bool bNiToHk = QReset();
    if (bNiToHk)
    {
        if (bhkNiCollisionObject::eSyncMode == bhkNiCollisionObject::SYNC_FROMHAVOK)
            return;
        bhkCollisionObject::NitohkTransform();
        m_uFlags &= 0xFFBF;
    }
    else if (QActive())
    {
        hktoNiTransform();
    }
}

// FUNCTION PC1.2.1 0x0088EBA0 XB1.2.1 0x82796F08 PC1.2 0x006E6FA0 PC1.1 0x007104F0 PC1.0 0x00710740 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088EC10 XB1.2.1 0x82797000 PC1.2 0x006E7010 PC1.1 0x00710560 PC1.0 0x007107B0 XB1.0 ?.
NiObject* bhkBlendCollisionObject::CreateClone(NiCloningProcess& arCloneData)
{
    bhkBlendCollisionObject* pobj = new bhkBlendCollisionObject;
    bhkCollisionObject::CopyMembers(pobj, arCloneData);
    pobj->fVelGain = fVelGain;
    pobj->fHeirGain = fHeirGain;
    pobj->pStoredWorld = pStoredWorld;
    return pobj;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0088EDC0 XB1.2.1 0x82797270 PC1.2 0x006E71C0 PC1.1 0x007106F0 PC1.0 0x00710940 XB1.0 ?.
void bhkBlendCollisionObject::UpdateWorldData()
{
    if (bhkNiCollisionObject::eSyncMode == bhkNiCollisionObject::SYNC_NONE)
        return;
    bool bNiToHk = QReset();
    if (bNiToHk)
    {
        if (bhkNiCollisionObject::eSyncMode == bhkNiCollisionObject::SYNC_FROMHAVOK)
            return;
        bhkCollisionObject::NitohkTransform();
        m_uFlags &= 0xFFBF;
        return;
    }
    if (!QActive())
        return;
    bhkWorldObject* prb = spWorldObject;
    if (!prb || !prb->IsAddedToWorld())
    {
        if (!(fHeirGain < 1.0f) && ePrevType != hkMotion::MOTION_DYNAMIC)
            return;
    }
    hktoNiTransform();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088EE20 XB1.2.1 0x82797348 PC1.2 0x006E7220 PC1.1 0x00710750 PC1.0 0x007109A0 XB1.0 ?.
bool bhkBlendCollisionObject::MoveBipToNonAccum(NiAVObject* apObject)
{
    bool bres = false;
    NiNode* pnode = apObject ? apObject->IsNode() : 0;
    if (pnode)
    {
        const char* pcName = pnode->GetName();
        if (pcName && !_strnicmp(pcName, "Bip", 3))
        {
            if (strlen(pcName) == 5)
            {
                NiAVObject* pChild = pnode->GetAt(0);
                const char* pname = pChild ? pChild->GetName() : 0;
                if (pname && !_stricmp(pname + 6, "NonAccum"))
                {
                    bhkBlendCollisionObject* pcol = GetbhkBlendCollisionObject(pnode);
                    if (pcol)
                    {
                        pChild->SetCollisionObject(pcol);
                        pnode->SetCollisionObject(0);
                        pChild->SetSelectiveUpdate(true);
                        pChild->SetSelectiveUpdateTransforms(true);
                        pChild->SetSelectiveUpdateRigid(false);
                        bres = true;
                        bhkBlendController* pcon = (bhkBlendController*)pnode->GetController(&bhkBlendController::ms_RTTI);
                        if (pcon)
                            pcon->SetTarget(pChild);
                        NiNode* pp = pnode->GetParent();
                        if (pp)
                        {
                            const char* pcSkeleton = pp->GetName();
                            if (!pcSkeleton)
                                pcSkeleton = "Unknown";
                            char assertBuf[0x200];
                            hkOstream ostr(assertBuf, 0x200, true);
                            ostr << "A very old skeleton for " << *pcSkeleton << " should be re-exported.\n";
                            hkError::getInstance().message(hkError::MESSAGE_WARNING, 0x234f224f, assertBuf, ".\\bhkBlendCollisionObject.cpp", 0x23a);
                        }
                    }
                }
            }
        }
        else
        {
            for (UInt32 I = 0; I < pnode->GetArrayCount(); I++)
                bres = MoveBipToNonAccum(pnode->GetAt(I));
        }
    }
    return bres;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0088F0A0 XB1.2.1 ? PC1.2 0x006E74A0 PC1.1 0x007109B0 PC1.0 0x00710C00 XB1.0 ?.
void bhkBlendCollisionObject::UpdateAddedToWorld()
{
    bhkWorldObject* pObject = spWorldObject;
    if (pObject)
    {
        hkWorldObject* pbody = pObject->GethkObject() ? static_cast<hkWorldObject*>(pObject->GethkObject()) : 0;
        hkCollidable* pCollidable = pbody ? bhkGetCollidable(pbody) : 0;
        UInt32 ifilter = pCollidable ? pCollidable->getCollisionFilterInfo() : 0;
        if (CFilter(ifilter).GetLayer() == L_BIPED && pStoredWorld)
            pObject->Add(pStoredWorld);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0088F160 XB1.2.1 ? PC1.2 0x006E7560 PC1.1 0x00710A60 PC1.0 0x00710CB0 XB1.0 ?.
void bhkBlendCollisionObject::DecForceAdd()
{
    --(int&)iForceAddCount;
    if ((int)iForceAddCount <= 0)
    {
        iForceAddCount = 0;
        UpdateAddedToWorld();
    }
}

// Converts a Gamebryo matrix to a Havok rotation.
// Converts a Havok rotation to a Gamebryo matrix.
// Converts a Havok vector to a Gamebryo point.
// Zero vector copied into hkVector4Zero at startup; never written.
// GLOBAL PC1.2.1 0x00BA7A30 XB1.2.1 ? PC1.2 0x00B9C430 PC1.1 0x00B623B0 PC1.0 0x00B48730 XB1.0 ?. Name src: inferred
hkVector4 g_kZeroVector;
// INIT PC1.2.1 0x00A120E0 XB1.2.1 ? PC1.2 0x00A00260 PC1.1 0x009DC0D0 PC1.0 0x009CAA80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7A40 XB1.2.1 0x82AEC0B0 PC1.2 0x00B9C440 PC1.1 0x00B623C0 PC1.0 0x00B48740 XB1.0 ?. Name src: OR PDB
const hkVector4 hkVector4Zero = g_kZeroVector;

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088FA60 XB1.2.1 0x827978B8 PC1.2 0x006E7E60 PC1.1 0x00711340 PC1.0 0x00711590 XB1.0 ?.
void bhkBlendCollisionObject::AddViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkCollisionObject::AddViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    apStrings->Add(NiGetViewerString("fHeirGain", fHeirGain));
    apStrings->Add(NiGetViewerString("fVelGain", fVelGain));
    apStrings->Add(NiGetViewerString("bBlendPos", GetBit(BLENDPOS_POS)));
    apStrings->Add(NiGetViewerString("bAlwaysBlend", GetBit(ALWAYSBLEND_POS)));
    char pstr[64];
    sprintf(pstr, "0x%08X", (UInt32)(uintptr_t)pStoredWorld);
    apStrings->Add(NiGetViewerString("Stored World", pstr));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0088F3D0 XB1.2.1 0x82797A90 PC1.2 0x006E77D0 PC1.1 0x00710CD0 PC1.0 0x00710F20 XB1.0 ?.
void bhkBlendCollisionObject::hktoNiTransform()
{
    float fdelta = bhkWorld::QDeltaTime();
    NiAVObject* pobj = GetTargetObject();
    bhkRigidBody* prb = (bhkRigidBody*)spWorldObject.m_pObject;
    bool bblendPos = (m_uFlags >> 8) & 1;
    hkMotion::MotionType emt = hkMotion::MOTION_DYNAMIC;
    int etransType;
    if (fHeirGain == 0.0f)
    {
        if (bhkNiCollisionObject::eSyncMode == bhkNiCollisionObject::SYNC_TOHAVOK)
            return;
        etransType = (fVelGain == 0.0f || bblendPos) ? 1 : 0;
    }
    else if (fHeirGain == 1.0f)
    {
        if (bhkNiCollisionObject::eSyncMode == bhkNiCollisionObject::SYNC_FROMHAVOK)
            return;
        etransType = 2;
        emt = hkMotion::MOTION_KEYFRAMED;
    }
    else
        etransType = (bhkNiCollisionObject::eSyncMode == bhkNiCollisionObject::SYNC_FROMHAVOK);
    bool bmotiontypeChanged = false;
    if (ePrevType != emt)
    {
        if (ePrevType == hkMotion::MOTION_KEYFRAMED)
            NitohkTransform();
        else if (prb)
        {
            prb->SetLinearVelocity(hkVector4Zero);
            prb->SetAngularVelocity(hkVector4Zero);
        }
        bhkCollisionObject::SetMotionType(emt, prb);
        ePrevType = emt;
        bmotiontypeChanged = true;
    }
    switch (etransType)
    {
    case 0:
    {
        NiTransform nit = pobj->GetWorldTransform();
        hkVector4 bonePos;
        bonePos(0) = nit.m_Translate.x * 0.1428767293691635f;
        bonePos(1) = nit.m_Translate.y * 0.1428767293691635f;
        bonePos(2) = nit.m_Translate.z * 0.1428767293691635f;
        hkRotation hkr;
        NI2HK(&hkr, &nit.m_Rotate);
        hkQuaternion boneRot;
        boneRot.set(hkr);
        hkVector4 rbPos;
        prb->GetPosition(rbPos);
        hkQuaternion rbRot;
        prb->GetRotation(rbRot);
        float fBlend = fHeirGain;
        hkVector4 pos;
        pos.setInterpolate4(rbPos, bonePos, fHeirGain);
        hkQuaternion rot;
        rot.setSlerp(rbRot, boneRot, fBlend);
        rot.m_vec.normalize4();
        hkTransform hkt(rot, bblendPos ? pos : bonePos);
        HK2NI(&nit.m_Rotate, &hkt);
        HK2NI(&nit.m_Translate, &hkt.getTranslation());
        if (bhkNiCollisionObject::eSyncMode == bhkNiCollisionObject::SYNC_BOTH)
            SetTransform(nit);
#ifdef VIBLIVION
        // No step this frame: retail used 1/1 s, leaving the keyframed body nearly still; aim at the next step.
        float finvDelta = (fdelta != 0.0f) ? 1.0f / fdelta
            : (bhkWorld::bFixedStepInterp ? 1.0f / bhkWorld::QFixedStep() : 1.0f);
#else
        float finvDelta = (fdelta != 0.0f) ? 1.0f / fdelta : 1.0f;
#endif
        float fBodyBlend = bblendPos ? 1.0f : fVelGain;
        prb->ApplyKeyframe(pos, rot, finvDelta, fBodyBlend);
        break;
    }
    case 1:
        bhkCollisionObject::hktoNiTransform();
        break;
    case 2:
        NitohkTransform();
        break;
    }
    if (bmotiontypeChanged && pStoredWorld && pStoredWorld->iBatchAdd <= 0)
        UpdateAddedToWorld();
}

// GLOBAL PC1.2.1 0x00B2E660 XB1.2.1 ? PC1.2 0x00B24478 PC1.1 0x00AE6018 PC1.0 0x00AD0A08 XB1.0 ?. Name src: OR PDB
float bhkBlendCollisionObject::pDefaultBlendA[32][2] = {
    { 1.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 1.0f },
    { 1.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 1.0f },
    { 1.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 1.0f },
    { 1.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 1.0f }, { 1.0f, 1.0f }
};

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088F2D0 XB1.2.1 0x82797068 PC1.2 0x006E76D0 PC1.1 0x00710BD0 PC1.0 0x00710E20 XB1.0 ?.
void bhkBlendCollisionObject::LoadBinary(NiStream& arStream)
{
    bhkCollisionObject::LoadBinary(arStream);
    NiStreamLoadBinary(arStream, fHeirGain);
    NiStreamLoadBinary(arStream, fVelGain);
    if (arStream.m_BSStreamHeader.uiVersion < 8)
    {
        float ftemp;
        NiStreamLoadBinary(arStream, ftemp);
        NiStreamLoadBinary(arStream, ftemp);
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0088ECD0 XB1.2.1 0x82797128 PC1.2 0x006E70D0 PC1.1 0x00710610 PC1.0 0x00710860 XB1.0 ?.
void bhkBlendCollisionObject::LinkObject(NiStream& arStream)
{
    bhkCollisionObject::LinkObject(arStream);
    m_uFlags |= 8;
    UInt32 uiFilter;
    if (spWorldObject.m_pObject && spWorldObject->phkObject)
    {
        hkCollidable* pCollidable = bhkGetCollidable(static_cast<hkWorldObject*>(spWorldObject->phkObject));
        if (pCollidable)
            uiFilter = pCollidable->getCollisionFilterInfo();
        else
            uiFilter = 0;
    }
    else
        uiFilter = 0;
    UInt32 iindex = CFilter(uiFilter).GetPart();
    fHeirGain = bhkBlendCollisionObject::pDefaultBlendA[iindex][0];
    fVelGain = bhkBlendCollisionObject::pDefaultBlendA[iindex][1];
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0088EAC0 XB1.2.1 0x82796D60 PC1.2 0x006E6EC0 PC1.1 0x00710410 PC1.0 0x00710660 XB1.0 ?.
bool bhkBlendCollisionObject::IsEqual(NiObject* apObject)
{
    bool bres = bhkCollisionObject::IsEqual(apObject);
    if (bres)
    {
        bhkBlendCollisionObject* pOther = (bhkBlendCollisionObject*)apObject;
        bres &= pOther->fVelGain == fVelGain;
        bres &= pOther->fHeirGain == fHeirGain;
    }
    return bres;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088F880 XB1.2.1 0x82798008 PC1.2 0x006E7C80 PC1.1 0x00711180 PC1.0 0x007113D0 XB1.0 ?.
void bhkBlendCollisionObject::SetMotionType(hkMotion::MotionType aeType, bhkWorldObject* apObject)
{
    int iType = (int)aeType;
    bhkRigidBody* prb = (bhkRigidBody*)apObject;
    if (prb)
        prb = NiIsKindOf(bhkRigidBody, prb) ? prb : 0;
    float fvelGain = 1.0f;
    float fgain = (iType < 6) ? 0.0f : 1.0f;
    fvelGain = fgain;
    if (!prb)
        prb = (bhkRigidBody*)spWorldObject.m_pObject;
    if (prb)
    {
        hkWorldObject* pEntity = prb->GethkObject() ? static_cast<hkWorldObject*>(prb->GethkObject()) : 0;
        hkCollidable* pColl = bhkGetCollidable(pEntity);
        UInt32 ifilter = pColl ? pColl->getCollisionFilterInfo() : 0;
        if (CFilter(ifilter).GetLayer() == L_BIPED)
        {
            UInt32 elayer = CFilter(ifilter).GetPart();
            float fdefGain = bhkBlendCollisionObject::pDefaultBlendA[elayer][0];
            if (fdefGain > 1.0f)
            {
                fgain = 1.0f;
                fvelGain = 1.0f;
            }
            else
            {
                fvelGain = bhkBlendCollisionObject::pDefaultBlendA[elayer][1] * fgain;
                fgain = fdefGain * fgain;
            }
            m_uFlags &= 0xFDFF;
            if (iType < 6)
            {
                hkEntity* pHkEntity = (hkEntity*)prb->GethkObject();
                if (pHkEntity)
                {
                    prb->MarkWrite();
                    pHkEntity->activate();
                    prb->MarkWrite();
                }
                NiAVObject* pav = GetTargetObject();
                if (pav)
                {
                    bhkBlendController* pcon = (bhkBlendController*)pav->GetController(&bhkBlendController::ms_RTTI);
                    if (pcon)
                        pcon->SetActive(false);
                }
            }
        }
        else if (!prb->SetMotionType(aeType) && iType < 6)
        {
            fgain = 1.0f;
            fvelGain = 1.0f;
        }
    }
    if (ePrevType != iType)
    {
        bool bNiToHk = QReset();
        if (!bNiToHk)
            ForceUpdateWorldData();
    }
    fVelGain = fvelGain;
    fHeirGain = fgain;
    SynchronizeMotionType();
    UpdateAddedToWorld();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0088F0E0 XB1.2.1 ? PC1.2 0x006E74E0 PC1.1 0x007109E0 PC1.0 0x00710C30 XB1.0 ?.
void bhkBlendCollisionObject::IncForceAdd()
{
    bool bFirst = iForceAddCount == 0;
    ++iForceAddCount;
    if (bFirst)
    {
        if (bhkNiCollisionObject::eSyncMode != bhkNiCollisionObject::SYNC_NONE)
        {
            bool bNiToHk = QReset();
            if (bNiToHk)
            {
                if (bhkNiCollisionObject::eSyncMode != bhkNiCollisionObject::SYNC_FROMHAVOK)
                {
                    bhkCollisionObject::NitohkTransform();
                    m_uFlags &= 0xFFBF;
                }
            }
            else if (QActive())
                hktoNiTransform();
        }
        UpdateAddedToWorld();
    }
}

// FUNCTION PC1.2.1 0x004A19F0 XB1.2.1 ? PC1.2 0x004A1870 PC1.1 0x0043B6D0 PC1.0 0x0043B6F0 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006BE9D0 XB1.2.1 ? PC1.2 0x00494DD0 PC1.1 0x006A7AA0 PC1.0 0x006A7910 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088FA30 XB1.2.1 0x82798220 PC1.2 0x006E7E30 PC1.1 0x00711320 PC1.0 0x00711570 XB1.0 ?.
float bhkBlendCollisionObject::GetBipBlendValue(NiNode* apBip)
{
    bhkBlendCollisionObject* pc = GetFirstCollisionObject(apBip);
    float value;
    if (pc)
        value = pc->fHeirGain;
    else
        value = 1.0f;
    return value;
}

// Name src: Gamebryo 2.0. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x008B7180 XB1.2.1 ? PC1.2 F0x0070F560 PC1.1 0x00710400 PC1.0 F0x00766010 XB1.0 ?.
bool bhkBlendCollisionObject::RegisterStreamables(NiStream& arStream)
{
    return bhkCollisionObject::RegisterStreamables(arStream);
}

// Velocity of a ragdolled actor's root.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088F700 XB1.2.1 0x82797E28 PC1.2 0x006E7B00 PC1.1 0x00710FE0 PC1.0 0x00711230 XB1.0 ?.
void bhkBlendCollisionObject::SetBipTransform(NiAVObject* apObject, NiPoint3& arDelta, bool abZeroZ)
{
    if (!apObject)
        return;
    NiNode* root = apObject->IsNode();
    if (!root || root->GetArrayCount() <= 0)
        return;
    NiNode* pnode = (NiNode*)root->m_kChildren.m_pBase[0].m_pObject;
    NiNode* child = pnode;
    if (!child || child->GetArrayCount() <= 0)
        return;
    NiAVObject* paccum = child->m_kChildren.m_pBase[0].m_pObject;
    if (!paccum)
        return;
    bhkBlendCollisionObject* pbc = bhkBlendCollisionObject::GetFirstCollisionObject(child);
    if (!pbc)
        return;
    bool bfullRagdoll = pbc->fHeirGain == 0.0f;
    if (paccum->GetCollisionObject() || bfullRagdoll)
    {
        NiTransform wtrans;
        bhkWorldObject* prb = pbc->spWorldObject;
        if (prb && prb->IsAddedToWorld())
        {
            NiQuaternion niq;
            static_cast<bhkRigidBody*>(prb)->GetPosition(wtrans.m_Translate);
            static_cast<bhkRigidBody*>(prb)->GetRotation(niq);
            niq.ToRotation(wtrans.m_Rotate);
        }
        else
            wtrans = paccum->GetWorldTransform();
        NiTransform ltrans = root->GetLocalTransform();
        if (abZeroZ || !bfullRagdoll)
            wtrans.m_Translate.z = ltrans.m_Translate.z;
        arDelta = wtrans.m_Translate;
        arDelta.x -= root->GetLocalTransform().m_Translate.x;
        arDelta.y -= root->GetLocalTransform().m_Translate.y;
        arDelta.z -= root->GetLocalTransform().m_Translate.z;
        root->SetTranslate(wtrans.m_Translate);
        root->SetRotate(wtrans.m_Rotate);
    }
    else
        return;
    if (abZeroZ)
        root->UpdateWorldData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool bhkNiCollisionObject::QReset()
{
    return GetBit(RESET_POS);
}
