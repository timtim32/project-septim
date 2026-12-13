// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkinternal/collide/agent3/machine/nn/hkAgentNnTrack.h).
#ifndef HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_AGENT3_MACHINE_NN_HKAGENTNNTRACK_H
#define HK_SDK_PHYSICS_HKINTERNAL_COLLIDE_AGENT3_MACHINE_NN_HKAGENTNNTRACK_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkinternal/collide/agent3/hkAgent3.h>

class hkCollidable;
class hkContactMgr;
class hkLinkedCollidable;
struct hkAgentNnTrack;
/* hkAgentNnEntry (+ padded/TIM entries), hkAgentNnSector: formerly inferred headers; the PDBs list hkagentnntrack.h, hkagentnnmachine.h and hklinkedcollidable.h in nn/, no entry/sector headers */
// Type location src: inferred.
struct hkAgentNnEntry : public hkAgentEntry
{
    // Name src: TDU PDB; body from 5.1 hkpAgentNnTrack.h.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCollidable* getCollidableA() { return reinterpret_cast<hkCollidable*>(m_collidable[0]); }
    // Name src: TDU PDB; body from 5.1 hkpAgentNnTrack.h.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkCollidable* getCollidableB() { return reinterpret_cast<hkCollidable*>(m_collidable[1]); }
    unsigned char m_collisionQualityIndex;  // +0x8. Name src: OR PDB
    unsigned char m_padding[3];  // +0x9. Name src: inferred
    unsigned short m_agentIndexOnCollidable[2];  // +0xC. Name src: OR PDB
    hkContactMgr* m_contactMgr;  // +0x10. Name src: OR PDB
    hkLinkedCollidable* m_collidable[2];  // +0x14. Name src: OR PDB
};

// The 3.1 Nn stream puts the agent data at the same +0x20 / +0x30. Name src: TH1 PDB.
// Type location src: inferred.
struct hkAgentNnMachinePaddedEntry : public hkAgentNnEntry
{
#ifdef VIBLIVION  // the stream copies entries in 16-byte blocks: 48-byte entry header + 16 = 64
    hkUint32 m_padOutTo16BytesAlignment[4];
#else
    hkUint32 m_padOutTo16BytesAlignment;  // +0x1C. Name src: inferred
#endif
};

// Type location src: inferred.
struct hkAgentNnMachineTimEntry : public hkAgentNnEntry
{
    hkReal m_timeOfSeparatingNormal;  // +0x1C. Name src: inferred
    hkVector4 m_separatingNormal;  // +0x20. Name src: inferred
};


// Type location src: inferred.
struct hkAgentNnSector
{
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_AGENT, hkAgentNnSector)  /* memory class from directory: verify */
    // Name src: TDU PDB; body from 5.1 hkpAgentNnTrack.h.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE hkAgentNnEntry* getBegin() { return reinterpret_cast<hkAgentNnEntry*>(&m_data[0]); }
    // Name src: TDU PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkAgentNnEntry* getEnd(const hkAgentNnTrack&);
    char m_data[1];  // +0x0. Name src: OR PDB
};


// Type location src: TDU PDB.
// CLASS hkAgentNnTrack. Name src: TDU PDB
struct hkAgentNnTrack
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkAgentNnTrack(int, int);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(HK_MEMORY_CLASS_AGENT, hkAgentNnTrack)  /* memory class from directory: verify */
    HK_FORCE_INLINE ~hkAgentNnTrack() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE int getSectorSize(int sectorIndex) const { return (sectorIndex + 1 == m_sectors.getSize()) ? m_bytesUsedInLastSector : m_sectorSize; }
    hkInplaceArray<hkAgentNnSector*,1> m_sectors;  // +0x0. Name src: OR PDB
    unsigned int m_bytesUsedInLastSector;  // +0x10. Name src: OR PDB
    unsigned short m_agentSize;  // +0x14. Name src: OR PDB
    unsigned short m_sectorSize;  // +0x16. Name src: OR PDB
};


// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkAgentNnEntry* hkAgentNnSector::getEnd(const hkAgentNnTrack& track)
{
    return hkAddByteOffset(getBegin(), track.m_sectorSize);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkAgentNnTrack::hkAgentNnTrack(int bytesPerAgent, int sectorSize)
{
    m_agentSize = static_cast<hkUint16>(bytesPerAgent);
    m_sectorSize = static_cast<hkUint16>(sectorSize);
    m_bytesUsedInLastSector = m_sectorSize;
}

#endif
