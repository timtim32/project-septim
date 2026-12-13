// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkRigidBody.cpp).
#include <hkdynamics/entity/hkSpatialRigidBodyDeactivator.h>
#include "BSHavok/bhkAction.h"
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkConstraint.h"
#include "BSHavok/bhkFixedConstraint.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkConvert.h"
#include "BSHavok/bhkPhantom.h"
#include "BSShared/BSCloningProcess.h"
#include "BSShared/BSTestObjects.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkbase/error/hkError.h>
#include <hkbase/memory/hkMemory.h>
#include <hkbase/stream/hkOstream.h>
#include <hkcollide/shape/hkShape.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/hkMotion.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkmath/linear/hkQuaternion.h>
#include <intrin.h>
#include <math.h>
#include "Port/PortLog.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "TESShared/DiskLayout.h"
#include <stdio.h>
#include "Types.h"
#include <xmmintrin.h>
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkWorldObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/world/hkWorldObject.h>
#include "BSHavok/bhkSerializable.h"

// Out-of-line in TEShavokUtilities.cpp; reached under these names.
// INIT PC1.2.1 0x00A12300 XB1.2.1 ? PC1.2 0x00A00480 PC1.1 0x009DD430 PC1.0 0x009CBDE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7D84 XB1.2.1 0x82AEC220 PC1.2 0x00B9C784 PC1.1 0x00B62F7C PC1.0 0x00B492FC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkRigidBody, bhkEntity);

// GLOBAL PC1.2.1 0x00BA7D80 XB1.2.1 ? PC1.2 0x00B9C780 PC1.1 0x00B62F78 PC1.0 0x00B492F8 XB1.0 ?. Name src: OR PDB
UInt32 bhkRigidBody::iCount;

// FUNCTION PC1.2.1 0x00533360 XB1.2.1 0x82287C08 PC1.2 0x00533220 PC1.1 0x00527E50 PC1.0 0x00528340 XB1.0 ?.

// GLOBAL PC1.2.1 0x00B2EB00 XB1.2.1 0x82A50F6C PC1.2 0x00B24918 PC1.1 0x00AE644C PC1.0 0x00AD0E3C XB1.0 ?. Name src: OR PDB
bool bhkRigidBody::bStartInactive = true;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00533350 XB1.2.1 0x82287C78 PC1.2 0x00533210 PC1.1 0x00527E40 PC1.0 0x00528330 XB1.0 ?.
UInt32 bhkRigidBody::QCinfoSize()
{
    return 0xE0;
}

// Ragdoll deactivator thresholds.
// GLOBAL PC1.2.1 0x00B2FD20 XB1.2.1 ? PC1.2 0x00B25B30 PC1.1 0x00AE6BEC PC1.0 0x00AD15DC XB1.0 ?. Name src: OR PDB
float hkSpatialRigidBodyDeactivator::fHighFreqTrans = 0.01f;
// GLOBAL PC1.2.1 0x00B2FD24 XB1.2.1 ? PC1.2 0x00B25B34 PC1.1 0x00AE6BF0 PC1.0 0x00AD15E0 XB1.0 ?. Name src: OR PDB
float hkSpatialRigidBodyDeactivator::fHighFreqRot = 0.005f;
// GLOBAL PC1.2.1 0x00B2FD28 XB1.2.1 ? PC1.2 0x00B25B38 PC1.1 0x00AE6BF4 PC1.0 0x00AD15E4 XB1.0 ?. Name src: OR PDB
float hkSpatialRigidBodyDeactivator::fLowFreqTrans = 0.1f;
// GLOBAL PC1.2.1 0x00B2FD2C XB1.2.1 ? PC1.2 0x00B25B3C PC1.1 0x00AE6BF8 PC1.0 0x00AD15E8 XB1.0 ?. Name src: OR PDB
float hkSpatialRigidBodyDeactivator::fLowFreqRot = 0.2f;

