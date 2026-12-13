// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkConstraint.h).
#ifndef BSHAVOK_BHKCONSTRAINT_H
#define BSHAVOK_BHKCONSTRAINT_H

#include "BSHavok/bhkEntity.h"
#include "BSHavok/bhkSerializable.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <hkdynamics/constraint/hkConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/world/hkWorldObject.h>
#include "Types.h"

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;
struct hkConstraintCinfo;

// CLASS bhkConstraint. Name src: EXE
class hkConstraintInstance;

class hkConstraintData;

// Type location src: OR PDB.
class bhkConstraint : public bhkSerializable
{
public:
    using bhkSerializable::GetCinfo;
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A07E0 XB1.2.1 0x827C02B8 PC1.2 0x006F8C30 PC1.1 0x00732A30 PC1.0 0x00732C00 XB1.0 ?.
    void GetCinfo(hkConstraintCinfo& arInfo);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkConstraintCinfo* QCinfoPtr() { bool bCreated; return (hkConstraintCinfo*)CreateCinfo(bCreated); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkConstraintData* GetData()
    {
        hkConstraintInstance* pc = **this;
        if (pc)
            return pc->getData();
        return pInfo ? *(hkConstraintData**)pInfo : 0;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkConstraintInstance* operator*() { return this ? (hkConstraintInstance*)phkObject : 0; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00539950 XB1.2.1 0x8228ED00 PC1.2 0x005399A0 PC1.1 0x0052E310 PC1.0 0x0052E8A0 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A0570 XB1.2.1 0x827BFD10 PC1.2 0x006F89C0 PC1.1 0x007327B0 PC1.0 0x00732980 XB1.0 ?.
    virtual void SethkObject(hkReferencedObject* aphkObject);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A0490 XB1.2.1 0x827BFB60 PC1.2 0x006F88E0 PC1.1 0x007326D0 PC1.0 0x007328A0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A0940 XB1.2.1 0x827BF850 PC1.2 0x006F8D90 PC1.1 0x00732B70 PC1.0 0x00732D40 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A03A0 XB1.2.1 0x827BFA80 PC1.2 0x006F87F0 PC1.1 0x00732600 PC1.0 0x007327D0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A03E0 XB1.2.1 0x827BFB00 PC1.2 0x006F8830 PC1.1 0x00732640 PC1.0 0x00732810 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A0760 XB1.2.1 0x827BFFF0 PC1.2 0x006F8BB0 PC1.1 0x00732980 PC1.0 0x00732B50 XB1.0 ?.
    virtual bool Remove();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A0610 XB1.2.1 0x827BFE40 PC1.2 0x006F8A60 PC1.1 0x00732850 PC1.0 0x00732A20 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A02C0 XB1.2.1 0x827BF948 PC1.2 0x006F8710 PC1.1 0x00732540 PC1.0 0x00732710 XB1.0 ?.
    virtual SInt32 LoadCInfo(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A0420 XB1.2.1 0x827BF540 PC1.2 0x006F8870 PC1.1 0x00732670 PC1.0 0x00732840 XB1.0 ?.
    virtual bool IsEqual(NiObject* apObject);
    // Havok world of the constraint's first entity.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A05E0 XB1.2.1 0x827BFDC0 PC1.2 0x006F8A30 PC1.1 0x00732820 PC1.0 0x007329F0 XB1.0 ?.
    virtual hkWorld* GethkWorld();
    // Moves the constraint into the given world, adding it to the Havok world.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A06E0 XB1.2.1 0x827BFF20 PC1.2 0x006F8B30 PC1.1 0x00732900 PC1.0 0x00732AD0 XB1.0 ?.
    virtual bool Add(class bhkWorld* apWorld);
    // Replaces entity A of the Havok constraint.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A04D0 XB1.2.1 0x827BFBF0 PC1.2 0x006F8920 PC1.1 0x00732710 PC1.0 0x007328E0 XB1.0 ?.
    virtual void SetEntityA(class hkEntity* apEntity);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A0500 XB1.2.1 0x827BFC58 PC1.2 0x006F8950 PC1.1 0x00732740 PC1.0 0x00732910 XB1.0 ?.
    virtual void SetEntityB(hkEntity* apEntity);
    // Entity A of the Havok constraint.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A0530 XB1.2.1 0x827BFCC0 PC1.2 0x006F8980 PC1.1 0x00732770 PC1.0 0x00732940 XB1.0 ?.
    virtual hkEntity* GethkEntityA();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008A0550 XB1.2.1 0x827BFCE8 PC1.2 0x006F89A0 PC1.1 0x00732790 PC1.0 0x00732960 XB1.0 ?.
    virtual hkEntity* GethkEntityB();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    class bhkEntity* GetEntityA()
    {
        hkWorldObject* pEntity = GethkEntityA();
        return pEntity ? (class bhkEntity*)pEntity->getUserData() : 0;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    class bhkEntity* GetEntityB()
    {
        hkWorldObject* pEntity = GethkEntityB();
        return pEntity ? (class bhkEntity*)pEntity->getUserData() : 0;
    }
    // Hooks the constraint to the world: with abFlag, adds entity B's owner (forcing it in, with a warning, when the
    // add is deferred) or retargets entity B to the world's fixed body; without it, drops a fixed-body entity B.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A0A70 XB1.2.1 0x827C0068 PC1.2 0x006F8EC0 PC1.1 0x00732C90 PC1.0 0x00732E60 XB1.0 ?.
    virtual bool ProcessEntityB(class bhkWorld* apWorld, bool abAdd);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A05B0 XB1.2.1 0x827BFD90 PC1.2 0x006F8A00 PC1.1 0x007327F0 PC1.0 0x007329C0 XB1.0 ?.
    virtual void Link(bool abAttach);
public:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A0320 XB1.2.1 0x827BF9E0 PC1.2 0x006F8770 PC1.1 0x00732590 PC1.0 0x00732760 XB1.0 ?.
    virtual void LinkObject(NiStream& arStream);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkConstraint() { ++iCount; }

    // Clones the wrapped Havok constraint into apDest through its cinfo.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A0860 XB1.2.1 0x827BF6F8 PC1.2 0x006F8CB0 PC1.1 0x00732AA0 PC1.0 0x00732C70 XB1.0 ?.
    void CopyMembers(bhkSerializable* pDest, NiCloningProcess& arCloneData);
    // FUNCTION PC1.2.1 0x008A0250 XB1.2.1 0x827BF4F0 PC1.2 0x006F86A0 PC1.1 0x007324E0 PC1.0 0x007326B0 XB1.0 ?.
    virtual ~bhkConstraint();

    // GLOBAL PC1.2.1 0x00BA7D4C XB1.2.1 ? PC1.2 0x00B9C74C PC1.1 0x00B62F44 PC1.0 0x00B492C4 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

class hkWorldObject;

// Head of the old (pre-versioned) on-disk constraint cinfos.
// Type location src: inferred.
// CLASS oldhkConstraintCinfo. Name src: OR PDB
struct oldhkConstraintCinfo
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline oldhkConstraintCinfo() {}  // 1.0/1.1 LoadOld leave the read buffer uninitialised
#else
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
    inline oldhkConstraintCinfo()
    {
        SetEntities(0, 0);
        m_userData = 0;
    }
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEntities(class hkEntity* apBodyA, class hkEntity* apBodyB)
    {
        m_bodyA = apBodyA;
        m_bodyB = apBodyB;
    }
    class hkEntity* m_bodyA;         // 00
    class hkEntity* m_bodyB;         // 04
    UInt32 m_userData;         // 08. Name src: OR PDB
};

#ifdef VIBLIVION
#include "TESShared/DiskLayout.h"
// Old constraint cinfos are 32-bit images: entity pointers and user data, then the subclass fields from +0xC.
#define VIBLIVION_OLD_CONSTRAINT_HEAD(T) \
    VIBLIVION_DISK_FIELD(T, m_bodyA, 0x0), VIBLIVION_DISK_FIELD(T, m_bodyB, 0x4), \
    VIBLIVION_DISK_FIELD(T, m_userData, 0x8)
void bhkReadOldConstraintCinfo64(NiStream& arStream, void* apInfo, UInt32 auiSize, const DiskField* apFields, UInt32 auiCount);
#endif
template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// Constraint data that wraps another one (malleable and breakable data) viewed through the shared child slot.
// Type location src: inferred.
// CLASS hkWrapperConstraintData. Name src: inferred
struct hkWrapperConstraintData : public hkConstraintData
{
    // Replaces the wrapped data, taking a reference on the new one.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008BED90 XB1.2.1 0x827D0A08 PC1.2 0x007170E0 PC1.1 0x007908B0 PC1.0 0x00790B40 XB1.0 ?.
    void SetWrapped(hkConstraintData* apChild);

    hkConstraintData* m_pChild;         // 0C. Name src: inferred
};

// Polymorphic constraint cinfo; the (empty) hkSerializableCinfo base sits at +4, after the vfptr.
// Type location src: OR PDB.
// CLASS hkConstraintCinfo. Name src: OR PDB.
struct hkConstraintCinfo : public hkSerializableCinfo
{
	friend class bhkConstraint;
	friend class hkBreakableConstraintCinfo;
	friend class hkMalleableConstraintCinfo;
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline hkConstraintCinfo()
    {
        pData = 0;
        pEntityA = 0;
        pEntityB = 0;
        ePriority = hkConstraintInstance::PRIORITY_PSI;
    }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline ~hkConstraintCinfo() { SetData(0); }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A07B0 XB1.2.1 0x827C0250 PC1.2 0x006F8C00 PC1.1 0x007329C0 PC1.0 0x00732B90 XB1.0 ?.
    virtual void CloneData(hkConstraintData* apData, NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A0C30 XB1.2.1 0x827C0380 PC1.2 0x006F9080 PC1.1 0x00732E30 PC1.0 0x00733000 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A0C80 XB1.2.1 0x827C03F8 PC1.2 0x006F90D0 PC1.1 0x00732E70 PC1.0 0x00733040 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A01F0 XB1.2.1 0x827BF4E0 PC1.2 0x006F8640 PC1.1 0x00732480 PC1.0 0x00732650 XB1.0 ?.
    virtual void LoadOld(NiStream& arStream, oldhkConstraintCinfo* apInfo);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual UInt32 CreateData(void) { return 0; }
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008A0D20 XB1.2.1 0x827C04D8 PC1.2 0x006F9170 PC1.1 0x00732F00 PC1.0 0x007330D0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);

    // Replaces the held constraint data, linking it back to this cinfo.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008A0200 XB1.2.1 0x827BF648 PC1.2 0x006F8650 PC1.1 0x00732490 PC1.0 0x00732660 XB1.0 ?.
    void SetData(hkConstraintData* apData);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEntities(hkEntity* apEntityA, hkEntity* apEntityB)
    {
        pEntityA = apEntityA;
        pEntityB = apEntityB;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEntities(bhkEntity* apEntityA, bhkEntity* apEntityB)
    {
        pEntityA = apEntityA ? static_cast<hkEntity*>(apEntityA->phkObject) : 0;
        pEntityB = apEntityB ? static_cast<hkEntity*>(apEntityB->phkObject) : 0;
    }

    hkConstraintData* pData;            // 04. Name src: OR PDB
    hkConstraintInstance::ConstraintPriority ePriority; // 08. Name src: OR PDB
protected:
    hkEntity* pEntityA;                 // 0C. Name src: OR PDB
    hkEntity* pEntityB;                 // 10. Name src: OR PDB
public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	hkConstraintData* GetData() { return pData; }
public:
	void SetEntityA(bhkEntity*);
public:
	void SetEntityA(hkEntity*);
public:
	void SetEntityB(bhkEntity*);
public:
	void SetEntityB(hkEntity*);
public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	hkEntity* GetEntityA() { return pEntityA; }
public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	hkEntity* GetEntityB() { return pEntityB; }
public:
};

#endif
