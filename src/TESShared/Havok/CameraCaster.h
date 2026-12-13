// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Havok/CameraCaster.h).
#ifndef TESSHARED_HAVOK_CAMERACASTER_H
#define TESSHARED_HAVOK_CAMERACASTER_H

#ifndef VIBLIVION
#include <control.h>
#include <dinput.h>
#include <dsound.h>
#endif
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include <intrin.h>
#include "BSShared/XInputManager.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Misc/controls.h"
#ifndef VIBLIVION
#include <strmif.h>
#endif
#include "TESShared/ActorValue.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/Package.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESObjectDOOR.h"
#include "TESShared/TESQuest.h"
#include "Oblivion/Audio/TESGameSound.h"
#include "Oblivion/Audio/AudioManager.h"
#include "TESShared/IOManager.h"

class bhkSimpleShapePhantom;

// Player data created on resurrection.
// Type location src: OR PDB.
// CLASS CameraCaster. Name src: OR PDB
class CameraCaster
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00532BC0 XB1.2.1 ? PC1.2 0x00532820 PC1.1 0x00527540 PC1.0 0x00527A50 XB1.0 ?.
    CameraCaster(float afRadius, UInt32 aiGroup);
    // FUNCTION PC1.2.1 0x00532180 XB1.2.1 ? PC1.2 0x00531DD0 PC1.1 0x00526A20 PC1.0 0x00526F90 XB1.0 ?.
    ~CameraCaster();
protected:
    // Builds the Havok objects.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00532370 XB1.2.1 0x82286040 PC1.2 0x00531FD0 PC1.1 0x00526CE0 PC1.0 0x005271F0 XB1.0 ?.
    void Init(float afRadius, UInt32 aiGroup);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00531F10 XB1.2.1 0x822865D8 PC1.2 F0x00538B10 PC1.1 0x00526B20 PC1.0 0x0052DAA0 XB1.0 ?.
    bhkWorld* GetWorld();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00531E90 XB1.2.1 0x82286520 PC1.2 0x00531AE0 PC1.1 0x00526AB0 PC1.0 0x00527020 XB1.0 ?.
    void Add(bhkWorld* apWorld);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void Remove() { Add(0); }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005326B0 XB1.2.1 0x82286298 PC1.2 0x00532310 PC1.1 0x00527080 PC1.0 0x00527590 XB1.0 ?.
    bool Pick(NiPoint3& arFrom, NiPoint3& arTo, struct hkRootCdPoint& arPoint);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005328B0 XB1.2.1 0x82286638 PC1.2 0x00532510 PC1.1 0x00527270 PC1.0 0x00527780 XB1.0 ?.
    bool KeepOutOfCharacter(class bhkCharacterController* apController, NiPoint3& arPoint, float afRadius, float afScaleOffset);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00531E80 XB1.2.1 ? PC1.2 0x00531AD0 PC1.1 0x00526AA0 PC1.0 0x00527010 XB1.0 ?.
    void SetPlayerGroup(UInt32 aiGroup);

protected:
    NiPointer<bhkSimpleShapePhantom> spPlayerShapePhantom; // 00. Name src: OR PDB
    NiPointer<bhkSimpleShapePhantom> spHorseShapePhantom;  // 04. Name src: OR PDB
};

#endif // TESSHARED_HAVOK_CAMERACASTER_H