// FUNCTION PC1.2.1 0x008A5790 XB1.2.1 0x827AF198 PC1.2 0x006FDB20 PC1.1 0x00737690 PC1.0 0x007377A0 XB1.0 ?.
bhkRigidBodyCinfo::bhkRigidBodyCinfo()
{
    hk.m_maxLinearVelocity = 10000.0f;
    hk.m_qualityType = HK_COLLIDABLE_QUALITY_INVALID;
    hk.m_maxAngularVelocity = 31.415901f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A3180 XB1.2.1 ? PC1.2 0x006FB5D0 PC1.1 0x00735120 PC1.0 0x00735260 XB1.0 ?.
void bhkRigidBody::SetDeactivatorValues(float afHighTrans, float afHighRot, float afLowTrans, float afLowRot)
{
    hkSpatialRigidBodyDeactivator::fHighFreqTrans = afHighTrans;
    hkSpatialRigidBodyDeactivator::fHighFreqRot = afHighRot;
    hkSpatialRigidBodyDeactivator::fLowFreqTrans = afLowTrans;
    hkSpatialRigidBodyDeactivator::fLowFreqRot = afLowRot;
}

// Compiler-generated destructor (releases m_entries); the helper only forces its emission.
// FUNCTION PC1.2.1 0x008A5090 XB1.2.1 ? PC1.2 0x00531E60 PC1.1 0x00526B90 PC1.0 0x005284E0 XB1.0 ?.
void EmithkEntityCinfoDtor(hkEntityCinfo* apInfo) { apInfo->hkEntityCinfo::~hkEntityCinfo(); }

// Fixes (abFlag) or releases every rigid body of a scene graph.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A5580 XB1.2.1 0x827AED60 PC1.2 0x006FD910 PC1.1 0x007373F0 PC1.0 0x00737500 XB1.0 ?.
void bhkRigidBody::SetFixed(NiAVObject* apObject, bool abFix)
{
    if (!apObject)
        return;
    bhkCollisionObject* pco = bhkCollisionObject::GetbhkCollisionObject(apObject);
    bhkRigidBody* prb = pco ? (bhkRigidBody*)pco->GetWorldObject() : 0;
    if (prb)
    {
        if (abFix)
            prb->Fix();
        else
            prb->UnFix();
    }
    NiNode* pnode = apObject->IsNode();
    if (pnode)
    {
        for (UInt32 I = 0; I < pnode->GetArrayCount(); I++)
            bhkRigidBody::SetFixed(pnode->GetAt(I), abFix);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A5600 XB1.2.1 ? PC1.2 0x006FD990 PC1.1 0x00737470 PC1.0 0x00737580 XB1.0 ?.
void bhkRigidBody::RemoveActionConstraints()
{
    NiTSimpleList<NiPointer<bhkSerializable> >* pList = &ActionConstraint;
    while (pList && pList->GetItem())
    {
        bhkSerializable* pact = pList->GetItem();
        if (pact)
        {
            if (pact->IsKindOf(&bhkConstraint::ms_RTTI))
            {
                if (pact->GethkWorld())
                    pact->Remove();
            }
            else if (pact->IsKindOf(&bhkAction::ms_RTTI))
            {
                if (pact->GethkWorld())
                    pact->Remove();
            }
        }
        pList->RemoveHead();
    }
}

// Walks a scene graph, running the helper on the world object of every collision object.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A5720 XB1.2.1 0x827AF0D8 PC1.2 0x006FDAB0 PC1.1 0x00737620 PC1.0 0x00737730 XB1.0 ?.
void bhkRigidBody::RemoveAllActionConstraints(NiAVObject* apObject)
{
    if (!apObject)
        return;
    bhkCollisionObject* pco = bhkCollisionObject::GetbhkCollisionObject(apObject);
    bhkRigidBody* prb = pco ? (bhkRigidBody*)pco->GetWorldObject() : 0;
    if (prb)
        prb->RemoveActionConstraints();
    NiNode* pnode = apObject->IsNode();
    if (pnode)
    {
        for (UInt32 I = 0; I < pnode->GetArrayCount(); I++)
            bhkRigidBody::RemoveAllActionConstraints((NiNode*)pnode->GetAt(I));
    }
}

// Pre-0x0B rigid body construction info, read raw by bhkRigidBody::LoadBinary. Name src: OR PDB
// Type location src: inferred.
struct oldhkRigidBodyCinfo : public hkEntityCinfo
{
    // FUNCTION PC1.2.1 0x008A4FF0 XB1.2.1 0x827AC8A8 PC1.2 0x006FD3D0 PC1.1 0x00736ED0 PC1.0 0x00737A10 XB1.0 ?.
    oldhkRigidBodyCinfo();
    bhkVector4 m_position;           // 20. Name src: OR PDB
    bhkVector4 m_rotation;           // 30. Name src: OR PDB
    bhkVector4 m_linearVelocity;     // 40. Name src: OR PDB
    bhkVector4 m_angularVelocity;    // 50. Name src: OR PDB
    bhkMatrix3 m_inertiaTensor;      // 60. Name src: OR PDB
    bhkVector4 m_centerOfMass;       // 90. Name src: OR PDB
    float m_mass;                    // A0. Name src: OR PDB
    float m_linearDamping;           // A4. Name src: OR PDB
    float m_angularDamping;          // A8. Name src: OR PDB
    float m_friction;                // AC. Name src: OR PDB
    float m_restitution;             // B0. Name src: OR PDB
    hkEnum<hkMotion::MotionType, signed char> m_motionType; // B4. Name src: OR PDB
    hkEnum<hkRigidBodyDeactivator::DeactivatorType, signed char> m_rigidBodyDeactivatorType; // B5. Name src: OR PDB
    UInt32 m_iPad2;                     // B8. Name src: inferred
    UInt32 m_iPad3;                     // BC. Name src: inferred
};

// FUNCTION PC1.2.1 0x008A4FF0 XB1.2.1 0x827AC8A8 PC1.2 0x006FD3D0 PC1.1 0x00736ED0 PC1.0 0x00737A10 XB1.0 ?.
oldhkRigidBodyCinfo::oldhkRigidBodyCinfo()
{
}

#ifdef VIBLIVION
// 32-bit image (0xC0 bytes); m_properties skipped so the destructor never frees its disk pointer.
static const DiskField kOldRigidBodyCinfo64[] = {
    VIBLIVION_DISK_FIELD(oldhkRigidBodyCinfo, m_collisionFilterInfo, 0x0),
    VIBLIVION_DISK_FIELD(oldhkRigidBodyCinfo, m_shape, 0x4),
    VIBLIVION_DISK_FIELD(oldhkRigidBodyCinfo, m_broadPhaseType, 0x8),
    VIBLIVION_DISK_FIELD(oldhkRigidBodyCinfo, m_collisionResponse, 0x18),
    VIBLIVION_DISK_FIELD(oldhkRigidBodyCinfo, m_processContactCallbackDelay, 0x1A),
    { 0x20, (UInt16)offsetof(oldhkRigidBodyCinfo, m_position), 0xA0, false },
};
static_assert(sizeof(oldhkRigidBodyCinfo) - offsetof(oldhkRigidBodyCinfo, m_position) >= 0xA0, "old cinfo tail");
#endif

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A3200 XB1.2.1 ? PC1.2 0x006FB650 PC1.1 0x00735190 PC1.0 0x007352D0 XB1.0 ?.
const char* bhkRigidBodyCinfo::GetQualityTypeString()
{
    const char* pstring = 0;
    switch (hk.m_qualityType)
    {
    case 0: pstring = "Invalid"; break;
    case 1: pstring = "Fixed"; break;
    case 2: pstring = "Keyframed"; break;
    case 3: pstring = "Debris"; break;
    case 4: pstring = "Moving"; break;
    case 5: pstring = "Critical"; break;
    case 6: pstring = "Bullet"; break;
    case 7: pstring = "User"; break;
    }
    return pstring;
}

// FUNCTION PC1.2.1 0x00532DF0 XB1.2.1 0x8228A750 PC1.2 0x00677730 PC1.1 0x0052AA30 PC1.0 0x0052AF80 XB1.0 ?.
template <> NiTSimpleList<NiPointer<bhkSerializable> >::NiTSimpleList(NiPointer<bhkSerializable> aspItem)
{
    m_item = aspItem;
    m_pkNext = 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008A41F0 XB1.2.1 0x827ADB38 PC1.2 0x006FC560 PC1.1 0x007360D0 PC1.0 0x00736280 XB1.0 ?.
NiObject* bhkRigidBody::CreateObject()
{
    return new bhkRigidBody;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A58C0 XB1.2.1 0x827B0238 PC1.2 0x006FDC50 PC1.1 0x007377A0 PC1.0 0x007378B0 XB1.0 ?.
NiObject* bhkRigidBody::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkRigidBody* pobj = new bhkRigidBody;
    CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A5980 XB1.2.1 0x827AF548 PC1.2 0x006FDD10 PC1.1 0x00737850 PC1.0 0x00737960 XB1.0 ?.
hkSerializableCinfo* bhkRigidBody::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        bhkRigidBodyCinfo* pkInfo = new bhkRigidBodyCinfo;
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

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008A50E0 XB1.2.1 0x827AF7A0 PC1.2 0x006FD470 PC1.1 0x00736F70 PC1.0 0x00737080 XB1.0 ?.
void bhkRigidBody::LinkObject(NiStream& arStream)
{
    bhkWorldObject::LinkObject(arStream);
    UInt32 ilinks = arStream.GetLinkCount();
    for (UInt32 i = 0; i < ilinks; i++)
    {
        bhkSerializable* pac = (bhkSerializable*)arStream.GetObjectFromLinkID();
        if (pac)
            AddActCon(pac);
    }
}

// Thickness limit under which a body gets the debris quality.
// Mass limit under which a body gets the debris quality.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A2D60 XB1.2.1 ? PC1.2 0x006FB1B0 PC1.1 0x00734CE0 PC1.0 0x00734E90 XB1.0 ?.
void bhkRigidBodyCinfo::Scale(float afScale)
{
    // Scales the center of mass, inertia tensor and mass of the Havok part.
    float fScale = afScale;
    float fscaleCubed = fScale * afScale * afScale;
    hk.m_centerOfMass.mul4(afScale);
    hkReal* pRow = &hk.m_inertiaTensor(0, 1);
    int iCount = 3;
    do
    {
        pRow[-4] *= fscaleCubed;
        pRow[0] *= fscaleCubed;
        pRow[4] *= fscaleCubed;
        ++pRow;
    } while (--iCount);
    hk.m_mass *= afScale;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A4E30 XB1.2.1 0x827AF2D8 PC1.2 0x006FD210 PC1.1 0x00736D20 PC1.0 0x00736ED0 XB1.0 ?.
void bhkRigidBody::CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData)
{
    bhkRigidBodyCinfo* pi = QCinfoPtr();
    if (pi)
    {
        float fScale = static_cast<BSCloningProcess&>(arCloneData).Scale.x;
        if (fScale != 1.0f)
            pi->Scale(fScale);
    }
    bhkWorldObject::CopyMembers(apDest, arCloneData);
    bhkRigidBody* prb = (bhkRigidBody*)apDest;
    UInt32 uiFlags = iFlags;
    NiTSimpleList<NiPointer<bhkSerializable> >* plist = &ActionConstraint;
    prb->iFlags = (prb->iFlags | uiFlags) & ~(UNDERWATER | BATCH_ADD_BODY | BATCH_REMOVE_BODY);

    hkRigidBody* pSourceBody = static_cast<hkRigidBody*>(phkObject);
    hkCollidable* pCollidable = bhkGetCollidable(pSourceBody);
    CFilter kFilter(pCollidable ? pCollidable->getCollisionFilterInfo() : 0);
    if (kFilter.QMoppScaled() || static_cast<BSCloningProcess&>(arCloneData).Scale.x != 1.0f)
    {
        hkRigidBody* pDestBody = static_cast<hkRigidBody*>(prb->phkObject);
        hkCollidable* pDestCollidable = bhkGetCollidable(pDestBody);
        CFilter kDestFilter(pDestCollidable ? pDestCollidable->getCollisionFilterInfo() : 0);
        kDestFilter.iFilter |= 0x2000;
        hkCollidable* pDestCollidableForWrite = bhkGetCollidable(pDestBody);
        if (pDestCollidableForWrite)
            pDestCollidableForWrite->setCollisionFilterInfo(kDestFilter.iFilter);
        prb->UpdateCFilter();
    }

    for (; plist && plist->GetItem(); plist = plist->m_pkNext)
    {
        bhkSerializable* pac = (bhkSerializable*)plist->GetItem()->CreateClone(arCloneData);
        prb->AddActCon(pac);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A4070 XB1.2.1 0x827B3CE0 PC1.2 0x00701770 PC1.1 0x00735F70 PC1.0 0x00736120 XB1.0 ?.
template <> void NiTSimpleList<NiPointer<bhkSerializable> >::AddHead(NiPointer<bhkSerializable> aspItem)
{
    if (aspItem == 0)
        return;
    if (m_item != 0)
    {
        NiTSimpleList<NiPointer<bhkSerializable> >* pNode = new NiTSimpleList<NiPointer<bhkSerializable> >(m_item);
        pNode->m_pkNext = m_pkNext;
        m_pkNext = pNode;
        m_item = aspItem;
    }
    else
        m_item = aspItem;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A4DB0 XB1.2.1 0x827ADA20 PC1.2 0x006FD190 PC1.1 0x00736CC0 PC1.0 0x00736E70 XB1.0 ?.
template <> void NiTSimpleList<NiPointer<bhkSerializable> >::RemoveAll()
{
    while (m_pkNext)
    {
        NiTSimpleList<NiPointer<bhkSerializable> >* pNext = m_pkNext->m_pkNext;
        delete m_pkNext;
        m_pkNext = pNext;
    }
    m_item = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A4260 XB1.2.1 0x827ACAC8 PC1.2 0x006FC5D0 PC1.1 0x00736130 PC1.0 0x007362E0 XB1.0 ?.
void bhkRigidBody::Init(hkSerializableCinfo* apInfo)
{
    if (!apInfo)
        return;

    bhkRigidBodyCinfo* pkInfo = (bhkRigidBodyCinfo*)apInfo;
    int etype = 8;

    if (pkInfo->GetHK().m_allowedPenetrationDepth <= 1.1920929e-7f || pkInfo->GetHK().m_allowedPenetrationDepth > 0.2f)
        pkInfo->GetHK().m_allowedPenetrationDepth = 0.15f;
    if (pkInfo->GetHK().m_maxLinearVelocity < 250.0f)
        pkInfo->GetHK().m_maxLinearVelocity = 250.0f;
    if (pkInfo->GetHK().m_restitution >= 1.99f)
        pkInfo->GetHK().m_restitution = 1.98f;

    if (pkInfo->GetHK().m_mass != 0.0f)
    {
        SInt8 cMotionType = pkInfo->GetHK().m_motionType;
        if (cMotionType >= 6)
        {
            etype = cMotionType;
            pkInfo->SetMotionType(hkMotion::MOTION_DYNAMIC);
            pkInfo->GetHK().m_qualityType = HK_COLLIDABLE_QUALITY_MOVING;
        }
        else if (pkInfo->GetHK().m_qualityType == 0)
        {
            pkInfo->GetHK().m_qualityType = HK_COLLIDABLE_QUALITY_MOVING;
        }
    }
    else if (pkInfo->GetHK().m_motionType == 7)
    {
        pkInfo->GetHK().m_qualityType = HK_COLLIDABLE_QUALITY_FIXED;
    }

    pkInfo->ToHK();
    hkRigidBody* pBody = new hkRigidBody(pkInfo->GetHK());
    if (etype != 8)
    {
        pkInfo->SetMotionType((hkMotion::MotionType)etype);
        pBody->setMotionType((hkMotion::MotionType)etype, HK_ENTITY_ACTIVATION_DO_ACTIVATE, HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK);
    }
    SethkObject(pBody);
    pBody->removeReference();

    if (!(pkInfo->GetHK().m_motionType >= 6))
    {
        if (pkInfo->GetHK().m_motionType > 0)
        {
            hkRigidBody* po = (hkRigidBody*)phkObject;
            hkRigidBody* pRigid = po;
            hkCollidable* pCollidable = pRigid ? pRigid->getCollidable() : 0;
            if (pCollidable)
            {
                hkAabb localAabb;
                GetAabbLocal(localAabb);
                hkVector4 dimensions;
                dimensions.setSub4(localAabb.m_max, localAabb.m_min);
                float* pfExtent = (float*)&dimensions;
                float fLight;
                int iThin;
                iThin = (pfExtent[0] > pfExtent[1]) ? ((pfExtent[1] > pfExtent[2]) ? 2 : 1) : ((pfExtent[0] > pfExtent[2]) ? 2 : 0);

                if (pfExtent[iThin] > bhkWorld::fDebrisMinExtent || (fLight = bhkWorld::fDebrisMaxVelocity, GetMaxLinearVelocity() < fLight))
                {
                    pCollidable->getBroadPhaseHandle()->m_objectQualityType = 3;
                    pkInfo->GetHK().m_qualityType = HK_COLLIDABLE_QUALITY_DEBRIS;
                }
                else if (pkInfo->GetHK().m_qualityType == 3)
                {
                    pCollidable->getBroadPhaseHandle()->m_objectQualityType = 4;
                    pkInfo->GetHK().m_qualityType = HK_COLLIDABLE_QUALITY_MOVING;
                }
            }
        }
    }
    PostInit(apInfo);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A44F0 XB1.2.1 0x827ADC40 PC1.2 0x006FC860 PC1.1 0x00736390 PC1.0 0x00736540 XB1.0 ?.
void bhkRigidBody::LoadBinary(NiStream& arStream)
{
    bhkEntity::LoadBinary(arStream);
    bhkRigidBodyCinfo* pi;
    {
        pi = QCinfoPtr();
    }
    if (pi)
    {
        pi->Endian();
        if (pi->GetHK().m_mass == 0.0f && GetDynamicMass() == 0.0f)
        {
            COL_LAYER elayer = (COL_LAYER)(pi->m_collisionFilterInfo & 0x3F);
            if (elayer != 2)
                pi->SetMotionType(hkMotion::MOTION_FIXED);
        }
    }
    arStream.ReadMultipleLinkIDs();
    NiStreamLoadBinary(arStream, iFlags);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A45A0 XB1.2.1 0x827ADD00 PC1.2 0x006FC910 PC1.1 0x00736440 PC1.0 0x007365F0 XB1.0 ?.
bool bhkRigidBody::RegisterStreamables(NiStream& arStream)
{
    bool bres = bhkWorldObject::RegisterStreamables(arStream);
    if (bres)
    {
        for (NiTSimpleList<NiPointer<bhkSerializable> >* plist = &ActionConstraint; plist && plist->GetItem(); plist = plist->m_pkNext)
        {
            plist->GetItem()->RegisterStreamables(arStream);
        }
    }
    return bres;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A5120 XB1.2.1 0x827AF800 PC1.2 0x006FD4B0 PC1.1 0x00736FB0 PC1.0 0x007370C0 XB1.0 ?.
void bhkRigidBody::SaveBinary(NiStream& arStream)
{
    bhkWorldObject::SaveBinary(arStream);
    UInt32 icount = GetActConCount();
    NiStreamSaveBinary(arStream, icount);
    for (NiTSimpleList<NiPointer<bhkSerializable> >* plist = &ActionConstraint; plist && plist->GetItem(); plist = plist->m_pkNext)
    {
        arStream.SaveLinkID(plist->GetItem());
    }
    NiStreamSaveBinary(arStream, iFlags);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A4740 XB1.2.1 0x827AE0D0 PC1.2 0x006FCAB0 PC1.1 0x007365C0 PC1.0 0x00736770 XB1.0 ?.
UInt32 bhkRigidBody::GetActConCount()
{
    UInt32 icount = 0;
    for (NiTSimpleList<NiPointer<bhkSerializable> >* plist = &ActionConstraint; plist && plist->GetItem(); plist = plist->m_pkNext)
    {
        ++icount;
    }
    return icount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A53C0 XB1.2.1 0x827AE1B8 PC1.2 0x006FD750 PC1.1 0x00737240 PC1.0 0x00737350 XB1.0 ?.
void bhkRigidBody::Kill()
{
    ActionConstraint.RemoveAll();
    bhkSerializable::Kill();
}

// Name src: Gamebryo.
// FUNCTION PC1.2.1 0x00677CA0 XB1.2.1 ? PC1.2 0x006777B0 PC1.1 0x00662DA0 PC1.0 0x00662F10 XB1.0 ?.
template <> bool NiTSimpleList<NiPointer<bhkSerializable> >::IsEmpty() const
{
    return !m_pkNext && m_item == NiPointer<bhkSerializable>(0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0067A760 XB1.2.1 ? PC1.2 F0x005387B0 PC1.1 F0x00664310 PC1.0 F0x00664480 XB1.0 ?.
template <> void NiTSimpleList<NiPointer<bhkSerializable> >::Remove(NiPointer<bhkSerializable> aspItem)
{
    if (aspItem && !IsEmpty())
    {
        NiTSimpleList<NiPointer<bhkSerializable> >* pPrev = this;
        for (NiTSimpleList<NiPointer<bhkSerializable> >* pNode = this; pNode; pPrev = pNode, pNode = pNode->m_pkNext)
        {
            if (pNode->m_item == aspItem)
            {
                if (pNode == this)
                {
                    NiTSimpleList<NiPointer<bhkSerializable> >* pNext = m_pkNext;
                    if (pNext)
                    {
                        m_pkNext = pNext->m_pkNext;
                        m_item = pNext->m_item;
                        delete pNext;
                    }
                    else
                        m_item = 0;
                }
                else
                {
                    pPrev->m_pkNext = pNode->m_pkNext;
                    delete pNode;
                }
                return;
            }
        }
    }
}

void (NiTSimpleList<NiPointer<bhkSerializable> >::*g_pfnEmitSerializableListRemove)(NiPointer<bhkSerializable>) = &NiTSimpleList<NiPointer<bhkSerializable> >::Remove;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A46C0 XB1.2.1 0x827AE008 PC1.2 0x006FCA30 PC1.1 0x00736550 PC1.0 0x00736700 XB1.0 ?.
void bhkRigidBody::AddActCon(bhkSerializable* apActCon)
{
    if (!apActCon)
        return;
    if (NiIsKindOf(bhkConstraint, apActCon) || NiIsKindOf(bhkAction, apActCon))
        ActionConstraint.AddHead(NiPointer<bhkSerializable>(apActCon));
}

// Deactivation of resting bodies when they are added.
// Disables the blend collision handling.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A47C0 XB1.2.1 0x827AE1F0 PC1.2 0x006FCB30 PC1.1 0x00736640 PC1.0 0x007367F0 XB1.0 ?.
void bhkRigidBody::AddActConToWorld(bhkWorld* apWorld)
{
    for (NiTSimpleList<NiPointer<bhkSerializable> >* plist = &ActionConstraint; plist && plist->GetItem(); plist = plist->m_pkNext)
    {
        plist->GetItem()->Add(apWorld);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A48C0 XB1.2.1 0x827AE358 PC1.2 0x006FCC30 PC1.1 0x00736730 PC1.0 0x007368E0 XB1.0 ?.
bool bhkRigidBody::Add(bhkWorld* apWorld)
{
    bhkNiCollisionObject* pcol = bhkNiCollisionObject::Getbhk(**this);
    bhkBlendCollisionObject* pblendCol;
    if (!pcol)
        pblendCol = 0;
    else
        pblendCol = NiIsKindOf(bhkBlendCollisionObject, pcol) ? (bhkBlendCollisionObject*)pcol : 0;
    if (pblendCol && !(pblendCol->QHeirGain() < 1.0f) && !(pblendCol->QVelGain() < 1.0f) && !pblendCol->GetForceAdd() && !bhkWorld::bAddBipedWhenKeyframed)
    {
        if (GethkWorld())
            Remove();
        pblendCol->SetStoredWorld(apWorld);
        return true;
    }

    bool bres = bhkWorldObject::Add(apWorld);
    if (bres)
    {
        if (bhkRigidBody::bStartInactive && !apWorld->IsBatchingAdds() && GetLinearVelocity().equals3(hkVector4Zero) && GetAngularVelocity().equals3(hkVector4Zero))
            SetActive(false);
        AddActConToWorld(apWorld);
    }
    if (pblendCol)
        pblendCol->SetStoredWorld(apWorld);
    return bres;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A4A60 XB1.2.1 0x827AE648 PC1.2 0x006FCDD0 PC1.1 0x00736900 PC1.0 0x00736AB0 XB1.0 ?.
bool bhkRigidBody::ForceAdd(bhkWorld* apWorld)
{
    bool bres = bhkWorldObject::Add(apWorld);
    if (bres)
    {
        if (bhkRigidBody::bStartInactive && !apWorld->IsBatchingAdds() && GetLinearVelocity().equals3(hkVector4Zero) && GetAngularVelocity().equals3(hkVector4Zero))
            SetActive(false);
        AddActConToWorld(apWorld);
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 join the property as int, rewrap it in a value assigned over a default one (dead high store kept).
    hkPropertyValue kValue;
    kValue = hkPropertyValue((this && phkObject) ? Gethk()->getProperty((unsigned int)&bhkNiCollisionObject::ms_RTTI).getInt() : 0);
    NiObject* pObject = (NiObject*)kValue.getPtr();
    if (pObject)
    {
        bhkBlendCollisionObject* pblendCol = NiIsKindOf(bhkBlendCollisionObject, pObject) ? (bhkBlendCollisionObject*)pObject : 0;
        if (pblendCol)
            pblendCol->SetStoredWorld(apWorld);
    }
#else
    bhkNiCollisionObject* pcol = bhkNiCollisionObject::Getbhk(**this);
    if (pcol)
    {
        bhkBlendCollisionObject* pblendCol = NiIsKindOf(bhkBlendCollisionObject, pcol) ? (bhkBlendCollisionObject*)pcol : 0;
        if (pblendCol)
            pblendCol->SetStoredWorld(apWorld);
    }
#endif
    return bres;
}

// Unit vector used when the body is missing.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A3420 XB1.2.1 0x827ACD50 PC1.2 0x006FB870 PC1.1 0x007353E0 PC1.0 0x00735520 XB1.0 ?.
bool bhkRigidBody::SetMotionType(hkMotion::MotionType aeMotion)
{
    if (this)
    {
        hkRigidBody* pb = static_cast<hkRigidBody*>(phkObject);
        if (pb)
        {
            CFilter ifilter = GetCollisionFilter();
            if (ifilter.GetLayer() == L_BIPED)
            {
                MarkWrite();
                pb->setMotionType((hkMotion::MotionType)aeMotion, HK_ENTITY_ACTIVATION_DO_ACTIVATE, HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK);
                MarkWrite();
                return true;
            }
            int eoldType = pb->m_motion->getType();
            if (eoldType != (int)aeMotion)
            {
                switch (eoldType)
                {
                case 6:
                case 7:
                    if ((int)aeMotion < hkMotion::MOTION_KEYFRAMED && GetDynamicMass() == 0.0f)
                        break;
                default:
                    MarkWrite();
                    pb->setMotionType((hkMotion::MotionType)aeMotion, HK_ENTITY_ACTIVATION_DO_ACTIVATE, HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK);
                    MarkWrite();
                    return true;
                }
            }
        }
    }
    return false;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline hkShape* GetBodyShape(hkRigidBody* apBody)
{
    hkCollidable* pCollidable = apBody ? bhkGetCollidable(apBody) : 0;
    return pCollidable ? const_cast<hkShape*>(pCollidable->getShape()) : 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A2ED0 XB1.2.1 0x827AC378 PC1.2 0x006FB320 PC1.1 0x00734E90 PC1.0 0x00735040 XB1.0 ?.
hkVector4& bhkRigidBody::GetPosition(hkVector4& arPos)
{
    hkRigidBody* pb = **this;
    arPos = pb ? pb->getPosition() : hkVector4Zero;
    return arPos;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A2F10 XB1.2.1 0x827AC3C0 PC1.2 0x006FB360 PC1.1 0x00734ED0 PC1.0 0x00735080 XB1.0 ?.
hkQuaternion& bhkRigidBody::GetRotation(hkQuaternion& arRot)
{
    hkRigidBody* pb = **this;
    arRot = pb ? pb->getRotation() : hkQuaternionIdentity;
    return arRot;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A2F50 XB1.2.1 0x827AC408 PC1.2 0x006FB3A0 PC1.1 0x00734F10 PC1.0 0x007350C0 XB1.0 ?.
void bhkRigidBody::SetPosition(const hkVector4& arPos)
{
    if (this)
    {
        hkRigidBody* pb = (hkRigidBody*)phkObject;
        if (pb)
        {
            MarkWrite();
            pb->setPosition(arPos);
            MarkWrite();
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A2F80 XB1.2.1 0x827AC450 PC1.2 0x006FB3D0 PC1.1 0x00734F40 PC1.0 0x007350F0 XB1.0 ?.
void bhkRigidBody::SetRotation(const hkQuaternion& arRot)
{
    if (this)
    {
        hkRigidBody* pb = static_cast<hkRigidBody*>(phkObject);
        if (pb)
        {
            MarkWrite();
            pb->setRotation(arRot);
            MarkWrite();
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A2FB0 XB1.2.1 0x827AC498 PC1.2 0x006FB400 PC1.1 0x00734F70 PC1.0 0x00735120 XB1.0 ?.
void bhkRigidBody::SetPosRot(const hkVector4& arPos, const hkQuaternion& arRot)
{
    if (this)
    {
        hkRigidBody* pb = static_cast<hkRigidBody*>(phkObject);
        if (pb)
        {
            MarkWrite();
            pb->setPositionAndRotation(arPos, arRot);
            MarkWrite();
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A2FF0 XB1.2.1 0x827AC4E8 PC1.2 0x006FB440 PC1.1 0x00734FB0 PC1.0 0x00735160 XB1.0 ?.
hkVector4& bhkRigidBody::GetCenterOfMassLocal(hkVector4& arCOM)
{
    hkRigidBody* pb = **this;
    arCOM = pb ? pb->getCenterOfMassLocal() : hkVector4Zero;
    return arCOM;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A3030 XB1.2.1 0x827AC530 PC1.2 0x006FB480 PC1.1 0x00734FF0 PC1.0 0x007351A0 XB1.0 ?.
hkVector4& bhkRigidBody::GetCenterOfMassInWorld(hkVector4& arCOM)
{
    hkRigidBody* pb = **this;
    arCOM = pb ? pb->getCenterOfMassInWorld() : hkVector4Zero;
    return arCOM;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A3070 XB1.2.1 0x827AC578 PC1.2 0x006FB4C0 PC1.1 0x00735030 PC1.0 0x007355C0 XB1.0 ?.
hkTransform& bhkRigidBody::GetTransform(hkTransform& arTrans)
{
    hkRigidBody* pb = this ? static_cast<hkRigidBody*>(phkObject) : 0;
    if (pb)
        arTrans = pb->getTransform();
    else
        arTrans.setIdentity();
    return arTrans;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bhkConstraint* AsConstraint(const NiPointer<bhkSerializable>& arspItem)
{
    bhkSerializable* pItem = arspItem;
    if (!pItem)
        return 0;
    return NiIsKindOf(bhkConstraint, pItem) ? (bhkConstraint*)pItem : 0;
}

// Drives the body towards a target pose: the velocities that reach the target centre of mass and rotation in one step of 1 / afInvDeltaTime
// (clamped to the motion's maximum velocities) are blended with the current ones by afBlend; gravity for the step is pre-compensated.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A34C0 XB1.2.1 0x827ACE48 PC1.2 0x006FB910 PC1.1 0x00735480 PC1.0 0x00735630 XB1.0 ?.
void bhkRigidBody::ApplyKeyframe(const hkVector4& arNewPos, const hkQuaternion& arNewRot, float afInvDeltaTime, float afVelGain)
{
    hkVector4 hkcom;
    hkVector4 newCenterOfMassInWorld;
    {
        hkVector4 kLocal = GetCenterOfMassLocal(hkcom);
        newCenterOfMassInWorld.setRotatedDir(arNewRot, kLocal);
    }
    newCenterOfMassInWorld.add4(arNewPos);
    hkVector4 lv = newCenterOfMassInWorld;
    lv.sub4(GetCenterOfMassInWorld(hkcom));
    lv.mul4(afInvDeltaTime);
    float fLength = lv.length3();
    float fMax = GethkMaxLinearVelocity();
    if (fLength > fMax)
    {
        lv.mul4(fMax / fLength);
    }
    hkQuaternion oldRotation;
    const hkQuaternion& kOld = GetRotation(oldRotation);
    hkQuaternion inverseOldRotation;
    inverseOldRotation.setInverse(kOld);
    hkQuaternion dR;
    dR.setMul(arNewRot, inverseOldRotation);
    dR.m_vec.normalize4();
    hkVector4 av = hkVector4Zero;
    float fAngle = dR.getAngle();
    if (0.001f < fAngle)
    {
        dR.getAxis(av);
        av.mul4(fAngle * afInvDeltaTime);
    }
    fLength = av.length3();
    fMax = GetMaxAngularVelocity();
    if (fLength > fMax)
    {
        av.mul4(fMax / fLength);
    }
    hkVector4 nlv;
    nlv.setInterpolate4(GetLinearVelocity(), lv, afVelGain);
    hkVector4 nav;
    nav.setInterpolate4(GetAngularVelocity(), av, afVelGain);
    hkWorld* pw = (hkWorld*)GethkWorld();
    if (pw)
    {
        nlv(2) = nlv(2) - ((hkReal)pw->getGravity().getSimdAt(2) * afVelGain) / afInvDeltaTime;
    }
    SetLinearVelocity(nlv);
    SetAngularVelocity(nav);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A3D30 XB1.2.1 0x827AD6F0 PC1.2 0x006FC180 PC1.1 0x00735C70 PC1.0 0x00735E20 XB1.0 ?.
void bhkRigidBody::GetAabb(hkAabb& arOut)
{
    hkTransform trn;
    GetTransform(trn);
    hkRigidBody* pBody = static_cast<hkRigidBody*>(phkObject);
    hkShape* ps = GetBodyShape(pBody);
    if (ps)
    {
        ps->getAabb(trn, 0.001f, arOut);
    }
    else
    {
        bhkVector4 kMin;
        kMin.set(-0.001f, -0.001f, -0.001f, 0.0f);
        bhkVector4 kMax;
        kMax.set(0.001f, 0.001f, 0.001f, 0.0f);
        arOut.m_min.setTransformedPos(trn, kMin.AsHk());
        arOut.m_max.setTransformedPos(trn, kMax.AsHk());
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A3E00 XB1.2.1 0x827AC720 PC1.2 0x006FC250 PC1.1 0x00735D30 PC1.0 0x00735EE0 XB1.0 ?.
void bhkRigidBody::GetAabbLocal(hkAabb& arOut)
{
    hkRigidBody* pBody = this ? static_cast<hkRigidBody*>(phkObject) : 0;
    hkShape* ps = GetBodyShape(pBody);
    if (ps)
    {
        ps->getAabb(hkTransform::getIdentity(), 0.001f, arOut);
    }
    else
    {
        hkVector4 vTemp;
        vTemp.set(-0.001f, -0.001f, -0.001f, 0.0f);
        arOut.m_min = vTemp;
        vTemp.set(0.001f, 0.001f, 0.001f, 0.0f);
        arOut.m_max = vTemp;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A4BA0 XB1.2.1 0x827AE898 PC1.2 0x006FCF10 PC1.1 0x00736A50 PC1.0 0x00736C00 XB1.0 ?.
void bhkRigidBody::Fix()
{
    if (((iFlags & FIXEDCONSTRAINTS) ? true : false))
        return;
    ahkWorld* pWorld = (ahkWorld*)GethkWorld();
    bhkWorld* pw = pWorld ? pWorld->GetbhkWorld() : 0;
    if (!pw)
        return;

    NiTSimpleList<NiPointer<bhkSerializable> >* plist = &ActionConstraint;
    while (plist && plist->GetItem())
    {
        bhkConstraint* pcon = AsConstraint(plist->GetItem());
        plist = plist->m_pkNext;
        if (!pcon)
            continue;
        float fstrength = 1.0f;
        hkRigidBody* pBody = static_cast<hkRigidBody*>(phkObject);
        hkCollidable* pCollidable = pBody ? bhkGetCollidable(pBody) : 0;
        UInt32 uiFilter = pCollidable ? pCollidable->getCollisionFilterInfo() : 0;
        if (CFilter(uiFilter).GetLayer() == L_BIPED)
        {
            switch (CFilter(uiFilter).GetPart() - 0x11)
            {
            case 0:
            case 1:
            case 6:
            case 7:
                fstrength = 0.3f;
                break;
            }
        }
        bhkConstraint* pfixed = bhkFixedConstraint::FixConstraint(pcon, fstrength);
        if (pfixed)
        {
            AddActCon(pfixed);
            pcon->Remove();
            pfixed->Add(pw);
        }
    }
    iFlags |= FIXEDCONSTRAINTS;
}

// Re-adds the attached constraints to the world when the pending flag is set: constraints already in a world are removed
// and dropped from the list, the others are added. The flag is cleared once the list is exhausted.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A53E0 XB1.2.1 0x827AEB50 PC1.2 0x006FD770 PC1.1 0x00737260 PC1.0 0x00737370 XB1.0 ?.
void bhkRigidBody::UnFix()
{
    if (!(((iFlags & FIXEDCONSTRAINTS) ? true : false)))
        return;
    ahkWorld* pWorld = (ahkWorld*)GethkWorld();
    bhkWorld* pw = pWorld ? pWorld->GetbhkWorld() : 0;
    if (!pw)
        return;
    NiTSimpleList<NiPointer<bhkSerializable> >* plist = &ActionConstraint;
    while (plist && plist->GetItem())
    {
        bhkConstraint* pcon = AsConstraint(plist->GetItem());
        if (!pcon)
            continue;
        if (pcon->GethkWorld())
        {
            pcon->Remove();
            ((BSSimpleList<NiPointer<NiRefObject> >*)&ActionConstraint)->RemoveHead();
        }
        else
        {
            plist = plist->m_pkNext;
            pcon->Add(pw);
        }
    }
    iFlags &= ~FIXEDCONSTRAINTS;
}

// Length of the fixed physics step.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A3900 XB1.2.1 0x827AD308 PC1.2 0x006FBD50 PC1.1 0x007358C0 PC1.0 0x00735A70 XB1.0 ?.
void bhkRigidBody::ApplyHardKeyframe(NiPoint3& arPos, NiQuaternion& arRot)
{
    ahkWorld* pWorld = (ahkWorld*)GethkWorld();
    if (!pWorld || !pWorld->getUserData())
    {
        return;
    }
    hkVector4 hkpos;
    hkpos(0) = NI2HK(arPos.x);
    hkpos(1) = NI2HK(arPos.y);
    hkpos(2) = NI2HK(arPos.z);
    hkQuaternion hkrot;
    hkrot.m_vec(0) = arRot.m_fX;
    hkrot.m_vec(1) = arRot.m_fY;
    hkrot.m_vec(2) = arRot.m_fZ;
    hkrot.m_vec(3) = arRot.m_fW;
    hkVector4 bodyPos;
    GetPosition(bodyPos);
    hkQuaternion bodyRot;
    GetRotation(bodyRot);
    hkVector4 kDelta; kDelta.setSub4(hkpos, bodyPos);
    bool bMoved = kDelta.lengthSquared3() > 1.0000001111620804e-06f;
    bool bRotated = fabsf(hkrot.m_vec.dot4(bodyRot.m_vec) - 1.0f) > 0.001f;
    if (!bMoved && !bRotated)
    {
        hkRigidBody* pBody = (hkRigidBody*)phkObject;
        if (pBody)
        {
            MarkWrite();
            pBody->activate();
            pBody->getRigidMotion()->setLinearVelocity(hkVector4Zero);
            MarkWrite();
        }
        pBody = (hkRigidBody*)phkObject;
        if (pBody)
        {
            MarkWrite();
            pBody->activate();
            pBody->getRigidMotion()->setAngularVelocity(hkVector4Zero);
            MarkWrite();
        }
        return;
    }
    float fStep = bhkWorld::QDeltaTime();
    if (fStep == 0.0f)
    {
        return;
    }
    float finvDelta = 1.0f / fStep;
    hkVector4 hkcom;
    hkVector4 linearVelocity;
    linearVelocity.setRotatedDir(hkrot, GetCenterOfMassLocal(hkcom));
    hkVector4 newCenterOfMassPosition;
    hkVector4 kSum; kSum.setAdd4(linearVelocity, hkpos);
    linearVelocity.setSub4(kSum, GetCenterOfMassInWorld(newCenterOfMassPosition));
    linearVelocity.mul4(finvDelta);
    SetLinearVelocity(linearVelocity);
    GetRotation(bodyRot);
    hkQuaternion quatDif;
    quatDif.setMulInverse(hkrot, bodyRot);
    quatDif.m_vec.normalize4();
    float fAngle = quatDif.getAngle();
    hkVector4 angularVelocity;
    if (!(0.001f <= fAngle))
    {
        angularVelocity.setZero4();
        SetAngularVelocity(angularVelocity);
        return;
    }
    quatDif.getAxis(angularVelocity);
    angularVelocity.mul4(fAngle * finvDelta);
    SetAngularVelocity(angularVelocity);
}

// Debug marker mesh of the given size.
// GLOBAL PC1.2.1 0x00A5977C XB1.2.1 0x820BD844 PC1.2 0x00A5995C PC1.1 0x00A40B9C PC1.0 0x00A2FEE0 XB1.0 ?. Name src: inferred
extern const float g_fRigidBodyMarkerSize = 6.0f;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A5A20 XB1.2.1 0x827AF5E8 PC1.2 0x006FDDB0 PC1.1 0x00737900 PC1.0 0x00738130 XB1.0 ?.
SInt32 bhkRigidBody::LoadCInfo(NiStream& arStream)
{
    UInt32 isize = QCinfoSize();
    bhkRigidBodyCinfo* pi = QCinfoPtr();
    if (arStream.m_BSStreamHeader.uiVersion < 6)
    {
        oldhkRigidBodyCinfo ci;
#ifdef VIBLIVION
        UInt8 aucImage[0xC0];
        arStream.Istr().BinaryRead(aucImage, sizeof(aucImage), 0, 0);
        DiskToMem(&ci, aucImage, sizeof(aucImage), kOldRigidBodyCinfo64, VIBLIVION_DISK_COUNT(kOldRigidBodyCinfo64));
        PortLog("x64: old bhkRigidBody in %s\n", arStream.GetFileName());
#else
        arStream.Istr().BinaryRead(&ci, 0xC0, 0, 0);
#endif
        if (pi)
        {
            *pi = ci;
            pi->FromHK();
            pi->m_broadPhaseType = hkWorldObjectCinfo::BROAD_PHASE_ENTITY;
        }
        const char* pname = arStream.GetFileName();
        const char* pdude = arStream.m_BSStreamHeader.pAuthor;
        if (!*pdude)
            pdude = "Please";
        char assertBuf[0x200];
        hkOstream ostr(assertBuf, 0x200, true);
        ostr << "File " << pname << " contains an old bhkRigidBody! " << pdude << " re-export\n";
        hkError::getInstance().message(hkError::MESSAGE_WARNING, 0x234f2250, assertBuf, ".\\bhkRigidBody.cpp", 0x21a);
    }
    else
        bhkSerializable::LoadCInfo(arStream);
    return isize;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A5280 XB1.2.1 0x827ADE88 PC1.2 0x006FD610 PC1.1 0x00737110 PC1.0 0x00737220 XB1.0 ?.
void bhkRigidBody::AddMotionType(NiViewerStringsArray* apStrings, hkMotion::MotionType aeType)
{
    switch (aeType)
    {
    case 1: apStrings->Add(NiGetViewerString("MOTION", "DYNAMIC")); return;
    case 2:
    case 3: apStrings->Add(NiGetViewerString("MOTION", "SPHERE")); return;
    case 4:
    case 5: apStrings->Add(NiGetViewerString("MOTION", "BOX")); return;
    case 6: apStrings->Add(NiGetViewerString("MOTION", "KEYFRAMED")); return;
    case 7: apStrings->Add(NiGetViewerString("MOTION", "FIXED")); return;
    default: apStrings->Add(NiGetViewerString("MOTION", "INVALID")); return;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A30E0 XB1.2.1 0x827AC620 PC1.2 0x006FB530 PC1.1 0x007350A0 PC1.0 0x007351E0 XB1.0 ?.
NiAVObject* bhkRigidBody::CreateDisplayGeometry(NiNode* apNode)
{
    NiNode* pNode = (NiNode*)bhkWorldObject::CreateDisplayGeometry(apNode);
    if (pNode)
    {
        hkVector4 com;
        GetCenterOfMassLocal(com);
        NiPoint3 pnt;
        HK2NI(&pnt, &com);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        NiTriShape* pcom = (NiTriShape*)BSTestObjects::CreateCoordinateJack(g_fRigidBodyMarkerSize);
#else
        // 1.0/1.1 pass the size as an immediate; 1.2 reads it from the shared constant.
        NiTriShape* pcom = (NiTriShape*)BSTestObjects::CreateCoordinateJack(6.0f);
#endif
        if (pcom)
        {
            pcom->SetTranslate(pnt);
            pNode->AttachChild(pcom, false);
        }
    }
    return pNode;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A3270 XB1.2.1 0x827AC8A8 PC1.2 0x006FB6C0 PC1.1 0x00735200 PC1.0 0x00735340 XB1.0 ?.
bhkRigidBodyCinfo& bhkRigidBodyCinfo::operator=(const oldhkRigidBodyCinfo& arInfo)
{
    SetCollisionFilter(arInfo.m_collisionFilterInfo);
    SetShape(const_cast<hkShape*>(arInfo.m_shape));
    hkQuadRealUnion kQuad;
    hkQuadRealUnion kQuadB;
    kQuad.r[0] = arInfo.m_position.fX;
    kQuad.r[1] = arInfo.m_position.fY;
    kQuad.r[2] = arInfo.m_position.fZ;
    kQuad.r[3] = arInfo.m_position.fW;
    hk.m_position.getQuad() = kQuad.q;
    kQuadB.r[0] = arInfo.m_rotation.fX;
    kQuadB.r[1] = arInfo.m_rotation.fY;
    kQuadB.r[2] = arInfo.m_rotation.fZ;
    kQuadB.r[3] = arInfo.m_rotation.fW;
    hk.m_rotation.m_vec.getQuad() = kQuadB.q;
    kQuad.r[0] = arInfo.m_linearVelocity.fX;
    kQuad.r[1] = arInfo.m_linearVelocity.fY;
    kQuad.r[2] = arInfo.m_linearVelocity.fZ;
    kQuad.r[3] = arInfo.m_linearVelocity.fW;
    hk.m_linearVelocity.getQuad() = kQuad.q;
    kQuad.r[0] = arInfo.m_angularVelocity.fX;
    kQuad.r[1] = arInfo.m_angularVelocity.fY;
    kQuad.r[2] = arInfo.m_angularVelocity.fZ;
    kQuad.r[3] = arInfo.m_angularVelocity.fW;
    hk.m_angularVelocity.getQuad() = kQuad.q;
    hkRotation hkr;
    SetInertiaTensor(const_cast<bhkMatrix3&>(arInfo.m_inertiaTensor).ToHK(hkr));
    kQuad.r[0] = arInfo.m_centerOfMass.fX;
    kQuad.r[1] = arInfo.m_centerOfMass.fY;
    kQuad.r[2] = arInfo.m_centerOfMass.fZ;
    kQuad.r[3] = arInfo.m_centerOfMass.fW;
    hk.m_centerOfMass.getQuad() = kQuad.q;
    hk.m_mass = arInfo.m_mass;
    hk.m_linearDamping = arInfo.m_linearDamping;
    hk.m_angularDamping = arInfo.m_angularDamping;
    hk.m_friction = arInfo.m_friction;
    hk.m_restitution = arInfo.m_restitution;
    SetMotionType(arInfo.m_motionType);
    hk.m_rigidBodyDeactivatorType = arInfo.m_rigidBodyDeactivatorType;
    Endian();
    return *this;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A3EB0 XB1.2.1 0x827AD800 PC1.2 0x006FC300 PC1.1 0x00735DD0 PC1.0 0x00735F80 XB1.0 ?.
void bhkRigidBody::CalculateCOMAndMassRecursive(NiAVObject* apObject, hkVector4& aCenter, float& afMass)
{
    if (!apObject)
        return;
    NiNode* pnode = apObject->IsNode();
    if (pnode)
    {
        for (UInt32 i = 0; i < pnode->GetArrayCount(); i++)
        {
            NiAVObject* pchild = pnode->GetAt(i);
            CalculateCOMAndMassRecursive(pchild, aCenter, afMass);
        }
    }
    NiCollisionObject* pCollision = apObject->GetCollisionObject();
    if (!pCollision)
        return;
    bhkCollisionObject* pcol = pCollision->IsKindOf(&bhkCollisionObject::ms_RTTI) ? (bhkCollisionObject*)pCollision : 0;
    if (!pcol)
        return;
    bhkRigidBody* pbody = (bhkRigidBody*)pcol->spWorldObject.GetPointer();
    float fmass = pbody->GetDynamicMass();
    hkVector4 center;
    pbody->GetCenterOfMassInWorld(center);
    float fTotal = afMass + fmass;
    afMass = fTotal;
    float fratio = fmass / fTotal;
    aCenter.setInterpolate4(aCenter, center, fratio);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A4000 XB1.2.1 0x827AD938 PC1.2 0x006FC450 PC1.1 0x00735F10 PC1.0 0x007360C0 XB1.0 ?.
void bhkRigidBody::CalculateTotalCenterOfMass(NiAVObject* apObject, hkVector4* apPosition, float* apMass)
{
    hkVector4 center;
    center(0) = 0.0f;
    center(1) = 0.0f;
    center(2) = 0.0f;
    center(3) = 0.0f;
    float fmass = 0.0f;
    bhkRigidBody::CalculateCOMAndMassRecursive(apObject, center, fmass);
    *apPosition = center;
    *apMass = fmass;
}

// Converts a Havok vector to a Gamebryo point.

// FUNCTION PC1.2.1 0x008A5820 XB1.2.1 0x827AF220 PC1.2 0x006FDBB0 PC1.1 0x00737710 PC1.0 0x00737820 XB1.0 ?.
bhkRigidBody::~bhkRigidBody()
{
    ActionConstraint.RemoveAll();
    bhkSerializable::Kill();
    --iCount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A2DE0 XB1.2.1 0x827AC298 PC1.2 0x006FB230 PC1.1 0x00734D60 PC1.0 0x00734F10 XB1.0 ?.
void bhkRigidBody::GetCinfo(bhkRigidBodyCinfo& arInfo)
{
    bhkWorldObject::GetCinfo(*(hkWorldObjectCinfo*)&arInfo);
    if (!phkObject)
        return;
    MarkWrite();
    hkRigidBody* pBody = (hkRigidBody*)phkObject;
    pBody->getCinfo(arInfo.GetHK());
    MarkWrite();
    pBody = (hkRigidBody*)phkObject;
    if (pBody)
    {
        hkRigidMotion* pmotion = pBody->getStoredDynamicMotion();
        if (pmotion)
        {
            arInfo.GetHK().m_mass = pmotion->getMass();
            arInfo.GetHK().m_centerOfMass = pmotion->getCenterOfMassLocal();
            arInfo.GetHK().m_linearDamping = pmotion->getLinearDamping();
            arInfo.GetHK().m_angularDamping = pmotion->getAngularDamping();
            pmotion->getInertiaLocal(arInfo.GetHK().m_inertiaTensor);
            arInfo.GetHK().m_centerOfMass = pmotion->getCenterOfMassLocal();
        }
    }
    pBody = (hkRigidBody*)phkObject;
    hkCollidable* pCollidable = pBody ? pBody->getCollidable() : 0;
    if (pCollidable)
    {
        arInfo.GetHK().m_maxLinearVelocity = GethkMaxLinearVelocity();
        arInfo.GetHK().m_maxAngularVelocity = GetMaxAngularVelocity();
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004D98E0 XB1.2.1 ? PC1.2 0x004D98E0 PC1.1 0x004CF460 PC1.0 0x004CF660 XB1.0 ?.
void bhkRigidBody::GetLinearVelocity(NiPoint3& arPos)
{
    hkRigidBody* pBody = this ? (hkRigidBody*)phkObject : 0;
    HK2NI(&arPos, pBody ? &pBody->getLinearVelocity() : &hkVector4Zero);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004D9920 XB1.2.1 ? PC1.2 0x004D9920 PC1.1 0x004CF4A0 PC1.0 0x004CF6A0 XB1.0 ?.
void bhkRigidBody::GetAngularVelocity(NiPoint3& arPos)
{
    hkRigidBody* pBody = this ? (hkRigidBody*)phkObject : 0;
    HK2NINS(&arPos, pBody ? &pBody->getAngularVelocity() : &hkVector4Zero);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D6A70 XB1.2.1 0x82224B60 PC1.2 0x004D6A80 PC1.1 0x004CD1C0 PC1.0 0x004CD380 XB1.0 ?.
float bhkRigidBody::GethkMaxLinearVelocity()
{
    hkRigidBody* pBody = this ? (hkRigidBody*)phkObject : 0;
    float fResult;
    if (pBody)
    {
        hkRigidMotion* pMotion = pBody->getStoredDynamicMotion();
        float fVelocity;
        if (pMotion)
            fVelocity = pMotion->getMotionState()->m_maxLinearVelocity;
        else
            fVelocity = pBody->getRigidMotion()->getMotionState()->m_maxLinearVelocity;
        fResult = fVelocity;
    }
    else
        fResult = 0.0f;
    return fResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A2D20 XB1.2.1 0x827AC008 PC1.2 0x006FB170 PC1.1 - PC1.0 - XB1.0 ?.
const float bhkRigidBody::GetMaxAngularVelocity()
{
    hkRigidBody* pBody = this ? (hkRigidBody*)phkObject : 0;
    float fResult;
    if (pBody)
    {
        hkRigidMotion* pMotion = pBody->getStoredDynamicMotion();
        float fVelocity;
        if (pMotion)
            fVelocity = pMotion->getMotionState()->m_maxAngularVelocity;
        else
            fVelocity = pBody->getRigidMotion()->getMotionState()->m_maxAngularVelocity;
        fResult = fVelocity;
    }
    else
        fResult = 0.0f;
    return fResult;
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008A2050 XB1.2.1 ? PC1.2 0x006FA4A0 PC1.1 0x00734080 PC1.0 0x00734230 XB1.0 -.
hkTransform& bhkTransform::ToHK(hkTransform& arDst) const
{
    Rot.ToHK(arDst.getRotation());
    const float* pSrc = (const float*)&Trans;
    float* pDst = (float*)&arDst.getTranslation();
    float fY = pSrc[1];
    float fZ = pSrc[2];
    float fW = pSrc[3];
    pDst[0] = pSrc[0];
    pDst[1] = fY;
    pDst[2] = fZ;
    pDst[3] = fW;
    return arDst;
}
#endif

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A2EB0 XB1.2.1 0x827ABE08 PC1.2 0x006FB300 PC1.1 0x00734E70 PC1.0 0x00735020 XB1.0 ?.
bool bhkRigidBody::IsEqual(NiObject* apObject)
{
    bool bres = bhkWorldObject::IsEqual(apObject);
    if (bres)
        bres = iFlags == static_cast<bhkRigidBody*>(apObject)->iFlags;
    return bres;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A31B0 XB1.2.1 ? PC1.2 0x006FB600 PC1.1 0x00735150 PC1.0 0x00735290 XB1.0 ?.
float bhkRigidBody::GetMaxLinearVelocity()
{
    float fMax;
    hkRigidBody* pBody = this ? (hkRigidBody*)phkObject : 0;
    if (pBody)
    {
        hkRigidMotion* pMotion = pBody->getStoredDynamicMotion();
        float fVelocity;
        if (pMotion)
            fVelocity = pMotion->getMotionState()->m_maxLinearVelocity;
        else
            fVelocity = pBody->getRigidMotion()->getMotionState()->m_maxLinearVelocity;
        fMax = fVelocity;
    }
    else
    {
        fMax = 0.0f;
    }
    return (float)(fMax * 6.999040126800537f);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008A5C10 XB1.2.1 0x827AF9D0 PC1.2 0x006FDFA0 PC1.1 0x00737AD0 PC1.0 0x00737AB0 XB1.0 ?.
void bhkRigidBody::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkEntity::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    bhkRigidBodyCinfo ci;
    GetCinfo(ci);
    NiPoint3 pnt;
    HK2NI(&pnt, &ci.GetHK().m_position);
    const hkQuaternion& rRotation = ci.GetHK().m_rotation;
    NiQuaternion rot;
    rot.m_fX = rRotation.m_vec(0);
    rot.m_fY = rRotation.m_vec(1);
    rot.m_fZ = rRotation.m_vec(2);
    rot.m_fW = rRotation.m_vec(3);
    apStrings->Add(pnt.GetViewerString("Position"));
    apStrings->Add(rot.GetViewerString("Rotation"));
    HK2NI(&pnt, &ci.GetHK().m_centerOfMass);
    apStrings->Add(pnt.GetViewerString("COM"));
    apStrings->Add(NiGetViewerString("MASS", ci.GetHK().m_mass));
    apStrings->Add(NiGetViewerString("LINDAMP", ci.GetHK().m_linearDamping));
    apStrings->Add(NiGetViewerString("ANGDAMP", ci.GetHK().m_angularDamping));
    apStrings->Add(NiGetViewerString("FRICTION", ci.GetHK().m_friction));
    apStrings->Add(NiGetViewerString("REST", ci.GetHK().m_restitution));
    AddMotionType(apStrings, (hkMotion::MotionType)(*(signed char*)&ci.GetHK().m_motionType));
    apStrings->Add(NiGetViewerString("MAXLINVEL", ci.GetHK().m_maxLinearVelocity));
    apStrings->Add(NiGetViewerString("MAXANGVEL", ci.GetHK().m_maxAngularVelocity));
    HK2NI(&pnt, &ci.GetHK().m_linearVelocity);
    apStrings->Add(pnt.GetViewerString("LinVel"));
    HK2NI(&pnt, &ci.GetHK().m_angularVelocity);
    apStrings->Add(pnt.GetViewerString("AngVel"));
    apStrings->Add(NiGetViewerString("PENDEPTH", ci.GetHK().m_allowedPenetrationDepth));
    apStrings->Add(NiGetViewerString("QUALITYTYPE", ci.GetQualityTypeString()));
    apStrings->Add(NiGetViewerString("ACTCONCOUNT", GetActConCount()));
    for (NiTSimpleList<NiPointer<bhkSerializable> >* plist = &ActionConstraint; plist && plist->GetItem(); plist = plist->m_pkNext)
    {
        bhkSerializable* pItem = plist->GetItem();
        char pstr[0x80];
        sprintf(pstr, "%s: 0x%8X", pItem->GetRTTI()->GetName(), (UInt32)(uintptr_t)pItem);
        apStrings->Add(NiGetViewerString("ACTCON", pstr));
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A2D00 XB1.2.1 ? PC1.2 0x006FB150 PC1.1 0x00734CC0 PC1.0 0x00734E70 XB1.0 ?.

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A1FB0 XB1.2.1 ? PC1.2 0x006FA400 PC1.1 - PC1.0 - XB1.0 -.
inline hkRotation& bhkMatrix3::ToHK(hkRotation& arDst) const
{
    bhkMatrix3* apOut = reinterpret_cast<bhkMatrix3*>(&arDst);
    {
        float fY = Col0.fY;
        float fZ = Col0.fZ;
        float fW = Col0.fW;
        apOut->Col0.fX = Col0.fX;
        apOut->Col0.fY = fY;
        apOut->Col0.fZ = fZ;
        apOut->Col0.fW = fW;
    }
    {
        float fY = Col1.fY;
        float fZ = Col1.fZ;
        float fW = Col1.fW;
        apOut->Col1.fX = Col1.fX;
        apOut->Col1.fY = fY;
        apOut->Col1.fZ = fZ;
        apOut->Col1.fW = fW;
    }
    {
        float fY = Col2.fY;
        float fZ = Col2.fZ;
        float fW = Col2.fW;
        apOut->Col2.fX = Col2.fX;
        apOut->Col2.fY = fY;
        apOut->Col2.fZ = fZ;
        apOut->Col2.fW = fW;
    }
    return arDst;
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x008BD670 XB1.2.1 ? PC1.2 F0x007159D0 PC1.1 F0x00770770 PC1.0 F0x0078ED40 XB1.0 ?.
void bhkRigidBody::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        bhkRigidBodyCinfo* pi = (bhkRigidBodyCinfo*)pInfo;
        if (pi)
            delete pi;
        pInfo = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D6900 XB1.2.1 0x822250D8 PC1.2 0x004D6910 PC1.1 0x004CD0B0 PC1.0 0x004CD270 XB1.0 ?.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
void bhkRigidBody::GetPosition(NiPoint3& arPos)
{
    hkVector4 kPosition;
    HK2NI(&arPos, &GetPosition(kPosition));
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004D6950 XB1.2.1 0x82225078 PC1.2 0x004D6960 PC1.1 0x004CD0E0 PC1.0 0x004CD2A0 XB1.0 ?.
void bhkRigidBody::GetRotation(NiQuaternion& arRot)
{
    hkQuaternion kRotation;
    const hkQuaternion& kResult = GetRotation(kRotation);
    arRot.m_fX = kResult.m_vec(0);
    arRot.m_fY = kResult.m_vec(1);
    arRot.m_fZ = kResult.m_vec(2);
    arRot.m_fW = kResult.m_vec(3);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool bhkBlendCollisionObject::GetForceAdd()
{
    return (SInt32)iForceAddCount > 0;
}

