// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkRigidBodyT.h).
#ifndef BSHAVOK_BHKRIGIDBODYT_H
#define BSHAVOK_BHKRIGIDBODYT_H

#include "BSHavok/bhkRigidBody.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Types.h"

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// CLASS bhkRigidBodyT. Name src: EXE
class hkRigidBody;

// Type location src: OR PDB.
class bhkRigidBodyT : public bhkRigidBody
{
	friend class bhkUtilFunctions;
	friend class ArrowProjectile;
	friend class bhkWorld;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkRigidBody* operator*() { return this ? (hkRigidBody*)phkObject : 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void GetLocalPos(NiPoint3& arPos);
    // Name src: OR PDB
    const hkVector4& GetLocalPos();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const hkQuaternion& GetLocalRot();
#ifdef VIBLIVION
    const hkVector4& QLocalPos() const { return LocalPos; }   // the interpolated draw (bhkCollisionObject) undoes it
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void GetLocalRot(NiQuaternion& arRot);
    using bhkRigidBody::GetCinfo;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetCinfo(bhkRigidBodyCinfo& arInfo);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008B8E60 XB1.2.1 0x827C87C0 PC1.2 0x007111E0 PC1.1 0x0076E2F0 PC1.0 0x0076E610 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B9900 XB1.2.1 0x827C9410 PC1.2 0x00711C80 PC1.1 0x0076EC80 PC1.0 0x0076EFA0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B96D0 XB1.2.1 0x827C91D8 PC1.2 0x00711A50 PC1.1 0x0076EA80 PC1.0 0x0076EDA0 XB1.0 ?.
    explicit bhkRigidBodyT(bhkRigidBody* apBody);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkRigidBodyT();
    // FUNCTION PC1.2.1 0x008B8DF0 XB1.2.1 0x827C87D0 PC1.2 0x00711170 PC1.1 0x0076E290 PC1.0 0x0076E5B0 XB1.0 ?.
    virtual ~bhkRigidBodyT();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008B97A0 XB1.2.1 0x827C9320 PC1.2 0x00711B20 PC1.1 0x0076EB40 PC1.0 0x0076EE60 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B9820 XB1.2.1 0x827C9368 PC1.2 0x00711BA0 PC1.1 0x0076EBB0 PC1.0 0x0076EED0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B8F40 XB1.2.1 0x827C87B8 PC1.2 0x007112C0 PC1.1 0x0076E3E0 PC1.0 0x0076E700 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);

    // Moves the body so that its local offset lands on the given position.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B92C0 XB1.2.1 0x827C8D80 PC1.2 0x00711640 PC1.1 0x0076E6F0 PC1.0 0x0076EA10 XB1.0 ?.
    virtual void SetPosition(const hkVector4& arPos);
    // Moves and rotates the body so that its local offset and rotation land on the given values.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B9400 XB1.2.1 0x827C8EB8 PC1.2 0x00711780 PC1.1 0x0076E810 PC1.0 0x0076EB30 XB1.0 ?.
    virtual void SetPosRot(const hkVector4& arPos, const hkQuaternion& arRot);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B9000 XB1.2.1 0x827C8AC0 PC1.2 0x00711380 PC1.1 0x0076E490 PC1.0 0x0076E7B0 XB1.0 ?.
    virtual void SetRotation(const hkQuaternion& arRot);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B9540 XB1.2.1 0x827C9008 PC1.2 0x007118C0 PC1.1 0x0076E920 PC1.0 0x0076EC40 XB1.0 ?.
    virtual NiAVObject* CreateDisplayGeometry(NiNode* apNode);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B9150 XB1.2.1 0x827C8C30 PC1.2 0x007114D0 PC1.1 0x0076E590 PC1.0 0x0076E8B0 XB1.0 ?.
    virtual hkVector4& GetPosition(hkVector4& arPos);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B8FB0 XB1.2.1 0x827C8A10 PC1.2 0x00711330 PC1.1 0x0076E450 PC1.0 0x0076E770 XB1.0 ?.
    virtual hkQuaternion& GetRotation(hkQuaternion& arRot);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B9050 XB1.2.1 0x827C8B48 PC1.2 0x007113D0 PC1.1 0x0076E4C0 PC1.0 0x0076E7E0 XB1.0 ?.
    virtual hkVector4& GetCenterOfMassInWorld(hkVector4& arCOM);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B90C0 XB1.2.1 0x827C8BC0 PC1.2 0x00711440 PC1.1 0x0076E510 PC1.0 0x0076E830 XB1.0 ?.
    virtual hkTransform& GetTransform(hkTransform& arTrans);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B8F50 XB1.2.1 0x827C8988 PC1.2 0x007112D0 PC1.1 0x0076E3F0 PC1.0 0x0076E710 XB1.0 ?.
    virtual void PostInit(hkSerializableCinfo* arInfo);
public:
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B8EF0 XB1.2.1 0x827C88F0 PC1.2 0x00711270 PC1.1 0x0076E390 PC1.0 0x0076E6B0 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B8E70 XB1.2.1 0x827C8850 PC1.2 0x007111F0 PC1.1 0x0076E300 PC1.0 0x0076E620 XB1.0 ?.
    void CopyMembers(bhkSerializable* pDest, NiCloningProcess& arCloneData);

    // Shapes need 16 byte alignment; the pad byte sits in front of the object.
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
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void operator delete(void* Ptr)
    {
        if (Ptr)
            g_formHeap.FreeIfNotNull((UInt8*)Ptr - ((UInt8*)Ptr)[-1]);
    }

    // GLOBAL PC1.2.1 0x00BA8014 XB1.2.1 ? PC1.2 0x00B9CA14 PC1.1 0x00B63A50 PC1.0 0x00B49DD8 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;

protected:
    // Local rotation quaternion ("Local Rot") and local position ("Local Pos"); the cinfo calls them the other way round.
    hkQuaternion LocalRot;                 // 20. Name src: OR PDB
    hkVector4 LocalPos;              // 30. Name src: OR PDB
};

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkRigidBodyT::GetCinfo(bhkRigidBodyCinfo& arInfo)
{
    bhkRigidBody::GetCinfo(arInfo);
    arInfo.GetHK().m_rotation.m_vec.getQuad() = LocalRot.m_vec.getQuad();
    arInfo.GetHK().m_position.getQuad() = LocalPos.getQuad();
}

#endif
