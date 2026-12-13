// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/ArrowProjectile.h).
#ifndef TESSHARED_ARROWPROJECTILE_H
#define TESSHARED_ARROWPROJECTILE_H

#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkCharacterListener.h"

class Actor;
class ItemChange;
class AlchemyItem;
class EnchantmentItem;

class bhkRigidBody;

// Type location src: OR PDB.
// CLASS ArrowProjectile. Name src: EXE
class ArrowProjectile : public MobileObject
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend void ClearArrowsStuckTo(void* apOwner, bool abDelete);
    friend class Actor;
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum ArrowCollisionType
    {
        STATE_STICK_ACTOR = 0,
        STATE_STICK_REF = 1,
        STATE_STICK_GROUND = 2,
        STATE_BOUNCE = 3,
        STATE_SIMULATE = 4,
    };
    // Collision data of an arrow.
    // Type location src: inferred.
    // CLASS ArrowProjectile::CollisionInfo. Name src: OR PDB
    struct CollisionInfo
    {
        ArrowCollisionType eCollisionType; // 00. Name src: OR PDB
        NiPoint3 Point;                 // 04. Name src: OR PDB
        NiPoint3 Normal;                // 10. Name src: OR PDB
        NiPoint3 Velocity;              // 1C. Name src: OR PDB
        TESObjectREFR* pCollidee;       // 28. Name src: OR PDB
        // Saved as the collision object index and count, or as a node name before
        // save version 0x20; resolved to the collision object on load.
        NiAVObject* pClosestObject;     // 2C. Name src: OR PDB
        NiMatrix3 Rotation;             // 30. Name src: OR PDB
    };

    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00608120 XB1.2.1 0x8239BBE0 PC1.2 0x00607F50 PC1.1 0x005F97E0 PC1.0 0x005F98B0 XB1.0 ?.
    static SInt32 LimitArrows(SInt32 aiCount, bool abInstant);
private:
    // GLOBAL PC1.2.1 0x00B3B7D0 XB1.2.1 0x82AF15DC PC1.2 0x00B3B7D0 PC1.1 0x00AFD4C0 PC1.0 0x00AE3EC0 XB1.0 ?. Name src: OR PDB
    static SInt32 iArrowCount;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static SInt32 GetArrowCount() { return iArrowCount; }
