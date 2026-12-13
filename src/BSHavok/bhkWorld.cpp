// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkWorld.cpp).
#include "BSHavok/bhkAabbPhantom.h"
#include "BSHavok/bhkAction.h"
#include "BSHavok/bhkAngularDashpotAction.h"
#include "BSHavok/bhkBallAndSocketConstraint.h"
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkBoxShape.h"
#include "BSHavok/bhkBreakableConstraint.h"
#include "BSHavok/bhkBvTreeShape.h"
#include "BSHavok/bhkCachingShapePhantom.h"
#include "BSHavok/bhkCapsuleShape.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkConstraint.h"
#include "BSHavok/bhkConvexSweepShape.h"
#include "BSHavok/bhkConvexTransformShape.h"
#include "BSHavok/bhkConvexVerticesShape.h"
#include "BSHavok/bhkCylinderShape.h"
#include "BSHavok/bhkDashpotAction.h"
#include "BSHavok/bhkEntity.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkExtraData.h"
#include "BSHavok/bhkFixedConstraint.h"
#include "BSHavok/bhkHingeConstraint.h"
#include "BSHavok/bhkLimitedHingeConstraint.h"
#include "BSHavok/bhkListShape.h"
#include "BSHavok/bhkMalleableConstraint.h"
#include "BSHavok/bhkMemory.h"
#include "BSHavok/bhkMoppBvTreeShape.h"
#include "BSHavok/bhkMotorAction.h"
#include "BSHavok/bhkMouseSpringAction.h"
#include "BSHavok/bhkMultiSphereShape.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkNiTriStripsShape.h"
#include "BSHavok/bhkPackedNiTriStripsShape.h"
#include "BSHavok/bhkPCollisionObject.h"
#include "BSHavok/bhkPhantom.h"
#include "BSHavok/bhkPhantomOverlapListener.h"
#include "BSHavok/bhkPlaneShape.h"
#include "BSHavok/bhkPrismaticConstraint.h"
#include "BSHavok/bhkRagdollConstraint.h"
#include "BSHavok/bhkRefObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkRigidBodyT.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSPCollisionObject.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/bhkSpringAction.h"
#include "BSHavok/bhkStiffSpringConstraint.h"
#include "BSHavok/bhkTransformShape.h"
#include "BSHavok/bhkTriangleShape.h"
#include "BSHavok/bhkTriSampledHeightFieldBvTreeShape.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "BSHavok/bhkWheelConstraint.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "BSHavok/hkPackedNiTriStripsShape.h"
#include "BSShared/BSXFlags.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiMessageBox.h"
#include <hkbase/baseobject/hkReferencedObject.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/basesystem/hkbaseSystem.h>
#include <hkbase/memory/hkMemory.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkbase/stream/hkOstream.h>
#include <hkbase/string/hkString.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/castutil/hkWorldRayCaster.h>
#include <hkcollide/castutil/hkWorldRayCastInput.h>
#include <hkcollide/collector/raycollector/hkAllRayHitCollector.h>
#include <hkcollide/collector/raycollector/hkClosestRayHitCollector.h>
#include <hkcollide/dispatch/hkAgentRegisterUtil.h>
#include <hkcollide/shape/hkShape.h>
#include <hkdynamics/action/hkAction.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/hkMotion.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkdynamics/world/util/hkWorldOperationUtil.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkmath/linear/hkQuaternion.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4.h>
#include <hkutilities/multithreading/hkMultithreadingUtil.h>
#include <hkutilities/serialize/hkHavokSnapshot.h>
#include <hkutilities/visualdebugger/hkPhysicsContext.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <hkvisualize/hkVisualDebugger.h>
#include <intrin.h>
#include <math.h>
#include <new>
#include "Oblivion/Audio/SoundCollisionListener.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <string.h>
#include "Types.h"
#include <xmmintrin.h>
#include "Oblivion/AI/ArrowProjectile.h"

// GLOBAL PC1.2.1 0x00A3D360 XB1.2.1 0x82090000 PC1.2 0x00A3D458 PC1.1 0x00A15A30 PC1.0 0x00A04BD8 XB1.0 ?. Name src: inferred
extern const double g_dMinusOne = -1.0;

// Havok keycode compiled into the game (HK_KEYCODE / HK_KEYVALUE, checked by hkKeycodeCheck.cpp).
// GLOBAL PC1.2.1 0x00B2E2D0 XB1.2.1 ? PC1.2 0x00B240E8 PC1.1 0x00AE4D84 PC1.0 0x00ACF774 XB1.0 ?. Name src: OR PDB
extern const char* HK_KEYCODE = "CLIENT.Ph.Bethesda_Oblivion";
// GLOBAL PC1.2.1 0x00A95BF8 XB1.2.1 ? PC1.2 0x00A799D0 PC1.1 0x00A4A9D4 PC1.0 0x00A39E2C XB1.0 ?. Name src: OR PDB
extern const unsigned int HK_KEYVALUE = 0x5B217B92;

// GLOBAL PC1.2.1 0x00BA791C XB1.2.1 ? PC1.2 0x00B9C31C PC1.1 0x00B61D20 PC1.0 0x00B480A0 XB1.0 ?. Name src: OR PDB
float bhkWorld::fDebrisMinExtent;

// GLOBAL PC1.2.1 0x00BA7920 XB1.2.1 ? PC1.2 0x00B9C320 PC1.1 0x00B61D24 PC1.0 0x00B480A4 XB1.0 ?. Name src: OR PDB
float bhkWorld::fDebrisMaxVelocity;


// INIT PC1.2.1 0x00A12040 XB1.2.1 ? PC1.2 0x00A001C0 PC1.1 0x009DB8A0 PC1.0 0x009CA250 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7938 XB1.2.1 0x82AEBE38 PC1.2 0x00B9C338 PC1.1 0x00B61D40 PC1.0 0x00B480C0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkWorld, bhkRefObject);

// INIT PC1.2.1 0x00A12060 XB1.2.1 ? PC1.2 0x00A001E0 PC1.1 0x009DB8C0 PC1.0 0x009CA270 XB1.0 ?.
// DEST PC1.2.1 0x00A27A30 XB1.2.1 ? PC1.2 0x00A26500 PC1.1 0x009FA530 PC1.0 0x009E8EC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7980 XB1.2.1 ? PC1.2 0x00B9C380 PC1.1 0x00B61D80 PC1.0 0x00B48100 XB1.0 ?. Name src: OR PDB
NiCriticalSection bhkWorld::CastCrit;

// GLOBAL PC1.2.1 0x00BA7904 XB1.2.1 ? PC1.2 0x00B9C304 PC1.1 0x00B61D04 PC1.0 0x00B48084 XB1.0 ?. Name src: OR PDB
bhkCollisionFilter* bhkWorld::pFilter;

// GLOBAL PC1.2.1 0x00B2E2E8 XB1.2.1 ? PC1.2 0x00B24100 PC1.1 0x00AE4D9C PC1.0 0x00ACF78C XB1.0 ?. Name src: OR PDB
float bhkWorld::fMaxStepTime = 0.01666666753590107f;

// GLOBAL PC1.2.1 0x00BA790C XB1.2.1 ? PC1.2 0x00B9C30C PC1.1 0x00B61D0C PC1.0 0x00B4808C XB1.0 ?. Name src: OR PDB
float bhkWorld::fStepTime;

// GLOBAL PC1.2.1 0x00BA7914 XB1.2.1 ? PC1.2 0x00B9C314 PC1.1 0x00000019 PC1.0 0x00000019 XB1.0 ?. Name src: OR PDB
UInt32 bhkWorld::iSteps;

// GLOBAL PC1.2.1 0x00BA7910 XB1.2.1 ? PC1.2 0x00B9C310 PC1.1 0x00B61D10 PC1.0 0x00B48090 XB1.0 ?. Name src: OR PDB
float bhkWorld::fTimeRemainder;
#ifdef VIBLIVION
bool bhkWorld::bFixedStepInterp;
float bhkWorld::fInterpAlpha;
#endif

// GLOBAL PC1.2.1 0x00B2E2E4 XB1.2.1 ? PC1.2 0x006E3450 PC1.1 0x00AE4D98 PC1.0 0x00ACF788 XB1.0 ?. Name src: OR PDB
float bhkWorld::fBSDeltaTime = 0.01600000075995922f;

// GLOBAL PC1.2.1 0x00B2E2D8 XB1.2.1 0x82A50D0C PC1.2 0x00B240F0 PC1.1 0x00AE4D8C PC1.0 0x00ACF77C XB1.0 ?. Name src: OR PDB
bool bhkWorld::bInitGroupDuringAdd = true;

