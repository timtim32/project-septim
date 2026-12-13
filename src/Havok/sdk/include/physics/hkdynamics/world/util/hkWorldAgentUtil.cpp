// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/world/util/hkworldagentutil.h).

#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/dispatch/contactmgr/hkContactMgrFactory.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkdynamics/world/hkSimulationIsland.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/util/hkWorldAgentUtil.h>
#include <hkdynamics/world/util/hkWorldOperationUtil.h>
#ifdef VIBLIVION
#include <stdio.h>
#endif
#include <hkinternal/collide/agent3/machine/nn/hkAgentNnMachine.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E7740 XB1.2.1 0x82801688 PC1.2 0x0073F910 PC1.1 0x007CFAF0 PC1.0 0x007CFAE0 XB1.0 ?.
hkSimulationIsland* HK_CALL hkWorldAgentUtil::getIslandFromAgentEntry(hkAgentNnEntry* entry, hkSimulationIsland* candidateA, hkSimulationIsland* candidateB)
{
	hkBool searchIsleA = candidateA->m_agentTrack.m_sectors.getSize() <= candidateB->m_agentTrack.m_sectors.getSize();
	hkSimulationIsland* isleToSearch = searchIsleA ? candidateA : candidateB;

	hkBool sectorFound = false;
	hkArray<hkAgentNnSector*>& sectors = isleToSearch->m_agentTrack.m_sectors;
	for (int i = 0; i < sectors.getSize(); ++i)
	{
		hkAgentNnSector* sector = sectors[i];
		hkAgentNnEntry* end = reinterpret_cast<hkAgentNnEntry*>(reinterpret_cast<char*>(sector) + isleToSearch->m_agentTrack.m_sectorSize);
		if (sector->getBegin() <= entry && entry < end)
		{
			sectorFound = true;
			break;
		}
	}
	return (searchIsleA ^ sectorFound) ? candidateB : candidateA;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E77C0 XB1.2.1 0x82801748 PC1.2 0x0073F990 PC1.1 0x007CFB70 PC1.0 0x007CFB60 XB1.0 ?.
void HK_CALL hkWorldAgentUtil::invalidateTim(hkEntity* entity, hkCollisionInput& collisionInput)
{
	hkLinkedCollidable* collidable = entity->getLinkedCollidable();
	for (int i = 0; i < collidable->m_collisionEntries.getSize(); ++i)
	{
		hkAgentNnEntry* entry = collidable->m_collisionEntries[i].m_agentEntry;
		hkAgentNnMachine_InvalidateTimInAgent(entry, collisionInput);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E77F0 XB1.2.1 0x828017A0 PC1.2 0x0073F9C0 PC1.1 0x007CFBA0 PC1.0 0x007CFB90 XB1.0 ?.
void HK_CALL hkWorldAgentUtil::warpTime(hkSimulationIsland* island, float oldTime, float newTime, hkCollisionInput& collisionInput)
{
	for (int sectorIndex = 0; sectorIndex < island->m_agentTrack.m_sectors.getSize(); )
	{
		hkAgentNnEntry* entry = reinterpret_cast<hkAgentNnEntry*>(island->m_agentTrack.m_sectors[sectorIndex]);
		++sectorIndex;
		char* end = reinterpret_cast<char*>(entry);
		if (sectorIndex == island->m_agentTrack.m_sectors.getSize())
		{
			end += island->m_agentTrack.m_bytesUsedInLastSector;
		}
		else
		{
			end += island->m_agentTrack.m_sectorSize;
		}
		while (reinterpret_cast<char*>(entry) < end)
		{
			hkAgentNnMachine_WarpTimeInAgent(entry, oldTime, newTime, &collisionInput);
			entry = reinterpret_cast<hkAgentNnEntry*>(reinterpret_cast<char*>(entry) + entry->m_size);
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkContactMgrFactory* hkCollisionDispatcher::getContactMgrFactory(int responseA, int responseB) const { return m_contactMgrFactory[responseA][responseB]; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E7850 XB1.2.1 0x82801510 PC1.2 0x0073FA20 PC1.1 0x007CFC00 PC1.0 0x007CFBF0 XB1.0 ?.
hkAgentNnEntry* HK_CALL hkWorldAgentUtil::addAgent(hkLinkedCollidable* collA, hkLinkedCollidable* collB, const hkProcessCollisionInput& input)
{
	hkEntity* entityA = static_cast<hkEntity*>(collA->getOwner());
	hkEntity* entityB = static_cast<hkEntity*>(collB->getOwner());

	if (!entityA->isFixed() && !entityB->isFixed() && entityA->getSimulationIsland() != entityB->getSimulationIsland())
	{
		hkWorldOperationUtil::mergeIslands(entityA->getWorld(), entityA, entityB);
	}

	hkSimulationIsland* islandA = entityA->getSimulationIsland();
	hkSimulationIsland* islandB = entityB->getSimulationIsland();
	hkSimulationIsland* theIsland = (islandA->m_storageIndex == 0xffff && islandB->m_storageIndex != 0xffff) ? islandB : islandA;

	int agentType;
	int isFlipped;
	hkAgentNnMachine_GetAgentType(collA, collB, &input, &agentType, &isFlipped);
	if (isFlipped)
	{
		hkLinkedCollidable* h = collA;
		collA = collB;
		collB = h;
	}

	hkContactMgrFactory* factory = input.m_dispatcher->getContactMgrFactory(entityA->getMaterial().m_responseType, entityB->getMaterial().m_responseType);
	hkContactMgr* mgr = factory->createContactMgr(*collA, *collB, input);
	return hkAgentNnMachine_CreateAgent(theIsland->m_agentTrack, collA, collB, agentType, const_cast<hkProcessCollisionInput*>(&input), mgr);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E7920 XB1.2.1 0x82801850 PC1.2 0x0073FAF0 PC1.1 0x007CFCD0 PC1.0 0x007CFCC0 XB1.0 ?.
void HK_CALL hkWorldAgentUtil::removeAgent(hkAgentNnEntry* agent)
{
	hkSimulationIsland* theIsland;
	hkEntity* entityA = static_cast<hkEntity*>(agent->m_collidable[0]->getOwner());
	hkEntity* entityB = static_cast<hkEntity*>(agent->m_collidable[1]->getOwner());
	hkSimulationIsland* islandA = entityA->getSimulationIsland();
	hkSimulationIsland* islandB = entityB->getSimulationIsland();

#ifdef VIBLIVION
	// A partner already out of its island (actor unloading mid motion-type change) holds no track: use the other.
	if (!islandA || !islandB)
	{
		static int s_iLogged;
		if (s_iLogged++ < 4)
			fprintf(stderr, "Havok: removeAgent with no island (A %p type %d, B %p type %d)\n", (void*)islandA,
				entityA->getMotion()->getType(), (void*)islandB, entityB->getMotion()->getType());
		theIsland = islandA ? islandA : islandB;
		if (!theIsland)
			return;
		hkContactMgr* manager = agent->m_contactMgr;
		hkAgentNnMachine_DestroyAgent(theIsland->m_agentTrack, agent, theIsland->getWorld()->getCollisionDispatcher());
		manager->cleanup();
		return;
	}
#endif
	if (islandA == islandB)
	{
		theIsland = islandA;
		theIsland->m_splitCheckRequested = true;
	}
	else if (entityA->isFixed())
	{
		theIsland = islandB;
	}
	else if (entityB->isFixed())
	{
		theIsland = islandA;
	}
	else
	{
		theIsland = getIslandFromAgentEntry(agent, islandA, islandB);
		islandA->m_splitCheckRequested = true;
		entityB->getSimulationIsland()->m_splitCheckRequested = true;
	}

	hkContactMgr* manager = agent->m_contactMgr;
	hkAgentNnMachine_DestroyAgent(theIsland->m_agentTrack, agent, theIsland->getWorld()->getCollisionDispatcher());
	manager->cleanup();
}
