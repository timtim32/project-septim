// File src: inferred.
// / hkAgent1nSector.
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_AGENT3_MACHINE_1N_HKAGENT1NTRACK_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_AGENT3_MACHINE_1N_HKAGENT1NTRACK_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkbase/memory/hkMemory.h>
#include <hkinternal/collide/agent3/hkAgent3.h>

// Type location src: inferred.
struct hkAgent1nSector
{
    enum { SECTOR_SIZE = 512, NET_SECTOR_SIZE = SECTOR_SIZE - 16 };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static HK_FORCE_INLINE void* operator new(hk_size_t nbytes) { return hkThreadMemory::getInstance().allocateChunkConstSize(nbytes, HK_MEMORY_CLASS_AGENT); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static HK_FORCE_INLINE void operator delete(void* p) { hkThreadMemory::getInstance().deallocateChunkConstSize(p, sizeof(hkAgent1nSector), HK_MEMORY_CLASS_AGENT); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkAgent1nSector() : m_bytesAllocated(0) {}

    int m_bytesAllocated;  // +0x0. Name src: inferred
    int m_pad0;  // +0x4. Name src: inferred
    int m_pad1;  // +0x8. Name src: inferred
    int m_pad2;  // +0xC. Name src: inferred
    unsigned char m_data[NET_SECTOR_SIZE];  // +0x10. Name src: inferred

    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void* getBegin() { return &m_data[0]; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int getCapacity() { return NET_SECTOR_SIZE; }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void* getEnd() { return &m_data[m_bytesAllocated]; }
};

// A 1n stream entry: the agent3 entry header plus the child shape key; padded to 0x10 bytes in the stream. Name src:
// TH1 PDB.
// Type location src: inferred.
struct hkAgent1nMachineEntry : public hkAgentEntry
{
    hkUint32 m_shapeKey;  // +0x8. Name src: inferred
};

// Type location src: inferred.
struct hkAgent1nMachinePaddedEntry : public hkAgent1nMachineEntry
{
#ifdef VIBLIVION  // entries are copied in 16-byte blocks: 24-byte entry + 8 = 32
    hkUint32 m_padUpTo16Bytes[2];
#else
    hkUint32 m_padUpTo16Bytes;  // +0xC. Name src: inferred
#endif
};

// Name src: TH1 PDB.
// Type location src: inferred.
struct hkAgent1nMachineTimEntry : public hkAgent1nMachineEntry
{
    hkReal m_timeOfSeparatingNormal;  // +0xC. Name src: inferred
    hkVector4 m_separatingNormal;  // +0x10. Name src: inferred
};

/* the track is the bare sector pointer array (an hkInplaceArray<hkAgent1nSector*, 1> inside hkBvTreeStreamAgent) */
typedef hkArray<hkAgent1nSector*> hkAgent1nTrack;

class hkCollisionDispatcher;
class hkContactMgr;
struct hkCollisionInput;

class hkCdBody;
class hkShapeCollection;

// The visitor argument record ( ; layout from the bvtree agents' updateShapeCollectionFilter, exact only as a
// temporary built inside the call expression, with this ctor-body store order and a sixth, unused dword). Name src:
// TDU PDB.
// Type location src: inferred.
struct hkAgent1nMachine_VisitorInput
{
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkAgent1nMachine_VisitorInput(const hkCdBody* a, const hkCdBody* b, const hkShapeCollection* shapes, const hkCollisionInput* input, hkContactMgr* mgr)
	{
		m_bodyA = a;
		m_bodyB = b;
		m_input = input;
		m_contactMgr = mgr;
		m_shapeCollection = shapes;
	}
	const hkCdBody* m_bodyA;  // +0x0. Name src: inferred
	const hkCdBody* m_bodyB;  // +0x4. Name src: inferred
	const hkShapeCollection* m_shapeCollection;  // +0x8. Name src: inferred
	const hkCollisionInput* m_input;  // +0xC. Name src: inferred
	hkContactMgr* m_contactMgr;  // +0x10. Name src: inferred
	unsigned int m_unused;  // +0x14. Name src: inferred
};
typedef void* (HK_CALL *hkAgent1nMachine_VisitorFunc)(hkAgent1nMachine_VisitorInput& input, hkAgent1nMachineEntry* entry, void* agentData);

void HK_CALL hkAgent1nMachine_Create(hkAgent1nTrack& track);
void HK_CALL hkAgent1nMachine_Destroy(hkAgent1nTrack& track, hkCollisionDispatcher* dispatcher, hkContactMgr* mgr);
void HK_CALL hkAgent1nMachine_InvalidateTim(hkAgent1nTrack& track, hkCollisionInput& input);
void HK_CALL hkAgent1nMachine_WarpTime(hkAgent1nTrack& track, float oldTime, float newTime, hkCollisionInput& input);
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00934DA0 XB1.2.1 ? PC1.2 0x0078D0C0 PC1.1 0x00827CD0 PC1.0 0x00827C50 XB1.0 ?.
void HK_CALL hkAgent1nMachine_UpdateShapeCollectionFilter(hkAgent1nTrack& track, hkAgent1nMachine_VisitorInput* input);
void HK_CALL hkAgent1nMachine_VisitAllAgents(hkAgent1nTrack& track, hkAgent1nMachine_VisitorInput* input, hkAgent1nMachine_VisitorFunc visitor);
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00934090 XB1.2.1 ? PC1.2 0x0078C3B0 PC1.1 0x00826FC0 PC1.0 0x00826F40 XB1.0 ?.
void* HK_CALL hkAgent1nMachine_UpdateShapeCollectionFilterVisitor(hkAgent1nMachine_VisitorInput& input, hkAgent1nMachineEntry* entry, void* agentData);

#endif
