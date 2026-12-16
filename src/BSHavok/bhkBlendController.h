// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkBlendController.h).
#ifndef BSHAVOK_BHKBLENDCONTROLLER_H
#define BSHAVOK_BHKBLENDCONTROLLER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Types.h"

class NiAVObject;
class NiPoint3;
class NiStream;
class NiCloningProcess;

// Blend key record kept by bhkBlendController; layout unresolved.
// Type location src: FNV PDB.
// CLASS BLENDKEY. Name src: EXE
struct BLENDKEY
{
    // Type location src: OR PDB.
    enum NoInit { NO_INIT };
    float fTime;  // Name src: OR PDB
    float fGain;  // Name src: OR PDB
    float fVelGain;  // Name src: OR PDB

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BLENDKEY()
    {
        fTime = -1.0f;
        float fPercent = 0.0f;
        fVelGain = fPercent / 100.0f;
        fGain = fVelGain;
    }
    // Same defaults as the constructor; no retail caller left.
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x008AA460 XB1.2.1 ? PC1.2 F0x00702820 PC1.1 F0x00751FA0 PC1.0 F0x00751F60 XB1.0 ?.
    void Reset();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    explicit BLENDKEY(NoInit) {}

    bool operator==(const BLENDKEY& arOther) const;
    bool operator!=(const BLENDKEY& arOther) const;
};

template <>
void NiTLargeArray<BLENDKEY>::SetSize(UInt32 size);
template <>
void NiTLargeArray<BLENDKEY>::RemoveAll();
template <>
void NiTLargeArray<BLENDKEY>::SetAt(UInt32 index, const BLENDKEY& element);
// Not used for keys; keeps the explicit instantiation off the pointer-only generic RemoveAt.
template <>
BLENDKEY NiTLargeArray<BLENDKEY>::RemoveAt(UInt32 index);