// GLOBAL PC1.2.1 0x00B2E300 XB1.2.1 ? PC1.2 0x00B24118 PC1.1 0x00AE4DB4 PC1.0 0x00ACF7A4 XB1.0 ?. Name src: OR PDB
bhkWorld::POBJECTRECFUNC bhkWorld::pRecFunctionA[OA_TOTAL] = {
    &bhkWorld::AddObject, &bhkWorld::RemoveObject, &bhkWorld::NI2HKObject, &bhkWorld::EnableObject,
    &bhkWorld::KillHavokOnObject, &bhkWorld::SetMotionOnObject, &bhkWorld::DebugDisplayObject, &bhkWorld::GroupObject,
    &bhkWorld::QActiveObject, &bhkWorld::ChangeLayerObject, &bhkWorld::FixedToKeyframedObject, &bhkWorld::ShiftPosition,
    &bhkWorld::ActivateObject, &bhkWorld::AdjustForceAddCount, &bhkWorld::DoEnableCollision };

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00889A60 XB1.2.1 0x82790AF0 PC1.2 0x006E1E90 PC1.1 0x006F47C0 PC1.0 0x006F49A0 XB1.0 ?.
void bhkWorld::SethkObject(hkReferencedObject* aphkObject)
{
    bhkRefObject::SethkObject(aphkObject);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0088B060 XB1.2.1 0x82792E80 PC1.2 0x006E3460 PC1.1 0x006F5CB0 PC1.0 0x006F5E60 XB1.0 ?.
UInt32 bhkWorld::QCinfoSize()
{
    return 0xA0;
}

// GLOBAL PC1.2.1 0x00B2E2DC XB1.2.1 ? PC1.2 0x00B240F4 PC1.1 0x00AE4D90 PC1.0 0x00ACF780 XB1.0 ?. Name src: OR PDB
hkWorldCinfo::SimulationType bhkWorldCinfo::eDefaultSimType = hkWorldCinfo::SIMULATION_TYPE_MULTITHREADED;

// FUNCTION PC1.2.1 F0x00889450 XB1.2.1 ? PC1.2 F0x006E2920 PC1.1 0x006F51C0 PC1.0 0x006F53A0 XB1.0 ? bhkMemory::`scalar deleting destructor'.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x006F51E0 PC1.0 0x006F53C0 XB1.0 ? bhkMemory::~bhkMemory.

// FUNCTION PC1.2.1 0x0088A540 XB1.2.1 0x82790C50 PC1.2 0x006E2990 PC1.1 0x006F5240 PC1.0 0x006F5420 XB1.0 ?.

// FUNCTION PC1.2.1 0x0088A4F0 XB1.2.1 0x82790DD0 PC1.2 0x006E2940 PC1.1 0x006F51F0 PC1.0 0x006F53D0 XB1.0 ?.
bhkWorldCinfo::bhkWorldCinfo()
{
    m_gravity(0) = 0.0f;
    m_gravity(1) = -73.57500457763672f;
    m_gravity(2) = 0.0f;
    m_gravity(3) = 0.0f;
    m_collisionTolerance = 0.1f;
    m_contactRestingVelocity = 3.4028234663852886e+38f;
    m_simulationType = eDefaultSimType;
    m_shouldActivateOnRigidBodyTransformChange = false;
    m_broadPhaseBorderBehaviour = hkWorldCinfo::BROADPHASE_BORDER_DO_NOTHING;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008896F0 XB1.2.1 ? PC1.2 0x006E1B20 PC1.1 0x006F4470 PC1.0 0x006F4650 XB1.0 ?.
void bhkWorldCinfo::SetSimulationType(UInt32 aiType)
{
    switch (aiType)
    {
    case 0:
        eDefaultSimType = hkWorldCinfo::SIMULATION_TYPE_DISCRETE;
        break;
    case 1:
        eDefaultSimType = hkWorldCinfo::SIMULATION_TYPE_CONTINUOUS;
        break;
    case 2:
        eDefaultSimType = hkWorldCinfo::SIMULATION_TYPE_ASYNCHRONOUS;
        break;
    case 3:
        eDefaultSimType = hkWorldCinfo::SIMULATION_TYPE_CONTINUOUS_HALFSTEP;
        break;
    case 4:
        eDefaultSimType = hkWorldCinfo::SIMULATION_TYPE_MULTITHREADED;
        break;
    default:
        eDefaultSimType = hkWorldCinfo::SIMULATION_TYPE_CONTINUOUS;
        break;
    }
}

// Settings of the partial flushes: how many queued entries stay behind.
// GLOBAL PC1.2.1 0x00B2E2FC XB1.2.1 0x82A50D30 PC1.2 0x00B24114 PC1.1 0x00AE4DB0 PC1.0 0x00ACF7A0 XB1.0 ?. Name src: OR PDB
UInt32 bhkWorld::iEntityBatchAddRate = 100;
// GLOBAL PC1.2.1 0x00B2E2F8 XB1.2.1 0x82A50D2C PC1.2 0x00B24110 PC1.1 0x00AE4DAC PC1.0 0x00ACF79C XB1.0 ?. Name src: OR PDB
UInt32 bhkWorld::iEntityBatchRemoveRate = 100;

// Settles the world after queued entities were added.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void SettleWorld(bhkWorld* apWorld, hkWorld* apAfter)
{
    if (apWorld->pThreadingUtil && apAfter->m_simulationType == hkWorldCinfo::SIMULATION_TYPE_MULTITHREADED)
    {
        apWorld->pThreadingUtil->startStepWorld(0.01f, 0.01f);
        apWorld->pThreadingUtil->waitForStepWorldFinished();
    }
    else
        apAfter->stepDeltaTime(0.01f);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00889750 XB1.2.1 0x82790E70 PC1.2 0x006E1B80 PC1.1 0x006F44D0 PC1.0 0x006F46B0 XB1.0 ?.
void bhkWorld::GetCinfo(bhkWorldCinfo& arInfo)
{
    if (this)
    {
        hkWorld* pw = (hkWorld*)GethkWorld();
        if (pw)
            pw->getCinfo(arInfo);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00889BB0 XB1.2.1 0x82791180 PC1.2 0x006E1FE0 PC1.1 0x006F48F0 PC1.0 0x006F4AD0 XB1.0 ?.
void bhkWorld::Link(bool abAttach)
{
    if (this)
    {
        void* pw = GethkWorld();
        if (pw)
            ((ahkWorld*)pw)->setUserData(abAttach ? this : 0);
    }
    bhkRefObject::Link(abAttach);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088A6B0 XB1.2.1 0x82791290 PC1.2 0x006E2B00 PC1.1 0x006F5370 PC1.0 0x006F5560 XB1.0 ?.
hkSerializableCinfo* bhkWorld::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        bhkWorldCinfo* pNew = new bhkWorldCinfo;
        pInfo = static_cast<hkSerializableCinfo*>(pNew);
        if (phkObject)
        {
            GetCinfo(*static_cast<bhkWorldCinfo*>(pInfo));
        }
        arCreated = true;
    }
    else
        arCreated = false;
    return (hkSerializableCinfo*)pInfo;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00889BF0 XB1.2.1 0x82790AF8 PC1.2 0x006E2020 PC1.1 0x006F4920 PC1.0 0x006F4B00 XB1.0 ?.
void bhkWorld::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        if (pInfo)
        {
            delete static_cast<bhkWorldCinfo*>(pInfo);
        }
        pInfo = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00889E00 XB1.2.1 0x82790BA0 PC1.2 0x006E2230 PC1.1 0x006F4B20 PC1.0 0x006F4D00 XB1.0 ?.
void bhkWorld::StartBatchingAdds()
{
    ++iBatchAdd;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00889E10 XB1.2.1 0x82790BB0 PC1.2 0x006E2240 PC1.1 0x006F4B30 PC1.0 0x006F4D10 XB1.0 ?.
void bhkWorld::StartBatchingRemovals()
{
    ++iBatchRemove;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00889E20 XB1.2.1 0x82791628 PC1.2 0x006E2250 PC1.1 0x006F4B40 PC1.0 0x006F4D20 XB1.0 ?.
void bhkWorld::AddBatchedEntities()
{
    if (iEntityBatchCount > 0)
    {
        if (iEntityBatchCount >= 3000)
            iEntityBatchCount = 3000;
        hkWorld* pw = (hkWorld*)GethkWorld();
        if (pw)
        {
            pw->addEntityBatch(pEntityBatch, iEntityBatchCount, HK_ENTITY_ACTIVATION_DO_NOT_ACTIVATE);
            for (UInt32 i = 0; i < iEntityBatchCount; ++i)
            {
                hkEntity* pEntity = pEntityBatch[i];
                bhkRigidBody* pbody = pEntity ? (bhkRigidBody*)pEntity->getUserData() : 0;
                if (pbody)
                    pbody->ClearFlags(bhkRigidBody::BATCH_ADD_BODY);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                // 1.0/1.1 leave bodiless entities in the world.
                else
                    pw->removeEntity(pEntityBatch[i]);
#endif
                pEntityBatch[i]->removeReference();
            }
            SettleWorld(this, (hkWorld*)GethkWorld());
            memset(pEntityBatch, 0, iEntityBatchCount * sizeof(*pEntityBatch));
            iEntityBatchCount = 0;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00889F20 XB1.2.1 0x82791778 PC1.2 0x006E2350 PC1.1 0x006F4C20 PC1.0 0x006F4E00 XB1.0 ?.
void bhkWorld::AddBatchedEntitiesPartial(bool abStepWorld)
{
    if (iEntityBatchCount > 0)
    {
        if (iEntityBatchCount >= 3000)
            iEntityBatchCount = 3000;
        UInt32 uiCount = iEntityBatchCount;
        UInt32 uiKept = bhkWorld::iEntityBatchAddRate;
        UInt32 uiBatch = uiCount < uiKept ? uiCount : uiKept;
        UInt32 istart = uiCount - uiBatch;
        hkWorld* pw = (hkWorld*)GethkWorld();
        if (pw)
        {
            if (abStepWorld)
            {
                pw->addEntityBatch(pEntityBatch + istart, uiBatch, HK_ENTITY_ACTIVATION_DO_NOT_ACTIVATE);
                pEntityBatch[istart]->activate();
                hkWorld* pAfter = (hkWorld*)GethkWorld();
                if (pThreadingUtil && pAfter->m_simulationType == hkWorldCinfo::SIMULATION_TYPE_MULTITHREADED)
                {
                    pThreadingUtil->startStepWorld(0.01f, 0.01f);
                    pThreadingUtil->waitForStepWorldFinished();
                }
                else
                    pAfter->stepDeltaTime(0.01f);
                pEntityBatch[istart]->deactivate();
            }
            else
                pw->addEntityBatch(pEntityBatch + istart, uiBatch, HK_ENTITY_ACTIVATION_DO_ACTIVATE);
            for (UInt32 i = istart; i < iEntityBatchCount; ++i)
            {
                hkEntity* pEntity = pEntityBatch[i];
                bhkRigidBody* pbody = pEntity ? (bhkRigidBody*)pEntity->getUserData() : 0;
                if (pbody)
                    pbody->ClearFlags(bhkRigidBody::BATCH_ADD_BODY);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                // 1.0/1.1 leave bodiless entities in the world.
                else
                    pw->removeEntity(pEntityBatch[i]);
#endif
                pEntityBatch[i]->removeReference();
            }
            memset(pEntityBatch + istart, 0, uiBatch * sizeof(*pEntityBatch));
            iEntityBatchCount = istart;
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088A080 XB1.2.1 0x82791930 PC1.2 0x006E24B0 PC1.1 0x006F4D50 PC1.0 0x006F4F30 XB1.0 ?.
void bhkWorld::AddBatchedActions()
{
    if (iActionBatchCount > 0)
    {
        if (iActionBatchCount >= 100)
            iActionBatchCount = 100;
        hkWorld* pw = (hkWorld*)GethkWorld();
        if (pw)
        {
            for (UInt32 i = 0; i < iActionBatchCount; ++i)
            {
                if (pActionBatch[i] && !pActionBatch[i]->getWorld())
                    pw->addAction(pActionBatch[i]);
                if (pActionBatch[i])
                    pActionBatch[i]->removeReference();
            }
            memset(pActionBatch, 0, iActionBatchCount * sizeof(*pActionBatch));
            iActionBatchCount = 0;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0088A120 XB1.2.1 0x82791A40 PC1.2 0x006E2550 PC1.1 0x006F4DF0 PC1.0 0x006F4FD0 XB1.0 ?.
void bhkWorld::AddBatchedConstraints()
{
    if (iConstraintInstanceBatchCount > 0 && !iEntityBatchCount)
    {
        if (iConstraintInstanceBatchCount >= 200)
            iConstraintInstanceBatchCount = 200;
        hkWorld* pw = (hkWorld*)GethkWorld();
        if (pw)
        {
            for (UInt32 i = 0; i < iConstraintInstanceBatchCount; ++i)
            {
                if (pConstraintInstanceBatch[i] && !pConstraintInstanceBatch[i]->getOwner())
                {
                    hkConstraintInstance* pInstance = pConstraintInstanceBatch[i];
                    if (!pInstance->getEntityA() || pInstance->getEntityA()->getSimulationIsland())
                    {
                        if (!pInstance->getEntityB() || pInstance->getEntityB()->getSimulationIsland())
                            pw->addConstraint(pInstance);
                    }
                }
                if (pConstraintInstanceBatch[i])
                    pConstraintInstanceBatch[i]->removeReference();
            }
            memset(pConstraintInstanceBatch, 0, iConstraintInstanceBatchCount * sizeof(*pConstraintInstanceBatch));
            iConstraintInstanceBatchCount = 0;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0088A1F0 XB1.2.1 0x82791B88 PC1.2 0x006E2620 PC1.1 0x006F4EC0 PC1.0 0x006F50A0 XB1.0 ?.
void bhkWorld::RemoveBatchedEntities()
{
    if (iEntityRemoveBatchCount > 0)
    {
        if (iEntityRemoveBatchCount >= 3000)
            iEntityRemoveBatchCount = 3000;
        hkWorld* pw = (hkWorld*)GethkWorld();
        if (pw)
        {
            pw->removeEntityBatch(pEntityRemoveBatch, iEntityRemoveBatchCount);
            for (UInt32 i = 0; i < iEntityRemoveBatchCount; ++i)
            {
                hkEntity* pEntity = pEntityRemoveBatch[i];
                bhkRigidBody* pbody = pEntity ? (bhkRigidBody*)pEntity->getUserData() : 0;
                if (pbody)
                    pbody->ClearFlags(bhkRigidBody::BATCH_REMOVE_BODY);
                pEntityRemoveBatch[i]->removeReference();
            }
            memset(pEntityRemoveBatch, 0, iEntityRemoveBatchCount * sizeof(*pEntityRemoveBatch));
            iEntityRemoveBatchCount = 0;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0088A280 XB1.2.1 0x82791C68 PC1.2 0x006E26B0 PC1.1 0x006F4F50 PC1.0 0x006F5130 XB1.0 ?.
void bhkWorld::RemoveBatchedEntitiesPartial()
{
    if (iEntityRemoveBatchCount > 0)
    {
        if (iEntityRemoveBatchCount >= 3000)
            iEntityRemoveBatchCount = 3000;
        UInt32 uiCount = iEntityRemoveBatchCount;
        UInt32 uiKept = bhkWorld::iEntityBatchRemoveRate;
        UInt32 uiBatch = uiCount < uiKept ? uiCount : uiKept;
        UInt32 istart = uiCount - uiBatch;
        hkWorld* pw = (hkWorld*)GethkWorld();
        if (pw)
        {
            pw->removeEntityBatch(pEntityRemoveBatch + istart, uiBatch);
            for (UInt32 i = istart; i < iEntityRemoveBatchCount; ++i)
            {
                hkEntity* pEntity = pEntityRemoveBatch[i];
                bhkRigidBody* pbody = pEntity ? (bhkRigidBody*)pEntity->getUserData() : 0;
                if (pbody)
                    pbody->ClearFlags(bhkRigidBody::BATCH_REMOVE_BODY);
                pEntityRemoveBatch[i]->removeReference();
                pEntityRemoveBatch[i] = 0;
            }
            iEntityRemoveBatchCount = istart;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0088A310 XB1.2.1 0x82791D58 PC1.2 0x006E2740 PC1.1 0x006F4FE0 PC1.0 0x006F51C0 XB1.0 ?.
void bhkWorld::RemoveBatchedPhantoms()
{
    if (iPhantomBatchCount > 0)
    {
        if (iPhantomBatchCount >= 200)
            iPhantomBatchCount = 200;
        hkWorld* pw = (hkWorld*)GethkWorld();
        if (pw)
        {
            pw->removePhantomBatch(pPhantomBatch, iPhantomBatchCount);
            for (UInt32 i = 0; i < iPhantomBatchCount; ++i)
            {
                hkPhantom* pPhantom = pPhantomBatch[i];
                bhkPhantom* pphantom = pPhantom ? (bhkPhantom*)pPhantom->getUserData() : 0;
                if (pphantom)
                    pphantom->ClearPhantomFlags(2);
                pPhantomBatch[i]->removeReference();
            }
            memset(pPhantomBatch, 0, iPhantomBatchCount * sizeof(*pPhantomBatch));
            iPhantomBatchCount = 0;
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088A3A0 XB1.2.1 0x82791E38 PC1.2 0x006E27D0 PC1.1 0x006F5070 PC1.0 0x006F5250 XB1.0 ?.
void bhkWorld::RemoveBatchedActions()
{
    if (iActionBatchCount > 0)
    {
        if (iActionBatchCount >= 100)
            iActionBatchCount = 100;
        hkWorld* pw = (hkWorld*)GethkWorld();
        if (pw)
        {
            for (UInt32 i = 0; i < iActionBatchCount; ++i)
            {
                if (pActionBatch[i] && pActionBatch[i]->getWorld())
                    pw->removeAction(pActionBatch[i]);
                if (pActionBatch[i])
                    pActionBatch[i]->removeReference();
            }
            memset(pActionBatch, 0, iActionBatchCount * sizeof(*pActionBatch));
            iActionBatchCount = 0;
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088A440 XB1.2.1 0x82791F48 PC1.2 0x006E2870 PC1.1 0x006F5110 PC1.0 0x006F52F0 XB1.0 ?.
void bhkWorld::RemoveBatchedConstraints()
{
    if (iConstraintInstanceBatchCount)
    {
        if (iConstraintInstanceBatchCount >= 200)
            iConstraintInstanceBatchCount = 200;
        hkWorld* pw = (hkWorld*)GethkWorld();
        if (pw)
        {
            for (UInt32 i = 0; i < iConstraintInstanceBatchCount; ++i)
            {
                if (pConstraintInstanceBatch[i] && pConstraintInstanceBatch[i]->getOwner())
                    pw->removeConstraint(pConstraintInstanceBatch[i]);
                if (pConstraintInstanceBatch[i])
                    pConstraintInstanceBatch[i]->removeReference();
            }
            memset(pConstraintInstanceBatch, 0, iConstraintInstanceBatchCount * sizeof(*pConstraintInstanceBatch));
            iConstraintInstanceBatchCount = 0;
        }
    }
}

// GLOBAL PC1.2.1 0x00BA790A XB1.2.1 ? PC1.2 0x00B9C30A PC1.1 0x00B61D3C PC1.0 0x00B480BC XB1.0 ?. Name src: OR PDB
bool bhkWorld::bPickCountOverride;
// GLOBAL PC1.2.1 0x00BA7924 XB1.2.1 ? PC1.2 0x00B9C324 PC1.1 0x00B61D28 PC1.0 0x00B480A8 XB1.0 ?. Name src: OR PDB
UInt32 bhkWorld::iPickCount;
// GLOBAL PC1.2.1 0x00BA7928 XB1.2.1 ? PC1.2 0x00B9C328 PC1.1 0x00B61D2C PC1.0 0x00B480AC XB1.0 ?. Name src: OR PDB
UInt32 bhkWorld::iPickPathing;
// GLOBAL PC1.2.1 0x00BA792C XB1.2.1 ? PC1.2 0x00B9C32C PC1.1 0x00B61D30 PC1.0 0x00B480B0 XB1.0 ?. Name src: OR PDB
UInt32 bhkWorld::iPickLOS;
// GLOBAL PC1.2.1 0x00BA7930 XB1.2.1 ? PC1.2 0x00B9C330 PC1.1 0x00B61D34 PC1.0 0x00B480B4 XB1.0 ?. Name src: OR PDB
UInt32 bhkWorld::iPickViewCaster;
// GLOBAL PC1.2.1 0x00BA7934 XB1.2.1 ? PC1.2 0x00B9C334 PC1.1 0x00B61D38 PC1.0 0x00B480B8 XB1.0 ?. Name src: OR PDB
UInt32 bhkWorld::iPickOther;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkWorld::ClearPickData()
{
    iPickCount = 0;
    iPickPathing = 0;
    iPickLOS = 0;
    iPickViewCaster = 0;
    iPickOther = 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00889A30 XB1.2.1 ? PC1.2 0x006E1E60 PC1.1 0x006F4790 PC1.0 0x006F4970 XB1.0 ?.
void bhkWorld::SetPickCountOverride(bool abVal)
{
    if (bPickCountOverride != abVal)
    {
        ClearPickData();
        bPickCountOverride = abVal;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088D2B0 XB1.2.1 0x827957C8 PC1.2 0x006E56F0 PC1.1 0x006F7E20 PC1.0 0x006F7FD0 XB1.0 ?.
void bhkWorld::SetDebugDisplay(NiAVObject* apRoot, bool abTF)
{
    if (bDebugDisplay != abTF)
        bDebugDisplay = abTF;
    if (apRoot)
        DebugDisplay(apRoot);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088BBE0 XB1.2.1 0x82794330 PC1.2 0x006E3FE0 PC1.1 0x006F6850 PC1.0 0x006F6A00 XB1.0 ?.
bool bhkWorld::DoObjects(NiAVObject* apObject, ObjectRecData& arData, POBJECTRECFUNC apFunc)
{
    bool bResult = false;
    if (apObject)
    {
        if (BSXFlags::GetFlags(apObject, BSXFlags::HAVOK))
        {
            bResult = true;
            bhkWorld::DoObjectRec(apObject, arData, apFunc);
        }
    }
    return bResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088CF20 XB1.2.1 0x82795338 PC1.2 0x006E5360 PC1.1 0x006F7AB0 PC1.0 0x006F7C60 XB1.0 ?.
bool bhkWorld::EnableCollision(NiAVObject* apObject, bool abEnable, bool abRecurse, bool abForce)
{
    bool bResult = false;
    if (apObject)
    {
        if (abForce || BSXFlags::GetFlags(apObject, BSXFlags::HAVOK))
        {
            bhkWorld::ObjectRecData recData;
            recData.bRecurse = abRecurse;
            UInt32 uiEnable = abEnable;
            bResult = true;
            recData.pWorld = 0;
            recData.eAction = bhkWorld::OA_ENABLECOLLISION;
            recData.uDataA[0].i = uiEnable;
            if (bhkWorld::pRecFunctionA[bhkWorld::OA_ENABLECOLLISION])
                bhkWorld::DoObjectRec(apObject, recData, bhkWorld::pRecFunctionA[bhkWorld::OA_ENABLECOLLISION]);
        }
    }
    return bResult;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkWorld::DebugDisplay(NiAVObject* apObject)
{
    bhkWorld::ObjectRecData recData;
    recData.pWorld = 0;
    recData.bRecurse = 1;
    recData.eAction = bhkWorld::OA_DEBUGDISPLAY;
    recData.uDataA[0].i = bDebugDisplay != 0;
    if (bhkWorld::pRecFunctionA[bhkWorld::OA_DEBUGDISPLAY])
        bhkWorld::DoObjectRec(apObject, recData, bhkWorld::pRecFunctionA[bhkWorld::OA_DEBUGDISPLAY]);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088D150 XB1.2.1 0x82795688 PC1.2 0x006E5590 PC1.1 0x006F7CE0 PC1.0 0x006F7E90 XB1.0 ?.
bool bhkWorld::IsActive(NiAVObject* apObject, bool abRecurse, bool abForce)
{
    bool bres = false;
    if (apObject)
    {
        if (abForce || BSXFlags::GetFlags(apObject, BSXFlags::HAVOK))
        {
            bhkWorld::ObjectRecData recData;
            recData.bRecurse = abRecurse;
            recData.pWorld = 0;
            recData.eAction = bhkWorld::OA_QACTIVE;
            recData.uDataA[0].i = 0;
            if (bhkWorld::pRecFunctionA[bhkWorld::OA_QACTIVE])
                bhkWorld::DoObjectRec(apObject, recData, bhkWorld::pRecFunctionA[bhkWorld::OA_QACTIVE]);
            bres = recData.uDataA[0].i != 0;
        }
    }
    return bres;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00889C20 XB1.2.1 ? PC1.2 0x006E2050 PC1.1 0x006F4950 PC1.0 0x006F4B30 XB1.0 ?.
bool bhkWorld::SetCollisionGroup(bhkWorldObject* apObject, ObjectRecData& arData)
{
    bool bres = false;
    const hkCollidable* pCollidable = apObject && apObject->phkObject
        ? static_cast<hkWorldObject*>(apObject->GethkObject())->getCollidable() : 0;
    UInt32 uiFilter = pCollidable ? pCollidable->getCollisionFilterInfo() : 0;
    UInt32 igroup = CFilter(uiFilter).GetGroup();
    if (arData.uDataA[1].i == 0)
    {
        if (igroup == 0)
        {
            igroup = bhkCollisionFilter::GetLayerGroup(CFilter(uiFilter).GetLayer());
            if (igroup == 0)
            {
                igroup = bhkCollisionFilter::GetNewSystemGroup();
            }
            bres = true;
        }
        arData.uDataA[1].i = igroup;
    }
    else
        bres = true;
    if (bres)
        apObject->SetCollisionGroup(arData.uDataA[1].i);
    return bres;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00889770 XB1.2.1 0x82790EC0 PC1.2 0x006E1BA0 PC1.1 0x006F44F0 PC1.0 0x006F46D0 XB1.0 ?.
void* bhkWorld::AlignedNew(UInt32 auiSize, UInt8 aucAlign)
{
    UInt8* pRaw = (UInt8*)g_formHeap.AllocateMemory(aucAlign + auiSize, 1);
    UInt8 ucPad = aucAlign - ((aucAlign - 1) & (UInt8)(uintptr_t)pRaw);
    pRaw += ucPad;
    pRaw[-1] = ucPad;
    return pRaw;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088A770 XB1.2.1 0x82791428 PC1.2 0x006E2BC0 PC1.1 0x006F5430 PC1.0 0x006F5620 XB1.0 ?.
bool bhkWorld::HasActiveItems()
{
    bool bres = false;
    hkWorld* pw = (hkWorld*)GethkWorld();
    if (pw)
        bres = pw->getActiveSimulationIslands().getSize() != 0;
    return bres;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088AA60 XB1.2.1 ? PC1.2 0x006E2EB0 PC1.1 0x006F5710 PC1.0 0x006F5900 XB1.0 ?.
void bhkWorld::GroupObject(bhkNiCollisionObject* apCollision, ObjectRecData& arData)
{
    bhkWorldObject* pwo = apCollision->GetWorldObject();
    if (pwo)
        pwo->SetCollisionGroup(arData.uDataA[0].i);
}

class bhkCollisionFilter;

// Havok shutdown: releases the listener singletons, the shared convex hull and the Havok base system.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008897A0 XB1.2.1 0x82790F40 PC1.2 0x006E1BD0 PC1.1 0x006F4520 PC1.0 0x006F4700 XB1.0 ?.
void bhkWorld::QuitSystem()
{
    bhkBackfaceCollisionListener::KillInstance();
    bhkPhantomOverlapListener::KillInstance();
    bhkCharacterControllerCinfo::ReleaseDefaultManager();
    bhkCharacterController::ReleaseDefaultShape();
    if (pFilter)
    {
        ((hkReferencedObject*)pFilter)->removeReference();
        pFilter = 0;
    }
    hkBaseSystem::quit();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088A870 XB1.2.1 0x82792468 PC1.2 0x006E2CC0 PC1.1 0x006F5530 PC1.0 0x006F5720 XB1.0 ?.
void bhkWorld::AddObject(bhkNiCollisionObject* apCollision, ObjectRecData& arData)
{
    bhkWorldObject* pwo = apCollision->GetWorldObject();
    if (pwo)
    {
        UInt16& usFlags = apCollision->m_uFlags;
        if (arData.uDataA[3].i)
            usFlags |= 0x40;
        else
            usFlags &= ~0x40;
        bhkBlendCollisionObject* pbc = (bhkBlendCollisionObject*)NiObject::DynamicCast(&bhkBlendCollisionObject::ms_RTTI, apCollision);
        if (pbc)
        {
            UInt16& usBlendFlags = pbc->m_uFlags;
            if (!arData.uDataA[2].i)
                usBlendFlags |= 0x100;
            else
                usBlendFlags &= ~0x100;
        }
        bool bnotify = (arData.uDataA[0].i & 1) != 0;
        apCollision->SetBit(bnotify, 4);
        if (bnotify)
            apCollision->SetBit(true, 8);
        if (bhkWorld::bInitGroupDuringAdd)
            bhkWorld::SetCollisionGroup(pwo, arData);
        void* pHavokWorld = arData.pWorld->GethkWorld();
        if (pwo->GethkWorld() != pHavokWorld)
        {
            arData.pWorld->MarkForWrite();
            pwo->Add(arData.pWorld);
            arData.pWorld->UnMarkForWrite();
        }
        apCollision->GetTargetObject()->UpdateWorldData();
        if (arData.pWorld->bDebugDisplay)
            ((bhkNiCollisionObject*)apCollision)->SetDebugDisplay(true);
    }
    arData.uDataA[0].i &= ~1;
    arData.uDataA[2].i++;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088A970 XB1.2.1 0x82792628 PC1.2 0x006E2DC0 PC1.1 0x006F5620 PC1.0 0x006F5810 XB1.0 ?.
void bhkWorld::RemoveObject(bhkNiCollisionObject* apCollision, ObjectRecData& arData)
{
    bhkWorldObject* pwo = apCollision->GetWorldObject();
    if (pwo)
        pwo->Remove();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088A990 XB1.2.1 0x82792648 PC1.2 0x006E2DE0 PC1.1 0x006F5640 PC1.0 0x006F5830 XB1.0 ?.
void bhkWorld::DoEnableCollision(bhkNiCollisionObject* apCollision, ObjectRecData& arData)
{
    bhkWorldObject* prb = apCollision->GetWorldObject();
    if (prb)
        prb->EnableCollision(arData.uDataA[0].i != 0);
}

// Activates or deactivates the rigid body of a collision object.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088A9B0 XB1.2.1 0x82792670 PC1.2 0x006E2E00 PC1.1 0x006F5660 PC1.0 0x006F5850 XB1.0 ?.
void bhkWorld::ActivateObject(bhkNiCollisionObject* apCollision, ObjectRecData& arData)
{
    if (!apCollision)
        return;
    bhkRigidBody* prb = (bhkRigidBody*)NiObject::DynamicCast(&bhkRigidBody::ms_RTTI, apCollision->GetWorldObject());
    if (prb)
        prb->SetActive(arData.uDataA[0].i != 0);
}

// Detaches a collision object from its scene graph object.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088A9F0 XB1.2.1 0x827926E8 PC1.2 0x006E2E40 PC1.1 0x006F56A0 PC1.0 0x006F5890 XB1.0 ?.
void bhkWorld::KillHavokOnObject(bhkNiCollisionObject* apCollision, ObjectRecData& arData)
{
    NiAVObject* pav = apCollision->GetSceneGraphObject();
    if (!pav)
        return;
    pav->SetCollisionObject(0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088AA80 XB1.2.1 0x82792730 PC1.2 0x006E2ED0 PC1.1 0x006F5730 PC1.0 0x006F5920 XB1.0 ?.
void bhkWorld::QActiveObject(bhkNiCollisionObject* apCollision, ObjectRecData& arData)
{
    bhkWorldObject* pwo = apCollision->GetWorldObject();
    if (pwo)
    {
        bhkRigidBody* prb = NiObject::IsKindOf(&bhkRigidBody::ms_RTTI, pwo) ? (bhkRigidBody*)pwo : 0;
        if (prb)
        {
            if (prb->IsActive())
                ++arData.uDataA[0].i;
            arData.bRecurse = false;
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088AAF0 XB1.2.1 0x827927B0 PC1.2 0x006E2F40 PC1.1 0x006F5790 PC1.0 0x006F5980 XB1.0 ?.
void bhkWorld::ChangeLayerObject(bhkNiCollisionObject* apCollision, ObjectRecData& arData)
{
    bhkWorldObject* pwo = apCollision->GetWorldObject();
    COL_LAYER eto = (COL_LAYER)arData.uDataA[1].i;
    UInt32 efrom = arData.uDataA[0].i;
    hkWorldObject* pBody = pwo && pwo->phkObject ? static_cast<hkWorldObject*>(pwo->phkObject) : 0;
    hkCollidable* pCollidable = pBody ? bhkGetCollidable(pBody) : 0;
    UInt32 ifilter = pCollidable ? pCollidable->getCollisionFilterInfo() : 0;
    COL_LAYER ecur = (COL_LAYER)CFilter(ifilter).GetLayer();
    if (eto != ecur)
    {
        if (!efrom || efrom == ecur)
        {
            UInt32 uiNew = ((ifilter ^ eto) & 0x3F) ^ ifilter;
            hkWorldObject* pSetBody = pwo && pwo->phkObject ? static_cast<hkWorldObject*>(pwo->phkObject) : 0;
            hkCollidable* pSetCollidable = pSetBody ? bhkGetCollidable(pSetBody) : 0;
            if (pSetCollidable)
                pSetCollidable->setCollisionFilterInfo(uiNew);
            pwo->UpdateCFilter();
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088AB60 XB1.2.1 0x82792840 PC1.2 0x006E2FB0 PC1.1 0x006F5800 PC1.0 0x006F59F0 XB1.0 ?.
void bhkWorld::AdjustForceAddCount(bhkNiCollisionObject* apCollision, ObjectRecData& arData)
{
    if (!apCollision)
        return;
    bhkBlendCollisionObject* pcol = NiObject::IsKindOf(&bhkBlendCollisionObject::ms_RTTI, apCollision) ? (bhkBlendCollisionObject*)apCollision : 0;
    if (pcol)
    {
        if (!arData.uDataA[0].i)
            pcol->DecForceAdd();
        else
            pcol->IncForceAdd();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088ABB0 XB1.2.1 0x827928B0 PC1.2 0x006E3000 PC1.1 0x006F5850 PC1.0 0x006F5A40 XB1.0 ?.
void bhkWorld::FixedToKeyframedObject(bhkNiCollisionObject* apCollision, ObjectRecData& arData)
{
    bhkWorldObject* pwo = apCollision->GetWorldObject();
    if (pwo)
    {
        bhkRigidBody* prb = NiObject::IsKindOf(&bhkRigidBody::ms_RTTI, pwo) ? (bhkRigidBody*)pwo : 0;
        if (prb)
        {
            if (prb->GetMotionType() == hkMotion::MOTION_FIXED)
                prb->SetMotionType(hkMotion::MOTION_KEYFRAMED);
        }
    }
}

// Adds everything batched since batching started.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkWorld::ProcessBatchAdds(bool abAllowPartial)
{
    if (abAllowPartial)
        AddBatchedEntitiesPartial(false);
    else
        AddBatchedEntities();
    AddBatchedPhantoms();
    AddBatchedActions();
    AddBatchedConstraints();
}

// Removes everything batched since batching started.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkWorld::ProcessBatchRemovals(bool abAllowPartial)
{
    RemoveBatchedConstraints();
    RemoveBatchedActions();
    RemoveBatchedPhantoms();
    if (abAllowPartial)
        RemoveBatchedEntitiesPartial();
    else
        RemoveBatchedEntities();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088C330 XB1.2.1 0x827948D0 PC1.2 0x006E4770 PC1.1 0x006F6F80 PC1.0 0x006F7130 XB1.0 ?.
void bhkWorld::Add(hkConstraintInstance* apObject)
{
    if (this)
    {
        hkWorld* pWorld = (hkWorld*)GethkWorld();
        if (pWorld)
        {
            if (iBatchAdd > 0)
            {
                if (iConstraintInstanceBatchCount >= 200)
                {
                    ProcessBatchAdds(false);
                }
                apObject->addReference();
                pConstraintInstanceBatch[iConstraintInstanceBatchCount] = apObject;
                ++iConstraintInstanceBatchCount;
            }
            else if (apObject && !apObject->getOwner())
            {
                hkEntity* pEntityA = apObject->m_entities[0];
                if (pEntityA && !pEntityA->getSimulationIsland())
                    return;
                hkEntity* pEntityB = apObject->m_entities[1];
                if (pEntityB && !pEntityB->getSimulationIsland())
                    return;
                pWorld->addConstraint(apObject);
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0088AD90 XB1.2.1 0x82792B70 PC1.2 0x006E31E0 PC1.1 0x006F5A10 PC1.0 0x006F5C00 XB1.0 ?.
void bhkWorld::AddBatchedPhantoms()
{
    if (iPhantomBatchCount > 0)
    {
        if (iPhantomBatchCount >= 200)
            iPhantomBatchCount = 200;
        hkWorld* pw = (hkWorld*)GethkWorld();
        if (pw)
        {
            pw->addPhantomBatch(pPhantomBatch, iPhantomBatchCount);
            for (UInt32 i = 0; i < iPhantomBatchCount; ++i)
            {
                hkPhantom* pPhantom = pPhantomBatch[i];
                bhkPhantom* pphantom = pPhantom ? (bhkPhantom*)pPhantom->getUserData() : 0;
                if (pphantom)
                    pphantom->ClearPhantomFlags(1);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                // 1.0/1.1 leave bodiless phantoms in the world.
                else
                    pw->removePhantom(pPhantom);
#endif
                hkPhantom* pCurrent = pPhantomBatch[i];
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                // 1.0/1.1 join the property as int (0 on the null arm), rewrap, then test the pointer.
                hkPropertyValue kValue;
                kValue = hkPropertyValue(pCurrent ? pCurrent->getProperty((unsigned int)(uintptr_t)&bhkNiCollisionObject::ms_RTTI).getInt() : 0);
                bhkNiCollisionObject* pcol = (bhkNiCollisionObject*)kValue.getPtr();
                if (pcol)
                    pcol->UpdateWorldData();
#else
                if (pCurrent)
                {
                    bhkNiCollisionObject* pcol = (bhkNiCollisionObject*)pCurrent->getProperty((unsigned int)(uintptr_t)&bhkNiCollisionObject::ms_RTTI).getPtr();
                    if (pcol)
                        pcol->UpdateWorldData();
                }
#endif
                pPhantomBatch[i]->removeReference();
            }
            memset(pPhantomBatch, 0, iPhantomBatchCount * sizeof(*pPhantomBatch));
            iPhantomBatchCount = 0;
        }
    }
}

// Ray cast output copied after a world ray cast.
struct __declspec(align(16)) bhkWorldRayCastOutput
{
    __m128 m_normal;        // 00. Name src: inferred
    UInt32 m_hitFraction;   // 10. Name src: inferred
    float m_extraInfo;      // 14. Name src: inferred
    UInt32 pad18;           // 18. Name src: inferred
    UInt32 pad1C;           // 1C. Name src: inferred
    UInt32 m_rootCollidable; // 20. Name src: inferred
    bhkWorldRayCastOutput* CopyFrom(const bhkWorldRayCastOutput& arSource);
};

// Name src: inferred.
// FUNCTION PC1.2.1 0x0088A630 XB1.2.1 ? PC1.2 0x006E2A80 PC1.1 - PC1.0 - XB1.0 ?.
bhkWorldRayCastOutput* bhkWorldRayCastOutput::CopyFrom(const bhkWorldRayCastOutput& arSource)
{
    m_normal = arSource.m_normal;
    m_hitFraction = arSource.m_hitFraction;
    m_extraInfo = arSource.m_extraInfo;
    m_rootCollidable = arSource.m_rootCollidable;
    return this;
}

// FUNCTION PC1.2.1 0x00889590 XB1.2.1 ? PC1.2 0x006E19C0 PC1.1 0x006F42E0 PC1.0 0x006F4500 XB1.0 ?.

// FUNCTION PC1.2.1 0x0088D230 XB1.2.1 0x82795760 PC1.2 0x006E5670 PC1.1 0x006F7DC0 PC1.0 0x006F7F70 XB1.0 ?.

// GLOBAL PC1.2.1 0x00B2E2D4 XB1.2.1 ? PC1.2 0x00B240EC PC1.1 0x00AE4D88 PC1.0 0x00ACF778 XB1.0 ?. Name src: OR PDB
UInt32 bhkWorld::iNumThreads = 1;

// GLOBAL PC1.2.1 0x00BA7900 XB1.2.1 ? PC1.2 0x00B9C300 PC1.1 0x00B62A08 PC1.0 0x00B48D88 XB1.0 ?. Name src: OR PDB
UInt32 bhkWorld::iCount;

// Creates the world wrapper from a world cinfo: the pending-operation queues are allocated up front, the Havok world is built
// through Init and, for the multithreaded simulation type, a step helper is attached.
// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0088AEB0 XB1.2.1 0x82792CD8 PC1.2 0x006E32B0 PC1.1 0x006F5B20 PC1.0 0x006F5CD0 XB1.0 ?.
bhkWorld::bhkWorld(bhkWorldCinfo* apInfo)
    : pThreadingUtil(0)
{
    ++iCount;
    bAdded = false;
    pDebugger = 0;
    bEnabled = false;
    bDebugDisplay = false;
    pTrapListener = 0;
    iBatchAdd = 0;
    iBatchRemove = 0;
    iEntityBatchCount = 0;
    pEntityBatch = (hkEntity**)::operator new(3000 * sizeof(hkEntity*));
    memset(pEntityBatch, 0, 3000 * sizeof(hkEntity*));
    iPhantomBatchCount = 0;
    pPhantomBatch = (hkPhantom**)::operator new(200 * sizeof(hkPhantom*));
    memset(pPhantomBatch, 0, 200 * sizeof(hkPhantom*));
    iActionBatchCount = 0;
    pActionBatch = (hkAction**)::operator new(100 * sizeof(hkAction*));
    memset(pActionBatch, 0, 100 * sizeof(hkAction*));
    iConstraintInstanceBatchCount = 0;
    pConstraintInstanceBatch = (hkConstraintInstance**)::operator new(200 * sizeof(hkConstraintInstance*));
    memset(pConstraintInstanceBatch, 0, 200 * sizeof(hkConstraintInstance*));
    iEntityRemoveBatchCount = 0;
    pEntityRemoveBatch = (hkEntity**)::operator new(3000 * sizeof(hkEntity*));
    memset(pEntityRemoveBatch, 0, 3000 * sizeof(hkEntity*));
    Origin.setZero4();
    bhkWorld::Init(static_cast<hkSerializableCinfo*>(apInfo));
    bhkSerializable* pSerializable = this;
    hkWorld* pw = (hkWorld*)pSerializable->GethkWorld();
    if (pSerializable->GethkWorld()->m_simulationType == hkWorldCinfo::SIMULATION_TYPE_MULTITHREADED)
    {
        pThreadingUtil = new hkMultithreadingUtil(pw, bhkWorld::iNumThreads);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkWorld::RegisterAllAgents()
{
    hkWorld* pw = (hkWorld*)GethkWorld();
    if (pw)
        hkAgentRegisterUtil::registerAllAgents(pw->m_collisionDispatcher);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00889A70 XB1.2.1 0x82791008 PC1.2 0x006E1EA0 PC1.1 0x006F47D0 PC1.0 0x006F49B0 XB1.0 ?.
void bhkWorld::Init(hkSerializableCinfo* apInfo)
{
    if (!apInfo)
        return;
    bhkWorldCinfo* pkInfo = static_cast<bhkWorldCinfo*>(apInfo);
    if (!pkInfo)
        return;
    pkInfo->m_enableDeactivation = true;
    ahkWorld* pWorld = new ahkWorld(*pkInfo, 0x7595);
    if (bhkWorld::pFilter)
        pWorld->setCollisionFilter(bhkWorld::pFilter, true, HK_UPDATE_FILTER_ON_WORLD_FULL_CHECK, HK_UPDATE_COLLECTION_FILTER_PROCESS_SHAPE_COLLECTIONS);
    SethkObject(pWorld);
    pWorld->removeReference();
    PostInit(apInfo);
    RegisterAllAgents();
    if (bhkBackfaceCollisionListener::pListener)
        AddCollisionListener(bhkBackfaceCollisionListener::pListener);
}

// GLOBAL PC1.2.1 0x00B2E2F4 XB1.2.1 ? PC1.2 0x00B2410C PC1.1 0x00AE4DA8 PC1.0 0x00ACF798 XB1.0 ?. Name src: OR PDB
UInt32 bhkWorld::iMaxPicks = 40;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088B850 XB1.2.1 0x82793F30 PC1.2 0x006E3C50 PC1.1 0x006F64A0 PC1.0 0x006F6650 XB1.0 ?.
bool bhkWorld::PickObject(bhkPickData& arPickData)
{
    if (!bPickCountOverride)
    {
        switch ((arPickData.m_filterInfo & 0x3F) - 0x14)
        {
        case 0:
            break;
        case 1:
        case 7:
            iPickCount++;
            iPickPathing++;
            if (iPickPathing > 0x1E)
            {
                arPickData.m_hitFraction = 1.0f;
                arPickData.m_rootCollidable = 0;
                return false;
            }
            break;
        case 6:
            iPickCount++;
            iPickLOS++;
            break;
        case 9:
            iPickCount++;
            iPickViewCaster++;
            break;
        default:
            iPickCount++;
            iPickOther = arPickData.m_filterInfo & 0x3F;
            break;
        }
        if (iPickCount > bhkWorld::iMaxPicks)
        {
            arPickData.m_hitFraction = 1.0f;
            arPickData.m_rootCollidable = 0;
            return false;
        }
    }

    {
        if (hkMonitorStream::memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = (hkMonitorStream::TimerCommand*)hkMonitorStream::end();
            h->m_commandAndMonitor = "TtPickObject";
            h->setTime();
            hkMonitorStream::end() = (char*)(h + 1);
        }
    }
    bool bres = false;
    hkWorld* pw = (hkWorld*)GethkWorld();
    if (pw)
    {
        arPickData.CalcTo();
        arPickData.reset();
        if (hkAllRayHitCollector* pacol = (hkAllRayHitCollector*)arPickData.GetAllCollector())
        {
            if (arPickData.pCache)
            {
                hkWorldRayCaster rayCaster;
                const hkCollisionFilter* pFilter = pw->m_collisionFilter;
                rayCaster.castRay(*pw->getBroadPhase(), arPickData, pFilter, (char*)arPickData.pCache, *pacol);
            }
            else
                pw->castRay(arPickData, *pacol);
            if (pacol->m_hits.getSize())
            {
                pacol->sortHits();
                static_cast<hkWorldRayCastOutput&>(arPickData) = pacol->m_hits[0];
                bres = true;
            }
        }
        else if (hkClosestRayHitCollector* pccol = (hkClosestRayHitCollector*)arPickData.pCloseCollector)
        {
            pccol->reset();
            if (arPickData.pCache)
            {
                hkWorldRayCaster rayCaster;
                const hkCollisionFilter* pFilter = pw->m_collisionFilter;
                rayCaster.castRay(*pw->getBroadPhase(), arPickData, pFilter, (char*)arPickData.pCache, *pccol);
            }
            else
                pw->castRay(arPickData, *pccol);
            if (pccol->m_rayHit.m_rootCollidable)
            {
                static_cast<hkWorldRayCastOutput&>(arPickData) = pccol->m_rayHit;
                bres = true;
            }
        }
        else
        {
            pw->castRay(arPickData, arPickData);
            bres = arPickData.m_rootCollidable != 0;
        }
        hkDebugDisplay::getInstance().displayLine(arPickData.m_from, arPickData.m_to, bres ? 0xFFFF00FF : 0xFF888888, 0);
    }
    HK_TIMER_END();
    return bres;
}

// Listener held at bhkWorld+0x14, stepped once per frame after the simulation.
// Type location src: inferred.
struct bhkWorldStepListener
{
    virtual void ScalarDeletingDestructor();
    virtual void CalcContentStatistics();
    virtual void Step(float afDelta);
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkWorld::UpdateDebugger()
{
    if (((bhkWorldStepListener*)pDebugger))
    {
        (((bhkWorldStepListener*)pDebugger))->Step(0.0f);
        hkMonitorStream::reset();
    }
}

// GLOBAL PC1.2.1 0x00B2E2E0 XB1.2.1 0x82A50D14 PC1.2 0x00B240F8 PC1.1 0x00AE4D94 PC1.0 0x00ACF784 XB1.0 ?. Name src: OR PDB
float bhkWorld::fDeltaTime = 0.016f;

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088C440 XB1.2.1 0x82793A58 PC1.2 0x006E4880 PC1.1 0x006F7090 PC1.0 0x006F7240 XB1.0 ?.
bool bhkWorld::Update()
{
    bool bres = false;
    if (!bPickCountOverride)
    {
        if (iPickCount > bhkWorld::iMaxPicks)
        {
            char ptemp[0x100];
            if (iPickOther)
                sprintf(ptemp, "%d Havok picks (%d path, %d LOS, %d ViewCaster) used this frame. (Other type = %d)", iPickCount, iPickPathing, iPickLOS, iPickViewCaster, iPickOther);
            else
                sprintf(ptemp, "%d Havok picks (%d path, %d LOS, %d ViewCaster) used this frame.", iPickCount, iPickPathing, iPickLOS, iPickViewCaster);
            NiMessageBox("WARNING", ptemp, 0);
        }
        iPickCount = 0;
        iPickPathing = 0;
        iPickLOS = 0;
        iPickViewCaster = 0;
    }
    if (iEntityBatchCount > 0)
    {
        AddBatchedEntitiesPartial(false);
        AddBatchedConstraints();
    }
    if (bEnabled)
    {
        UInt32 ilocalSteps = bhkWorld::iSteps;
        if (ilocalSteps)
        {
            do
            {
                --ilocalSteps;
                if (pThreadingUtil && GethkWorld()->m_simulationType == hkWorldCinfo::SIMULATION_TYPE_MULTITHREADED)
                {
                    pThreadingUtil->startStepWorld(bhkWorld::fStepTime, bhkWorld::fStepTime);
                    pThreadingUtil->waitForStepWorldFinished();
                }
                else
                    GethkWorld()->stepDeltaTime(bhkWorld::fStepTime);
            } while (ilocalSteps);
            UpdateListeners(bhkWorld::fDeltaTime);
            UpdateDebugger();
            UpdateDebugColor();
            bres = true;
        }
    }
    if (iEntityRemoveBatchCount > 0)
        RemoveBatchedEntitiesPartial();
    return bres;
}

// Handler table indexed by message type.

// GLOBAL PC1.2.1 0x00BA7908 XB1.2.1 ? PC1.2 0x00B9C308 PC1.1 0x00B61D08 PC1.0 0x00B48088 XB1.0 ?. Name src: OR PDB
bool bhkWorld::bNoFixedObjects;

// FUNCTION PC1.2.1 0x0088BDB0 XB1.2.1 0x82794578 PC1.2 0x006E41F0 PC1.1 0x006F6A10 PC1.0 0x006F6BC0 XB1.0 ?.
bhkWorld::~bhkWorld()
{
    --iCount;
    SetVisualDebugger(false);
    hkMultithreadingUtil* pStepHelper = pThreadingUtil;
    if (pStepHelper)
    {
        pStepHelper->~hkMultithreadingUtil();
        ::operator delete(pStepHelper);
        pThreadingUtil = 0;
    }
    MarkForWrite();
    bhkSerializable::Kill();
    UnMarkForWrite();
    delete pEntityBatch;
    delete pPhantomBatch;
    delete pActionBatch;
    delete pConstraintInstanceBatch;
    delete pEntityRemoveBatch;
    for (int I = 0; I < pEntityListenerA.getSize(); I++)
    {
        hkBaseObject* pl = reinterpret_cast<hkBaseObject*>(pEntityListenerA[I]);
        if (pl)
            delete pl;
    }
    pEntityListenerA.m_size = 0;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0088BF40 XB1.2.1 0x82792E88 PC1.2 0x006E4380 PC1.1 0x006F6B90 PC1.0 0x006F6D40 XB1.0 ?.
void bhkWorld::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkSerializable::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    bool bIsEnabled = bEnabled;
    apStrings->Add(NiGetViewerString("Enabled", bIsEnabled));
    apStrings->Add(NiGetViewerString("Vis Debug", QVisualDebugger()));
    apStrings->Add(NiGetViewerString("Worlds", (UInt32)iCount));
    apStrings->Add(NiGetViewerString("Actions", (UInt32)bhkAction::iCount));
    apStrings->Add(NiGetViewerString("Contraints", (UInt32)bhkConstraint::iCount));
    apStrings->Add(NiGetViewerString("Entities", (UInt32)bhkEntity::iCount));
    apStrings->Add(NiGetViewerString("RigidBodies", (UInt32)bhkRigidBody::iCount));
    apStrings->Add(NiGetViewerString("Shapes", (UInt32)bhkShape::iCount));
    apStrings->Add(NiGetViewerString("Phantoms", (UInt32)bhkPhantom::iCount));
    apStrings->Add(NiGetViewerString("MoppBVTreeShapes", (UInt32)bhkMoppBvTreeShape::iCount));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088C210 XB1.2.1 0x82794700 PC1.2 0x006E4650 PC1.1 0x006F6E60 PC1.0 0x006F7010 XB1.0 ?.
void bhkWorld::Add(hkWorldObject* apObject)
{
    if (!this)
        return;
    hkWorld* pWorld = (hkWorld*)GethkWorld();
    if (!pWorld)
        return;
    char* pObject = (char*)apObject;
    char* pWrapper;
    if (((hkWorldObject*)pObject)->getCollidable()->getType() == 1)
    {
        if (iBatchAdd > 0)
        {
            if (iEntityBatchCount >= 3000)
            {
                ProcessBatchAdds(true);
            }
            bhkRigidBody* pbody = bhkRigidBody::Getbhk(apObject);
			if (pbody)
            {
				if (!pbody->QFlags(bhkRigidBody::BATCH_ADD_BODY | bhkRigidBody::BATCH_REMOVE_BODY))
				{
					pbody->SetFlags(bhkRigidBody::BATCH_ADD_BODY, true);
					((hkWorldObject*)pObject)->addReference();
					pEntityBatch[iEntityBatchCount] = (hkEntity*)pObject;
					++iEntityBatchCount;
				}
            }
        }
        else
        {
            bhkRigidBody* pbody = bhkRigidBody::Getbhk(apObject);
            if (pbody && !pbody->QFlags(bhkRigidBody::BATCH_ADD_BODY | bhkRigidBody::BATCH_REMOVE_BODY))
                pWorld->addEntity((hkEntity*)pObject, HK_ENTITY_ACTIVATION_DO_ACTIVATE);
        }
    }
    else if (iBatchAdd > 0)
    {
        if (iPhantomBatchCount >= 200)
        {
            ProcessBatchAdds(true);
        }
        bhkPhantom* pphantom = bhkPhantom::Getbhk(apObject);
        if (pphantom && !pphantom->QPhantomFlags(bhkPhantom::BATCH_ADD_PHANTOM | bhkPhantom::BATCH_REMOVE_PHANTOM))
        {
            pphantom->SetPhantomFlags(bhkPhantom::BATCH_ADD_PHANTOM, true);
			((hkWorldObject*)pObject)->addReference();
            pPhantomBatch[iPhantomBatchCount] = (hkPhantom*)pObject;
            ++iPhantomBatchCount;
        }
    }
    else
    {
        bhkPhantom* pphantom = bhkPhantom::Getbhk(apObject);
        if (pphantom && !pphantom->QPhantomFlags(bhkPhantom::BATCH_ADD_PHANTOM | bhkPhantom::BATCH_REMOVE_PHANTOM))
            pWorld->addPhantom((hkPhantom*)pObject);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088C3D0 XB1.2.1 0x827949D8 PC1.2 0x006E4810 PC1.1 0x006F7020 PC1.0 0x006F71D0 XB1.0 ?.
void bhkWorld::Add(hkAction* apObject)
{
    if (!this)
        return;
    hkWorld* pWorld = (hkWorld*)GethkWorld();
    if (!pWorld)
        return;
    if (iBatchAdd > 0)
    {
        if (iActionBatchCount >= 100)
        {
            ProcessBatchAdds(true);
        }
        apObject->addReference();
        pActionBatch[iActionBatchCount] = (hkAction*)apObject;
        ++iActionBatchCount;
    }
    else
        pWorld->addAction((hkAction*)apObject);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088B680 XB1.2.1 0x82793C20 PC1.2 0x006E3A80 PC1.1 0x006F62E0 PC1.0 0x006F6490 XB1.0 ?.
void bhkWorld::SetVisualDebugger(bool abTF)
{
    if (abTF)
    {
        if (pDebugger)
            return;
        hkArray<hkProcessContext*> contexts;
        hkPhysicsContext::registerAllPhysicsProcesses();
        hkPhysicsContext* pcontext = new hkPhysicsContext();
        GethkWorld();
        pcontext->addWorld(GethkWorld());
        contexts.pushBack(pcontext);
        pDebugger = new hkVisualDebugger(contexts, 0);
        GethkWorld();
        hkMonitorStream::resize(0x7D000);
        hkMonitorStream::reset();
        pDebugger->serve(25001);
    }
    else
    {
        bhkWorld* pThis = this;
        pThis->MarkForWrite();
        if (pDebugger)
            delete pDebugger;
        GethkWorld();
        pDebugger = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088C600 XB1.2.1 0x82793E18 PC1.2 0x006E4A40 PC1.1 0x006F7230 PC1.0 0x006F73E0 XB1.0 ?.
void bhkWorld::SethkOrigin(hkVector4& arOrigin)
{
    hkArray<hkBroadPhaseHandle*> objectsAtBorderA;
    hkVector4 shiftDist;
    shiftDist.setSub4(arOrigin, Origin);
    hkVector4 effectiveShift;
    hkWorld* pWorld = (hkWorld*)GethkWorld();
    GethkWorld();
    pWorld->m_broadPhase->shiftBroadPhase(shiftDist, effectiveShift, objectsAtBorderA);
    Origin.add4(effectiveShift);
    pWorld->m_broadPhaseExtents[0].add4(effectiveShift);
    pWorld->m_broadPhaseExtents[1].add4(effectiveShift);
    GethkWorld();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088C740 XB1.2.1 0x82794AF8 PC1.2 0x006E4B80 PC1.1 0x006F7340 PC1.0 0x006F74F0 XB1.0 ?.
bool bhkWorld::AddObjectsAndMoveController(NiAVObject* apObject, NiAVObject* apRoot)
{
    bool bres = false;
    if (apObject && apRoot && BSXFlags::GetFlags(apRoot, BSXFlags::HAVOK))
    {

        UInt32 inotify = 0;
        bhkNiCollisionObject* pcol = bhkNiCollisionObject::GetbhkNiCollisionObject(apObject);
        if (pcol)
        {
            inotify = 1;
            bhkWorldObject* pwo = (bhkWorldObject*)pcol->GetWorldObject();
            if (pwo && !pcol->QKeyframe())
            {
            bAdded = true;
                bres = true;
                if (apRoot != apObject)
                {
                    bhkRigidBodyT* pbody = 0;
                    if (NiObject::IsKindOf(&bhkRigidBodyT::ms_RTTI, pwo))
                    {
                        pbody = (bhkRigidBodyT*)pwo;
                    }
                    else
                    {
                        NiPointer<bhkRigidBody> spbhkBody = NiDynamicCast(bhkRigidBody, pwo);
                        if (spbhkBody)
                        {
                            pcol->SetWorldObject(0);
                            pbody = new bhkRigidBodyT(spbhkBody);
                            hkVector4 localPos;
                            hkQuaternion localRot;
                            spbhkBody->GetPosition(localPos);
                            spbhkBody->GetRotation(localRot);
                            pbody->LocalPos = localPos;
                            pbody->LocalRot.m_vec = localRot.m_vec;
                            pbody->SetPosition(hkVector4Zero);
                            pbody->SetRotation(hkQuaternionIdentity);
                            pcol->SetWorldObject(pbody);
                        }
                        spbhkBody = 0;
                    }
                    if (pbody)
                    {
                        {
                            hkTransform objectTrans;
                            NI2HK(&objectTrans, &apObject->m_kLocal);
                            hkVector4 tmp;
                            tmp.setRotatedDir(pbody->LocalRot, pbody->LocalPos);
                            hkVector4 pos;
                            pos.setTransformedPos(objectTrans, tmp);
                            hkQuaternion rot;
                            rot.set(objectTrans.getRotation());
                            hkQuaternion tmpRot;
                            tmpRot.setMul(pbody->LocalRot, rot);
                            tmp.setRotatedInverseDir(pbody->LocalRot, pos);
                            pbody->LocalPos = tmp;
                            pbody->LocalRot = tmpRot;
                        }
                        apRoot->SetCollisionObject(pcol);
                        apObject->SetCollisionObject(0);
                        apObject->SetSelectiveUpdate(true);
                        apObject->SetSelectiveUpdateRigid(false);
                        apObject->SetSelectiveUpdateTransforms(true);
                    }
                    else
                    {
                        apRoot->SetCollisionObject(pcol);
                        apObject->SetCollisionObject(0);
                        apObject->SetRotate(NiMatrix3::IDENTITY);
                        apObject->SetTranslate(NiPoint3::ZERO);
                        apObject->SetSelectiveUpdate(true);
                        apObject->SetSelectiveUpdateRigid(false);
                        apObject->SetSelectiveUpdateTransforms(true);
                    }
                }
            }
        }
        bhkWorld::ObjectRecData recData;
        recData.pWorld = this;
        recData.bRecurse = 1;
        if (bhkWorld::bNoFixedObjects)
        {
            recData.eAction = bhkWorld::OA_FIXEDTOKEYFRAMED;
            bhkWorld::DoObjects(apRoot, recData);
        }
        recData.uDataA[0].i = inotify;
        recData.eAction = bhkWorld::OA_ADD;
        recData.uDataA[1].i = 0;
        recData.uDataA[2].i = 0;
        recData.uDataA[3].i = 1;
        bhkWorld::DoObjects(apRoot, recData);
    }
    return bres;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088CC80 XB1.2.1 0x82795008 PC1.2 0x006E50C0 PC1.1 0x006F7800 PC1.0 0x006F79B0 XB1.0 ?.
bool bhkWorld::AddObjects(NiAVObject* apObject, bool abRecurse, bool abNotify, UInt32 aiGroup, bool abForce)
{
    bool bResult = false;
    if (apObject && (abForce || BSXFlags::GetFlags(apObject, BSXFlags::HAVOK)))
    {
            bAdded = true;
        bhkWorld::ObjectRecData recData;
        recData.pWorld = this;
        recData.bRecurse = abRecurse;
        if (bhkWorld::bNoFixedObjects)
        {
            recData.eAction = bhkWorld::OA_FIXEDTOKEYFRAMED;
            if (bhkWorld::GetRecFunction(bhkWorld::OA_FIXEDTOKEYFRAMED))
                bhkWorld::DoObjectRec(apObject, recData, bhkWorld::GetRecFunction(bhkWorld::OA_FIXEDTOKEYFRAMED));
        }
        UInt32 uiFlag = abNotify != 0;
        if (!apObject->GetCollisionObject())
            uiFlag = 0;
        recData.eAction = bhkWorld::OA_ADD;
        recData.uDataA[0].i = uiFlag;
        recData.uDataA[1].i = aiGroup;
        recData.uDataA[2].i = 0;
        recData.uDataA[3].i = 1;
        if (bhkWorld::GetRecFunction(bhkWorld::OA_ADD))
            bhkWorld::DoObjectRec(apObject, recData, bhkWorld::GetRecFunction(bhkWorld::OA_ADD));
        bResult = true;
    }
    return bResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088B430 XB1.2.1 0x82793678 PC1.2 0x006E3830 PC1.1 0x006F6070 PC1.0 0x006F6220 XB1.0 ?.
bool bhkWorld::Remove(hkEntity* apEntity)
{
    bool bres = false;
    hkWorld* pWorld = (hkWorld*)GethkWorld();
    if (pWorld && apEntity)
    {
        if (iBatchRemove > 0)
        {
            bhkRigidBody* pbody = bhkRigidBody::Getbhk(apEntity);
            if (pbody && !pbody->QFlags(bhkRigidBody::BATCH_ADD_BODY | bhkRigidBody::BATCH_REMOVE_BODY))
            {
                pbody->SetFlags(bhkRigidBody::BATCH_REMOVE_BODY, true);
                if (iEntityRemoveBatchCount >= 3000)
                {
                    ProcessBatchRemovals(true);
                }
                ((hkWorldObject*)apEntity)->addReference();
                pEntityRemoveBatch[iEntityRemoveBatchCount] = (hkEntity*)apEntity;
                ++iEntityRemoveBatchCount;
                bres = true;
            }
            else
                return true;
        }
        else
        {
            bhkRigidBody* pbody = bhkRigidBody::Getbhk(apEntity);
            if (!pbody || pbody->QFlags(bhkRigidBody::BATCH_ADD_BODY | bhkRigidBody::BATCH_REMOVE_BODY))
                return true;
            bres = pWorld->removeEntity((hkEntity*)apEntity);
        }
    }
    return bres;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088B4E0 XB1.2.1 0x827937A8 PC1.2 0x006E38E0 PC1.1 0x006F6120 PC1.0 0x006F62D0 XB1.0 ?.
bool bhkWorld::Remove(hkPhantom* apPhantom)
{
    bool bres = false;
    hkWorld* pWorld = (hkWorld*)GethkWorld();
    if (pWorld && apPhantom)
    {
        if (iBatchRemove > 0)
        {
            bhkPhantom* pphantom = bhkPhantom::Getbhk(apPhantom);
            if (pphantom && !pphantom->QPhantomFlags(bhkPhantom::BATCH_ADD_PHANTOM | bhkPhantom::BATCH_REMOVE_PHANTOM))
            {
                pphantom->SetPhantomFlags(bhkPhantom::BATCH_REMOVE_PHANTOM, true);
                if (iPhantomBatchCount >= 200)
                {
                    ProcessBatchRemovals(true);
                }
                apPhantom->addReference();
                pPhantomBatch[iPhantomBatchCount] = (hkPhantom*)apPhantom;
                ++iPhantomBatchCount;
            }
            else
                return true;
        }
        else
        {
            bhkPhantom* pphantom = bhkPhantom::Getbhk(apPhantom);
            if (!pphantom || pphantom->QPhantomFlags(bhkPhantom::BATCH_ADD_PHANTOM | bhkPhantom::BATCH_REMOVE_PHANTOM))
                return true;
            pWorld->removePhantom((hkPhantom*)apPhantom);
        }
        bres = true;
    }
    return bres;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088B580 XB1.2.1 0x827938C0 PC1.2 0x006E3980 PC1.1 0x006F61C0 PC1.0 0x006F6370 XB1.0 ?.
bool bhkWorld::Remove(hkAction* apAction)
{
    bool bres = false;
    hkWorld* pWorld = (hkWorld*)GethkWorld();
    if (pWorld && apAction)
    {
        if (iBatchRemove > 0)
        {
            if (iActionBatchCount >= 100)
                ProcessBatchRemovals(true);
            apAction->addReference();
            pActionBatch[iActionBatchCount] = (hkAction*)apAction;
            ++iActionBatchCount;
        }
        else
            pWorld->removeAction((hkAction*)apAction);
        bres = true;
    }
    return bres;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088B600 XB1.2.1 0x82793988 PC1.2 0x006E3A00 PC1.1 0x006F6250 PC1.0 0x006F6400 XB1.0 ?.
bool bhkWorld::Remove(hkConstraintInstance* apConstraint)
{
    bool bres = false;
    hkWorld* pWorld = (hkWorld*)GethkWorld();
    if (pWorld && apConstraint)
    {
        if (iBatchRemove > 0)
        {
            if (iConstraintInstanceBatchCount >= 200)
                ProcessBatchRemovals(true);
            apConstraint->addReference();
            pConstraintInstanceBatch[iConstraintInstanceBatchCount] = (hkConstraintInstance*)apConstraint;
            ++iConstraintInstanceBatchCount;
        }
        else
            pWorld->removeConstraint((hkConstraintInstance*)apConstraint);
        bres = true;
    }
    return bres;
}

// Posts world message 1 to the collision objects of a tree; returns whether it was forced.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088CD50 XB1.2.1 0x82795100 PC1.2 0x006E5190 PC1.1 0x006F78E0 PC1.0 0x006F7A90 XB1.0 ?.
bool bhkWorld::RemoveObjects(NiAVObject* apObject, bool abRecurse, bool abForce)
{
    bool bres = false;
    if (apObject)
    {
        if (abForce || BSXFlags::GetFlags(apObject, BSXFlags::HAVOK))
        {
            bhkWorld::ObjectRecData recData;
            recData.bRecurse = abRecurse;
            bres = abForce;
            recData.pWorld = 0;
            recData.eAction = bhkWorld::OA_REMOVE;
            if (bhkWorld::GetRecFunction(bhkWorld::OA_REMOVE))
                bhkWorld::DoObjectRec(apObject, recData, bhkWorld::GetRecFunction(bhkWorld::OA_REMOVE));
        }
    }
    return bres;
}

// Posts world message 2 to the collision objects of a tree.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088CDC0 XB1.2.1 0x82795188 PC1.2 0x006E5200 PC1.1 0x006F7950 PC1.0 0x006F7B00 XB1.0 ?.
bool bhkWorld::UpdatePosition(NiAVObject* apObject, bool abRecurse, bool abForce)
{
    bool bResult = false;
    if (apObject)
    {
        if (abForce || BSXFlags::GetFlags(apObject, BSXFlags::HAVOK))
        {
            bhkWorld::ObjectRecData recData;
            recData.bRecurse = abRecurse;
            bResult = true;
            recData.pWorld = 0;
            recData.eAction = bhkWorld::OA_NI2HK;
            if (bhkWorld::GetRecFunction(bhkWorld::OA_NI2HK))
                bhkWorld::DoObjectRec(apObject, recData, bhkWorld::GetRecFunction(bhkWorld::OA_NI2HK));
        }
    }
    return bResult;
}

// Posts world message 13 to the collision objects of a tree.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088CE30 XB1.2.1 0x82795208 PC1.2 0x006E5270 PC1.1 0x006F79C0 PC1.0 0x006F7B70 XB1.0 ?.
bool bhkWorld::AdjustForceAddCount(NiAVObject* apObject, bool abIncrement, bool abRecurse, bool abForce)
{
    bool bResult = false;
    if (apObject)
    {
        if (abForce || BSXFlags::GetFlags(apObject, BSXFlags::HAVOK))
        {
            bhkWorld::ObjectRecData recData;
            recData.bRecurse = abRecurse;
            bResult = true;
            recData.pWorld = 0;
            recData.eAction = bhkWorld::OA_FORCEADD;
            recData.uDataA[0].i = abIncrement != 0;
            if (bhkWorld::GetRecFunction(bhkWorld::OA_FORCEADD))
                bhkWorld::DoObjectRec(apObject, recData, bhkWorld::GetRecFunction(bhkWorld::OA_FORCEADD));
        }
    }
    return bResult;
}

// Posts world message 3 to the collision objects of a tree.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088CEB0 XB1.2.1 0x827952A8 PC1.2 0x006E52F0 PC1.1 0x006F7A40 PC1.0 0x006F7BF0 XB1.0 ?.
bool bhkWorld::Enable(NiAVObject* apObject, bool abEnable, bool abRecurse, bool abForce)
{
    bool bResult = false;
    if (apObject)
    {
        if (abForce || BSXFlags::GetFlags(apObject, BSXFlags::HAVOK))
        {
            bhkWorld::ObjectRecData recData;
            recData.bRecurse = abRecurse;
            bResult = true;
            recData.pWorld = 0;
            recData.eAction = bhkWorld::OA_ENABLE;
            recData.uDataA[0].i = abEnable;
            if (bhkWorld::GetRecFunction(bhkWorld::OA_ENABLE))
                bhkWorld::DoObjectRec(apObject, recData, bhkWorld::GetRecFunction(bhkWorld::OA_ENABLE));
        }
    }
    return bResult;
}

// Posts world message 12 to the collision objects of a tree.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088CF90 XB1.2.1 0x827953C8 PC1.2 0x006E53D0 PC1.1 0x006F7B20 PC1.0 0x006F7CD0 XB1.0 ?.
bool bhkWorld::Activate(NiAVObject* apObject, bool abActivate, bool abRecurse, bool abForce)
{
    bool bResult = false;
    if (apObject)
    {
        if (abForce || BSXFlags::GetFlags(apObject, BSXFlags::HAVOK))
        {
            bhkWorld::ObjectRecData recData;
            recData.bRecurse = abRecurse;
            bResult = true;
            recData.pWorld = 0;
            recData.eAction = bhkWorld::OA_ACTIVATE;
            recData.uDataA[0].i = abActivate;
            if (bhkWorld::GetRecFunction(bhkWorld::OA_ACTIVATE))
                bhkWorld::DoObjectRec(apObject, recData, bhkWorld::GetRecFunction(bhkWorld::OA_ACTIVATE));
        }
    }
    return bResult;
}

// Enables or disables the collision of a tree when it has Havok (or when forced).
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088D000 XB1.2.1 0x82795458 PC1.2 0x006E5440 PC1.1 0x006F7B90 PC1.0 0x006F7D40 XB1.0 ?.
bool bhkWorld::KillHavok(NiAVObject* apObject, bool abRecurse, bool abForce)
{
    bool bResult = false;
    if (apObject)
    {
        if (abForce || BSXFlags::GetFlags(apObject, BSXFlags::HAVOK))
        {
            bhkWorld::ObjectRecData recData;
            recData.bRecurse = abRecurse;
            bResult = true;
            recData.pWorld = 0;
            recData.eAction = bhkWorld::OA_KILLHAVOK;
            if (bhkWorld::pRecFunctionA[bhkWorld::OA_KILLHAVOK])
                bhkWorld::DoObjectRec(apObject, recData, bhkWorld::pRecFunctionA[bhkWorld::OA_KILLHAVOK]);
        }
    }
    return bResult;
}

// Posts world message 5 to the collision objects of a tree.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088D070 XB1.2.1 0x827954D8 PC1.2 0x006E54B0 PC1.1 0x006F7C00 PC1.0 0x006F7DB0 XB1.0 ?.
bool bhkWorld::SetMotion(NiAVObject* apObject, hkMotion::MotionType aeType, bool abRecurse, bool abForce)
{
    bool bResult = false;
    if (apObject)
    {
        if (abForce || BSXFlags::GetFlags(apObject, BSXFlags::HAVOK))
        {
            bhkWorld::ObjectRecData recData;
            recData.bRecurse = abRecurse;
            bResult = true;
            recData.pWorld = 0;
            recData.eAction = bhkWorld::OA_MOTION;
            recData.uDataA[0].i = aeType;
            if (bhkWorld::GetRecFunction(bhkWorld::OA_MOTION))
                bhkWorld::DoObjectRec(apObject, recData, bhkWorld::GetRecFunction(bhkWorld::OA_MOTION));
        }
    }
    return bResult;
}

// Sets the collision group of the collision objects of a tree.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088D0E0 XB1.2.1 0x82795560 PC1.2 0x006E5520 PC1.1 0x006F7C70 PC1.0 0x006F7E20 XB1.0 ?.
bool bhkWorld::SetGroup(NiAVObject* apObject, UInt32 aiGroup, bool abRecurse, bool abForce)
{
    bool bResult = false;
    if (apObject)
    {
        if (abForce || BSXFlags::GetFlags(apObject, BSXFlags::HAVOK))
        {
            bhkWorld::ObjectRecData recData;
            recData.bRecurse = abRecurse;
            bResult = true;
            recData.pWorld = 0;
            recData.eAction = bhkWorld::OA_GROUP;
            recData.uDataA[0].i = aiGroup;
            if (bhkWorld::GetRecFunction(bhkWorld::OA_GROUP))
                bhkWorld::DoObjectRec(apObject, recData, bhkWorld::GetRecFunction(bhkWorld::OA_GROUP));
        }
    }
    return bResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
hkWorld* bhkWorld::GethkWorld()
{
    return static_cast<hkWorld*>(phkObject);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088A660 XB1.2.1 0x827911F8 PC1.2 0x006E2AB0 PC1.1 0x006F5310 PC1.0 0x006F5500 XB1.0 ?.
void bhkWorld::UpdateListeners(float afDelta)
{
    if (GethkObject())
    {
        for (int I = 0; I < pEntityListenerA.getSize(); I++)
        {
            bhkEntityListener* pl = pEntityListenerA[I];
            if (pl && afDelta != 0.0f)
                pl->Update(afDelta);
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088BB60 XB1.2.1 0x827922D8 PC1.2 0x006E3F60 PC1.1 0x006F67C0 PC1.0 0x006F6970 XB1.0 ?.
void bhkWorld::SetDebugObjectColor(bhkWorldObject* apObject, UInt32 aiColor)
{
    bhkDebugGeometry kGeometry;
    kGeometry.m_uiColor = aiColor;
    hkWorldObject* pHk = apObject ? (hkWorldObject*)apObject->phkObject : 0;
    kGeometry.m_uiId = (UInt32)(uintptr_t)(pHk ? pHk->getCollidable() : 0);
    DebugColorA.pushBack(kGeometry);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0088A790 XB1.2.1 0x82791498 PC1.2 0x006E2BE0 PC1.1 0x006F5450 PC1.0 0x006F5640 XB1.0 ?.
void bhkWorld::UpdateDebugColor()
{
    if (!pDebugger)
    {
        DebugColorA.clear();
        return;
    }
    unsigned int I = DebugColorA.getSize();
    while (I--)
    {
        bhkDebugGeometry& kGeometry = DebugColorA[I];
        hkDebugDisplay::getInstance().setGeometryColor(kGeometry.m_uiColor, kGeometry.m_uiId, 0);
    }
    DebugColorA.clear();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088A7D0 XB1.2.1 0x82792368 PC1.2 0x006E2C20 PC1.1 0x006F5490 PC1.0 0x006F5680 XB1.0 ?.
void bhkWorld::DoObjectRec(NiAVObject* apObject, ObjectRecData& arData, POBJECTRECFUNC apFunc)
{
    if (apObject)
    {
        NiCollisionObject* pcol = bhkNiCollisionObject::GetbhkNiCollisionObject(apObject);
        if (arData.eAction == OA_ADD)
        {
            apObject->SetSelectiveUpdate(true);
            apObject->SetSelectiveUpdateTransforms(true);
            apObject->SetSelectiveUpdateRigid(false);
        }
        if (pcol)
            apFunc((bhkNiCollisionObject*)pcol, arData);
        if (arData.bRecurse)
        {
            NiNode* pnode = apObject->IsNode();
            if (pnode)
            {
                for (UInt32 I = 0; I < pnode->GetArrayCount(); ++I)
                    bhkWorld::DoObjectRec(pnode->GetAt(I), arData, apFunc);
            }
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00889D60 XB1.2.1 0x827915A8 PC1.2 0x006E2190 PC1.1 0x006F4A90 PC1.0 0x006F4C70 XB1.0 ?.
bool bhkWorld::SaveSnapshot(const char* apFileName)
{
    hkOstream outfile(apFileName);
    hkBool bres = hkHavokSnapshot::save((const hkWorld*)GetahkWorld(), outfile.getStreamWriter(), false, 0);
    return bres.m_bool != 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0088BC20 XB1.2.1 0x827943A0 PC1.2 0x006E4020 PC1.1 0x006F6890 PC1.0 0x006F6A40 XB1.0 ?.
void bhkWorld::DeactivateAllIslands()
{
    hkWorld* pw = (hkWorld*)GethkWorld();
    if (!pw)
        return;
    GethkWorld();
    hkArray<hkSimulationIsland*> islands;
    islands = pw->getActiveSimulationIslands();
    for (int i = 0; i < islands.getSize(); i++)
        hkWorldOperationUtil::markIslandInactive(pw, islands[i]);
    GethkWorld();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088D1D0 XB1.2.1 0x82795720 PC1.2 0x006E5610 PC1.1 0x006F7D60 PC1.0 0x006F7F10 XB1.0 ?.
void bhkWorld::StopBatchingAdds(bool abAllowPartial)
{
    if (iBatchAdd > 0)
    {
        if (--iBatchAdd == 0)
        {
            ProcessBatchAdds(abAllowPartial);
        }
    }
    else if (iEntityBatchCount > 0 && !abAllowPartial)
    {
        AddBatchedEntities();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088BD60 XB1.2.1 ? PC1.2 0x006E4160 PC1.1 0x006F69C0 PC1.0 0x006F6B70 XB1.0 ?.
void bhkWorld::StopBatchingRemovals(bool abAllowPartial)
{
    if (iBatchRemove > 0)
    {
        if (--iBatchRemove == 0)
        {
            ProcessBatchRemovals(abAllowPartial);
        }
    }
    else if (iEntityRemoveBatchCount > 0 && !abAllowPartial)
    {
        RemoveBatchedEntities();
    }
}

// Game units to Havok units.
// GLOBAL PC1.2.1 0x00A39088 XB1.2.1 0x820BD604 PC1.2 0x00A39110 PC1.1 0x00A05934 PC1.0 0x009F4C34 XB1.0 ?. Name src: EXE
#if OBLIVION_VERSION < OBLIVION_1_2_0214
static const float hkFactor = 0.142876729f;
#else
extern const double hkFactor;
#endif

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088D260 XB1.2.1 0x82794AA0 PC1.2 0x006E56A0 PC1.1 0x006F7DE0 PC1.0 0x006F7F90 XB1.0 ?.
void bhkWorld::SetOrigin(NiPoint3& arOrigin)
{
    hkVector4 hkno;
    hkno(0) = arOrigin.x * hkFactor;
    hkno(1) = arOrigin.y * hkFactor;
    hkno(2) = arOrigin.z * hkFactor;
    SethkOrigin(hkno);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00889CB0 XB1.2.1 ? PC1.2 0x006E20E0 PC1.1 0x006F49E0 PC1.0 0x006F4BC0 XB1.0 ?.
NiAVObject* bhkPickData::GetNiAVObject()
{
    if (m_rootCollidable)
        return bhkUtilFunctions::GetNiAVObject(m_rootCollidable);
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00889CD0 XB1.2.1 ? PC1.2 0x006E2100 PC1.1 0x006F4A00 PC1.0 0x006F4BE0 XB1.0 ?.
hkRigidBody* bhkPickData::GethkRigidBody()
{
    const hkCollidable* pCollidable = m_rootCollidable;
    if (pCollidable && pCollidable->getType() == hkWorldObject::BROAD_PHASE_ENTITY)
        return (hkRigidBody*)pCollidable->getOwner();
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F90C0 XB1.2.1 ? PC1.2 0x004F9150 PC1.1 0x004EED50 PC1.0 0x004EF210 XB1.0 ?.
void bhkPickData::SetTo(const NiPoint3& arTo)
{
    const float dScale = 0.1428767293691635f;
    hkVector4 hkv;
    hkv(0) = arTo.x * dScale;
    hkv(1) = arTo.y * dScale;
    hkv(2) = arTo.z * dScale;
    hkLength = hkVector4::getZero();
    m_to = hkv;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x005EA270 XB1.2.1 ? PC1.2 0x005EA0C0 PC1.1 0x005D5F20 PC1.0 0x005D6070 XB1.0 ?.
void bhkPickData::CalcHitPoint(NiPoint3& arPoint)
{
    hkVector4 hkv;
    hkv.setInterpolate4(m_from, m_to, m_hitFraction);
    HK2NI(&arPoint, &hkv);
}

// Name src: EXE.
// FUNCTION PC1.2.1 F0x00889450 XB1.2.1 ? PC1.2 0x006E2920 PC1.1 F0x006F41D0 PC1.0 F0x006F43F0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00889600 XB1.2.1 0x82790D10 PC1.2 0x006E1AA0 PC1.1 0x006F4380 PC1.0 0x006F45C0 XB1.0 ?.
void* bhkMemory::alignedAllocate(int aiAlign, int aiSize, HK_MEMORY_CLASS aeClass)
{
    UInt8 aucAlign = (UInt8)aiAlign;
    UInt8* pBlock = (UInt8*)g_formHeap.AllocateMemory(aucAlign + aiSize, 1);
    UInt8 ucPad = aucAlign - ((aucAlign - 1) & (uintptr_t)pBlock);
    pBlock += ucPad;
    pBlock[-1] = ucPad;
    return pBlock;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00889630 XB1.2.1 ? PC1.2 0x006E1A80 PC1.1 0x006F43B0 PC1.0 0x006F45F0 XB1.0 ?.
void bhkMemory::alignedDeallocate(void* apData)
{
    ourMemalignFree(apData);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00889650 XB1.2.1 ? PC1.2 0x006E1A50 PC1.1 0x006F43D0 PC1.0 0x006F4590 XB1.0 ?.
void* bhkMemory::allocateChunk(int aiSizeAndFlags, HK_MEMORY_CLASS aeClass)
{
    UInt8* pBlock = (UInt8*)g_formHeap.AllocateMemory(aiSizeAndFlags + 16, 1);
    UInt8 ucPad = 16 - ((uintptr_t)pBlock & 0xF);
    pBlock += ucPad;
    pBlock[-1] = ucPad;
    return pBlock;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x00889680 XB1.2.1 ? PC1.2 0x006E1AD0 PC1.1 0x006F4400 PC1.0 0x006F4610 XB1.0 ?.
void bhkMemory::deallocateChunk(void* apData, int aiBytes, HK_MEMORY_CLASS aeClass)
{
    if (apData)
        g_formHeap.FreeIfNotNull((UInt8*)apData - ((UInt8*)apData)[-1]);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00889650 XB1.2.1 ? PC1.2 F0x006E1A50 PC1.1 F0x006F43D0 PC1.0 F0x006F4590 XB1.0 ?.
void* bhkMemory::allocate(int aiBytes, HK_MEMORY_CLASS aeClass)
{
    return bhkMemory::allocateChunk(aiBytes, aeClass);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00889630 XB1.2.1 ? PC1.2 F0x006E1A80 PC1.1 F0x006F43B0 PC1.0 F0x006F45F0 XB1.0 ?.
void bhkMemory::deallocate(void* apData)
{
    bhkMemory::alignedDeallocate(apData);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void bhkMemory::printStatistics(hkOstream* apStream)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void bhkMemory::getStatSynopsis(hkMemoryStatistics* apStats)
{
}

__declspec(align(16)) UInt8 bhkWorld::pStack[0x60000]; // 0xB47900 (.bss; Havok's static stack/pool block)
// GLOBAL PC1.2.1 0x00B2EB04 XB1.2.1 ? PC1.2 0x00B2491C PC1.1 0x00AE6464 PC1.0 0x00AD0E54 XB1.0 ?. Name src: inferred
extern void* (*g_pfHavokAlloc)(int, int); // 0xB2EB04
// GLOBAL PC1.2.1 0x00B2EB08 XB1.2.1 ? PC1.2 0x00B24920 PC1.1 0x00AE6468 PC1.0 0x00AD0E58 XB1.0 ?. Name src: inferred
extern void (*g_pfHavokFree)(void*); // 0xB2EB08

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0088BBB0 XB1.2.1 ? PC1.2 0x006E3FB0 PC1.1 0x006F6820 PC1.0 0x006F69D0 XB1.0 ?.
void bhkWorld::DoObjects(NiAVObject* apObject, ObjectRecData& arData)
{
    POBJECTRECFUNC pfunc = pRecFunctionA[arData.eAction];
    if (pfunc)
        DoObjectRec(apObject, arData, pfunc);
}

// Array of eight-byte elements that frees its storage.
// Type location src: inferred.
struct bhkArray8
{
    void* m_pData;  // Name src: inferred
    int m_iSize;  // Name src: inferred
    unsigned m_uiCapacityAndFlags;  // Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x0088AE60 XB1.2.1 ? PC1.2 F0x00534080 PC1.1 F0x006F5AE0 PC1.0 F0x005291E0 XB1.0 ?.
    void Release();
};

// Name src: inferred.
// FUNCTION PC1.2.1 F0x0088AE60 XB1.2.1 ? PC1.2 F0x00534080 PC1.1 F0x006F5AE0 PC1.0 F0x005291E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0088AE60 XB1.2.1 ? PC1.2 0x00534080 PC1.1 0x006F5AE0 PC1.0 0x005291E0 XB1.0 ?.
void bhkArray8::Release()
{
    if (!(m_uiCapacityAndFlags & 0x80000000))
        hkThreadMemory::getInstance().deallocateChunk(m_pData, (m_uiCapacityAndFlags & 0x3FFFFFFF) * 8, HK_MEMORY_CLASS_ARRAY);
}

// Moves the rigid body of a collision object by the offset of the record, scaled by the object's blend weight (+0x18) when it
// is a blend collision object; a blend weight of 0 skips the move, a weight of at least 1 applies it unscaled and tiny scaled
// offsets are dropped.
// FUNCTION PC1.2.1 F0x00536DD0 XB1.2.1 ? PC1.2 F0x006E41B0 PC1.1 F0x007A2680 PC1.0 F0x007058B0 XB1.0 ?.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0088AC20 XB1.2.1 0x82792940 PC1.2 0x006E3070 PC1.1 0x006F58B0 PC1.0 0x006F5AA0 XB1.0 ?.
void bhkWorld::ShiftPosition(bhkNiCollisionObject* apCollision, ObjectRecData& arData)
{
    bhkBlendCollisionObject* pbc = !apCollision ? 0 : (NiIsKindOf(bhkBlendCollisionObject, apCollision) ? (bhkBlendCollisionObject*)apCollision : 0);
    bhkWorldObject* pwo = apCollision->GetWorldObject();
    bhkRigidBody* prb = pwo ? (NiIsKindOf(bhkRigidBody, pwo) ? (bhkRigidBody*)pwo : 0) : 0;
    if (!prb)
        return;
    if (!arData.uDataA[0].p)
        return;
    hkVector4 hkoffset = *(const hkVector4*)arData.uDataA[0].p;
    if (pbc && pbc->QHeirGain() < 1.0f)
    {
        if (pbc->QHeirGain() == 0.0f)
            return;
        hkVector4 kZero = hkVector4Zero;
        float fScale = pbc->QVelGain();
        hkoffset.mul4(fScale);
        hkVector4 kDiff;
        kDiff.setSub4(hkoffset, kZero);
        kDiff.setAbs4(kDiff);
        hkVector4 kEps;
        kEps.setAll(0.001f);
        if (!(kEps.compareLessThan4(kDiff) & 7))
            return;
    }
    {
        hkVector4 curPos;
        prb->GetPosition(curPos);
        curPos.setAdd4(curPos, hkoffset);
        prb->SetPosition(curPos);
    }
}

// Brings up the Havok base system and registers the BSHavok stream loaders.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0088B070 XB1.2.1 0x827931C0 PC1.2 0x006E3470 PC1.1 0x006F5CC0 PC1.0 0x006F5E70 XB1.0 ?.
void bhkWorld::InitSystem()
{
    hkBool bInitialize = !hkBaseSystemIsInitialized.m_bool;
    if (bInitialize)
    {
        g_pfHavokAlloc = (void* (*)(int, int))bhkWorld::AlignedNew;
        g_pfHavokFree = AlignedDelete;
        bhkMemory* pMemory = new bhkMemory;
        hkBaseSystem::init(pMemory, HK_NULL, (void (HK_CALL*)(const char*, void*))printf, HK_NULL);
        pMemory->removeReference();
        UInt8* pBuffer = pStack;
        int iSize = 0x60000;
        int iMisalign = (uintptr_t)pBuffer & 0xF;
        if (iMisalign)
        {
            int iShift = 0x10 - iMisalign;
            pBuffer += iShift;
            iSize -= iShift;
        }
        hkThreadMemory::getInstance().setStackArea(pBuffer, iSize);
        bhkCollisionFilter::InitFlags();
        bhkWorld::pFilter = new bhkCollisionFilter;
        NiStream::RegisterLoader("bhkBoxShape", bhkBoxShape::CreateObject);
        NiStream::RegisterLoader("bhkConvexSweepShape", bhkConvexSweepShape::CreateObject);
        NiStream::RegisterLoader("bhkConvexTransformShape", bhkConvexTransformShape::CreateObject);
        NiStream::RegisterLoader("bhkConvexVerticesShape", bhkConvexVerticesShape::CreateObject);
        NiStream::RegisterLoader("bhkCylinderShape", bhkCylinderShape::CreateObject);
        NiStream::RegisterLoader("bhkMultiSphereShape", bhkMultiSphereShape::CreateObject);
        NiStream::RegisterLoader("bhkMeshShape", bhkNiTriStripsShape::CreateObject);
        NiStream::RegisterLoader("bhkNiTriStripsShape", bhkNiTriStripsShape::CreateObject);
        NiStream::RegisterLoader("bhkPackedNiTriStripsShape", bhkPackedNiTriStripsShape::CreateObject);
        NiStream::RegisterLoader("hkPackedNiTriStripsData", hkPackedNiTriStripsData::CreateObject);
        NiStream::RegisterLoader("bhkPlaneShape", bhkPlaneShape::CreateObject);
        NiStream::RegisterLoader("bhkSphereShape", bhkSphereShape::CreateObject);
        NiStream::RegisterLoader("bhkTriangleShape", bhkTriangleShape::CreateObject);
        NiStream::RegisterLoader("bhkMoppBvTreeShape", bhkMoppBvTreeShape::CreateObject);
        NiStream::RegisterLoader("bhkTransformShape", bhkTransformShape::CreateObject);
        NiStream::RegisterLoader("bhkCapsuleShape", bhkCapsuleShape::CreateObject);
        NiStream::RegisterLoader("bhkListShape", bhkListShape::CreateObject);
        NiStream::RegisterLoader("bhkBallAndSocketConstraint", bhkBallAndSocketConstraint::CreateObject);
        NiStream::RegisterLoader("bhkHingeConstraint", bhkHingeConstraint::CreateObject);
        NiStream::RegisterLoader("bhkFixedConstraint", bhkFixedConstraint::CreateObject);
        NiStream::RegisterLoader("bhkLimitedHingeConstraint", bhkLimitedHingeConstraint::CreateObject);
        NiStream::RegisterLoader("bhkPrismaticConstraint", bhkPrismaticConstraint::CreateObject);
        NiStream::RegisterLoader("bhkRagdollConstraint", bhkRagdollConstraint::CreateObject);
        NiStream::RegisterLoader("bhkStiffSpringConstraint", bhkStiffSpringConstraint::CreateObject);
        NiStream::RegisterLoader("bhkWheelConstraint", bhkWheelConstraint::CreateObject);
        NiStream::RegisterLoader("bhkBreakableConstraint", bhkBreakableConstraint::CreateObject);
        NiStream::RegisterLoader("bhkMalleableConstraint", bhkMalleableConstraint::CreateObject);
        NiStream::RegisterLoader("bhkMouseSpringAction", bhkMouseSpringAction::CreateObject);
        NiStream::RegisterLoader("bhkMotorAction", bhkMotorAction::CreateObject);
        NiStream::RegisterLoader("bhkDashpotAction", bhkDashpotAction::CreateObject);
        NiStream::RegisterLoader("bhkAngularDashpotAction", bhkAngularDashpotAction::CreateObject);
        NiStream::RegisterLoader("bhkSpringAction", bhkSpringAction::CreateObject);
        NiStream::RegisterLoader("bhkAabbPhantom", bhkAabbPhantom::CreateObject);
        NiStream::RegisterLoader("bhkCollisionObject", bhkCollisionObject::CreateObject);
        NiStream::RegisterLoader("bhkPCollisionObject", bhkPCollisionObject::CreateObject);
        NiStream::RegisterLoader("bhkSPCollisionObject", bhkSPCollisionObject::CreateObject);
        NiStream::RegisterLoader("bhkBlendCollisionObject", bhkBlendCollisionObject::CreateObject);
        NiStream::RegisterLoader("bhkBlendController", bhkBlendController::CreateObject);
        NiStream::RegisterLoader("bhkRigidBody", bhkRigidBody::CreateObject);
        NiStream::RegisterLoader("bhkRigidBodyT", bhkRigidBodyT::CreateObject);
        NiStream::RegisterLoader("bhkSimpleShapePhantom", bhkSimpleShapePhantom::CreateObject);
        NiStream::RegisterLoader("bhkCachingShapePhantom", bhkCachingShapePhantom::CreateObject);
        NiStream::RegisterLoader("bhkExtraData", (NiStream::CreateFunction)bhkExtraData::CreateObject);
    }
}

// Allocates 16 byte aligned memory with the pad stored in the byte before the block.
// Name src: inferred.
// FUNCTION PC1.2.1 0x008896A0 XB1.2.1 0x82790D88 PC1.2 0x006E1AF0 PC1.1 0x006F4420 PC1.0 0x006F4560 XB1.0 ?.
void* AllocateAligned16(size_t auiSize)
{
    char* pRaw = (char*)g_formHeap.AllocateMemory(auiSize + 0x10, 1);
    UInt8 ucPad = 0x10 - ((UInt8)(uintptr_t)pRaw & 0xF);
    pRaw += ucPad;
    pRaw[-1] = ucPad;
    return pRaw;
}

// Sets bit 0x40 of the 16 bit flags at +0xC.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00889CF0 XB1.2.1 ? PC1.2 0x006E2120 PC1.1 0x006F4A20 PC1.0 0x006F4C00 XB1.0 ?.
void bhkWorld::NI2HKObject(bhkNiCollisionObject* apCollision, ObjectRecData& arData)
{
    apCollision->m_uFlags |= bhkNiCollisionObject::RESET_POS;
}

// Frees a Havok object block whose size is the 16 bit field at +4 (exception cleanup of the shape/action creators).
// Name src: inferred.
// FUNCTION PC1.2.1 0x008896D0 XB1.2.1 ? PC1.2 0x006E19A0 PC1.1 0x006F4450 PC1.0 0x006F4630 XB1.0 ?.
void DeleteHavokVisualDebuggerObject(void* apObject)
{
    hkMemory::getInstance().deallocateChunk(apObject, static_cast<hkReferencedObject*>(apObject)->m_memSizeAndFlags, (HK_MEMORY_CLASS)0x32);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00889D00 XB1.2.1 ? PC1.2 0x006E2130 PC1.1 0x006F4A30 PC1.0 0x006F4C10 XB1.0 ?.
void bhkWorld::EnableObject(bhkNiCollisionObject* apCollision, ObjectRecData& arData)
{
    if (arData.uDataA[0].i)
        apCollision->m_uFlags |= bhkNiCollisionObject::ACTIVE_POS;
    else
        apCollision->m_uFlags &= 0xFFFE;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00889D20 XB1.2.1 0x82790B60 PC1.2 0x006E2150 PC1.1 0x006F4A50 PC1.0 0x006F4C30 XB1.0 ?.
void bhkWorld::SetMotionOnObject(bhkNiCollisionObject* apCollision, ObjectRecData& arData)
{
    apCollision->SetMotionType((hkMotion::MotionType)arData.uDataA[0].i, 0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00889D40 XB1.2.1 0x82790B78 PC1.2 0x006E2170 PC1.1 0x006F4A70 PC1.0 0x006F4C50 XB1.0 ?.
void bhkWorld::DebugDisplayObject(bhkNiCollisionObject* apCollision, ObjectRecData& arData)
{
    apCollision->SetDebugDisplay(arData.uDataA[0].i != 0);
}

// GLOBAL PC1.2.1 0x00B2E2EC XB1.2.1 ? PC1.2 0x00B24104 PC1.1 0x009FC56C PC1.0 0x009EB4E0 XB1.0 ?. Name src: OR PDB
float bhkWorld::fChaseDelta = 0.032f;

// GLOBAL PC1.2.1 0x00B2E2F0 XB1.2.1 ? PC1.2 0x00B24108 PC1.1 0x00AE4DA4 PC1.0 0x00ACF794 XB1.0 ?. Name src: OR PDB
float bhkWorld::fChaseDeltaMultPerFrame = 0.05f;

// GLOBAL PC1.2.1 0x00BA7909 XB1.2.1 0x82AEBE09 PC1.2 0x00B9C309 PC1.1 0x00B61D1C PC1.0 0x00B4809C XB1.0 ?. Name src: OR PDB
bool bhkWorld::bAddBipedWhenKeyframed;

// GLOBAL PC1.2.1 0x00BA7918 XB1.2.1 ? PC1.2 0x00B9C318 PC1.1 0x00B61D18 PC1.0 0x00B48098 XB1.0 ?. Name src: OR PDB
UInt32 bhkWorld::iUpdateType;

// Splits the frame time (plus the remainder of the last frame) into physics steps: mode 0 uses fixed steps, mode 10 one
// smoothed step, otherwise equal steps of at most the fixed length; at most 2 (flag) or 3 steps are taken per frame.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00889810 XB1.2.1 ? PC1.2 0x006E1C40 PC1.1 0x006F4580 PC1.0 0x006F4760 XB1.0 ?.
void bhkWorld::SetDeltaTime(float afDeltaTime, bool abQuickSimulate)
{
    bhkWorld::fBSDeltaTime = afDeltaTime;
    bhkWorld::fDeltaTime = afDeltaTime + bhkWorld::fTimeRemainder;
    if (bhkWorld::fDeltaTime > 166.66667f)
        bhkWorld::fDeltaTime = 166.66667f;
    if (bhkWorld::fDeltaTime <= 0.0f)
    {
        bhkWorld::iSteps = 0;
        bhkWorld::fStepTime = 0.0f;
        return;
    }
    unsigned int imaxSteps = abQuickSimulate ? 2 : 3;
#ifdef VIBLIVION
    if (bhkWorld::bFixedStepInterp)
    {
        // Whole steps only (mode 0's odd-sized half steps made bodies stutter at high fps). Up to 4 catch-up steps
        // hold real time down to 15 fps at 1/60; the rest is dropped.
        const float fstep = bhkWorld::fMaxStepTime;
        unsigned int isteps = (unsigned int)(bhkWorld::fDeltaTime / fstep);
        if (isteps > 4)
            isteps = 4;
        float fremainder = bhkWorld::fDeltaTime - isteps * fstep;
        if (fremainder > fstep)
            fremainder = fstep;
        else if (fremainder < 0.0f)
            fremainder = 0.0f;
        bhkWorld::iSteps = isteps;
        bhkWorld::fStepTime = fstep;
        bhkWorld::fDeltaTime = isteps * fstep;
        bhkWorld::fTimeRemainder = fremainder;
        bhkWorld::fInterpAlpha = fremainder / fstep;
        return;
    }
#endif
    switch (bhkWorld::iUpdateType)
    {
    case 0:
    {
            bhkWorld::fStepTime = bhkWorld::fMaxStepTime;
            unsigned int uiCount = (unsigned int)(bhkWorld::fDeltaTime / bhkWorld::fMaxStepTime);
            bhkWorld::iSteps = uiCount;
            if (bhkWorld::iSteps > imaxSteps)
                bhkWorld::iSteps = imaxSteps;
            uiCount = bhkWorld::iSteps;
            if (uiCount)
            {
                bhkWorld::fTimeRemainder = bhkWorld::fDeltaTime - uiCount * bhkWorld::fMaxStepTime;
                bhkWorld::fDeltaTime = bhkWorld::fDeltaTime - bhkWorld::fTimeRemainder;
                if (!(bhkWorld::fTimeRemainder < bhkWorld::fMaxStepTime))
                    bhkWorld::fTimeRemainder = bhkWorld::fMaxStepTime;
                return;
            }
            if (bhkWorld::fMaxStepTime * 0.5f > bhkWorld::fDeltaTime)
            {
                bhkWorld::fTimeRemainder = bhkWorld::fDeltaTime;
                bhkWorld::fDeltaTime = 0.0f;
                bhkWorld::fStepTime = 0.0f;
                return;
            }
            bhkWorld::fStepTime = bhkWorld::fDeltaTime;
            bhkWorld::iSteps = 1;
            bhkWorld::fTimeRemainder = 0.0f;
            return;

    }
    case 10:
            bhkWorld::fChaseDelta = bhkWorld::fChaseDelta + (bhkWorld::fDeltaTime - bhkWorld::fChaseDelta) * bhkWorld::fChaseDeltaMultPerFrame;
            bhkWorld::fStepTime = bhkWorld::fChaseDelta;
            bhkWorld::iSteps = 1;
            bhkWorld::fTimeRemainder = 0.0f;
            return;

    default:
    {
        if (bhkWorld::fDeltaTime < 0.008333334f)
        {
            bhkWorld::fTimeRemainder = bhkWorld::fDeltaTime;
            bhkWorld::iSteps = 0;
            bhkWorld::fDeltaTime = 0.0f;
            bhkWorld::fStepTime = 0.0f;
            return;
        }
        bhkWorld::fTimeRemainder = 0.0f;
        unsigned int uiCount = (unsigned int)(bhkWorld::fDeltaTime / bhkWorld::fMaxStepTime);
        bhkWorld::iSteps = uiCount;
        if (bhkWorld::iSteps > imaxSteps)
            bhkWorld::iSteps = imaxSteps;
        uiCount = bhkWorld::iSteps;
        if (uiCount)
            bhkWorld::fStepTime = bhkWorld::fDeltaTime / uiCount;
        else
        {
            bhkWorld::fStepTime = bhkWorld::fDeltaTime;
            bhkWorld::iSteps = 1;
        }
    }
    }
}

// Returns a chunk to the Havok thread memory using the size stored in the object header.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00889570 XB1.2.1 ? PC1.2 0x006E19F0 PC1.1 0x006F4320 PC1.0 0x006F4540 XB1.0 ?.
void DeleteHavokWorld(void* apObject)
{
    hkMemory::getInstance().deallocateChunk(apObject, static_cast<hkReferencedObject*>(apObject)->m_memSizeAndFlags, (HK_MEMORY_CLASS)0x2C);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
UInt32 bhkCollisionFilter::GetLayerGroup(COL_LAYER auiLayer)
{
    return iLayerGroupA[auiLayer];
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void bhkPhantom::ClearPhantomFlags(UInt32 auiFlags)
{
    cFlags &= ~auiFlags;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool bhkPhantom::QPhantomFlags(UInt32 auiFlags)
{
    return (cFlags & auiFlags) != 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void bhkPhantom::SetPhantomFlags(UInt8 aucFlags, bool abSet)
{
    if (abSet) cFlags |= aucFlags;
    else cFlags &= ~aucFlags;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
hkAllRayHitCollector* bhkPickData::GetAllCollector()
{
    return pAllCollector;
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x006F4310 PC1.0 0x006F4530 XB1.0 ?.
