// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/MagicProjectile.h).
#ifndef OBLIVION_MAGICPROJECTILE_H
#define OBLIVION_MAGICPROJECTILE_H

#include "Oblivion/AI/MobileObject.h"
#include "Types.h"

class bhkRigidBody;

class MagicCaster;
class MagicLight;
class NiAVObject;
class MagicItem;
class EffectItem;
class EffectSetting;
class MagicTarget;
class ActiveEffect;
class TESObjectREFR;
class TESAmmo;
class EffectSetting;

// Type location src: OR PDB.
// CLASS MagicProjectile. Name src: EXE
class MagicProjectile : public MobileObject
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    friend class CombatController;
    friend class MagicBoltProjectile;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCaster(MagicCaster* a) { pCaster = a; }
    // Magic tracking limit, the complex-scene one while the scene is complex.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00612930 XB1.2.1 ? PC1.2 0x006125F0 PC1.1 0x00601CF0 PC1.0 0x00601D90 XB1.0 ?.
    static float GetProjectileTrackingLimit();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0069FBF0 XB1.2.1 0x8245B5E0 PC1.2 0x0069F7C0 PC1.1 0x00688130 PC1.0 0x00688450 XB1.0 ?.
    static NiAVObject* Clone3D(const char* apFilename);
private:
    // GLOBAL PC1.2.1 0x00B3C0CC XB1.2.1 ? PC1.2 0x00B3C0CC PC1.1 0x00AFF760 PC1.0 0x00AE5DD8 XB1.0 ?. Name src: OR PDB
    static TESBoundObject* pDummyObjectRef;
    // GLOBAL PC1.2.1 0x00B3C0D0 XB1.2.1 ? PC1.2 0x00B3C0D0 PC1.1 0x00AFF764 PC1.0 0x00AE5DDC XB1.0 ?. Name src: OR PDB
    static float fProjectileTracker;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void RemoveTrackedProjectile(float afTrackingMult)
    {
        float amount = 0.0f > afTrackingMult ? 0.0f : afTrackingMult;
        fProjectileTracker = fProjectileTracker - amount;
    }
    // Counts a projectile not cast by the player into the tracker. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void AddTrackedProjectile(const float& afMult);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void Update(float afDelta) {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069F1D0 XB1.2.1 ? PC1.2 0x0069EDA0 PC1.1 0x00687970 PC1.0 0x00687C90 XB1.0 ?.
    virtual void Collide(NiPoint3 aContactPoint, bhkRigidBody* apTargetBody, TESObjectREFR* apCollidee, bool abFizzle);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
    virtual void AddAreaTarget(MagicTarget* apTarget, ActiveEffect* apActiveEffect) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00696BF0 XB1.2.1 0x82453238 PC1.2 0x00696550 PC1.1 0x0067F5A0 PC1.0 0x0067F8C0 XB1.0 ?.
    virtual bool IsActive();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void BuildAreaEffectGeometry() {}
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069F280 XB1.2.1 0x8245BD28 PC1.2 0x0069EE50 PC1.1 0x00687B70 PC1.0 0x00687E90 XB1.0 ?.
    virtual bool CheckDeletedCaster(MagicCaster* apCaster);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00738500 XB1.2.1 ? PC1.2 F0x00694900 PC1.1 F0x0044A7A0 PC1.0 F0x00772FC0 XB1.0 ?.
    virtual bool CheckAddTarget(MagicTarget* apSpellTarget, ActiveEffect* apEffect) { return true; }
    // Whether the projectile may be dropped from its list (true here; bolts override).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool PostProcess() { return true; }
    // FUNCTION PC1.2.1 0x0069FA60 XB1.2.1 0x8245B0E8 PC1.2 0x0069F630 PC1.1 0x00687F50 PC1.0 0x00688270 XB1.0 ?.
    virtual ~MagicProjectile();