class bhkBlendCollisionObject;
template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;
// CLASS bhkBlendController. Name src: EXE
class NiPoint2;
// Type location src: OR PDB.
class bhkBlendController : public NiTimeController
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x008B8350 XB1.2.1 ? PC1.2 F0x0097C950 PC1.1 F0x00729940 PC1.0 F0x007796E0 XB1.0 ?.
    virtual bool TargetIsRequiredType() const;
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008AB8A0 XB1.2.1 0x827B5918 PC1.2 0x00703C60 PC1.1 0x00753310 PC1.0 0x007532D0 XB1.0 ?.
    static void DoGetUp(NiAVObject* apObject, float afTime);
    // GLOBAL PC1.2.1 0x00B2EC58 XB1.2.1 ? PC1.2 0x00B24A70 PC1.1 0x00AE65C4 PC1.0 0x00AD0FB4 XB1.0 ?. Name src: OR PDB
    static float fMinVelGainS;
    // GLOBAL PC1.2.1 0x00B2EC54 XB1.2.1 ? PC1.2 0x00B24A6C PC1.1 0x00AE65C0 PC1.0 0x00AD0FB0 XB1.0 ?. Name src: OR PDB
    static float fMinHeirGainS;
    // GLOBAL PC1.2.1 0x00B2ED68 XB1.2.1 ? PC1.2 0x00B24B80 PC1.1 0x00AE66D0 PC1.0 0x00AD10C0 XB1.0 ?. Name src: OR PDB
    static NiPoint2 pHitBlendQuadA[32];
    // GLOBAL PC1.2.1 0x00B2EC68 XB1.2.1 ? PC1.2 0x00B24A80 PC1.1 0x00AE65D0 PC1.0 0x00AD0FC0 XB1.0 ?. Name src: OR PDB
    static NiPoint2 pHitBlendA[32];
    // GLOBAL PC1.2.1 0x00B2EEE8 XB1.2.1 ? PC1.2 0x00B24D00 PC1.1 0x00AE6850 PC1.0 0x00AD1240 XB1.0 ?. Name src: OR PDB
    static float pKnockDownBlendA[32];
    // GLOBAL PC1.2.1 0x00B2EE68 XB1.2.1 ? PC1.2 0x00B24C80 PC1.1 0x00AE67D0 PC1.0 0x00AD11C0 XB1.0 ?. Name src: OR PDB
    static float pGetUpBlendA[32];
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum BHKCONTROLLERFLAGS
    {
        CLEARKEYS_POS = 0x40,
        CLEARFORCE_POS = 0x80,
        RESTOREGAINS_POS = 0x100,
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QClearKeys() { return GetBit(CLEARKEYS_POS); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetClearKeys(bool abSet) { SetBit(abSet, CLEARKEYS_POS); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QClearForce();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetClearForce(bool abSet) { SetBit(abSet, CLEARFORCE_POS); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QRestoreGains() { return GetBit(RESTOREGAINS_POS); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRestoreGains(bool abSet) { SetBit(abSet, RESTOREGAINS_POS); }
    // GLOBAL PC1.2.1 0x00B2EC60 XB1.2.1 ? PC1.2 0x00B24A78 PC1.1 0x00AE65CC PC1.0 0x00AD0FBC XB1.0 ?. Name src: OR PDB
    static float fPassOutTime;
    // GLOBAL PC1.2.1 0x00B2EC5C XB1.2.1 ? PC1.2 0x00B24A74 PC1.1 0x00AE65C8 PC1.0 0x00AD0FB8 XB1.0 ?. Name src: OR PDB
    static float fPassOutForce;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008AA890 XB1.2.1 0x827B3F88 PC1.2 0x00702C50 PC1.1 0x00752380 PC1.0 0x00752340 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 0x008AA810 XB1.2.1 0x827B4470 PC1.2 0x00702BD0 PC1.1 0x00752310 PC1.0 0x007522D0 XB1.0 ?.
    bhkBlendController();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008AA920 XB1.2.1 0x827B4640 PC1.2 0x00702CE0 PC1.1 0x00752440 PC1.0 0x00752400 XB1.0 ?.
    static NiObject* CreateObject();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008AB9B0 XB1.2.1 0x827B5A38 PC1.2 0x00703D70 PC1.1 0x00753410 PC1.0 0x007533D0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008AA8A0 XB1.2.1 0x827B4570 PC1.2 0x00702C60 PC1.1 0x007523C0 PC1.0 0x00752380 XB1.0 ?.
    virtual bool IsEqual(NiObject* apObject);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00752390 PC1.0 0x00752350 XB1.0 ?.
    virtual inline ~bhkBlendController();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008AB440 XB1.2.1 0x827B52D8 PC1.2 0x00703800 PC1.1 0x00752ED0 PC1.0 0x00752E90 XB1.0 ?.
    static void DoKnockDown(NiAVObject* apObject, const NiPoint3& arDirection, bool abKill, float afTime, bool abNoForce);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008AB240 XB1.2.1 0x827B5040 PC1.2 0x00703600 PC1.1 0x00752CD0 PC1.0 0x00752C90 XB1.0 ?.
    static void DoGetUpRecursive(NiAVObject* apObject, float afTime);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008AB040 XB1.2.1 0x827B4DE0 PC1.2 0x00703400 PC1.1 0x00752AD0 PC1.0 0x00752A90 XB1.0 ?.
    static void DoHit(NiAVObject* apObject, float afTime, bool abQuad);
    // Game feel (procedural hit reactions): one body, not its subtree. Its gains dip from where they are to afGain /
    // afVelGain over afDip seconds, hold for afHold and return to 1 over afRecover. Never lowers a deeper dip.
    static void DoLocalHit(NiAVObject* apObject, float afGain, float afVelGain, float afDip, float afHold, float afRecover);
    // Empties the keys and resets the cached blend state.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008AA7F0 XB1.2.1 0x827B41A0 PC1.2 0x00702BB0 PC1.1 0x007522F0 PC1.0 0x007522B0 XB1.0 ?.
    void ClearKeys();
protected:
    // Interpolates both key values at afTime, walking the cached key index (+0x3C) forward.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008AA990 XB1.2.1 0x827B4688 PC1.2 0x00702D50 PC1.1 0x007524A0 PC1.0 0x00752460 XB1.0 ?.
    bool CalculateGain(float afTime, float& arGain, float& arVelGain);

public:
    // Appends a key and invalidates the cached blend state.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008AB000 XB1.2.1 0x827B4D80 PC1.2 0x007033C0 PC1.1 0x00752A90 PC1.0 0x00752A50 XB1.0 ?.
    void AddKey(const BLENDKEY& arKey);
    // Recomputes the blend range from the keys.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008AABE0 XB1.2.1 ? PC1.2 0x00702FA0 PC1.1 0x007526A0 PC1.0 0x00752660 XB1.0 ?.
    void FixStartAndEndTimes();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const BLENDKEY& GetKey(UInt32 auiIndex) { return pBlendKeyA.m_pBase[auiIndex]; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 NumKeys();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetNumKeys(UInt32 auiCount) { pBlendKeyA.SetSize(auiCount); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPriority(UInt32 auiPriority) { iPriority = auiPriority; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 QPriority() { return iPriority; }
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008AB710 XB1.2.1 0x827B5658 PC1.2 0x00703AD0 PC1.1 0x00753190 PC1.0 0x00753150 XB1.0 ?.
    void CopyMembers(bhkBlendController* pDest, NiCloningProcess& arCloneData);
public:
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008AAE50 XB1.2.1 0x827B4A08 PC1.2 0x00703210 PC1.1 0x007528E0 PC1.0 0x007528A0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008AAD60 XB1.2.1 0x827B4C00 PC1.2 0x00703120 PC1.1 0x007527F0 PC1.0 0x007527B0 XB1.0 ?.
    virtual void Update(float afTime);
protected:
    // Removes the blend controller of the target from its controller list.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008AA3E0 XB1.2.1 0x827B3F98 PC1.2 0x007027A0 PC1.1 0x00751F20 PC1.0 0x00751EE0 XB1.0 ?.
    bool ClearForceController();
    // Gives the collision object the stored blend values and resets them.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008AA420 XB1.2.1 ? PC1.2 0x007027E0 PC1.1 0x00751F60 PC1.0 0x00751F20 XB1.0 ?.
    void RestoreOriginalGains(bhkBlendCollisionObject* apCol);
public:
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008AB7B0 XB1.2.1 0x827B5780 PC1.2 0x00703B70 PC1.1 0x00753240 PC1.0 0x00753200 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008AACD0 XB1.2.1 0x827B4960 PC1.2 0x00703090 PC1.1 0x00752760 PC1.0 0x00752720 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);

protected:
    UInt32 iLastIndex;                       // 3C. Name src: OR PDB
   NiTLargeArray<BLENDKEY> pBlendKeyA;    // 40. Name src: OR PDB
    float fOriginalGain;                        // 58. Name src: OR PDB
    float fOriginalVelGain;                        // 5C. Name src: OR PDB
    UInt32 iPriority;                       // 60. Name src: OR PDB
public:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00754E90 XB1.2.1 ? PC1.2 F0x0091A450 PC1.1 F0x0072A010 PC1.0 F0x0072A250 XB1.0 ?.
    virtual void LinkObject(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00754EA0 XB1.2.1 ? PC1.2 F0x0097D400 PC1.1 F0x0072A020 PC1.0 F0x00780D70 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& arStream);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsTransformController() const;
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008AA7F0 XB1.2.1 0x827B41A0 PC1.2 0x00702BB0 PC1.1 0x007522F0 PC1.0 0x007522B0 XB1.0 ?.
inline void bhkBlendController::ClearKeys()
{
    pBlendKeyA.RemoveAll();
    iPriority = 0;
    fOriginalVelGain = -1.0f;
    fOriginalGain = -1.0f;
}

#endif
