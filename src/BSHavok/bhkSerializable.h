// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkSerializable.h).
#ifndef BSHAVOK_BHKSERIALIZABLE_H
#define BSHAVOK_BHKSERIALIZABLE_H

#include "BSHavok/bhkRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Types.h"
#include "OblivionVersion.h"

// 1.2 declares the Havok cinfo default ctors throw(): callers lose the EH frame around new.
// 1.0/1.1 declare them without it.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
#define BHK_CINFO_NOTHROW throw()
#else
#define BHK_CINFO_NOTHROW
#endif


#include "Types.h"

// CLASS hkSerializableCinfo. Name src: OR PDB
// hkConstraintCinfo and the second base of bhkWorldCinfo)
// Type location src: FNV PDB.
class hkSerializableCinfo
{
public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	hkSerializableCinfo() {}
};

class hkSerializableCinfo;
class hkWorld;
struct hkConstraintCinfo;
class NiCloningProcess;

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

#ifdef VIBLIVION
// x64 port: reads a cinfo's 32-bit .nif image into the 64-bit struct.
class NiStream;
void bhkReadCinfoImage64(NiStream& arStream, const char* apClassName, void* apInfo, SInt32 aiSize);
#endif

// Type location src: OR PDB.
// CLASS bhkSerializable. Name src: EXE
class bhkSerializable : public bhkRefObject
{
public:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006E7270 XB1.2.1 0x826910B0 PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 0x0072AB40 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0047DD80 XB1.2.1 0x821AD4D0 PC1.2 0x0047DBB0 PC1.1 0x00476440 PC1.0 0x00476520 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkSerializable() : pInfo(0) {}
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089D820 XB1.2.1 0x827AA4A0 PC1.2 0x006F5C60 PC1.1 0x0072A9C0 PC1.0 0x0072AC70 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089D650 XB1.2.1 0x827AA178 PC1.2 0x006F5AA0 PC1.1 0x0072A820 PC1.0 0x0072AAB0 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089D6F0 XB1.2.1 ? PC1.2 F0x009744E0 PC1.1 F0x00777F10 PC1.0 0x0072AB50 XB1.0 ?.
    virtual bool IsEqual(NiObject* apObject);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089D6C0 XB1.2.1 0x827AA1C8 PC1.2 0x006F5B10 PC1.1 0x0072A890 PC1.0 0x0072AB20 XB1.0 ?.
    virtual void LinkObject(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0089D7B0 XB1.2.1 0x827AA400 PC1.2 0x006F5BF0 PC1.1 0x0072A960 PC1.0 0x0072AC10 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void GetCinfo(hkSerializableCinfo& arInfo)
    {
    }
    // Havok world of the wrapped object, or 0.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual hkWorld* GethkWorld() { return 0; }
    // Links the object into a world. Name src: OR PDB
    // Shared exe stubs behind declared virtuals (tools/vtable_name_slots.py --define).
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
    virtual bool Add(class bhkWorld * apWorld) { return false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool Remove(void) { return false; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008B6950 XB1.2.1 0x827C1C20 PC1.2 F0x00707970 PC1.1 F0x00757FB0 PC1.0 F0x0079AC60 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0091FEA0 XB1.2.1 ? PC1.2 F0x0060E1E0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
    virtual UInt32 QCinfoSize() { return 0x1; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089D670 XB1.2.1 0x827AA2E0 PC1.2 0x006F5AC0 PC1.1 0x0072A840 PC1.0 0x0072AAD0 XB1.0 ?.
    virtual SInt32 LoadCInfo(NiStream& arStream);
    virtual void Init(hkSerializableCinfo* apInfo) = 0;
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated) = 0;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkSerializableCinfo* QCinfoPtr() { bool bCreated; return (hkSerializableCinfo*)CreateCinfo(bCreated); }
protected:
    // Releases the Havok object and unloads; every bhk destructor calls it (non-virtually)
    // before decrementing its class instance counter.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0089D700 XB1.2.1 0x827AA218 PC1.2 0x006F5B40 PC1.1 0x0072A8B0 PC1.0 0x0072AB60 XB1.0 ?.
    virtual void Kill();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089D720 XB1.2.1 0x827AA278 PC1.2 0x006F5B60 PC1.1 0x0072A8D0 PC1.0 0x0072AB80 XB1.0 ?.
    virtual void PostInit(hkSerializableCinfo* apInfo);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0089D730 XB1.2.1 0x827AA360 PC1.2 0x006F5B70 PC1.1 0x0072A8E0 PC1.0 0x0072AB90 XB1.0 ?.
    virtual void SethkObject(hkReferencedObject* aphkObject);
    // FUNCTION PC1.2.1 0x0089D780 XB1.2.1 0x827AA290 PC1.2 0x006F5BC0 PC1.1 0x0072A930 PC1.0 0x0072ABE0 XB1.0 ?.
    virtual ~bhkSerializable();

protected:
    // Clones the wrapped Havok object into apDest through its cinfo.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0089D610 XB1.2.1 0x827AA0F8 PC1.2 0x006F5A60 PC1.1 0x0072A7E0 PC1.0 0x0072AA70 XB1.0 ?.
    void CopyMembers(bhkSerializable* pDest, NiCloningProcess& arCloneData);

    // Name src: inferred
    hkSerializableCinfo* pInfo;  // 0x0C. Name src: OR PDB

public:
    // Serializes cloning of Havok-backed objects.
    // GLOBAL PC1.2.1 0x00BA7C80 XB1.2.1 ? PC1.2 0x00B9C680 PC1.1 0x00B62980 PC1.0 0x00B48D00 XB1.0 ?. Name src: OR PDB
    static NiCriticalSection CloneCrit;
};

#endif
