// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCollisionObject.cpp).
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkMouseSpringAction.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkRigidBodyT.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#ifdef VIBLIVION
#include "BSHavok/bhkWorld.h"
#endif
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkbase/memory/hkMemory.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/hkMotion.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <intrin.h>
#include "SDK/BSMemory/MemoryHeap.h"
#include <xmmintrin.h>

// INIT PC1.2.1 0x00A12200 XB1.2.1 ? PC1.2 0x00A00380 PC1.1 0x009DCF40 PC1.0 0x009CB8F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7D24 XB1.2.1 0x82AEC208 PC1.2 0x00B9C724 PC1.1 0x00B62A48 PC1.0 0x00B48DC8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkCollisionObject, bhkNiCollisionObject);

// FUNCTION PC1.2.1 0x00532DD0 XB1.2.1 0x82287990 PC1.2 0x00563990 PC1.1 0x00527740 PC1.0 0x00558000 XB1.0 ?.
// Implicit destructor, emitted out of line before 1.2.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00557980 PC1.0 0x00557A80 XB1.0 ? bhkCollisionObject::~bhkCollisionObject.

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0089E940 XB1.2.1 0x827A88C8 PC1.2 0x006F73C0 PC1.1 0x0072D120 PC1.0 0x0072D3F0 XB1.0 ?.
void bhkCollisionObject::LoadBinary(NiStream& arStream)
{
    bhkNiCollisionObject::LoadBinary(arStream);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0089E9C0 XB1.2.1 0x827AA978 PC1.2 0x006F6DF0 PC1.1 0x0072D1C0 PC1.0 0x0072D490 XB1.0 ?.
bool bhkCollisionObject::QKeyframe()
{
    if (spWorldObject.m_pObject)
    {
        hkMotion::MotionType et = ((bhkRigidBody*)(bhkWorldObject*)spWorldObject)->GetMotionType();
        return et == hkMotion::MOTION_KEYFRAMED || et == hkMotion::MOTION_FIXED;
    }
    return false;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0089EF90 XB1.2.1 0x827AA830 PC1.2 0x006F6D70 PC1.1 0x0072D130 PC1.0 0x0072D400 XB1.0 ?.
void bhkCollisionObject::LinkObject(NiStream& arStream)
{
    bhkNiCollisionObject::LinkObject(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0089E950 XB1.2.1 0x827AA838 PC1.2 0x006F6D80 PC1.1 0x0072D160 PC1.0 0x0072D430 XB1.0 ?.
bool bhkCollisionObject::IsEqual(NiObject* apObject)
{
    return bhkNiCollisionObject::IsEqual(apObject);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0089E960 XB1.2.1 0x827AA910 PC1.2 0x006F6D90 PC1.1 0x0072D170 PC1.0 0x0072D440 XB1.0 ?.
NiObject* bhkCollisionObject::CreateObject()
{
    return new bhkCollisionObject;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089E910 XB1.2.1 ? PC1.2 0x006F6D40 PC1.1 0x0072D0F0 PC1.0 0x0072D3C0 XB1.0 ?.
bool bhkCollisionObject::QUseVel()
{
    UInt16 usFlags = m_uFlags;
    return (usFlags & 0x20) && !(bool)((usFlags >> 6) & 1);
}

// Converts a Havok vector to a Gamebryo point.

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0089E9F0 XB1.2.1 0x827AA8B0 PC1.2 0x006F6E20 PC1.1 0x0072D1F0 PC1.0 0x0072D4C0 XB1.0 ?.
NiObject* bhkCollisionObject::CreateClone(NiCloningProcess& arCloneData)
{
    bhkCollisionObject* pobj = new bhkCollisionObject;
    bhkNiCollisionObject::CopyMembers(pobj, arCloneData);
    return pobj;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0089EEF0 XB1.2.1 0x827AB070 PC1.2 0x006F7320 PC1.1 0x0072D6C0 PC1.0 0x0072D990 XB1.0 ?.
void bhkCollisionObject::AddViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkNiCollisionObject::AddViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    bool bPending = ((m_uFlags >> 6) & 1) != 0;
    apStrings->Add(NiGetViewerString("bUseVel", (bool)(int)((m_uFlags & 0x20) == 0x20 && !bPending)));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089EA70 XB1.2.1 0x827AA9F0 PC1.2 0x006F6EA0 PC1.1 0x0072D270 PC1.0 0x0072D540 XB1.0 ?.
void bhkCollisionObject::hktoNiTransform()
{
    bhkRigidBody* prb = (bhkRigidBody*)GetWorldObject();
    if (!prb || !**prb)
        return;
    if (!prb->QOkToMove())
        return;

    NiTransform nit;
#ifdef VIBLIVION
    // Fixed-step physics: draw the body between its last two states (the swept transform's interval, normally one
    // step ending now), at now - (1 - alpha) * step. TOI-shortened intervals clamp; frozen bodies (inverse interval
    // 0) take the plain copy below.
    if (bhkWorld::bFixedStepInterp)
    {
        const hkSweptTransform& rswept = (**prb)->getRigidMotion()->m_motionState.getSweptTransform();
        float finvInterval = rswept.getInvDeltaTime();
        if (finvInterval > 0.0f)
        {
            float fr = 1.0f - (1.0f - bhkWorld::fInterpAlpha) * bhkWorld::QFixedStep() * finvInterval;
            if (fr < 0.0f)
                fr = 0.0f;
            else if (fr > 1.0f)
                fr = 1.0f;
            hkTransform hkt;
            rswept.approxTransformAt(rswept.getBaseTime() + fr / finvInterval, hkt);
            // A T body sits at a local offset from its node; GetRotation/GetPosition remove it, so do the same here.
            if (bhkRigidBodyT* pt = NiDynamicCast(bhkRigidBodyT, prb))
            {
                hkQuaternion kBody(hkt.getRotation());
                hkQuaternion kNode;
                kNode.setMulInverse(kBody, pt->GetLocalRot());
                hkVector4 kOffset;
                kOffset.setRotatedDir(kNode, pt->QLocalPos());
                hkt.getTranslation().sub4(kOffset);
                hkt.getRotation().set(kNode);
            }
            HK2NI(&nit.m_Rotate, &hkt);
            HK2NI(&nit.m_Translate, &hkt.getTranslation());
            SetTransform(nit);
            return;
        }
    }
#endif
    {
        NiQuaternion niq;
        prb->GetRotation(niq);
        niq.ToRotation(nit.m_Rotate);
    }
    prb->GetPosition(nit.m_Translate);
    SetTransform(nit);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089ECC0 XB1.2.1 0x827AAD18 PC1.2 0x006F70F0 PC1.1 0x0072D4A0 PC1.0 0x0072D770 XB1.0 ?.
NiPoint3 bhkCollisionObject::GetVelocity()
{
    NiPoint3 kVelocity;
    if (spWorldObject)
        HK2NI(&kVelocity, &((bhkRigidBody*)(bhkWorldObject*)spWorldObject)->GetLinearVelocity());
    else
        kVelocity = NiPoint3::ZERO;
    return kVelocity;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0089ED20 XB1.2.1 0x827AAD80 PC1.2 0x006F7150 PC1.1 0x0072D510 PC1.0 0x0072D7E0 XB1.0 ?.
void bhkCollisionObject::SetMotionType(hkMotion::MotionType aeType, bhkWorldObject* apObject)
{
    bhkRigidBody* prb = 0;
    if (apObject)
        prb = apObject->IsKindOf(&bhkRigidBody::ms_RTTI)
            ? static_cast<bhkRigidBody*>(apObject) : 0;
    if (!prb)
        prb = (bhkRigidBody*)(bhkWorldObject*)spWorldObject;
    if (!prb)
        return;
    if (prb->GetMotionType() == (int)aeType)
        return;
    if (!prb->SetMotionType(aeType))
        return;
    SetSetLocal(prb->GetMotionType() < hkMotion::MOTION_KEYFRAMED);
    if (prb->GetMotionType() < hkMotion::MOTION_KEYFRAMED)
        prb->SetActive(true);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0089EE00 XB1.2.1 0x827AAEB0 PC1.2 0x006F7230 PC1.1 0x0072D5D0 PC1.0 0x0072D8A0 XB1.0 ?.
void bhkCollisionObject::ClearVelocities()
{
    bhkRigidBody* prb = (bhkRigidBody*)(bhkWorldObject*)spWorldObject;
    if (!prb)
        return;
    if (!prb->GetLinearVelocity().equals3(hkVector4::getZero()))
        prb->SetLinearVelocity(hkVector4::getZero());
    if (!prb->GetAngularVelocity().equals3(hkVector4::getZero()))
        prb->SetAngularVelocity(hkVector4::getZero());
}

// Game units to Havok units.
// Defined elsewhere.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0089E930 XB1.2.1 0x827AA828 PC1.2 0x006F6D60 PC1.1 0x0072D110 PC1.0 0x0072D3E0 XB1.0 ?.
void bhkCollisionObject::CopyMembers(bhkCollisionObject* apDest, NiCloningProcess& arCloneData)
{
    bhkNiCollisionObject::CopyMembers(apDest, arCloneData);
}



// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089EAE0 XB1.2.1 0x827AAAA0 PC1.2 0x006F6F10 PC1.1 0x0072D2F0 PC1.0 0x0072D5C0 XB1.0 ?.
void bhkCollisionObject::NitohkTransform()
{
    bhkRigidBody* prb = (bhkRigidBody*)(bhkWorldObject*)spWorldObject;
    if (!prb || !prb->Gethk() || !prb->QOkToMove())
        return;
    hkRigidBody* pbody = prb->Gethk();
    NiAVObject* pobj = GetTargetObject();
    if (!pbody || !pobj)
        return;
    NiTransform nit = pobj->GetWorldTransform();
    NiQuaternion niq;
    niq.FromRotation(nit.m_Rotate);
    bool bKeyframed = (m_uFlags >> 6) & 1;
    if (bKeyframed)
    {
        hkVector4 hkv;
        NI2HK(&hkv, &nit.m_Translate);
        hkQuaternion hkr;
        hkr.m_vec(0) = niq.GetX();
        hkr.m_vec(1) = niq.GetY();
        hkr.m_vec(2) = niq.GetZ();
        hkr.m_vec(3) = niq.GetW();
        hkr.m_vec.normalize4();
        bhkNiCollisionObject::KeyframeCrit.Lock();
        prb->SetPosRot(hkv, hkr);
        bhkNiCollisionObject::KeyframeCrit.Unlock();
    }
    else if (QUseVel())
        prb->ApplyHardKeyframe(nit.m_Translate, niq);
    else if (prb->GetMotionType() < hkMotion::MOTION_KEYFRAMED)
        prb->ApplyHardKeyframe(nit.m_Translate, niq);
    else
    {
        hkVector4 hkv;
        NI2HK(&hkv, &nit.m_Translate);
        hkQuaternion hkr;
        hkr.m_vec(0) = niq.GetX();
        hkr.m_vec(1) = niq.GetY();
        hkr.m_vec(2) = niq.GetZ();
        hkr.m_vec(3) = niq.GetW();
        hkr.m_vec.normalize4();
        bhkNiCollisionObject::KeyframeCrit.Lock();
        prb->SetPosRot(hkv, hkr);
        bhkNiCollisionObject::KeyframeCrit.Unlock();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047F950 XB1.2.1 ? PC1.2 0x0047F770 PC1.1 - PC1.0 - XB1.0 ?.

// Name src: Gamebryo 2.0. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0089EFA0 XB1.2.1 ? PC1.2 F0x006F73D0 PC1.1 F0x0072D140 PC1.0 F0x0072D410 XB1.0 ?.
bool bhkCollisionObject::RegisterStreamables(NiStream& arStream)
{
    return bhkNiCollisionObject::RegisterStreamables(arStream);
}

// Name src: Gamebryo 2.0. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0089EFB0 XB1.2.1 ? PC1.2 F0x006F73E0 PC1.1 F0x0072D150 PC1.0 F0x0072D420 XB1.0 ?.
void bhkCollisionObject::SaveBinary(NiStream& arStream)
{
    bhkNiCollisionObject::SaveBinary(arStream);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool bhkRigidBody::QOkToMove()
{
    hkRigidBody* pRigid = Gethk();
    return !(pRigid->m_motion->getType() == 7 && pRigid->getWorld() != 0);
}
