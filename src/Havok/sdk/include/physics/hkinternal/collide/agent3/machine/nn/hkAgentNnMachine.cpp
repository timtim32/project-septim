// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkAgentNnMachine.obj).
// Streamed-agent time-warp dispatch.

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/hkBase.h>
#include <hkbase/memory/hkMemory.h>
#include <hkbase/string/hkString.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/agent/hkCollisionAgent.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/agent/hkCollisionQualityInfo.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/hkShape.h>
#include <hkinternal/collide/agent3/hkAgent3.h>
#include <hkinternal/collide/agent3/machine/nn/hkAgentNnMachine.h>
#include <hkinternal/collide/agent3/machine/nn/hkAgentNnTrack.h>
#include <hkinternal/collide/agent3/machine/nn/hkLinkedCollidable.h>
#include <hkmath/basetypes/hkMotionState.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkSweptTransformUtil.h>
#include <hkmath/linear/hkTransform.h>

#ifdef VIBLIVION  // agent streams are copied in 16-byte blocks (hkString::memCpy16)
static_assert((sizeof(hkAgentNnMachinePaddedEntry) & 15) == 0, "hkAgentNnMachinePaddedEntry must be a multiple of 16 bytes");
static_assert((sizeof(hkAgentNnMachineTimEntry) & 15) == 0, "hkAgentNnMachineTimEntry must be a multiple of 16 bytes");
#endif


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E6630 XB1.2.1 ? PC1.2 0x0073E8D0 PC1.1 0x007CEAB0 PC1.0 0x007CEAA0 XB1.0 ?.
void HK_CALL hkAgentNnMachine_WarpTimeInAgent(hkAgentEntry* entry, float oldTime, float newTime, hkCollisionInput* input)
{
    switch (entry->m_streamCommand)
    {
    case 2:
    case 6:
        {
            hkAgent3::WarpTimeFunc function = input->m_dispatcher->getAgent3WarpTimeFunc(entry->m_agentType);
            if (function)
            {
                function(entry, static_cast<hkAgentNnMachinePaddedEntry*>(entry) + 1, oldTime, newTime, *input);
            }
        }
        break;
    case 4:
        {
            hkAgentNnMachineTimEntry* timEntry = static_cast<hkAgentNnMachineTimEntry*>(entry);
            void* agentData = timEntry + 1;
            float& time = timEntry->m_timeOfSeparatingNormal;
            if (time == oldTime)
            {
                time = newTime;
            }
            else
            {
                time = -1.0f;
            }
            hkAgent3::WarpTimeFunc function = input->m_dispatcher->getAgent3WarpTimeFunc(entry->m_agentType);
            if (function)
            {
                function(entry, agentData, oldTime, newTime, *input);
            }
        }
        break;
    default:
        return;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E67F0 XB1.2.1 0x82800320 PC1.2 0x0073E9C0 PC1.1 0x007CEBA0 PC1.0 0x007CEB90 XB1.0 ?.
extern "C" void HK_CALL hkAgentNnMachine_InternalDeallocateEntry(hkAgentNnTrack& track, hkAgentNnEntry* entry)
{
    hkAgentNnSector* lastSector = track.m_sectors[track.m_sectors.getSize() - 1];
    hkAgentNnEntry* lastEntry = hkAddByteOffset(lastSector->getBegin(), track.m_bytesUsedInLastSector - track.m_agentSize);

    if (entry != lastEntry)
    {
        hkString::memCpy(entry, lastEntry, track.m_agentSize);
        unsigned int index0 = entry->m_agentIndexOnCollidable[0];
        hkLinkedCollidable::CollisionEntry* entries0 = entry->m_collidable[0]->m_collisionEntries.begin();
        unsigned short index1 = entry->m_agentIndexOnCollidable[1];
        entries0[index0].m_agentEntry = entry;
        hkLinkedCollidable::CollisionEntry* entries1 = entry->m_collidable[1]->m_collisionEntries.begin();
        entries1[index1].m_agentEntry = entry;
    }

    track.m_bytesUsedInLastSector -= track.m_agentSize;
    if (track.m_bytesUsedInLastSector == 0)
    {
        hkAgentNnSector* emptySector = track.m_sectors[track.m_sectors.getSize() - 1];
        track.m_sectors.popBack();
        if ((track.m_sectors.m_capacityAndFlags & 0x80000000u) == 0)
        {
            int requestedSize = track.m_sectors.m_size + 1;
            int doubledSize = requestedSize + requestedSize;
            if (requestedSize < 1 || doubledSize < (track.m_sectors.m_capacityAndFlags & 0x3fffffff))
            {
                hkArrayUtil::_reduce(&track.m_sectors, sizeof(hkAgentNnSector*), reinterpret_cast<char*>(track.m_sectors.m_storage), 1);
            }
        }
        hkMemory::getInstance().deallocateChunk(emptySector, track.m_sectorSize, HK_MEMORY_CLASS_CDINFO);
        track.m_bytesUsedInLastSector = track.m_sectorSize;
    }
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E65B0 XB1.2.1 ? PC1.2 0x0073E850 PC1.1 0x007CEA30 PC1.0 0x007CEA20 XB1.0 ?.
void HK_CALL hkAgentNnMachine_InvalidateTimInAgent(hkAgentEntry* entry, hkCollisionInput& input)
{
    switch (entry->m_streamCommand)
    {
    case 2:
    case 6:
        {
            hkAgent3::InvalidateTimFunc function = input.m_dispatcher->getAgent3InvalidateTimFunc(entry->m_agentType);
            if (function)
            {
                function(entry, static_cast<hkAgentNnMachinePaddedEntry*>(entry) + 1, input);
            }
        }
        break;
    case 4:
        {
            hkAgentNnMachineTimEntry* timEntry = static_cast<hkAgentNnMachineTimEntry*>(entry);
            timEntry->m_timeOfSeparatingNormal = -1.0f;
            timEntry->m_separatingNormal.setZero4();
            hkAgent3::InvalidateTimFunc function = input.m_dispatcher->getAgent3InvalidateTimFunc(entry->m_agentType);
            if (function)
            {
                function(entry, timEntry + 1, input);
            }
        }
        break;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E66D0 XB1.2.1 0x828002B8 PC1.2 0x0073E970 PC1.1 0x007CEB50 PC1.0 0x007CEB40 XB1.0 ?.
extern "C" hkAgentNnEntry* HK_CALL hkAgentNnMachine_FindAgent(hkLinkedCollidable* collA, hkLinkedCollidable* collB)
{
    hkLinkedCollidable* fewer;
    hkLinkedCollidable* other;
    if (collA->m_collisionEntries.getSize() <= collB->m_collisionEntries.getSize())
    {
        fewer = collA;
        other = collB;
    }
    else
    {
        fewer = collB;
        other = collA;
    }
    for (int i = 0; i < fewer->m_collisionEntries.getSize(); i++)
    {
        if (fewer->m_collisionEntries[i].m_partner == other)
        {
            return fewer->m_collisionEntries[i].m_agentEntry;
        }
    }
    return HK_NULL;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E68A0 XB1.2.1 0x82800448 PC1.2 0x0073EA70 PC1.1 0x007CEC50 PC1.0 0x007CEC40 XB1.0 ?.
hkAgentNnEntry* HK_CALL hkAgentNnMachine_InternalStealAgent(hkAgentNnTrack& track, hkAgentNnEntry* source)
{
    if (track.m_bytesUsedInLastSector == track.m_sectorSize)
    {
        hkAgentNnSector* sector = static_cast<hkAgentNnSector*>(hkThreadMemory::getInstance().allocateChunk(track.m_sectorSize, HK_MEMORY_CLASS_CDINFO));
        track.m_sectors.pushBack(sector);
        track.m_bytesUsedInLastSector = 0;
    }
    hkAgentNnSector* lastSector = track.m_sectors[track.m_sectors.getSize() - 1];
    hkAgentNnEntry* entry = hkAddByteOffset(lastSector->getBegin(), track.m_bytesUsedInLastSector);
    track.m_bytesUsedInLastSector += track.m_agentSize;
    hkString::memCpy(entry, source, track.m_agentSize);
    unsigned int index0 = entry->m_agentIndexOnCollidable[0];
    hkLinkedCollidable::CollisionEntry* entries0 = entry->m_collidable[0]->m_collisionEntries.begin();
    unsigned short index1 = entry->m_agentIndexOnCollidable[1];
    entries0[index0].m_agentEntry = entry;
    hkLinkedCollidable::CollisionEntry* entries1 = entry->m_collidable[1]->m_collisionEntries.begin();
    entries1[index1].m_agentEntry = entry;
    return entry;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E6B20 XB1.2.1 0x82800770 PC1.2 0x0073ECF0 PC1.1 0x007CEED0 PC1.0 0x007CEEC0 XB1.0 ?.
void HK_CALL hkAgentNnMachine_DestroyAgent(hkAgentNnTrack& track, hkAgentNnEntry* entry, hkCollisionDispatcher* dispatch)
{
    switch (entry->m_streamCommand)
    {
    case 2:
    case 6:
        dispatch->getAgent3DestroyFunc(entry->m_agentType)(entry, static_cast<hkAgentNnMachinePaddedEntry*>(entry) + 1, entry->m_contactMgr);
        break;
    case 4:
        dispatch->getAgent3DestroyFunc(entry->m_agentType)(entry, static_cast<hkAgentNnMachineTimEntry*>(entry) + 1, entry->m_contactMgr);
        break;
    }
    for (int i = 0; i < 2; i++)
    {
        hkLinkedCollidable* collidable = entry->m_collidable[i];
        int index = entry->m_agentIndexOnCollidable[i];
        /* removeAt / optimizeCapacity members on the array, the compare and the moved-entry read through the collidable */
        collidable->m_collisionEntries.removeAt(index);
        if (index < collidable->m_collisionEntries.m_size)
        {
            hkAgentNnEntry* moved = collidable->m_collisionEntries.m_data[index].m_agentEntry;
            int which = moved->m_collidable[0] != collidable;
            moved->m_agentIndexOnCollidable[which] = static_cast<unsigned short>(index);
        }
        collidable->m_collisionEntries.optimizeCapacity(4);
    }
    hkAgentNnMachine_InternalDeallocateEntry(track, entry);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E6490 XB1.2.1 0x82800018 PC1.2 0x0073E730 PC1.1 0x007CE910 PC1.0 0x007CE900 XB1.0 ?.
// Picks the agent3 type for a body pair and
// whether the pair has to be flipped (agent3 entry IS_NOT_SYMMETRIC_AND_FLIPPED, or the agent2 bridge entry's m_isFlipped).
extern "C" void HK_CALL hkAgentNnMachine_GetAgentType(const hkCdBody* cdBodyA, const hkCdBody* cdBodyB, const hkCollisionInput* input, int* agentTypeOut, int* isFlippedOut)
{
	hkCollisionDispatcher* dispatcher = input->m_dispatcher;
	hkShapeType typeA = cdBodyA->getShape()->getType();
	hkShapeType typeB = cdBodyB->getShape()->getType();
	int agentType;
	if (input->m_createPredictiveAgents) agentType = dispatcher->m_agent3TypesPred[typeA][typeB]; else agentType = dispatcher->m_agent3Types[typeA][typeB];
	int isFlipped = dispatcher->m_agent3Func[agentType].m_symmetric == hkAgent3::IS_NOT_SYMMETRIC_AND_FLIPPED;
	if (agentType == 1) { bool flipped = dispatcher->m_agent2Func[dispatcher->m_agent2Types[typeA][typeB]].m_isFlipped; isFlipped = flipped; }
	*isFlippedOut = isFlipped;
	if (isFlipped)
	{
		if (input->m_createPredictiveAgents) agentType = dispatcher->m_agent3TypesPred[typeB][typeA]; else agentType = dispatcher->m_agent3Types[typeB][typeA];
	}
	*agentTypeOut = agentType;
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E6560 XB1.2.1 ? PC1.2 0x0073E800 PC1.1 0x007CE9E0 PC1.0 0x007CE9D0 XB1.0 ?.
extern "C" void HK_CALL hkAgentNnMachine_UpdateShapeCollectionFilter(hkAgentNnEntry* entry, const hkCollisionInput& input)
{
	void* agentData;
	switch (entry->m_streamCommand)
	{
	case 2:
	case 6:
		agentData = static_cast<hkAgentNnMachinePaddedEntry*>(entry) + 1;
		break;
	case 4:
		agentData = static_cast<hkAgentNnMachineTimEntry*>(entry) + 1;
		break;
	default:
		return;
	}
	hkAgent3::UpdateFilterFunc function = input.m_dispatcher->getAgent3UpdateFilterFunc(entry->m_agentType);
	if (function)
	{
		function(entry, agentData, *entry->m_collidable[0], *entry->m_collidable[1], input);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E6720 XB1.2.1 0x827E8FB0 PC1.2 0x00763D90 PC1.1 0x007BC790 PC1.0 0x007BC6E0 XB1.0 ?.
template void hkArray<hkAgentNnSector*>::insertAt(int index, const hkArray<hkAgentNnSector*>& source);

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E6C30 XB1.2.1 0x828008A0 PC1.2 0x0073EE00 PC1.1 0x007CEFE0 PC1.0 0x007CEFD0 XB1.0 ?.
// Fills the last sector of the track entry by entry from the end of the
// appendee, then moves the appendee's remaining sectors over wholesale.
extern "C" void HK_CALL hkAgentNnMachine_AppendTrack(hkAgentNnTrack& track, hkAgentNnTrack& appendee)
{
    if (track.m_bytesUsedInLastSector != track.m_sectorSize)
    {
        do
        {
            if (appendee.m_sectors.m_size == 0) break;
            hkAgentNnSector* lastSector = appendee.m_sectors[appendee.m_sectors.getSize() - 1];
            hkAgentNnEntry* entry = hkAddByteOffset(lastSector->getBegin(), appendee.m_bytesUsedInLastSector - appendee.m_agentSize);
            hkAgentNnMachine_InternalStealAgent(track, entry);
            appendee.m_bytesUsedInLastSector -= appendee.m_agentSize;
            if (appendee.m_bytesUsedInLastSector == 0)
            {
                hkAgentNnSector* emptySector = appendee.m_sectors[appendee.m_sectors.getSize() - 1];
                appendee.m_sectors.popBack();
                if ((appendee.m_sectors.m_capacityAndFlags & 0x80000000u) == 0)
                {
                    int requestedSize = appendee.m_sectors.m_size + 1;
                    int doubledSize = requestedSize + requestedSize;
                    if (requestedSize < 1 || doubledSize < (appendee.m_sectors.m_capacityAndFlags & 0x3fffffff))
                    {
                        hkArrayUtil::_reduce(&appendee.m_sectors, sizeof(hkAgentNnSector*), reinterpret_cast<char*>(appendee.m_sectors.m_storage), 1);
                    }
                }
                hkMemory::getInstance().deallocateChunk(emptySector, appendee.m_sectorSize, HK_MEMORY_CLASS_CDINFO);
                appendee.m_bytesUsedInLastSector = appendee.m_sectorSize;
            }
        } while (track.m_bytesUsedInLastSector != track.m_sectorSize);
    }
    if (appendee.m_sectors.m_size != 0)
    {
        track.m_sectors.insertAt(track.m_sectors.m_size, appendee.m_sectors);
        track.m_bytesUsedInLastSector = appendee.m_bytesUsedInLastSector;
        appendee.m_sectors.m_size = 0;
        appendee.m_bytesUsedInLastSector = track.m_sectorSize;
    }
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E6950 XB1.2.1 0x82800530 PC1.2 0x0073EB20 PC1.1 0x007CED00 PC1.0 0x007CECF0 XB1.0 ?.
// Allocates an entry at the end of the track, links it into both collidables'
// collision-entry lists, picks the collision quality and runs the agent3 create function (sepNormal agents get the 0x30 layout).
extern "C" hkAgentNnEntry* HK_CALL hkAgentNnMachine_CreateAgent(hkAgentNnTrack& track, hkLinkedCollidable* collA, hkLinkedCollidable* collB, int agentType, hkProcessCollisionInput* input, hkContactMgr* mgr)
{
    hkCollisionDispatcher* dispatcher = input->m_dispatcher;
    if (track.m_bytesUsedInLastSector == track.m_sectorSize)
    {
        hkAgentNnSector* sector = static_cast<hkAgentNnSector*>(hkThreadMemory::getInstance().allocateChunk(track.m_sectorSize, HK_MEMORY_CLASS_CDINFO));
        track.m_sectors.pushBack(sector);
        track.m_bytesUsedInLastSector = 0;
    }
    hkAgentNnSector* lastSector = track.m_sectors[track.m_sectors.getSize() - 1];
    int used = track.m_bytesUsedInLastSector;
    hkAgentNnEntry* entry = hkAddByteOffset(lastSector->getBegin(), used);
    track.m_bytesUsedInLastSector = used + track.m_agentSize;
    entry->m_contactMgr = mgr;
    entry->m_collidable[0] = collA;
    entry->m_collidable[1] = collB;
    entry->m_agentIndexOnCollidable[0] = (unsigned short)collA->m_collisionEntries.getSize();
    entry->m_agentIndexOnCollidable[1] = (unsigned short)collB->m_collisionEntries.getSize();
    hkLinkedCollidable::CollisionEntry& entryA = collA->m_collisionEntries.expandOne();
    hkLinkedCollidable::CollisionEntry& entryB = collB->m_collisionEntries.expandOne();
    entryA.m_agentEntry = entry;
    entryB.m_agentEntry = entry;
    entryA.m_partner = collB;
    entryB.m_partner = collA;
    hkAgent3Input in;
    in.m_contactMgr = entry->m_contactMgr;
    in.m_bodyA = collA;
    in.m_bodyB = collB;
    in.m_input = input;
    in.m_aTb.setMulInverseMul(collA->getTransform(), collB->getTransform());
    entry->m_collisionQualityIndex = reinterpret_cast<const unsigned char(*)[8]>(input->m_dispatcher->m_collisionQualityTable)[collA->getBroadPhaseHandle()->m_objectQualityType][collB->getBroadPhaseHandle()->m_objectQualityType];
    input->m_collisionQualityInfo = &input->m_dispatcher->m_collisionQualityInfo[(signed char)entry->m_collisionQualityIndex];
    entry->m_agentType = (unsigned char)agentType;
    void* agentData;
    if (dispatcher->getAgent3SepNormalFunc(agentType) != HK_NULL)
    {
        entry->m_streamCommand = 4;
        hkAgentNnMachineTimEntry* timEntry = static_cast<hkAgentNnMachineTimEntry*>(entry);
        timEntry->m_timeOfSeparatingNormal = -1.0f;
        timEntry->m_separatingNormal.setZero4();
        agentData = timEntry + 1;
    }
    else
    {
        entry->m_streamCommand = 2;
        agentData = static_cast<hkAgentNnMachinePaddedEntry*>(entry) + 1;
    }
    dispatcher->getAgent3CreateFunc((unsigned char)agentType)(in, entry, agentData);
    entry->m_size = (unsigned char)track.m_agentSize;
    return entry;
}

// The game builds the process input without a constructor call.


/* linear motion of B relative to A over the step (xyz) and the summed angular safety distance (w) */
// The two bodies and their transforms at the start of the step ( ). Name src: TH1 PDB.
// Type location src: inferred.
struct hkAgentNnMachineBodyTemp
{
    hkCdBody m_bodyA;  // +0x0. Name src: FNV PDB
    hkCdBody m_bodyB;  // +0x10. Name src: FNV PDB
    hkTransform m_transA;  // +0x20. Name src: FNV PDB
    hkTransform m_transB;  // +0x60. Name src: FNV PDB
};

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static HK_FORCE_INLINE void hkAgentNnMachine_initInputAtTime(const hkAgent3ProcessInput& in, hkAgentNnMachineBodyTemp& temp, hkAgent3Input& out)
{
    hkSweptTransformUtil::lerp2(static_cast<const hkMotionState*>(in.m_bodyA->getMotionState())->getSweptTransform(), in.m_input->m_stepInfo.m_startTime, temp.m_transA);
    hkSweptTransformUtil::lerp2(static_cast<const hkMotionState*>(in.m_bodyB->getMotionState())->getSweptTransform(), in.m_input->m_stepInfo.m_startTime, temp.m_transB);
    out.m_bodyA = &temp.m_bodyA;
    out.m_bodyB = &temp.m_bodyB;
    out.m_contactMgr = in.m_contactMgr;
    out.m_input = in.m_input;
    temp.m_bodyA.setShape(in.m_bodyA->getShape(), in.m_bodyA->getShapeKey());
    temp.m_bodyB.setShape(in.m_bodyB->getShape(), in.m_bodyB->getShapeKey());
    new (&temp.m_bodyA) hkCdBody(in.m_bodyA, &temp.m_transA);
    new (&temp.m_bodyB) hkCdBody(in.m_bodyB, &temp.m_transB);
    out.m_aTb.setMulInverseMul(temp.m_transA, temp.m_transB);
}

// Name src: TH1 PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static HK_FORCE_INLINE void HK_CALL hkAgentNnMachine_InlineProcessAgent(hkAgentNnEntry* entry, const hkProcessCollisionInput& input, int& numTim, hkProcessCollisionOutput& output)
{
    switch (entry->m_streamCommand)
    {
    case 2:
        {
            hkAgent3ProcessInput in3;
            in3.m_bodyA = entry->m_collidable[0];
            in3.m_bodyB = entry->m_collidable[1];
            in3.m_contactMgr = entry->m_contactMgr;
            in3.m_input = &input;
            const hkMotionState* msA = static_cast<const hkMotionState*>(in3.m_bodyA->getMotionState());
            const hkMotionState* msB = static_cast<const hkMotionState*>(in3.m_bodyB->getMotionState());
            hkSweptTransformUtil::calcTimInfo(*msA, *msB, in3.m_input->m_stepInfo.m_deltaTime, in3.m_linearTimInfo);
            in3.m_aTb.setMulInverseMul(msA->getTransform(), msB->getTransform());
            input.m_dispatcher->getAgent3ProcessFunc(entry->m_agentType)(in3, entry, static_cast<hkAgentNnMachinePaddedEntry*>(entry) + 1, HK_NULL, output);
            return;
        }
    case 4:
        {
            hkAgentNnMachineTimEntry* timEntry = static_cast<hkAgentNnMachineTimEntry*>(entry);
            hkAgent3ProcessInput in3;
            const hkMotionState* msA = static_cast<const hkMotionState*>(entry->m_collidable[0]->getMotionState());
            const hkMotionState* msB = static_cast<const hkMotionState*>(entry->m_collidable[1]->getMotionState());
            in3.m_bodyA = entry->m_collidable[0];
            in3.m_bodyB = entry->m_collidable[1];
            in3.m_contactMgr = entry->m_contactMgr;
            in3.m_input = &input;
            hkSweptTransformUtil::calcTimInfo(*msA, *msB, in3.m_input->m_stepInfo.m_deltaTime, in3.m_linearTimInfo);
            hkAgentNnMachineBodyTemp prevTemp;
            hkAgent3Input prevInput;
            hkReal distAtT1;
            if (timEntry->m_timeOfSeparatingNormal != input.m_stepInfo.m_startTime)
            {
                if (!input.m_collisionQualityInfo->m_useContinuousPhysics)
                {
                    timEntry->m_timeOfSeparatingNormal = input.m_stepInfo.m_endTime;
                    timEntry->m_separatingNormal.setZero4();
                    timEntry->m_separatingNormal(3) = -HK_REAL_MAX;
                    distAtT1 = -HK_REAL_MAX;
                    goto processAgent;
                }
                HK_TIMER_BEGIN("recalcT0", HK_NULL);
                {
                    hkAgentNnMachine_initInputAtTime(in3, prevTemp, prevInput);
                    input.m_dispatcher->getAgent3SepNormalFunc(entry->m_agentType)(prevInput, static_cast<hkAgentNnMachineTimEntry*>(entry) + 1, timEntry->m_separatingNormal);
                }
                HK_TIMER_END();
            }
            timEntry->m_timeOfSeparatingNormal = input.m_stepInfo.m_endTime;
            distAtT1 = timEntry->m_separatingNormal(3) - in3.m_linearTimInfo.dot4xyz1(timEntry->m_separatingNormal);
            if (distAtT1 >= input.m_tolerance)
            {
                timEntry->m_separatingNormal(3) = distAtT1;
                if (entry->m_numContactPoints)
                {
                    input.m_dispatcher->getAgent3CleanupFunc(entry->m_agentType)(entry, static_cast<hkAgentNnMachineTimEntry*>(entry) + 1, entry->m_contactMgr);
                }
                numTim++;
                return;
            }
processAgent:
            in3.m_distAtT1 = distAtT1;
            in3.m_aTb.setMulInverseMul(msA->getTransform(), msB->getTransform());
            input.m_dispatcher->getAgent3ProcessFunc(entry->m_agentType)(in3, entry, static_cast<hkAgentNnMachineTimEntry*>(entry) + 1, &timEntry->m_separatingNormal, output);
            return;
        }
    case 6:
        {
            hkCollisionAgent* agent = reinterpret_cast<hkCollisionAgent*>(entry->m_userData);
            agent->processCollision(*entry->m_collidable[0], *entry->m_collidable[1], input, output);
            return;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E6D10 XB1.2.1 0x828009E0 PC1.2 0x0073EEE0 PC1.1 0x007CF0C0 PC1.0 0x007CF0B0 XB1.0 ?.
// Runs one streamed agent: plain agent3 entries are processed directly,
// separating-normal entries only when the normal (recomputed at the step start for continuous qualities) predicts contact within the
// tolerance, and wrapped collision agents through their virtual processCollision.
extern "C" void HK_CALL hkAgentNnMachine_ProcessAgent(hkAgentNnEntry* entry, const hkProcessCollisionInput& input, hkProcessCollisionOutput& output)
{
    int numTim = 0;
    hkAgentNnMachine_InlineProcessAgent(entry, input, numTim, output);
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E7180 XB1.2.1 0x82800E80 PC1.2 0x0073F350 PC1.1 0x007CF530 PC1.0 0x007CF520 XB1.0 ?.
// Walks every entry of every sector, processing each agent into a fresh output
// and handing any produced contact points to its contact manager; stops when the memory system runs out, otherwise reports the number
// of separating-normal agents skipped.
extern "C" void HK_CALL hkAgentNnMachine_ProcessTrack(hkAgentNnTrack& track, const hkProcessCollisionInput& input)
{
    hkAgentNnTrack* pTrack = &track;
    int numTim = 0;
    hkProcessCollisionOutput output;
    for (int i = 0; i < pTrack->m_sectors.getSize(); )
    {
        hkAgentNnEntry* entry = pTrack->m_sectors[i]->getBegin();
        i++;
        hkAgentNnEntry* end;
        if (i == pTrack->m_sectors.getSize())
        {
            end = hkAddByteOffset(entry, pTrack->m_bytesUsedInLastSector);
        }
        else
        {
            end = hkAddByteOffset(entry, pTrack->m_sectorSize);
        }
        while (entry < end)
        {
            hkCollidable* collA = entry->m_collidable[0];
            hkCollidable* collB = entry->m_collidable[1];
            output.m_toi = HK_REAL_MAX;
            output.m_potentialContacts = HK_NULL;
            output.m_firstFreeContactPoint = output.m_contactPoints;
            _mm_prefetch(reinterpret_cast<const char*>(entry) + 0x80, _MM_HINT_NTA);
            _mm_prefetch(reinterpret_cast<const char*>(entry->m_contactMgr), _MM_HINT_NTA);
            hkAgentNnMachine_InlineProcessAgent(entry, input, numTim, output);
            hkMemory& memory = hkMemory::getInstance();
            if (memory.getAvailableMemory() == 0)
            {
                memory.m_memoryState = hkMemory::MEMORY_STATE_OUT_OF_MEMORY;
            }
            if (hkMemory::getInstance().m_memoryState == hkMemory::MEMORY_STATE_OUT_OF_MEMORY)
            {
                return;
            }
            if (output.m_firstFreeContactPoint != output.m_contactPoints)
            {
                entry->m_contactMgr->processContact(*collA, *collB, input, output);
            }
            entry = hkAddByteOffset(entry, entry->m_size);
        }
    }
    HK_MONITOR_ADD_VALUE("numTim", (float)numTim, HK_MONITOR_TYPE_INT);
}
