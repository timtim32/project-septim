// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCharacterListener.h).
#ifndef BSHAVOK_BHKCHARACTERLISTENER_H
#define BSHAVOK_BHKCHARACTERLISTENER_H

#include <float.h>
#include <hkcollide/collector/pointcollector/hkRootCdPoint.h>
#include <hkmath/basetypes/hkContactPoint.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxyListener.h>
#include "BSHavok/bhkCollisionFilter.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "TESShared/Defines.h"
#include "Types.h"

// Enum src: OR PDB
// Type location src: inferred.
enum MATERIAL_TYPE : int   // fixed type: Actor.h and ImpactMixer.h declare it opaquely
{
    MT_STONE = 0,
    MT_CLOTH = 1,
    MT_DIRT = 2,
    MT_GLASS = 3,
    MT_GRASS = 4,
    MT_METAL = 5,
    MT_ORGANIC = 6,
    MT_SKIN = 7,
    MT_WATER = 8,
    MT_WOOD = 9,
    MT_HEAVYSTONE = 10,
    MT_HEAVYMETAL = 11,
    MT_HEAVYWOOD = 12,
    MT_CHAIN = 13,
    MT_SNOW = 14,
    MT_STAIRS = 15,
    MT_STONESTAIRS = 15,
    MT_CLOTHSTAIRS = 16,
    MT_DIRTSTAIRS = 17,
    MT_GLASSSTAIRS = 18,
    MT_GRASSSTAIRS = 19,
    MT_METALSTAIRS = 20,
    MT_ORGANICSTAIRS = 21,
    MT_SKINSTAIRS = 22,
    MT_WATERSTAIRS = 23,
    MT_WOODSTAIRS = 24,
    MT_HEAVYSTONESTAIRS = 25,
    MT_HEAVYMETALSTAIRS = 26,
    MT_HEAVYWOODSTAIRS = 27,
    MT_CHAINSTAIRS = 28,
    MT_SNOWSTAIRS = 29,
    MT_ELEVATOR = 30,
    MT_TOTAL = 31,
    MT_INVALID = 31,
};

// Enum src: OR PDB
// Type location src: inferred.
enum HKTRAP_ACTION
{
    HKTRAP_ADD = 0,
    HKTRAP_REMOVE = 1,
};

// CLASS bhkCharacterListener. Name src: EXE

class TESObjectREFR;
class bhkCharacterController;
// Type location src: OR PDB.
class bhkCharacterListener : public hkCharacterProxyListener
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
	friend class bhkCharacterStateSwimming;
	friend class bhkCharacterStateFlying;
	friend class TES;
	friend class PathHigh;
	friend class Actor;
	friend class ImpactMixer;
	friend class ArrowProjectile;
	friend class HighProcess;
	friend class MagicBallProjectile;
	friend class MiddleHighProcess;
	friend class MobileObject;
	friend class bhkCharacterStateOnGround;
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00890B90 XB1.2.1 ? PC1.2 F0x0060CE90 PC1.1 F0x006FCED0 PC1.0 F0x007C8D10 XB1.0 ?.
    virtual void objectInteractionCallback(hkCharacterProxy* apProxy, const hkCharacterObjectInteractionEvent& arInput, hkCharacterObjectInteractionResult& arOutput);
protected:
    // GLOBAL PC1.2.1 0x00BA7A50 XB1.2.1 ? PC1.2 0x00B9C450 PC1.1 0x00B623D0 PC1.0 0x00B4889C XB1.0 ?. Name src: OR PDB
    static bool (*pTrapCallback)(const hkRootCdPoint& arPoint, HKTRAP_ACTION aeAction);
