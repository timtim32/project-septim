// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkWorld.h).
#ifndef BSHAVOK_BHKWORLD_H
#define BSHAVOK_BHKWORLD_H

#include "BSHavok/bhkSerializable.h"
#include "BSHavok/bhkConvert.h"
#include "BSShared/NiObjectGarbage.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkbase/htl/hkArray.h>
#include <hkdynamics/motion/hkMotion.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/world/hkWorld.h>
class hkMultithreadingUtil;
#include "Types.h"


#include "BSHavok/bhkConvert.h"
#include "BSHavok/bhkCollisionFilter.h"
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/castutil/hkWorldRayCastInput.h>
#include <hkcollide/castutil/hkWorldRayCastOutput.h>
#include <hkdynamics/world/hkWorldObject.h>
#include "Types.h"

class NiAVObject;
class hkRigidBody;
class hkClosestRayHitCollector;
class hkAllRayHitCollector;

// Havok record of a pick hit.
// Type location src: inferred.
struct hkPickHit
{
    UInt8 pad00[0x10];                  // 00. Name src: inferred
    SInt32 m_iOwnerOffset;              // 10, offset from this record to the owner object. Name src: inferred
    UInt8 pad14[4];                     // 14. Name src: inferred
    UInt8 m_ucType;                     // 18, 1 when the owner is a rigid body. Name src: inferred
    UInt8 pad19[3];                     // 19. Name src: inferred
    UInt32 m_uiFilterInfo;              // 1C, collision filter info, system group in the high word. Name src: inferred
};

// CLASS bhkPickData. Name src: OR PDB
class TESObjectREFR;
class TESForm;
// Type location src: OR PDB.
class bhkPickData : public hkWorldRayCastInput, public hkWorldRayCastOutput
{
	friend class Actor;
	friend class bhkWorld;
public:
    // FUNCTION PC1.2.1 0x004F5EA0 XB1.2.1 ? PC1.2 0x004F5F20 PC1.1 0x004E9DC0 PC1.0 0x004EA280 XB1.0 ?.
    bhkPickData()
    {
        pCache = 0;
        pCloseCollector = 0;
        pAllCollector = 0;
        hkLength = hkVector4::getZero();
    }

    // Scene graph object that was hit, or 0.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00889CB0 XB1.2.1 ? PC1.2 0x006E20E0 PC1.1 0x006F49E0 PC1.0 0x006F4BC0 XB1.0 ?.
    NiAVObject* GetNiAVObject();
    // Rigid body that was hit, or 0.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00889CD0 XB1.2.1 ? PC1.2 0x006E2100 PC1.1 0x006F4A00 PC1.0 0x006F4BE0 XB1.0 ?.
    hkRigidBody* GethkRigidBody();

    // Sets the ray end from a Gamebryo point (Havok units) and clears the ray length.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004F90C0 XB1.2.1 ? PC1.2 0x004F9150 PC1.1 0x004EED50 PC1.0 0x004EF210 XB1.0 ?.
    void SetTo(const class NiPoint3& arTo);
    // Name src: OR PDB
    void SetTo(const hkVector4&);
    // Point along the ray at the hit fraction.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x005EA270 XB1.2.1 ? PC1.2 0x005EA0C0 PC1.1 0x005D5F20 PC1.0 0x005D6070 XB1.0 ?.
    void CalcHitPoint(class NiPoint3& apOut);
    // Name src: OR PDB
    void CalcHitPoint(hkVector4&);
    // Name src: OR PDB
    // The phantom the ray hit, if the hit collidable belongs to one.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    class hkPhantom* GethkPhantom();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    CFilter GetFilter() { return CFilter(m_filterInfo); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const hkVector4& GethkFrom() { return m_from; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const hkVector4& GethkTo() { return m_to; }
    // Sets the ray start from a Gamebryo point (Havok units).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFrom(const class NiPoint3& arFrom) { ((bhkVector4*)&m_from)->NI2HKNS(arFrom); }
    // Name src: OR PDB
    void SetFrom(const hkVector4&);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLength(const hkVector4& arLength) { hkLength = arLength; }
    // Ray length from a Gamebryo vector (Havok units).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00663FF0 XB1.2.1 ? PC1.2 0x00663AA0 PC1.1 0x0064AF20 PC1.0 0x0064B1B0 XB1.0 ?.
    void SetLength(const class NiPoint3& arLength);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QLength();
protected:
    // Ray end from the ray length, when one is set.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0043F450 XB1.2.1 ? PC1.2 0x0043F6F0 PC1.1 0x0043A400 PC1.0 0x0043A420 XB1.0 ?.
    void CalcTo();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetClosestCollector(hkClosestRayHitCollector* apCollector)
    {
        pCloseCollector = apCollector;
        pAllCollector = 0;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAllCollector(hkAllRayHitCollector* apCollector)
    {
        pAllCollector = apCollector;
        pCloseCollector = 0;
    }

protected:
    hkVector4 hkLength;                 // 60. Name src: OR PDB
    char* pCache;                      // 70. Name src: OR PDB
    hkClosestRayHitCollector* pCloseCollector; // 74. Name src: OR PDB
    hkAllRayHitCollector* pAllCollector;      // 78. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const hkVector4& GethkLength() { return hkLength; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkAllRayHitCollector* GetAllCollector();
};

// The phantom the ray hit, if the hit collidable belongs to one.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline class hkPhantom* bhkPickData::GethkPhantom()
{
    const hkCollidable* pCollidable = m_rootCollidable;
    if (pCollidable && pCollidable->getType() == hkWorldObject::BROAD_PHASE_PHANTOM)
        return (class hkPhantom*)pCollidable->getOwner();
    return 0;
}


#include "BSHavok/bhkEntityListener.h"
#include "Types.h"

// Type location src: FNV PDB.
// CLASS bhkArrowTargetListener. Name src: OR PDB
class bhkArrowTargetListener : public bhkEntityListener
{
};


#include "BSHavok/bhkEntityListener.h"
#include <hkdynamics/Phantom/hkPhantomListener.h>
#include "Types.h"

#include "BSShared/BSMath.h"
#include <hkbase/baseobject/hkReferencedObject.h>
#include "Types.h"

// Small BSHavok-range functions whose owning classes are not recovered yet.

class hkCollidable;

// Name src: inferred.
// FUNCTION PC1.2.1 0x00889570 XB1.2.1 ? PC1.2 0x006E19F0 PC1.1 0x006F4320 PC1.0 0x006F4540 XB1.0 ?.
void DeleteHavokWorld(void* apObject);

// Type location src: FNV PDB.
// CLASS bhkTrapListener. Name src: OR PDB
class bhkTrapListener : public bhkEntityListener, public hkPhantomListener
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkTrapListener() {}
};