private:
    // GLOBAL PC1.2.1 0x00B3B7D4 XB1.2.1 0x82AF15E0 PC1.2 0x00B3B7D4 PC1.1 0x00AFD4C4 PC1.0 0x00AE3EC4 XB1.0 ?. Name src: OR PDB
    static UInt32 iarrowGroup;
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum ArrowState
    {
        STATE_FLYING = 0,
        STATE_COLLISION = 1,
        STATE_POST_COLLISION = 2,
        STATE_DELETING = 3,
    };
    // Getters of the weapon enchantment, arrow enchantment and poison. Names unknown.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EF1A0 XB1.2.1 ? PC1.2 0x004EF180 PC1.1 0x005F7A40 PC1.0 F0x005F7B30 XB1.0 ?.
    EnchantmentItem* GetEnchantment();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00607400 XB1.2.1 ? PC1.2 0x00607250 PC1.1 0x005F7A50 PC1.0 0x005F7B30 XB1.0 ?.
    EnchantmentItem* GetBowEnchantment();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00607410 XB1.2.1 ? PC1.2 0x00607260 PC1.1 0x005F7A60 PC1.0 0x005F7B40 XB1.0 ?.
    AlchemyItem* GetPoison();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00607B60 XB1.2.1 ? PC1.2 0x00607990 PC1.1 0x005F7A70 PC1.0 0x005F7B50 XB1.0 ?.
    static UInt32 GetArrowGroup();
    // Damage of the arrow.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004B9F60 XB1.2.1 ? PC1.2 0x00607240 PC1.1 F0x004A20E0 PC1.0 F0x004A2220 XB1.0 ?.
    float GetArrowDamage();

    // FUNCTION PC1.2.1 0x006078E0 XB1.2.1 ? PC1.2 0x00607710 PC1.1 0x005F76D0 PC1.0 0x005F77C0 XB1.0 ?.
    ArrowProjectile();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060C940 XB1.2.1 0x82396D68 PC1.2 0x0060C770 PC1.1 0x005FC610 PC1.0 0x005FC6E0 XB1.0 ?.
    ArrowProjectile(Actor* apShooter, NiPoint3 aPos, float afAngleZ, float afAngleX, float afPower,
        ItemChange* apAmmo, ItemChange* apBow);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Init3D();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00608CB0 XB1.2.1 0x823973D0 PC1.2 0x00608AE0 PC1.1 0x005F8770 PC1.0 0x005F8840 XB1.0 ?.
    void OnModelAttached();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060A230 XB1.2.1 0x82397538 PC1.2 0x0060A060 PC1.1 0x005FA160 PC1.0 0x005FA230 XB1.0 ?.
    void InitHavok(Actor* apShooter, float afPower);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060C170 XB1.2.1 0x823979D0 PC1.2 0x0060BFA0 PC1.1 0x005FBEB0 PC1.0 0x005FBF80 XB1.0 ?.
    void Update(float afDelta);
    // Finishes the arrow after a load.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0060BE90 XB1.2.1 0x8239A2F0 PC1.2 0x0060BCC0 PC1.1 0x005FBDD0 PC1.0 0x005FBEA0 XB1.0 ?.
    bool ProcessCollision();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006094C0 XB1.2.1 0x8239AA20 PC1.2 0x006092F0 PC1.1 0x005F8DA0 PC1.0 0x005F8E70 XB1.0 ?.
    bool ProcessCollisionTerrain(bhkRigidBody* apArrowRB);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0060C5B0 XB1.2.1 0x8239D0C8 PC1.2 0x0060C3E0 PC1.1 0x005FC2A0 PC1.0 0x005FC370 XB1.0 ?.
    void CheckShotBehindWall();
    // Moves the arrow along with the body it is stuck in; true when it is not stuck.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006092A0 XB1.2.1 0x8239A788 PC1.2 0x006090D0 PC1.1 0x005F8BB0 PC1.0 0x005F8C80 XB1.0 ?.
    bool PostProcess();
    // Pushes the body hit by the arrow.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006088F0 XB1.2.1 0x8239D928 PC1.2 0x00608720 PC1.1 0x005F83E0 PC1.0 0x005F84B0 XB1.0 ?.
    void ApplyCollisionForce(NiPoint3 aContactPoint, NiPoint3 aDirection, bhkRigidBody* apTargetBody);
    // Switches the arrow to simulated collision.
    // Defined in ArrowProjectile.cpp.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006079A0 XB1.2.1 0x8239A060 PC1.2 0x006077D0 PC1.1 0x005F7770 PC1.0 0x005F7860 XB1.0 ?.
    void Simulate(Actor* apCollidee);
    // Collision handlers of the ground, an actor and a reference.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060BAC0 XB1.2.1 0x82399728 PC1.2 0x0060B8F0 PC1.1 0x005FB780 PC1.0 0x005FB850 XB1.0 ?.
    void CollideTerrain(const NiPoint3& aContactPoint, const NiPoint3& aContactNormal);
    // Plays the impact effects of the arrow.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00609D50 XB1.2.1 0x8239D3B8 PC1.2 0x00609B80 PC1.1 0x005F9CC0 PC1.0 0x005F9D90 XB1.0 ?.
    void PlayArrowCollisionSound(float afVelocity, NiPoint3 aContactPoint, bhkRigidBody* pTargetBody, MATERIAL_TYPE aeTargetMaterial);

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00608410 XB1.2.1 0x8239C400 PC1.2 0x00608240 PC1.1 0x005F7C10 PC1.0 0x005F7CE0 XB1.0 ?.
    virtual void LoadGame(UInt32 mask, UInt32 unk);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00608310 XB1.2.1 0x8239BE88 PC1.2 0x00608140 PC1.1 0x005F7B20 PC1.0 0x005F7BF0 XB1.0 ?.
    virtual UInt16 GetSaveSize(UInt32 mask);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006099D0 XB1.2.1 0x8239BFB8 PC1.2 0x00609800 PC1.1 0x005F9930 PC1.0 0x005F9A00 XB1.0 ?.
    virtual void SaveGame(UInt32 mask);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060BF70 XB1.2.1 0x8239CA70 PC1.2 0x0060BDA0 PC1.1 0x005FBC20 PC1.0 0x005FBCF0 XB1.0 ?.
    virtual void FinishInitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00607420 XB1.2.1 0x8239C8E8 PC1.2 0x00607270 PC1.1 0x005F80D0 PC1.0 0x005F81A0 XB1.0 ?.
    virtual void InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006088B0 XB1.2.1 0x8239CD98 PC1.2 0x006086E0 PC1.1 0x005F81E0 PC1.0 0x005F82B0 XB1.0 ?.
    virtual void Revert(UInt32 arg);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00607710 XB1.2.1 0x8239D080 PC1.2 0x00607560 PC1.1 0x005F83C0 PC1.0 0x005F8490 XB1.0 ?.
    virtual NiAVObject* Load3D();
    // Switch the process to high or middle-high. Names unknown.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00607530 XB1.2.1 0x8239CE28 PC1.2 0x00607380 PC1.1 0x005F8220 PC1.0 0x005F82F0 XB1.0 ?.
    virtual bool MovetoHigh();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00607620 XB1.2.1 0x8239CF48 PC1.2 0x00607470 PC1.1 0x005F82F0 PC1.0 0x005F83C0 XB1.0 ?.
    virtual bool MovetoMiddleHigh();
    // Picks the process level from the cell state.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006072E0 XB1.2.1 0x8239B238 PC1.2 0x00607120 PC1.1 0x005F7930 PC1.0 0x005F7A20 XB1.0 ?.
    virtual bool ChangeProcessLevel();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060CD70 XB1.2.1 0x823979C0 PC1.2 0x0060CBA0 PC1.1 0x005FC9E0 PC1.0 0x005FCAB0 XB1.0 ?.
    virtual void Process(float delta);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00607990 XB1.2.1 ? PC1.2 0x006077C0 PC1.1 0x005FCAA0 PC1.0 0x005FCB70 XB1.0 ?.
    virtual float GetAcrobatics();
    // FUNCTION PC1.2.1 0x00608B60 XB1.2.1 0x82397240 PC1.2 0x00608990 PC1.1 0x005F8640 PC1.0 0x005F8710 XB1.0 ?.
    virtual ~ArrowProjectile();

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00608DA0 XB1.2.1 0x82399CF0 PC1.2 0x00608BD0 PC1.1 0x005F8840 PC1.0 0x005F8910 XB1.0 ?.
    void Bounce(const NiPoint3& aContactPoint, const NiPoint3& aContactNormal);
    // Ray picks the collision of a scene graph, shortening the fraction on a hit.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00609DF0 XB1.2.1 0x8239D4B0 PC1.2 0x00609C20 PC1.1 0x005F9D60 PC1.0 0x005F9E30 XB1.0 ?.
    NiAVObject* PickSceneGraph(NiAVObject* apObject, NiPoint3 aPickFrom, NiPoint3 aDirection, float& afPickLength, bool abIgnoreHead);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESObjectREFR* GetAttachedRef() { return psCollisionData ? psCollisionData->pCollidee : 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00607730 XB1.2.1 ? PC1.2 0x00607580 PC1.1 0x005F85B0 PC1.0 0x005F8680 XB1.0 ?.
    void ClearAttachedRef();
private:
    CollisionInfo* psCollisionData; // 5C Name src: OR PDB. Name src: OR PDB
    ArrowProjectile::ArrowState eState;                  // 60 Name src: OR PDB. Name src: OR PDB
    float fFadeAlpha;               // 64 Name src: OR PDB. Name src: OR PDB
    float fAge;                     // 68 Name src: OR PDB. Name src: OR PDB
    float fSpeed;                   // 6C Name src: OR PDB. Name src: OR PDB
    float fDamage;                  // 70 Name src: OR PDB. Name src: OR PDB
    float fWaterSpeed;              // 74 Name src: OR PDB. Name src: OR PDB
    Actor* pShooter;                 // 78. Name src: OR PDB
    EnchantmentItem* pEnchantment; // 7C. Name src: OR PDB
    EnchantmentItem* pBowEnchantment;  // 80. Name src: OR PDB
    AlchemyItem* pPoison;            // 84. Name src: OR PDB
    NiPoint3 DeltaS;                 // 88. Name src: OR PDB
    bool bNeedsFinishInitLoadGame;                    // 94. Name src: OR PDB
    bool bAddedToInventory;                    // 95. Name src: OR PDB
    bool bBowIgnoresWeaponsResist;                    // 96. Name src: OR PDB
    bool bPostForce;                    // 97. Name src: OR PDB
    UInt32 iLoadGameFlags;                   // 98. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsProjectile() { return true; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsTransient() { return true; }
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00608280 XB1.2.1 0x8239BD98 PC1.2 0x006080B0 PC1.1 0x005F7AA0 PC1.0 0x005F7B80 XB1.0 ?.
    static float GetGravity(Actor* apShooter);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00608FC0 XB1.2.1 0x8239A438 PC1.2 0x00608DF0 PC1.1 0x005F8A40 PC1.0 0x005F8B10 XB1.0 ?.
    bool ProcessCollisionActor(bhkRigidBody* apArrowRB);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00609150 XB1.2.1 0x8239A600 PC1.2 0x00608F80 PC1.1 0x005FBB00 PC1.0 0x005FBBD0 XB1.0 ?.
    bool ProcessCollisionReference(bhkRigidBody* apArrowRB);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006095B0 XB1.2.1 0x8239ABA8 PC1.2 0x006093E0 PC1.1 0x005F8E90 PC1.0 0x005F8F60 XB1.0 ?.
    bool ProcessBounce(bhkRigidBody* apArrowRB);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006098C0 XB1.2.1 0x8239B0B0 PC1.2 0x006096F0 PC1.1 0x005F9140 PC1.0 0x005F9210 XB1.0 ?.
    bool ProcessSimulate(bhkRigidBody* apArrowRB);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060A640 XB1.2.1 0x82397EC8 PC1.2 0x0060A470 PC1.1 0x005FA510 PC1.0 0x005FA5E0 XB1.0 ?.
    void CollideActor(const NiPoint3& aContactPoint, const NiPoint3& aContactNormal, Actor* apCollidee);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0060B120 XB1.2.1 0x82398B70 PC1.2 0x0060AF50 PC1.1 0x005FAE70 PC1.0 0x005FAF40 XB1.0 ?.
    void CollideReference(const NiPoint3& aContactPoint, const NiPoint3& aContactNormal, TESObjectREFR* apCollidee, bhkRigidBody* apTargetBody);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00607B90 XB1.2.1 0x8239B3D8 PC1.2 0x006079C0 PC1.1 0x005F9270 PC1.0 0x005F9340 XB1.0 ?.
    static void DeleteAttachedArrows(TESObjectREFR* apRef, bool abInstant);
    // Name src: OR PDB
    static void DeleteAttachedArrows(NiAVObject*, bool);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00607F90 XB1.2.1 0x8239B9B0 PC1.2 0x00607DC0 PC1.1 0x005F9650 PC1.0 0x005F9720 XB1.0 ?.
    static void DeleteAttachedArrows(TESBoundObject* apForm, SInt32 aiCount, TESObjectREFR* apActor, bool abDelete, bool abStuckOnly);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ArrowProjectile::ArrowState GetState() { return eState; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetDamage() { return fDamage; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetSpeed() { return fSpeed; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetAddedToInventory() { return bAddedToInventory ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetPostForce() { return bPostForce ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Actor* GetShooter();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetState(ArrowProjectile::ArrowState aValue) { eState = aValue; }
};

void ClearArrowsStuckTo(void* apOwner, bool abDelete);

// Name src: inferred.
// FUNCTION PC1.2.1 0x006078C0 XB1.2.1 ? PC1.2 0x004CA300 PC1.1 0x00718F90 PC1.0 0x0076C340 XB1.0 ?.
void AlignedDelete(void*);

#endif