protected:
    // FUNCTION PC1.2.1 0x0069F2B0 XB1.2.1 0x8245AED0 PC1.2 0x0069EE80 PC1.1 0x00687D80 PC1.0 0x006880A0 XB1.0 ?.
    MagicProjectile();
    // Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0069F360 XB1.2.1 0x8245AF90 PC1.2 0x0069EF30 PC1.1 0x00687E30 PC1.0 0x00688150 XB1.0 ?.
    MagicProjectile(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apDominantEffect,
        EffectSetting* apAVEffect, NiPoint3 aOrigin, NiPoint3 aRotation);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069F740 XB1.2.1 0x8245BA18 PC1.2 0x0069F310 PC1.1 0x00687980 PC1.0 0x00687CA0 XB1.0 ?.
    virtual UInt16 GetSaveSize(UInt32 mask);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0069F770 XB1.2.1 0x8245BA78 PC1.2 0x0069F340 PC1.1 0x006879B0 PC1.0 0x00687CD0 XB1.0 ?.
    virtual void SaveGame(UInt32 mask);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069F800 XB1.2.1 0x8245BB40 PC1.2 0x0069F3D0 PC1.1 0x00687A40 PC1.0 0x00687D60 XB1.0 ?.
    virtual void LoadGame(UInt32 mask, UInt32 unk);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0069F100 XB1.2.1 0x8245B4C8 PC1.2 0x0069ECD0 PC1.1 0x006878A0 PC1.0 0x00687BC0 XB1.0 ?.
    virtual TESBoundObject* GetObjectReference();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0069FD40 XB1.2.1 0x8245B700 PC1.2 0x0069F910 PC1.1 0x006882A0 PC1.0 0x006885C0 XB1.0 ?.
    virtual NiAVObject* Load3D();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069F1E0 XB1.2.1 0x8245BBF8 PC1.2 0x0069EDB0 PC1.1 0x00687AD0 PC1.0 0x00687DF0 XB1.0 ?.
    virtual void InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0069F190 XB1.2.1 0x8245B568 PC1.2 0x0069ED60 PC1.1 0x00687930 PC1.0 0x00687C50 XB1.0 ?.
    virtual bool ChangeProcessLevel();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0069FB80 XB1.2.1 0x8245B918 PC1.2 0x0069F750 PC1.1 0x006880F0 PC1.0 0x00688410 XB1.0 ?.
    virtual void SetDisplayGeometry(bool arg);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0069F060 XB1.2.1 0x8245B230 PC1.2 0x0069EC30 PC1.1 0x006875C0 PC1.0 0x006878E0 XB1.0 ?.
    virtual void Process(float afDelta);

    // Creates the projectile of an effect and adds it to the process lists.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0069F490 XB1.2.1 0x8245B2B0 PC1.2 0x0069F060 PC1.1 0x00687660 PC1.0 0x00687980 XB1.0 ?.
    static void Launch(MagicCaster* apCaster, NiAVObject* apData3D, MagicLight* apLight, MagicItem* apSpell,
        EffectItem* apDominantEffect, EffectSetting* apAVEffect, NiPoint3 aOrigin, NiPoint3 aRotation);
    // Detaches the area display node.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0069F6D0 XB1.2.1 ? PC1.2 0x0069F2A0 PC1.1 0x00688060 PC1.0 0x00688380 XB1.0 ?.
    void KillAreaEffectGeometry();
    // Hits the first reference between the player's eye and the projectile.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0069FF10 XB1.2.1 0x8245BD98 PC1.2 0x0069FAE0 PC1.1 0x00688450 PC1.0 0x00688770 XB1.0 ?.
    void CheckShotBehindWall();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069F880 XB1.2.1 0x8245C0E0 PC1.2 0x0069F450 PC1.1 0x00687BA0 PC1.0 0x00687EC0 XB1.0 ?.
    void ApplyCollisionForce(NiPoint3 aContactPoint, NiPoint3 aDirection, bhkRigidBody* apTargetBody);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MagicCaster* GetCaster() { return pCaster; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    MagicItem* GetSpell() { return pSpell; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    EffectSetting* GetAVEffect() { return pAVEffect; }

protected:
    float fSpeed;  // 5C. speed. Name src: OR PDB
    float fDistanceMoved;  // 60. distance travelled. Name src: OR PDB
private:
    float fAge;  // 64. seconds alive. Name src: OR PDB
    MagicCaster* pCaster;           // 68. Name src: OR PDB
    MagicItem* pSpell;          // 6C. Name src: OR PDB
    EffectItem* pDominantEffect;            // 70. Name src: OR PDB
    EffectSetting* pAVEffect;  // 74. Name src: OR PDB
    float fLastUpdate;  // 78. process time of the last update. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsProjectile() { return true; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsTransient() { return true; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void Revert(UInt32 aiFlags)
    {
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069FD20 XB1.2.1 ? PC1.2 0x0069F8F0 PC1.1 0x00688280 PC1.0 0x006885A0 XB1.0 ?.
    static NiAVObject* Clone3D(EffectSetting* effect);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    EffectItem* GetDominantEffect() { return pDominantEffect; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetAge() { return fAge; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetLastUpdate();
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00696BF0 XB1.2.1 0x82453238 PC1.2 0x00696550 PC1.1 0x0067F5A0 PC1.0 0x0067F8C0 XB1.0 ?.
inline bool MagicProjectile::IsActive()
{
    return !GetDelete();
}

#endif