public:
protected:
    // GLOBAL PC1.2.1 0x00B2E764 XB1.2.1 ? PC1.2 0x00B2457C PC1.1 0x00000014 PC1.0 0x00000014 XB1.0 ?. Name src: OR PDB
    static float fMoveLimitMass;
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~bhkCharacterListener() {}
    // Counts contacts with a character body (filter layer 0x14) and wakes the controller.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088FE70 XB1.2.1 0x827986B8 PC1.2 0x006E8270 PC1.1 0x00718C60 PC1.0 0x00719F50 XB1.0 ?.
    virtual void contactPointAddedCallback(const hkRootCdPoint& arPoint);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088FEB0 XB1.2.1 0x827986F8 PC1.2 0x006E82B0 PC1.1 0x00718CA0 PC1.0 0x00719F90 XB1.0 ?.
    virtual void contactPointRemovedCallback(const hkRootCdPoint& arPoint);

    // Adds the horizontal contact direction scaled by the first proxy velocity to the second proxy velocity.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00890020 XB1.2.1 0x827987F8 PC1.2 0x006E8420 PC1.1 0x00718DC0 PC1.0 0x0071A0B0 XB1.0 ?.
    virtual void characterInteractionCallback(hkCharacterProxy* apProxy, hkCharacterProxy* apOtherProxy, const hkContactPoint& arContact);
    // Stores the up direction, the cosine of the maximum slope angle and a contact height.
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00890130 XB1.2.1 0x827985E8 PC1.2 0x006E8530 PC1.1 0x00718EE0 PC1.0 0x0071A1D0 XB1.0 ?.
    bhkCharacterListener(const hkVector4& arUp, float afMaxSlope, float afStepHeight);

    // Controller state flags.
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFlags() const { return iFlags; }

    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum CLISTENER_FLAGS
    {
        QUADRUPED = 0x1,
        STUCKQUAD = 0x2,
        TRYSTEP = 0x4,
        NOFRICTION = 0x8,
        TESTIT = 0x10,
    };

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFlag(UInt32 aeFlag) const { return iFlags & aeFlag; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFlag(UInt32 aeFlag, bool abSet) { if (abSet) iFlags |= aeFlag; else iFlags &= ~aeFlag; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearFlag(UInt32 aeFlag) { iFlags &= ~aeFlag; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QQuadruped() const { return GetFlag(QUADRUPED); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetQuadruped(bool abQuadruped) { if (abQuadruped) SetFlag(QUADRUPED, true); else ClearFlag(QUADRUPED); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QStuckQuadriped() const { return GetFlag(STUCKQUAD); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetStuckQuadriped(bool abStuck) { if (abStuck) SetFlag(STUCKQUAD, true); else ClearFlag(STUCKQUAD); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QStep() { return GetFlag(TRYSTEP); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QNoFriction() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float QBSStepHeight() { return fStepHeight; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x005E14E0 XB1.2.1 ? PC1.2 0x005E1370 PC1.1 0x005D1B00 PC1.0 0x005D1C90 XB1.0 ?.
    void SetStickyCollisions(const bool& bSticky);
    // Whether sticky collisions are on and a character is touching.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00628E70 XB1.2.1 ? PC1.2 0x00628C30 PC1.1 0x00616C80 PC1.0 0x00616DD0 XB1.0 ?.
    bool StuckToSomeone();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearSupportHeight() { SupportHeight[1] = FLT_MIN; SupportHeight[0] = FLT_MIN; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearSupportMaterial() { eSupportMaterial = MT_INVALID; eSupportLayer = L_UNIDENTIFIED; }
    // Clears the per-pass support state.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Reset()
    {
        ClearSupportHeight();
        ClearFlag(TRYSTEP);
        hkSupportNorm.setZero4();
    }

protected:
    UInt32 iFlags;                   // 04. Name src: OR PDB
public:
    UInt8 pad08[0x10 - 0x08];           // 08. Name src: inferred
protected:
    hkVector4 hkUp;                    // 10. Name src: OR PDB
    float fMaxSlope;               // 20. Name src: OR PDB
    MATERIAL_TYPE eSupportMaterial;                   // 24. Name src: OR PDB
    COL_LAYER eSupportLayer;                // 28. Name src: OR PDB
public:
    UInt8 pad2C[0x30 - 0x2C];           // 2C. Name src: inferred
protected:
    hkVector4 hkSupportVelocity;                 // 30. Name src: OR PDB
    hkVector4 hkSupportNorm;                 // 40 surface accumulated by the constraint pass. Name src: OR PDB
    float SupportHeight[2];               // 50. Name src: OR PDB
    float fStepHeight;                    // 58. Name src: OR PDB
    float fCastDepth;                     // 5C. Name src: OR PDB
    bool bAllSurfacesStopped;                      // 60. Name src: OR PDB
    bool bStickyCollisions;             // 61. Name src: OR PDB
public:
    UInt8 pad62[0x64 - 0x62];           // 62. Name src: inferred
protected:
    UInt32 iNumCollisions;              // 64. Name src: OR PDB

public:
    // Records a contact height for end aiIndex: the first value is stored, later ones are averaged in (FLT_MIN marks an empty slot).
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088FEE0 XB1.2.1 ? PC1.2 0x006E82E0 PC1.1 0x00718CC0 PC1.0 0x00719FB0 XB1.0 ?.
    void AddSupportHeight(UInt32 aiIndex, float afHeight);
    // Records a contact height for the nearer of the two capsule ends. Name src: OR PDB
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0088FF20 XB1.2.1 ? PC1.2 0x006E8320 PC1.1 0x00718CF0 PC1.0 0x00719FE0 XB1.0 ?.
    void AddSupportHeight2(hkVector4* apFrontBack, const hkVector4& arPos);

    // Allocated with the alignment pad byte stored in front of the object.
    // Name src: inferred. Args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void operator delete(void* Ptr)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (Ptr)
            g_formHeap.FreeIfNotNull((UInt8*)Ptr - ((UInt8*)Ptr)[-1]);
#else
        g_formHeap.FreeIfNotNull((UInt8*)Ptr - ((UInt8*)Ptr)[-1]);
#endif
    }
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool (*GetTrapCallbackFunction())(const hkRootCdPoint&, HKTRAP_ACTION) { return pTrapCallback; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetTrapCallbackFunction(bool (*apCallback)(const hkRootCdPoint&, HKTRAP_ACTION));
};

#endif