// Id and colour of a debug display geometry.
// Type location src: inferred.
struct bhkDebugGeometry
{
    UInt32 m_uiId;  // Name src: inferred
    UInt32 m_uiColor;  // Name src: inferred
};

class bhkCollisionFilter;

class bhkCollisionObject;
class bhkNiCollisionObject;
class NiCollisionObject;
class NiObject;
// CLASS bhkWorld. Name src: EXE
// Four-byte argument slot of a rec-function message. Name src: OR PDB
// Type location src: inferred.
union UDATA
{
    UInt32 i;  // Name src: OR PDB
    float f;  // Name src: OR PDB
    void* p;  // Name src: OR PDB
    struct
    {
        UInt16 top;  // Name src: OR PDB
        UInt16 bottom;  // Name src: OR PDB
    } s;
};

class hkWorld;
// Type location src: OR PDB.
class bhkWorld : public bhkSerializable
{
    friend class TESObjectREFR;
    friend class TESTrapListener;
    friend class Actor;
	friend void SettleWorld(bhkWorld* apWorld, hkWorld* apAfter);
	friend class ArrowProjectile;
	friend class GridCellArray;
	friend class MagicBallProjectile;
	friend class MagicBoltProjectile;
	friend class MagicFogProjectile;
	friend class Main;
	friend class MobileObject;
	friend class TES;
	friend class TESObjectCELL;
	friend class bhkBlendCollisionObject;
	friend class bhkBlendController;
	friend class bhkCharacterController;
	friend class bhkRigidBody;
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum OBJECTACTION
    {
        OA_ADD = 0,
        OA_REMOVE = 1,
        OA_NI2HK = 2,
        OA_ENABLE = 3,
        OA_KILLHAVOK = 4,
        OA_MOTION = 5,
        OA_DEBUGDISPLAY = 6,
        OA_GROUP = 7,
        OA_QACTIVE = 8,
        OA_CHANGELAYER = 9,
        OA_FIXEDTOKEYFRAMED = 10,
        OA_SHIFT = 11,
        OA_ACTIVATE = 12,
        OA_FORCEADD = 13,
        OA_ENABLECOLLISION = 14,
        OA_TOTAL = 15,
    };
    // Data handed to every rec function of a tree walk. Name src: OR PDB
    // Type location src: inferred.
    struct ObjectRecData
    {
        bhkWorld* pWorld;           // 00. Name src: OR PDB
        bool bRecurse;              // 04. Name src: OR PDB
        OBJECTACTION eAction;       // 08. Name src: OR PDB
        UDATA uDataA[4];            // 0C. Name src: OR PDB
    };
    // Name src: OR PDB
    typedef void (*POBJECTRECFUNC)(bhkNiCollisionObject*, ObjectRecData&);
    // Per-collision-object callbacks of the rec-function table (pRecFunctionA), by message type.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088A870 XB1.2.1 0x82792468 PC1.2 0x006E2CC0 PC1.1 0x006F5530 PC1.0 0x006F5720 XB1.0 ?.
    static void AddObject(bhkNiCollisionObject* apCollision, ObjectRecData& arData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088A970 XB1.2.1 0x82792628 PC1.2 0x006E2DC0 PC1.1 0x006F5620 PC1.0 0x006F5810 XB1.0 ?.
    static void RemoveObject(bhkNiCollisionObject* apCollision, ObjectRecData& arData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00889CF0 XB1.2.1 ? PC1.2 0x006E2120 PC1.1 0x006F4A20 PC1.0 0x006F4C00 XB1.0 ?.
    static void NI2HKObject(bhkNiCollisionObject* apCollision, ObjectRecData& arData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00889D00 XB1.2.1 ? PC1.2 0x006E2130 PC1.1 0x006F4A30 PC1.0 0x006F4C10 XB1.0 ?.
    static void EnableObject(bhkNiCollisionObject* apCollision, ObjectRecData& arData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088A9F0 XB1.2.1 0x827926E8 PC1.2 0x006E2E40 PC1.1 0x006F56A0 PC1.0 0x006F5890 XB1.0 ?.
    static void KillHavokOnObject(bhkNiCollisionObject* apCollision, ObjectRecData& arData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00889D20 XB1.2.1 0x82790B60 PC1.2 0x006E2150 PC1.1 0x006F4A50 PC1.0 0x006F4C30 XB1.0 ?.
    static void SetMotionOnObject(bhkNiCollisionObject* apCollision, ObjectRecData& arData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00889D40 XB1.2.1 0x82790B78 PC1.2 0x006E2170 PC1.1 0x006F4A70 PC1.0 0x006F4C50 XB1.0 ?.
    static void DebugDisplayObject(bhkNiCollisionObject* apCollision, ObjectRecData& arData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088AA60 XB1.2.1 ? PC1.2 0x006E2EB0 PC1.1 0x006F5710 PC1.0 0x006F5900 XB1.0 ?.
    static void GroupObject(bhkNiCollisionObject* apCollision, ObjectRecData& arData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088AA80 XB1.2.1 0x82792730 PC1.2 0x006E2ED0 PC1.1 0x006F5730 PC1.0 0x006F5920 XB1.0 ?.
    static void QActiveObject(bhkNiCollisionObject* apCollision, ObjectRecData& arData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088AAF0 XB1.2.1 0x827927B0 PC1.2 0x006E2F40 PC1.1 0x006F5790 PC1.0 0x006F5980 XB1.0 ?.
    static void ChangeLayerObject(bhkNiCollisionObject* apCollision, ObjectRecData& arData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088ABB0 XB1.2.1 0x827928B0 PC1.2 0x006E3000 PC1.1 0x006F5850 PC1.0 0x006F5A40 XB1.0 ?.
    static void FixedToKeyframedObject(bhkNiCollisionObject* apCollision, ObjectRecData& arData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088AC20 XB1.2.1 0x82792940 PC1.2 0x006E3070 PC1.1 0x006F58B0 PC1.0 0x006F5AA0 XB1.0 ?.
    static void ShiftPosition(bhkNiCollisionObject* apCollision, ObjectRecData& arData);
    // Name src: OR PDB
    static bool ShiftPosition(NiAVObject*, NiPoint3&, bool, bool);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088A9B0 XB1.2.1 0x82792670 PC1.2 0x006E2E00 PC1.1 0x006F5660 PC1.0 0x006F5850 XB1.0 ?.
    static void ActivateObject(bhkNiCollisionObject* apCollision, ObjectRecData& arData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088AB60 XB1.2.1 0x82792840 PC1.2 0x006E2FB0 PC1.1 0x006F5800 PC1.0 0x006F59F0 XB1.0 ?.
    static void AdjustForceAddCount(bhkNiCollisionObject* apCollision, ObjectRecData& arData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088A990 XB1.2.1 0x82792648 PC1.2 0x006E2DE0 PC1.1 0x006F5640 PC1.0 0x006F5830 XB1.0 ?.
    static void DoEnableCollision(bhkNiCollisionObject* apCollision, ObjectRecData& arData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088CE30 XB1.2.1 0x82795208 PC1.2 0x006E5270 PC1.1 0x006F79C0 PC1.0 0x006F7B70 XB1.0 ?.
    static bool AdjustForceAddCount(NiAVObject* apNode, bool abIncrement, bool abRecurse, bool abForce);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088D000 XB1.2.1 0x82795458 PC1.2 0x006E5440 PC1.1 0x006F7B90 PC1.0 0x006F7D40 XB1.0 ?.
    static bool KillHavok(NiAVObject* apObject, bool abEnable, bool abForce);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088CEB0 XB1.2.1 0x827952A8 PC1.2 0x006E52F0 PC1.1 0x006F7A40 PC1.0 0x006F7BF0 XB1.0 ?.
    static bool Enable(NiAVObject* apObject, bool abEnable, bool abRecurse, bool abForce);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088CF90 XB1.2.1 0x827953C8 PC1.2 0x006E53D0 PC1.1 0x006F7B20 PC1.0 0x006F7CD0 XB1.0 ?.
    static bool Activate(NiAVObject* apObject, bool abActivate, bool abRecurse, bool abForce);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088D070 XB1.2.1 0x827954D8 PC1.2 0x006E54B0 PC1.1 0x006F7C00 PC1.0 0x006F7DB0 XB1.0 ?.
    static bool SetMotion(NiAVObject* apObject, hkMotion::MotionType aeType, bool abRecurse, bool abForce);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0088B070 XB1.2.1 0x827931C0 PC1.2 0x006E3470 PC1.1 0x006F5CC0 PC1.0 0x006F5E70 XB1.0 ?.
    static void InitSystem();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008897A0 XB1.2.1 0x82790F40 PC1.2 0x006E1BD0 PC1.1 0x006F4520 PC1.0 0x006F4700 XB1.0 ?.
    static void QuitSystem();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088CD50 XB1.2.1 0x82795100 PC1.2 0x006E5190 PC1.1 0x006F78E0 PC1.0 0x006F7A90 XB1.0 ?.
    static bool RemoveObjects(NiAVObject* apObject, bool abRecurse, bool abForce);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00889810 XB1.2.1 ? PC1.2 0x006E1C40 PC1.1 0x006F4580 PC1.0 0x006F4760 XB1.0 ?.
    static void SetDeltaTime(float afDelta, bool abFlag);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088D0E0 XB1.2.1 0x82795560 PC1.2 0x006E5520 PC1.1 0x006F7C70 PC1.0 0x006F7E20 XB1.0 ?.
    static bool SetGroup(NiAVObject* apNode, UInt32 aArg, bool abEnable, bool abForce);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088CDC0 XB1.2.1 0x82795188 PC1.2 0x006E5200 PC1.1 0x006F7950 PC1.0 0x006F7B00 XB1.0 ?.
    static bool UpdatePosition(NiAVObject* apObject, bool abEnable, bool auiForce);
protected:
    // GLOBAL PC1.2.1 0x00B2E300 XB1.2.1 ? PC1.2 0x00B24118 PC1.1 0x00AE4DB4 PC1.0 0x00ACF7A4 XB1.0 ?. Name src: OR PDB
    static POBJECTRECFUNC pRecFunctionA[OA_TOTAL];
public:
    // GLOBAL PC1.2.1 0x00BA7908 XB1.2.1 ? PC1.2 0x00B9C308 PC1.1 0x00B61D08 PC1.0 0x00B48088 XB1.0 ?. Name src: OR PDB
    static bool bNoFixedObjects;
protected:
    // GLOBAL PC1.2.1 0x00BA7904 XB1.2.1 ? PC1.2 0x00B9C304 PC1.1 0x00B61D04 PC1.0 0x00B48084 XB1.0 ?. Name src: OR PDB
    static bhkCollisionFilter* pFilter;
    // GLOBAL PC1.2.1 0x00B47900 XB1.2.1 ? PC1.2 0x00B3C300 PC1.1 0x00B01D00 PC1.0 0x00AE8080 XB1.0 ?. Name src: OR PDB
    static UInt8 pStack[0x60000];
    // GLOBAL PC1.2.1 0x00BA7920 XB1.2.1 ? PC1.2 0x00B9C320 PC1.1 0x00B61D24 PC1.0 0x00B480A4 XB1.0 ?. Name src: OR PDB
    static float fDebrisMaxVelocity;
    // GLOBAL PC1.2.1 0x00BA791C XB1.2.1 ? PC1.2 0x00B9C31C PC1.1 0x00B61D20 PC1.0 0x00B480A0 XB1.0 ?. Name src: OR PDB
    static float fDebrisMinExtent;
    // GLOBAL PC1.2.1 0x00BA7918 XB1.2.1 ? PC1.2 0x00B9C318 PC1.1 0x00B61D18 PC1.0 0x00B48098 XB1.0 ?. Name src: OR PDB
    static UInt32 iUpdateType;
    // GLOBAL PC1.2.1 0x00BA7914 XB1.2.1 ? PC1.2 0x00B9C314 PC1.1 0x00000019 PC1.0 0x00000019 XB1.0 ?. Name src: OR PDB
    static UInt32 iSteps;
    // GLOBAL PC1.2.1 0x00BA7909 XB1.2.1 0x82AEBE09 PC1.2 0x00B9C309 PC1.1 0x00B61D1C PC1.0 0x00B4809C XB1.0 ?. Name src: OR PDB
    static bool bAddBipedWhenKeyframed;
    // GLOBAL PC1.2.1 0x00B2E2F4 XB1.2.1 ? PC1.2 0x00B2410C PC1.1 0x00AE4DA8 PC1.0 0x00ACF798 XB1.0 ?. Name src: OR PDB
    static UInt32 iMaxPicks;
    // GLOBAL PC1.2.1 0x00BA7910 XB1.2.1 ? PC1.2 0x00B9C310 PC1.1 0x00B61D10 PC1.0 0x00B48090 XB1.0 ?. Name src: OR PDB
    static float fTimeRemainder;
    // GLOBAL PC1.2.1 0x00BA790C XB1.2.1 ? PC1.2 0x00B9C30C PC1.1 0x00B61D0C PC1.0 0x00B4808C XB1.0 ?. Name src: OR PDB
    static float fStepTime;
    // GLOBAL PC1.2.1 0x00B2E2FC XB1.2.1 0x82A50D30 PC1.2 0x00B24114 PC1.1 0x00AE4DB0 PC1.0 0x00ACF7A0 XB1.0 ?. Name src: OR PDB
    static UInt32 iEntityBatchAddRate;
    // GLOBAL PC1.2.1 0x00B2E2F8 XB1.2.1 0x82A50D2C PC1.2 0x00B24110 PC1.1 0x00AE4DAC PC1.0 0x00ACF79C XB1.0 ?. Name src: OR PDB
    static UInt32 iEntityBatchRemoveRate;
    // GLOBAL PC1.2.1 0x00B2E2F0 XB1.2.1 ? PC1.2 0x00B24108 PC1.1 0x00AE4DA4 PC1.0 0x00ACF794 XB1.0 ?. Name src: OR PDB
    static float fChaseDeltaMultPerFrame;
    // GLOBAL PC1.2.1 0x00B2E2EC XB1.2.1 ? PC1.2 0x00B24104 PC1.1 0x009FC56C PC1.0 0x009EB4E0 XB1.0 ?. Name src: OR PDB
    static float fChaseDelta;
    // GLOBAL PC1.2.1 0x00B2E2E8 XB1.2.1 ? PC1.2 0x00B24100 PC1.1 0x00AE4D9C PC1.0 0x00ACF78C XB1.0 ?. Name src: OR PDB
    static float fMaxStepTime;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetMaxStepTime(float afTime) { fMaxStepTime = afTime < 1.0f ? afTime : 1.0f; }
protected:
    // GLOBAL PC1.2.1 0x00B2E2E4 XB1.2.1 ? PC1.2 0x006E3450 PC1.1 0x00AE4D98 PC1.0 0x00ACF788 XB1.0 ?. Name src: OR PDB
    static float fBSDeltaTime;
    // GLOBAL PC1.2.1 0x00B2E2D8 XB1.2.1 0x82A50D0C PC1.2 0x00B240F0 PC1.1 0x00AE4D8C PC1.0 0x00ACF77C XB1.0 ?. Name src: OR PDB
    static bool bInitGroupDuringAdd;
public:
    // GLOBAL PC1.2.1 0x00B2E2D4 XB1.2.1 ? PC1.2 0x00B240EC PC1.1 0x00AE4D88 PC1.0 0x00ACF778 XB1.0 ?. Name src: OR PDB
    static UInt32 iNumThreads;
protected:
    // GLOBAL PC1.2.1 0x00B2E2E0 XB1.2.1 0x82A50D14 PC1.2 0x00B240F8 PC1.1 0x00AE4D94 PC1.0 0x00ACF784 XB1.0 ?. Name src: OR PDB
    static float fDeltaTime;
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0088B050 XB1.2.1 0x82792E70 PC1.2 0x006E3450 PC1.1 0x006F5CA0 PC1.0 0x006F5E50 XB1.0 ?.
    NiDeclareRTTI;
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088AEB0 XB1.2.1 0x82792CD8 PC1.2 0x006E32B0 PC1.1 0x006F5B20 PC1.0 0x006F5CD0 XB1.0 ?.
    explicit bhkWorld(struct bhkWorldCinfo* arInfo);
    // FUNCTION PC1.2.1 0x0088BDB0 XB1.2.1 0x82794578 PC1.2 0x006E41F0 PC1.1 0x006F6A10 PC1.0 0x006F6BC0 XB1.0 ?.
    virtual ~bhkWorld();
    // Name src: inferred. Args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void operator delete(void* Ptr)
    {
        if (Ptr)
            g_formHeap.FreeIfNotNull((UInt8*)Ptr - ((UInt8*)Ptr)[-1]);
    }
    // Allocated 16-byte aligned with the pad byte stored in front of the object.
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void* operator new(size_t uiSize)
    {
        char* pRaw = (char*)g_formHeap.AllocateMemory(uiSize + 0x10, 1);
        UInt8 ucPad = 0x10 - ((UInt8)(uintptr_t)pRaw & 0xF);
        pRaw += ucPad;
        pRaw[-1] = ucPad;
        return pRaw;
    }
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088BF40 XB1.2.1 0x82792E88 PC1.2 0x006E4380 PC1.1 0x006F6B90 PC1.0 0x006F6D40 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00889A60 XB1.2.1 0x82790AF0 PC1.2 F0x006E1E90 PC1.1 F0x006F47C0 PC1.0 F0x006F49A0 XB1.0 ?.
    virtual void SethkObject(hkReferencedObject* aphkObject);
    // Creates the Havok world from the cinfo and registers agents and listeners.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00889A70 XB1.2.1 0x82791008 PC1.2 0x006E1EA0 PC1.1 0x006F47D0 PC1.0 0x006F49B0 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0088B060 XB1.2.1 0x82792E80 PC1.2 F0x006E3460 PC1.1 F0x006F5CB0 PC1.0 F0x006F5E60 XB1.0 ?.
    virtual UInt32 QCinfoSize();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00889BF0 XB1.2.1 0x82790AF8 PC1.2 0x006E2020 PC1.1 0x006F4920 PC1.0 0x006F4B00 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
protected:
    // Points the Havok world's back reference (+0x2B0) at this wrapper.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00889BB0 XB1.2.1 0x82791180 PC1.2 0x006E1FE0 PC1.1 0x006F48F0 PC1.0 0x006F4AD0 XB1.0 ?.
    virtual void Link(bool abAttach);
public:
    // The world wraps the hkWorld itself, so it is its own world.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00452A60 XB1.2.1 ? PC1.2 F0x0053AEB0 PC1.1 F0x0077DFD0 PC1.0 F0x007FF190 XB1.0 ?.
    virtual hkWorld* GethkWorld();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    class ahkWorld* GetahkWorld() { return (class ahkWorld*)GethkWorld(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AddCollisionListener(hkCollisionListener* apListener)
    {
        hkWorld* pWorld = (hkWorld*)GethkWorld();
        if (pWorld)
            pWorld->addCollisionListener(apListener);
    }
    // Registers an entity listener with the Havok world and records it.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004CD2D0 XB1.2.1 0x82210928 PC1.2 0x004CD320 PC1.1 0x004C6650 PC1.0 0x004C66C0 XB1.0 ?.
    void AddEntityListener(class bhkEntityListener* apListener);
    // Registers the trap listener as entity and phantom listener and keeps it.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004CD320 XB1.2.1 0x822109C8 PC1.2 0x004CD370 PC1.1 0x004C66A0 PC1.0 0x004C6710 XB1.0 ?.
    void AddTrapListener(class bhkTrapListener* apListener);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void MarkForWrite() { if (this) GethkWorld()->markForWrite(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void UnMarkForWrite() { if (this) GethkWorld()->unmarkForWrite(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void MarkForRead() { if (this) GethkWorld()->markForRead(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void UnMarkForRead() { if (this) GethkWorld()->unmarkForRead(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    class ahkWorld* operator*() { return GetahkWorld(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline hkRigidBody* GetFixedhkRigidBody();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static inline bhkWorld* Getbhk(const hkWorld* apWorld);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsBatchingAdds() { return iBatchAdd > 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsBatchingRemovals() { return iBatchRemove > 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QVisualDebugger() { return pDebugger != 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static float QDeltaTime() { return fDeltaTime; }
#ifdef VIBLIVION
    // Fixed-step physics (iUpdateType 0 and bPhysicsInterpolation): SetDeltaTime takes whole fMaxStepTime steps
    // and keeps the rest; fInterpAlpha = rest / step places each body between its last two states.
    static bool bFixedStepInterp;
    static float fInterpAlpha;
    static float QFixedStep() { return fMaxStepTime; }
    static UInt32 QUpdateType() { return iUpdateType; }
    static UInt32 QSteps() { return iSteps; }
    // Repro.cpp: the next physics step starts a whole step from now, so a script's lines land on the same phase.
    static void ResetTimeRemainder() { fTimeRemainder = 0.0f; }
#endif
    // Adds a world object to the Havok world.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088C210 XB1.2.1 0x82794700 PC1.2 0x006E4650 PC1.1 0x006F6E60 PC1.0 0x006F7010 XB1.0 ?.
    void Add(hkWorldObject* apObject);
    // Adds an object with a collision filter.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088BB60 XB1.2.1 0x827922D8 PC1.2 0x006E3F60 PC1.1 0x006F67C0 PC1.0 0x006F6970 XB1.0 ?.
    void SetDebugObjectColor(class bhkWorldObject* apObject, UInt32 aiColor);
    // Writes the Havok world to a file.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00889D60 XB1.2.1 0x827915A8 PC1.2 0x006E2190 PC1.1 0x006F4A90 PC1.0 0x006F4C70 XB1.0 ?.
    bool SaveSnapshot(const char* apFilename);
    // Adds a constraint to the Havok world, batching when many are pending.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088C330 XB1.2.1 0x827948D0 PC1.2 0x006E4770 PC1.1 0x006F6F80 PC1.0 0x006F7130 XB1.0 ?.
    void Add(class hkConstraintInstance* apObject);
    // Adds an entity or action to the Havok world, batching when many are pending.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088C3D0 XB1.2.1 0x827949D8 PC1.2 0x006E4810 PC1.1 0x006F7020 PC1.0 0x006F71D0 XB1.0 ?.
    void Add(class hkAction* apObject);
    // Removes an action from the Havok world.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088B580 XB1.2.1 0x827938C0 PC1.2 0x006E3980 PC1.1 0x006F61C0 PC1.0 0x006F6370 XB1.0 ?.
    bool Remove(class hkAction* apAction);
    // Removes a phantom from the Havok world.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088B4E0 XB1.2.1 0x827937A8 PC1.2 0x006E38E0 PC1.1 0x006F6120 PC1.0 0x006F62D0 XB1.0 ?.
    bool Remove(class hkPhantom* apPhantom);
    // Removes an entity from the Havok world.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088B430 XB1.2.1 0x82793678 PC1.2 0x006E3830 PC1.1 0x006F6070 PC1.0 0x006F6220 XB1.0 ?.
    bool Remove(class hkEntity* apEntity);
    // Removes a constraint from the Havok world.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088B600 XB1.2.1 0x82793988 PC1.2 0x006E3A00 PC1.1 0x006F6250 PC1.0 0x006F6400 XB1.0 ?.
    bool Remove(class hkConstraintInstance* apConstraint);
    // Marks every active simulation island of the Havok world inactive.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0088BC20 XB1.2.1 0x827943A0 PC1.2 0x006E4020 PC1.1 0x006F6890 PC1.0 0x006F6A40 XB1.0 ?.
    void DeactivateAllIslands();
protected:
    // Passes a time delta to every listener.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088A660 XB1.2.1 0x827911F8 PC1.2 0x006E2AB0 PC1.1 0x006F5310 PC1.0 0x006F5500 XB1.0 ?.
    void UpdateListeners(float afDelta);
    // Restores the colours of the debug display geometry and forgets it.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0088A790 XB1.2.1 0x82791498 PC1.2 0x006E2BE0 PC1.1 0x006F5450 PC1.0 0x006F5640 XB1.0 ?.
    void UpdateDebugColor();
public:
    // Ends one level of removal batching; the last level flushes the queues.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088BD60 XB1.2.1 ? PC1.2 0x006E4160 PC1.1 0x006F69C0 PC1.0 0x006F6B70 XB1.0 ?.
    void StopBatchingRemovals(bool abPartial);
    // Ends one level of add batching; the last level flushes the queues.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088D1D0 XB1.2.1 0x82795720 PC1.2 0x006E5610 PC1.1 0x006F7D60 PC1.0 0x006F7F10 XB1.0 ?.
    void StopBatchingAdds(bool abPartial);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ProcessBatchAdds(bool abAllowPartial);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ProcessBatchRemovals(bool abAllowPartial);
    // Flushes of the batching queues. Names src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00889E20 XB1.2.1 0x82791628 PC1.2 0x006E2250 PC1.1 0x006F4B40 PC1.0 0x006F4D20 XB1.0 ?.
    void AddBatchedEntities();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00889F20 XB1.2.1 0x82791778 PC1.2 0x006E2350 PC1.1 0x006F4C20 PC1.0 0x006F4E00 XB1.0 ?.
    void AddBatchedEntitiesPartial(bool abStepWorld);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0088AD90 XB1.2.1 0x82792B70 PC1.2 0x006E31E0 PC1.1 0x006F5A10 PC1.0 0x006F5C00 XB1.0 ?.
    void AddBatchedPhantoms();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088A080 XB1.2.1 0x82791930 PC1.2 0x006E24B0 PC1.1 0x006F4D50 PC1.0 0x006F4F30 XB1.0 ?.
    void AddBatchedActions();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0088A120 XB1.2.1 0x82791A40 PC1.2 0x006E2550 PC1.1 0x006F4DF0 PC1.0 0x006F4FD0 XB1.0 ?.
    void AddBatchedConstraints();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0088A1F0 XB1.2.1 0x82791B88 PC1.2 0x006E2620 PC1.1 0x006F4EC0 PC1.0 0x006F50A0 XB1.0 ?.
    void RemoveBatchedEntities();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0088A280 XB1.2.1 0x82791C68 PC1.2 0x006E26B0 PC1.1 0x006F4F50 PC1.0 0x006F5130 XB1.0 ?.
    void RemoveBatchedEntitiesPartial();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0088A310 XB1.2.1 0x82791D58 PC1.2 0x006E2740 PC1.1 0x006F4FE0 PC1.0 0x006F51C0 XB1.0 ?.
    void RemoveBatchedPhantoms();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088A3A0 XB1.2.1 0x82791E38 PC1.2 0x006E27D0 PC1.1 0x006F5070 PC1.0 0x006F5250 XB1.0 ?.
    void RemoveBatchedActions();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088A440 XB1.2.1 0x82791F48 PC1.2 0x006E2870 PC1.1 0x006F5110 PC1.0 0x006F52F0 XB1.0 ?.
    void RemoveBatchedConstraints();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00889E00 XB1.2.1 0x82790BA0 PC1.2 0x006E2230 PC1.1 0x006F4B20 PC1.0 0x006F4D00 XB1.0 ?.
    void StartBatchingAdds();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00889E10 XB1.2.1 0x82790BB0 PC1.2 F0x006E2240 PC1.1 0x006F4B30 PC1.0 0x006F4D10 XB1.0 ?.
    void StartBatchingRemovals();
    // Flushes the queued adds, steps the simulation for the frame's step count and flushes removals.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088C440 XB1.2.1 0x82793A58 PC1.2 0x006E4880 PC1.1 0x006F7090 PC1.0 0x006F7240 XB1.0 ?.
    virtual bool Update();
    // Copies the settings of the Havok world into a cinfo.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00889750 XB1.2.1 0x82790E70 PC1.2 0x006E1B80 PC1.1 0x006F44D0 PC1.0 0x006F46B0 XB1.0 ?.
    virtual void GetCinfo(struct bhkWorldCinfo& arInfo);
    // Casts a debug ray through the world, limited by the per-layer pick counts.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088B850 XB1.2.1 0x82793F30 PC1.2 F0x006E3C50 PC1.1 0x006F64A0 PC1.0 0x006F6650 XB1.0 ?.
    virtual bool PickObject(class bhkPickData& arPickData);
    // Creates the construction info and fills it from the Havok world.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088A6B0 XB1.2.1 0x82791290 PC1.2 0x006E2B00 PC1.1 0x006F5370 PC1.0 0x006F5560 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Whether the Havok world has any active entry (field at +0x3C is nonzero).
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088A770 XB1.2.1 0x82791428 PC1.2 0x006E2BC0 PC1.1 0x006F5430 PC1.0 0x006F5620 XB1.0 ?.
    virtual bool HasActiveItems();
    // Posts the 0xA notice and a type 0 message (collision flag, value) to a node, unless its BSX flags forbid it.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088CC80 XB1.2.1 0x82795008 PC1.2 0x006E50C0 PC1.1 0x006F7800 PC1.0 0x006F79B0 XB1.0 ?.
    virtual bool AddObjects(class NiAVObject* apObject, bool abRecurse, bool abNotify, UInt32 aiGroup, bool abForce);
    // Moves the collision object of the source node onto the target node, converting its body to a transform body.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088C740 XB1.2.1 0x82794AF8 PC1.2 F0x006E4B80 PC1.1 0x006F7340 PC1.0 0x006F74F0 XB1.0 ?.
    virtual bool AddObjectsAndMoveController(class NiAVObject* apObject, class NiAVObject* apRoot);
    // Toggles debug display and notifies the world.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088D2B0 XB1.2.1 0x827957C8 PC1.2 0x006E56F0 PC1.1 0x006F7E20 PC1.0 0x006F7FD0 XB1.0 ?.
    virtual void SetDebugDisplay(NiAVObject* apRoot, bool abTF);
    // Sets the pick-count override flag, clearing the cached pick counts when it changes.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00889A30 XB1.2.1 ? PC1.2 0x006E1E60 PC1.1 0x006F4790 PC1.0 0x006F4970 XB1.0 ?.
    static void SetPickCountOverride(bool abVal);
protected:
    // Sets the collision group of the object held by apHolder to the group stored in apSource.
    // Assigns a collision group to an object, allocating a fresh one when it has none.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00889C20 XB1.2.1 ? PC1.2 0x006E2050 PC1.1 0x006F4950 PC1.0 0x006F4B30 XB1.0 ?.
    static bool SetCollisionGroup(class bhkWorldObject* apObject, ObjectRecData& arData);
public:
    // Posts a collision enable message to an object, unless its BSX flags forbid it.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088CF20 XB1.2.1 0x82795338 PC1.2 0x006E5360 PC1.1 0x006F7AB0 PC1.0 0x006F7C60 XB1.0 ?.
    static bool EnableCollision(class NiAVObject* apObject, bool abEnable, bool abRecurse, bool abForce);

    // Posts a message to an object, unless its BSX flags forbid it.
    // Asks the object's collision whether it is enabled (message 8).
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088D150 XB1.2.1 0x82795688 PC1.2 0x006E5590 PC1.1 0x006F7CE0 PC1.0 0x006F7E90 XB1.0 ?.
    static bool IsActive(class NiAVObject* apObject, bool abRecurse, bool abForce);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088BBE0 XB1.2.1 0x82794330 PC1.2 0x006E3FE0 PC1.1 0x006F6850 PC1.0 0x006F6A00 XB1.0 ?.
    static bool DoObjects(class NiAVObject* apObject, ObjectRecData& arData, POBJECTRECFUNC apFunc);
protected:
    // Runs the rec function registered for the action of the data.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088BBB0 XB1.2.1 ? PC1.2 0x006E3FB0 PC1.1 0x006F6820 PC1.0 0x006F69D0 XB1.0 ?.
    static void DoObjects(class NiAVObject* apObject, ObjectRecData& arData);
public:
    // Runs the handler on the collision object of a node and of every descendant when the message propagates.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088A7D0 XB1.2.1 0x82792368 PC1.2 0x006E2C20 PC1.1 0x006F5490 PC1.0 0x006F5680 XB1.0 ?.
    static void DoObjectRec(class NiAVObject* apObject, ObjectRecData& arData, POBJECTRECFUNC apFunc);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static POBJECTRECFUNC GetRecFunction(OBJECTACTION aeAction) { return pRecFunctionA[aeAction]; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetRecFunction(OBJECTACTION aeAction, POBJECTRECFUNC apFunc) { pRecFunctionA[aeAction] = apFunc; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void UpdateDebugger();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RegisterAllAgents();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void DebugDisplay(class NiAVObject* apRoot);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void ClearPickData();
    // Allocates an object with the given alignment, storing the pad byte in front of it.
    // Creates or destroys the Havok visual debugger serving this world. Name src: OR PDB
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088B680 XB1.2.1 0x82793C20 PC1.2 0x006E3A80 PC1.1 0x006F62E0 PC1.0 0x006F6490 XB1.0 ?.
    void SetVisualDebugger(bool abTF);
    // Adds a world object to this world through its Add virtual.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00532C80 XB1.2.1 0x82287A00 PC1.2 0x005328E0 PC1.1 0x00527600 PC1.0 0x00527BF0 XB1.0 ?.
    UInt32 AddWorldObject(class bhkWorldObject* apObject);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00889770 XB1.2.1 0x82790EC0 PC1.2 0x006E1BA0 PC1.1 0x006F44F0 PC1.0 0x006F46D0 XB1.0 ?.
    static void* AlignedNew(UInt32 auiSize, UInt8 aucAlign);
    // GLOBAL PC1.2.1 0x00BA7900 XB1.2.1 ? PC1.2 0x00B9C300 PC1.1 0x00B62A08 PC1.0 0x00B48D88 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
protected:
    // GLOBAL PC1.2.1 0x00BA790A XB1.2.1 ? PC1.2 0x00B9C30A PC1.1 0x00B61D3C PC1.0 0x00B480BC XB1.0 ?. Name src: OR PDB
    static bool bPickCountOverride;
    // GLOBAL PC1.2.1 0x00BA7924 XB1.2.1 ? PC1.2 0x00B9C324 PC1.1 0x00B61D28 PC1.0 0x00B480A8 XB1.0 ?. Name src: OR PDB
    static UInt32 iPickCount;
    static UInt32 iPickPathing;
    static UInt32 iPickLOS;
    static UInt32 iPickViewCaster;
    static UInt32 iPickOther;
    // GLOBAL PC1.2.1 0x00BA7980 XB1.2.1 ? PC1.2 0x00B9C380 PC1.1 0x00B61D80 PC1.0 0x00B48100 XB1.0 ?. Name src: OR PDB
    static NiCriticalSection CastCrit;

public:
    // Re-centres the broad phase by the offset from the current origin to the given position.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088C600 XB1.2.1 0x82793E18 PC1.2 0x006E4A40 PC1.1 0x006F7230 PC1.0 0x006F73E0 XB1.0 ?.
    void SethkOrigin(hkVector4& arOrigin);
    // Re-centres the broad phase on a game-unit position (scaled into Havok units).
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0088D260 XB1.2.1 0x82794AA0 PC1.2 0x006E56A0 PC1.1 0x006F7DE0 PC1.0 0x006F7F90 XB1.0 ?.
    void SetOrigin(class NiPoint3& apPos);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetOrigin(NiPoint3& arOrigin);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    class bhkPhantom* GetPhantomAt(UInt32 aiIndex);
    // Broad phase origin in Havok units.

protected:
    hkMultithreadingUtil* pThreadingUtil; // 10 multithreaded stepping helper. Name src: OR PDB
    class hkVisualDebugger* pDebugger; // 14
    bool bAdded;                        // 18 Name src: OR PDB
    bool bEnabled;                      // 19 Name src: OR PDB
    bool bDebugDisplay;                 // 1A Name src: OR PDB
public:
    UInt8 pad1B;                        // 1B. Name src: inferred
protected:
    UInt32 iBatchAdd;            // 1C. Name src: OR PDB
    UInt32 iBatchRemove;        // 20. Name src: OR PDB
    class bhkTrapListener* pTrapListener; // 24 Name src: OR PDB
    // Pending Havok objects (reference held) queued while batching.
    class hkEntity** pEntityBatch;   // 28
    UInt32 iEntityBatchCount;             // 2C. Name src: OR PDB
    class hkPhantom** pPhantomBatch;     // 30
    UInt32 iPhantomBatchCount;                // 34. Name src: OR PDB
    class hkAction** pActionBatch;       // 38
    UInt32 iActionBatchCount;                 // 3C. Name src: OR PDB
    class hkConstraintInstance** pConstraintInstanceBatch; // 40
    UInt32 iConstraintInstanceBatchCount;             // 44. Name src: OR PDB
    class hkEntity** pEntityRemoveBatch; // 48
    UInt32 iEntityRemoveBatchCount;          // 4C. Name src: OR PDB
    hkVector4 Origin;                   // 50 broad-phase origin. Name src: OR PDB
    hkArray<class bhkEntityListener*> pEntityListenerA; // 60. Name src: OR PDB
    hkArray<struct bhkDebugGeometry> DebugColorA; // 6C id/colour pairs. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS bhkWorldCinfo. Name src: EXE
struct bhkWorldCinfo : public hkWorldCinfo, public hkSerializableCinfo  // Name src: OR PDB
{
public:
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_WORLD)
    // FUNCTION PC1.2.1 0x0088A4F0 XB1.2.1 0x82790DD0 PC1.2 0x006E2940 PC1.1 0x006F51F0 PC1.0 0x006F53D0 XB1.0 ?.
    bhkWorldCinfo();
    // Sets the simulation type used by new worlds; unknown values select 4.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008896F0 XB1.2.1 ? PC1.2 0x006E1B20 PC1.1 0x006F4470 PC1.0 0x006F4650 XB1.0 ?.
    static void SetSimulationType(UInt32 aiType);

    // GLOBAL PC1.2.1 0x00B2E2DC XB1.2.1 ? PC1.2 0x00B240F4 PC1.1 0x00AE4D90 PC1.0 0x00ACF780 XB1.0 ?. Name src: OR PDB
    static hkWorldCinfo::SimulationType eDefaultSimType;
};

// Type location src: OR PDB.
// CLASS ahkWorld. Name src: EXE
class ahkWorld : public hkWorld
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ahkWorld(const hkWorldCinfo& arInfo, unsigned int auiVersion) : hkWorld(arInfo, auiVersion) { m_userData = 0; }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~ahkWorld() {}

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    class bhkWorld* GetbhkWorld() const { return (class bhkWorld*)m_userData; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void* getUserData() { return m_userData; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void setUserData(void* apData) { m_userData = apData; }
protected:
    void* m_userData;    // 2B0 Name src: OR PDB
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkRigidBody* bhkWorld::GetFixedhkRigidBody()
{
    ahkWorld* pWorld = GetahkWorld();
    return pWorld ? pWorld->getFixedRigidBody() : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bhkWorld* bhkWorld::Getbhk(const hkWorld* apWorld)
{
    return apWorld ? (bhkWorld*)((ahkWorld*)apWorld)->getUserData() : 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkWorld::GetOrigin(NiPoint3& arOrigin)
{
    arOrigin.x = HK2NI(Origin(0));
    arOrigin.y = HK2NI(Origin(1));
    arOrigin.z = HK2NI(Origin(2));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline class bhkPhantom* bhkWorld::GetPhantomAt(UInt32 aiIndex)
{
    hkWorld* pw = (hkWorld*)GethkWorld();
    if (pw)
    {
        hkPhantom* ph = pw->getPhantoms()[aiIndex];
        if (ph)
            return (class bhkPhantom*)ph->getUserData();
    }
    return 0;
}

#endif
