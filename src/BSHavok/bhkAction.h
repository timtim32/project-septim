// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkAction.h).
#ifndef BSHAVOK_BHKACTION_H
#define BSHAVOK_BHKACTION_H

#include "BSHavok/bhkSerializable.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Types.h"

// Common head of every action cinfo.
// Type location src: FNV PDB.
// CLASS hkActionCinfo. Name src: OR PDB
struct hkActionCinfo : public hkSerializableCinfo  // Name src: OR PDB
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkActionCinfo() : m_userData(0) {}
#ifdef VIBLIVION  // copies hkAction::m_userData, which holds the bhkAction pointer
    hkUlong m_userData;                 // 00. Name src: OR PDB
#else
    unsigned int m_userData;            // 00. Name src: OR PDB
#endif
};

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// CLASS bhkAction. Name src: EXE
class hkAction;

// Type location src: OR PDB.
class bhkAction : public bhkSerializable
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089D940 XB1.2.1 ? PC1.2 F0x006F78A0 PC1.1 0x0072AD00 PC1.0 0x0072AFB0 XB1.0 ?.
    virtual hkWorld* GethkWorld();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkAction* operator*() { return this ? (hkAction*)phkObject : 0; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0047DDB0 XB1.2.1 0x821AD540 PC1.2 0x0047DBE0 PC1.1 0x00476470 PC1.0 0x00476550 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089DA00 XB1.2.1 0x827AA080 PC1.2 0x006F5E20 PC1.1 0x0072ADB0 PC1.0 0x0072B060 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0089D6F0 XB1.2.1 0x8267F628 PC1.2 F0x009744E0 PC1.1 F0x00777F10 PC1.0 F0x0072AB50 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089D910 XB1.2.1 0x827A9F18 PC1.2 0x006F5D50 PC1.1 0x0072ACD0 PC1.0 0x0072AF80 XB1.0 ?.
    virtual void Link(bool abAttach);
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkAction() { ++iCount; }
    // Adds the action to a world, leaving any other world first.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089D960 XB1.2.1 0x827A9F70 PC1.2 0x006F5D80 PC1.1 0x0072AD20 PC1.0 0x0072AFD0 XB1.0 ?.
    virtual bool Add(class bhkWorld* apWorld);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089D9C0 XB1.2.1 0x827AA010 PC1.2 0x006F5DE0 PC1.1 0x0072AD80 PC1.0 0x0072B030 XB1.0 ?.
    virtual bool Remove();
    // FUNCTION PC1.2.1 0x0089D870 XB1.2.1 0x827A9E98 PC1.2 0x006F5CB0 PC1.1 0x0072AC40 PC1.0 0x0072AEF0 XB1.0 ?.
    virtual ~bhkAction();

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089D8E0 XB1.2.1 0x827A9EE8 PC1.2 0x006F5D20 PC1.1 0x0072ACA0 PC1.0 0x0072AF50 XB1.0 ?.
    void GetCinfo(hkActionCinfo& arInfo);

    // GLOBAL PC1.2.1 0x00BA7D00 XB1.2.1 ? PC1.2 0x00B9C700 PC1.1 0x00B62A08 PC1.0 0x00B48D88 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;
};

#endif
