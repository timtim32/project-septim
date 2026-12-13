// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkdynamics/world/hkworld.h).
#include <hkcollide/dispatch/contactmgr/hkNullContactMgr.h>

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkbase/error/hkError.h>
#include <hkbase/memory/hkLocalArray.h>
#include <hkbase/multithreaded/hkCriticalSection.h>
#include <hkbase/stream/hkOstream.h>
#include <hkbase/string/hkString.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/agent/hkCollisionAgentConfig.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkcollide/agent/null/hkNullAgent.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/castutil/hkSimpleWorldRayCaster.h>
#include <hkcollide/castutil/hkWorldRayCaster.h>
#include <hkcollide/castutil/hkWorldRayCastInput.h>
#include <hkcollide/castutil/hkWorldRayCastOutput.h>
#include <hkcollide/dispatch/broadphase/hkTypedBroadPhaseDispatcher.h>
#include <hkcollide/dispatch/broadphase/hkTypedBroadPhaseHandle.h>
#include <hkcollide/dispatch/contactmgr/hkNullContactMgr.h>
#include <hkcollide/dispatch/contactmgr/hkNullContactMgrFactory.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/filter/hkCollisionFilter.h>
#include <hkcollide/filter/null/hkNullCollisionFilter.h>
#include <hkcollide/shape/hkRayHitCollector.h>
#include <hkcollide/shape/hkShape.h>
#include <hkdynamics/action/hkAction.h>
#include <hkdynamics/action/hkActionListener.h>
#include <hkdynamics/collide/hkCollisionListener.h>
#include <hkdynamics/collide/hkReportContactMgr.h>
#include <hkdynamics/collide/hkSimpleConstraintContactMgr.h>
#include <hkdynamics/constraint/hkConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkdynamics/constraint/hkConstraintListener.h>
#include <hkdynamics/entity/hkEntity.h>
#include <hkdynamics/entity/hkEntityListener.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/entity/hkRigidBodyCinfo.h>
#include <hkdynamics/entity/util/hkEntityCallbackUtil.h>
#include <hkdynamics/Phantom/hkPhantom.h>
#include <hkdynamics/Phantom/hkPhantomListener.h>
#include <hkdynamics/world/hkPhysicsSystem.h>
#include <hkdynamics/world/hkSimulationIsland.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/hkWorldCinfo.h>
#include <hkdynamics/world/memory/hkWorldMemoryWatchDog.h>
#include <hkdynamics/world/listener/hkIslandActivationListener.h>
#include <hkdynamics/world/listener/hkIslandPostCollideListener.h>
#include <hkdynamics/world/listener/hkIslandPostIntegrateListener.h>
#include <hkdynamics/world/listener/hkWorldDeletionListener.h>
#include <hkdynamics/world/listener/hkWorldPostCollideListener.h>
#include <hkdynamics/world/listener/hkWorldPostIntegrateListener.h>
#include <hkdynamics/world/listener/hkWorldPostSimulationListener.h>
#include <hkdynamics/world/maintenance/hkWorldMaintenanceMgr.h>
#include <hkdynamics/world/simulation/asynchronous/hkAsynchronousSimulation.h>
#include <hkdynamics/world/simulation/backstep/hkBackstepSimulation.h>
#include <hkinternal/dynamics/world/simulation/continuous/hkContinuousSimulation.h>
#include <hkdynamics/world/simulation/discrete/hkDiscreteSimulation.h>
#include <hkdynamics/world/simulation/halfstep/hkHalfstepSimulation.h>
#include <hkdynamics/world/simulation/hkSimulation.h>
#include <hkdynamics/world/simulation/multithreaded/hkMultiThreadedSimulation.h>
#include <hkdynamics/world/broadphaseborder/hkBroadPhaseBorder.h>
#include <hkdynamics/world/util/broadphase/hkEntityEntityBroadPhaseListener.h>
#include <hkdynamics/Phantom/hkPhantomBroadPhaseListener.h>
#include <hkdynamics/world/util/hkWorldAgentUtil.h>
#include <hkdynamics/world/util/hkWorldCallbackUtil.h>
#include <hkdynamics/world/util/hkWorldOperationQueue.h>
#include <hkdynamics/world/util/hkWorldOperationUtil.h>
#include <hkinternal/collide/agent3/machine/nn/hkAgentNnMachine.h>
#include <hkinternal/collide/agent3/machine/nn/hkLinkedCollidable.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkinternal/collide/broadphase/hkBroadPhaseCastCollector.h>
#include <hkmath/linear/hkSweptTransformUtil.h>
#include <new>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00898940 XB1.2.1 ? PC1.2 0x006F0DA0 PC1.1 0x0074C0D0 PC1.0 0x0074C140 XB1.0 ?.
void hkWorld::removeActionListener(hkActionListener* listener) { int i = m_actionListeners.indexOf(listener); m_actionListeners.m_data[i] = 0; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00898990 XB1.2.1 ? PC1.2 0x006F0DF0 PC1.1 0x0074C120 PC1.0 0x0074C190 XB1.0 ?.
void hkWorld::removeConstraintListener(hkConstraintListener* listener) { int i = m_constraintListeners.indexOf(listener); m_constraintListeners.m_data[i] = 0; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008989E0 XB1.2.1 0x827A2110 PC1.2 0x006F0E40 PC1.1 0x0074C170 PC1.0 0x0074C1E0 XB1.0 ?.
void hkWorld::removeEntityListener(hkEntityListener* listener) { int i = m_entityListeners.indexOf(listener); m_entityListeners.m_data[i] = 0; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00898A30 XB1.2.1 0x827A2158 PC1.2 0x006F0E90 PC1.1 0x0074C1C0 PC1.0 0x0074C230 XB1.0 ?.
void hkWorld::removePhantomListener(hkPhantomListener* listener) { int i = m_phantomListeners.indexOf(listener); m_phantomListeners.m_data[i] = 0; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00898A80 XB1.2.1 0x827A21A0 PC1.2 0x006F0EE0 PC1.1 0x0074C210 PC1.0 0x0074C280 XB1.0 ?.
void hkWorld::removeWorldPostSimulationListener(hkWorldPostSimulationListener* listener) { int i = m_worldPostSimulationListeners.indexOf(listener); m_worldPostSimulationListeners.m_data[i] = 0; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00898AD0 XB1.2.1 0x827A21E8 PC1.2 0x006F0F30 PC1.1 0x0074C260 PC1.0 0x0074C2D0 XB1.0 ?.
void hkWorld::removeCollisionListener(hkCollisionListener* listener) { int i = m_collisionListeners.indexOf(listener); m_collisionListeners.m_data[i] = 0; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00898B20 XB1.2.1 0x827A2230 PC1.2 0x006F0F80 PC1.1 0x0074C2B0 PC1.0 0x0074C320 XB1.0 ?.
void hkWorld::removeWorldDeletionListener(hkWorldDeletionListener* listener) { int i = m_worldDeletionListeners.indexOf(listener); m_worldDeletionListeners.m_data[i] = 0; }

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkWorldMemoryWatchDog::watchMemory(hkWorld* world)
{
	if (getMemoryUsed() > m_memoryLimit)
	{
		HK_TIMER_BEGIN("WatchDog:FreeMem", world);
		freeHeapMemoryTillRequestedAmountIsAvailable(world);
		HK_TIMER_END();
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00898B70 XB1.2.1 0x827A2278 PC1.2 0x006F0FD0 PC1.1 0x0074C300 PC1.0 0x0074C370 XB1.0 ?.
hkStepResult hkWorld::stepDeltaTime(hkReal physicsDeltaTime)
{
#ifdef VIBLIVION
	// restore the whole word: sse2neon reports ARM FZ as DAZ too, so clearing 0x8000 alone left FZ on for good
	unsigned int savedCsr = _mm_getcsr();
	_mm_setcsr(savedCsr | 0x8000);
#else
	unsigned int flushToZero = _mm_getcsr() & 0x8000;
	_mm_setcsr(_mm_getcsr() | 0x8000);
#endif
	hkStepResult result = m_simulation->stepDeltaTime(this, physicsDeltaTime, physicsDeltaTime);
	if (result == HK_STEP_RESULT_SUCCESS)
	{
		hkWorldMemoryWatchDog* watchDog = m_memoryWatchDog;
		if (watchDog)
		{
			watchDog->watchMemory(this);
		}
	}
#ifdef VIBLIVION
	_mm_setcsr(savedCsr);
#else
	_mm_setcsr((_mm_getcsr() & 0xFFFF7FFF) | flushToZero);
#endif
	return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00898C90 XB1.2.1 0x827A23C0 PC1.2 0x006F10F0 PC1.1 0x0074C420 PC1.0 0x0074C490 XB1.0 ?.
hkStepResult hkWorld::stepAsynchronously(hkReal physicsDeltaTime, hkReal frameDeltaTime)
{
#ifdef VIBLIVION
	// restore the whole word: sse2neon reports ARM FZ as DAZ too, so clearing 0x8000 alone left FZ on for good
	unsigned int savedCsr = _mm_getcsr();
	_mm_setcsr(savedCsr | 0x8000);
#else
	unsigned int flushToZero = _mm_getcsr() & 0x8000;
	_mm_setcsr(_mm_getcsr() | 0x8000);
#endif
	hkStepResult result = m_simulation->stepDeltaTime(this, physicsDeltaTime, frameDeltaTime);
	if (result == HK_STEP_RESULT_SUCCESS)
	{
		hkWorldMemoryWatchDog* watchDog = m_memoryWatchDog;
		if (watchDog)
		{
			watchDog->watchMemory(this);
		}
	}
#ifdef VIBLIVION
	_mm_setcsr(savedCsr);
#else
	_mm_setcsr((_mm_getcsr() & 0xFFFF7FFF) | flushToZero);
#endif
	return result;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00899C20 XB1.2.1 0x827A3AF8 PC1.2 0x006F2070 PC1.1 0x0074D420 PC1.0 0x0074D400 XB1.0 ?.
void hkWorld::addActionListener(hkActionListener* listener) { m_actionListeners.pushBack(listener); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00899C60 XB1.2.1 0x827A3B68 PC1.2 0x006F20B0 PC1.1 0x0074D460 PC1.0 0x0074D440 XB1.0 ?.
void hkWorld::addConstraintListener(hkConstraintListener* listener) { m_constraintListeners.pushBack(listener); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00899CA0 XB1.2.1 0x827A3BD8 PC1.2 0x006F20F0 PC1.1 0x0074D4A0 PC1.0 0x0074D480 XB1.0 ?.
void hkWorld::addEntityListener(hkEntityListener* listener) { m_entityListeners.pushBack(listener); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00899CE0 XB1.2.1 0x827A3C48 PC1.2 0x006F2130 PC1.1 0x0074D4E0 PC1.0 0x0074D4C0 XB1.0 ?.
void hkWorld::addPhantomListener(hkPhantomListener* listener) { m_phantomListeners.pushBack(listener); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00899D20 XB1.2.1 0x827A3CB8 PC1.2 0x006F2170 PC1.1 0x0074D520 PC1.0 0x0074D500 XB1.0 ?.
void hkWorld::addWorldPostSimulationListener(hkWorldPostSimulationListener* listener) { m_worldPostSimulationListeners.pushBack(listener); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00899D60 XB1.2.1 0x827A3D28 PC1.2 0x006F21B0 PC1.1 0x0074D560 PC1.0 0x0074D540 XB1.0 ?.
void hkWorld::addCollisionListener(hkCollisionListener* listener) { m_collisionListeners.pushBack(listener); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00899DA0 XB1.2.1 0x827A3D98 PC1.2 0x006F21F0 PC1.1 0x0074D5A0 PC1.0 0x0074D580 XB1.0 ?.
void hkWorld::addWorldDeletionListener(hkWorldDeletionListener* listener) { m_worldDeletionListeners.pushBack(listener); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008987E0 XB1.2.1 0x827A1EA0 PC1.2 0x006F0C40 PC1.1 0x0074BF90 PC1.0 0x0074C030 XB1.0 ?.
void hkWorld::castRay(const hkWorldRayCastInput& input,
                      hkRayHitCollector& collector)
{
    hkWorldRayCaster rayCaster;
    rayCaster.castRay(*m_broadPhase, input, m_collisionFilter, 0, collector);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00898820 XB1.2.1 0x827A1EF8 PC1.2 0x006F0C80 PC1.1 0x0074BFD0 PC1.0 0x0074C070 XB1.0 ?.
void hkWorld::queueOperation(const hkWorldOperation::BaseOperation& operation)
{
    m_pendingOperations->queueOperation(operation);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00898ED0 XB1.2.1 0x827A26F0 PC1.2 0x006F1330 PC1.1 0x0074C6C0 PC1.0 0x0074C6D0 XB1.0 ?.
void hkWorld::castRay(const hkWorldRayCastInput& input, hkWorldRayCastOutput& output)
{
    hkSimpleWorldRayCaster rayCaster;
    rayCaster.castRay(*m_broadPhase, input, m_collisionFilter, 0, output);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00898DB0 XB1.2.1 ? PC1.2 0x006F1210 PC1.1 0x0074C540 PC1.0 0x0074C5B0 XB1.0 ?.
void hkWorld::getCinfo(hkWorldCinfo& info) const
{
    info.m_gravity = m_gravity;
    info.m_broadPhaseQuerySize = m_broadPhaseQuerySize;
    info.m_broadPhaseWorldAabb.m_min = m_broadPhaseExtents[0];
    info.m_broadPhaseWorldAabb.m_max = m_broadPhaseExtents[1];
    info.m_collisionTolerance = m_collisionInput->m_tolerance;
    info.m_collisionFilter = m_collisionFilter;
    info.m_broadPhaseBorderBehaviour = m_broadPhaseBorder ? m_broadPhaseBorder->m_type : hkWorldCinfo::BroadPhaseBorderBehaviour(3);
    info.m_expectedMaxLinearVelocity = m_collisionDispatcher->m_expectedMaxLinearVelocity;
    info.m_expectedMinPsiDeltaTime = m_collisionDispatcher->m_expectedMinPsiDeltaTime;
    info.m_memoryWatchDog = m_memoryWatchDog;
    info.m_broadPhaseNumMarkers = m_broadPhaseNumMarkers;
    info.m_contactPointGeneration = m_contactPointGeneration;
    info.m_contactRestingVelocity = m_dynamicsStepInfo.m_solverInfo.m_contactRestingVelocity;
    info.m_solverTau = m_dynamicsStepInfo.m_solverInfo.m_tau;
    info.m_solverDamp = m_dynamicsStepInfo.m_solverInfo.m_damping;
    info.m_solverIterations = m_dynamicsStepInfo.m_solverInfo.m_numSteps;
    info.m_iterativeLinearCastEarlyOutDistance = m_collisionInput->m_config->m_iterativeLinearCastEarlyOutDistance;
    info.m_iterativeLinearCastMaxIterations = m_collisionInput->m_config->m_iterativeLinearCastMaxIterations;
    info.m_highFrequencyDeactivationPeriod = m_highFrequencyDeactivationPeriod;
    info.m_lowFrequencyDeactivationPeriod = m_lowFrequencyDeactivationPeriod;
    info.m_shouldActivateOnRigidBodyTransformChange = m_shouldActivateOnRigidBodyTransformChange;
    info.m_toiCollisionResponseRotateNormal = m_toiCollisionResponseRotateNormal;
    info.m_enableDeactivation = m_wantDeactivation;
    info.m_simulationType = m_simulationType;
    info.m_enableSimulationIslands = m_wantSimulationIslands;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008988A0 XB1.2.1 0x827A1FB0 PC1.2 0x006F0D00 PC1.1 0x0074C030 PC1.0 0x0074C0A0 XB1.0 ?.
hkConstraintInstance* hkWorld::addConstraint(hkConstraintInstance* constraint)
{
    if (m_lockCount)
    {
        hkWorldOperation::AddConstraint op;
        op.m_constraint = constraint;
        queueOperation(op);
        return 0;
    }
    return hkWorldOperationUtil::addConstraintImmediately(this, constraint, hkWorldOperationUtil::DO_FIRE_CALLBACKS);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008988F0 XB1.2.1 0x827A2008 PC1.2 0x006F0D50 PC1.1 0x0074C080 PC1.0 0x0074C0F0 XB1.0 ?.
hkBool hkWorld::removeConstraint(hkConstraintInstance* constraint)
{
    if (m_lockCount)
    {
        hkWorldOperation::RemoveConstraint op;
        op.m_constraint = constraint;
        queueOperation(op);
        return false;
    }
    hkWorldOperationUtil::removeConstraintImmediately(this, constraint, hkWorldOperationUtil::DO_FIRE_CALLBACKS);
    return true;
}

// GetWorldAsOneSystem helpers.
// Name src: TDU map.
// FUNCTION PC1.2.1 0x00898F10 XB1.2.1 0x827A2748 PC1.2 0x006F1370 PC1.1 0x0074C700 PC1.0 0x0074C710 XB1.0 ?.
static void enumerateAllEntitiesInWorld(const hkWorld* world, hkPhysicsSystem* system)
{
	if (world->m_fixedIsland)
	{
		const hkSimulationIsland* island = world->m_fixedIsland;
		for (int i = 0; i < island->m_entities.getSize(); i++)
		{
			/* the fixed body has no shape unless the user gave it one */
			if (i != 0 || island->m_entities[0]->getCollidable()->getShape() != HK_NULL)
			{
				system->addRigidBody(reinterpret_cast<hkRigidBody*>(island->m_entities[i]));
			}
		}
	}
	for (hkSimulationIsland* const* it = world->m_activeSimulationIslands.begin(); it != world->m_activeSimulationIslands.begin() + world->m_activeSimulationIslands.getSize(); it++)
	{
		const hkArray<hkEntity*>& entities = (*it)->m_entities;
		for (int i = 0; i < entities.getSize(); i++)
		{
			system->addRigidBody(reinterpret_cast<hkRigidBody*>(entities[i]));
		}
	}
	for (hkSimulationIsland* const* it = world->m_inactiveSimulationIslands.begin(); it != world->m_inactiveSimulationIslands.begin() + world->m_inactiveSimulationIslands.getSize(); it++)
	{
		const hkArray<hkEntity*>& entities = (*it)->m_entities;
		for (int i = 0; i < entities.getSize(); i++)
		{
			system->addRigidBody(reinterpret_cast<hkRigidBody*>(entities[i]));
		}
	}
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00898FE0 XB1.2.1 0x827A28B0 PC1.2 0x006F1440 PC1.1 0x0074C7D0 PC1.0 0x0074C7E0 XB1.0 ?.
static void enumerateAllConstraintsInIsland(hkSimulationIsland* island, hkPhysicsSystem* system)
{
	for (int i = 0; i < island->m_entities.getSize(); i++)
	{
		hkEntity* entity = island->m_entities[i];
		const hkConstraintInternal* c = entity->m_constraintsMaster.begin();
		for (int j = entity->m_constraintsMaster.getSize() - 1; j >= 0; j--)
		{
			if (c->m_data->getType() != 11)
			{
				system->addConstraint(c->m_constraint);
			}
			c++;
		}
	}
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00899030 XB1.2.1 ? PC1.2 0x006F1490 PC1.1 0x0074C820 PC1.0 0x0074C830 XB1.0 ?.
static void enumerateAllConstraintsInWorld(const hkWorld* world, hkPhysicsSystem* system)
{
	for (hkSimulationIsland* const* it = world->m_activeSimulationIslands.begin(); it != world->m_activeSimulationIslands.begin() + world->m_activeSimulationIslands.getSize(); it++)
	{
		enumerateAllConstraintsInIsland(*it, system);
	}
	for (hkSimulationIsland* const* it = world->m_inactiveSimulationIslands.begin(); it != world->m_inactiveSimulationIslands.begin() + world->m_inactiveSimulationIslands.getSize(); it++)
	{
		enumerateAllConstraintsInIsland(*it, system);
	}
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00899090 XB1.2.1 ? PC1.2 0x006F14F0 PC1.1 0x0074C880 PC1.0 0x0074C890 XB1.0 ?.
static void enumerateAllActionsInWorld(const hkWorld* world, hkPhysicsSystem* system)
{
	for (hkSimulationIsland* const* it = world->m_activeSimulationIslands.begin(); it != world->m_activeSimulationIslands.begin() + world->m_activeSimulationIslands.getSize(); it++)
	{
		const hkArray<hkAction*>& actions = (*it)->m_actions;
		for (int i = 0; i < actions.getSize(); i++)
		{
			system->addAction(actions[i]);
		}
	}
	for (hkSimulationIsland* const* it = world->m_inactiveSimulationIslands.begin(); it != world->m_inactiveSimulationIslands.begin() + world->m_inactiveSimulationIslands.getSize(); it++)
	{
		const hkArray<hkAction*>& actions = (*it)->m_actions;
		for (int i = 0; i < actions.getSize(); i++)
		{
			system->addAction(actions[i]);
		}
	}
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00899130 XB1.2.1 ? PC1.2 0x006F1590 PC1.1 0x0074C920 PC1.0 0x0074C930 XB1.0 ?.
static void enumerateAllPhantomsInWorld(const hkWorld* world, hkPhysicsSystem* system)
{
	hkBroadPhaseBorder* border = world->getBroadPhaseBorder();
	if (border)
	{
		for (int i = 0; i < world->getPhantoms().getSize(); i++)
		{
			hkPhantom* p = world->getPhantoms()[i];
			if (p != border->m_phantoms[0] && p != border->m_phantoms[1] && p != border->m_phantoms[2] &&
				p != border->m_phantoms[3] && p != border->m_phantoms[4] && p != border->m_phantoms[5])
			{
				system->addPhantom(p);
			}
		}
	}
	else
	{
		for (int i = 0; i < world->getPhantoms().getSize(); i++)
		{
			system->addPhantom(world->getPhantoms()[i]);
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008991C0 XB1.2.1 0x827A2A30 PC1.2 0x006F1620 PC1.1 0x0074C9B0 PC1.0 0x0074C9C0 XB1.0 ?.
hkPhysicsSystem* hkWorld::getWorldAsOneSystem() const
{
	hkPhysicsSystem* system = new hkPhysicsSystem();
	enumerateAllEntitiesInWorld(this, system);
	enumerateAllPhantomsInWorld(this, system);
	enumerateAllConstraintsInWorld(this, system);
	enumerateAllActionsInWorld(this, system);
	return system;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008994E0 XB1.2.1 0x827A30A0 PC1.2 0x006F1930 PC1.1 0x0074CCE0 PC1.0 0x0074CCC0 XB1.0 ?.
hkEntity* hkWorld::addEntity(hkEntity* entity, hkEntityActivation initialActivationState)
{
    if (areCriticalOperationsLocked())
    {
        hkWorldOperation::AddEntity op;
        op.m_entity = entity;
        op.m_activation = initialActivationState;
        queueOperation(op);
        return 0;
    }
    HK_TIMER_BEGIN_LIST("AddEntity", "Island");
    if (!entity->m_collidable.getMotionState()) entity->m_collidable.setMotionState(entity->getMotionState());
    hkSweptTransformUtil::setTimeInformation(0, 0, *static_cast<hkRigidMotion*>(entity->m_motion)->getMotionState());
    m_criticalOperationsAllowed = false;
    entity->addReference();
    hkWorldOperationUtil::addEntitySI(this, entity, initialActivationState);
    lockCriticalOperations();
    m_criticalOperationsAllowed = true;
    HK_TIMER_SPLIT_LIST("Broadphase");
    hkWorldOperationUtil::addEntityBP(this, entity);
    HK_TIMER_SPLIT_LIST("Callbacks");
    hkWorldCallbackUtil::fireEntityAdded(this, entity);
    hkEntityCallbackUtil::fireEntityAdded(entity);
    unlockAndAttemptToExecutePendingOperations();
    HK_TIMER_END_LIST();
    return entity;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00899A50 XB1.2.1 0x827A3880 PC1.2 0x006F1EA0 PC1.1 0x0074D250 PC1.0 0x0074D230 XB1.0 ?.
hkPhantom* hkWorld::addPhantom(hkPhantom* phantom)
{
    if (m_lockCount + m_lockCountForPhantoms)
    {
        hkWorldOperation::AddPhantom op;
        op.m_phantom = phantom;
        queueOperation(op);
        return 0;
    }
    m_lockCount++;
    if (!phantom->m_collidable.getMotionState()) phantom->m_collidable.setMotionState(phantom->getMotionState());
    phantom->m_world = this;
    phantom->addReference();
    m_phantoms.pushBack(phantom);
    hkWorldOperationUtil::addPhantomBP(this, phantom);
    hkWorldCallbackUtil::firePhantomAdded(this, phantom);
    phantom->firePhantomAdded();
    m_lockCount--;
    attemptToExecutePendingOperations();
    return phantom;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00899B30 XB1.2.1 0x827A39A8 PC1.2 0x006F1F80 PC1.1 0x0074D330 PC1.0 0x0074D310 XB1.0 ?.
void hkWorld::removePhantom(hkPhantom* phantom)
{
    if (m_lockCount + m_lockCountForPhantoms)
    {
        hkWorldOperation::RemovePhantom op;
        op.m_phantom = phantom;
        queueOperation(op);
        return;
    }
    m_lockCount++;
    hkWorldCallbackUtil::firePhantomRemoved(this, phantom);
    phantom->firePhantomRemoved();
    hkWorldOperationUtil::removePhantomBP(this, phantom);
    m_phantoms.removeAt(m_phantoms.indexOf(phantom));
    phantom->m_world = 0;
    if (phantom->m_memSizeAndFlags == 0) phantom->deallocateInternalArrays();
    phantom->removeReference();
    unlockAndAttemptToExecutePendingOperations();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008992B0 XB1.2.1 0x827A2D38 PC1.2 0x006F1710 PC1.1 0x0074CAA0 PC1.0 0x0074CAB0 XB1.0 ?.
int hkWorld::getMemUsageForIntegration()
{
    int maxMem = 0;
    for (int i = m_activeSimulationIslands.getSize() - 1; i >= 0; i--)
    {
        hkSimulationIsland* island = m_activeSimulationIslands[i];
        int mem = island->m_sumSizeOfMotions + island->m_sumNumSolverResults * 4 + 0x9c + island->m_sumSizeOfSchemas + island->m_sumSizeOfJacobians;
        maxMem = (maxMem > mem) ? maxMem : mem;
    }
    return maxMem;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00899DE0 XB1.2.1 0x827A3E08 PC1.2 0x006F2230 PC1.1 0x0074D5E0 PC1.0 0x0074D5C0 XB1.0 ?.
void hkWorld::calcStatistics(hkStatisticsCollector* collector) const
{
    collector->beginObject("hkWorld", hkStatisticsCollector::MEMORY_INSTANCE, this);
    for (int i = m_activeSimulationIslands.getSize() - 1; i >= 0; i--)
    {
        collector->addChildObject("Active", hkStatisticsCollector::MEMORY_RUNTIME, m_activeSimulationIslands[i]);
    }
    for (int i = m_inactiveSimulationIslands.getSize() - 1; i >= 0; i--)
    {
        collector->addChildObject("Inactive", hkStatisticsCollector::MEMORY_RUNTIME, m_inactiveSimulationIslands[i]);
    }
    collector->addChildObject("Fixed", hkStatisticsCollector::MEMORY_RUNTIME, m_fixedIsland);
    collector->addArray("PhantomPtrs", hkStatisticsCollector::MEMORY_ENGINE, m_phantoms);
    for (int i = 0; i < m_phantoms.getSize(); i++)
    {
        collector->addChildObject("Phantoms", hkStatisticsCollector::MEMORY_INSTANCE, m_phantoms[i]);
    }
    collector->pushDir("Internal");
    collector->addChildObject("Simulation", hkStatisticsCollector::MEMORY_ENGINE, m_simulation);
    collector->addArray("DirtyIslPtr", hkStatisticsCollector::MEMORY_RUNTIME, m_dirtySimulationIslands);
    collector->addChildObject("MaintnceMgr", hkStatisticsCollector::MEMORY_ENGINE, m_maintenanceMgr);
    collector->addChunk("OpQueue", hkStatisticsCollector::MEMORY_ENGINE, m_pendingOperations, 0x28, 0);
    collector->pushDir("OpQueue");
    collector->addArray("Operations", hkStatisticsCollector::MEMORY_RUNTIME, m_pendingOperations->m_pending);
    collector->popDir();
    collector->pushDir("Collide");
    collector->addChildObject("Broadphase", hkStatisticsCollector::MEMORY_ENGINE, m_broadPhase);
    collector->addChunk("BpDispatch", hkStatisticsCollector::MEMORY_ENGINE, m_broadPhaseDispatcher, 0x104, 0);
    collector->addChunk("BpDispatch", hkStatisticsCollector::MEMORY_ENGINE, m_entityEntityBroadPhaseListener, 0xc, 0);
    collector->addChunk("BpDispatch", hkStatisticsCollector::MEMORY_ENGINE, m_phantomBroadPhaseListener, 8, 0);
    collector->addChunk("CollInput", hkStatisticsCollector::MEMORY_ENGINE, m_collisionInput, 0x2c, 0);
    collector->addChildObject("Filter", hkStatisticsCollector::MEMORY_SHARED, m_collisionFilter);
    collector->addChildObject("Dispatcher", hkStatisticsCollector::MEMORY_ENGINE, m_collisionDispatcher);
    collector->popDir();
    collector->popDir();
    collector->pushDir("Listeners");
    collector->addArray("EntLisPtr", hkStatisticsCollector::MEMORY_ENGINE, m_entityListeners);
    collector->addArray("PhantLisPtr", hkStatisticsCollector::MEMORY_ENGINE, m_phantomListeners);
    collector->addArray("ConstrLisPtr", hkStatisticsCollector::MEMORY_ENGINE, m_constraintListeners);
    collector->addArray("WldDelLisPtr", hkStatisticsCollector::MEMORY_ENGINE, m_worldDeletionListeners);
    collector->addArray("IslActLisPtr", hkStatisticsCollector::MEMORY_ENGINE, m_islandActivationListeners);
    collector->addArray("PstSimLisPtr", hkStatisticsCollector::MEMORY_ENGINE, m_worldPostSimulationListeners);
    collector->addArray("PstIntLisPtr", hkStatisticsCollector::MEMORY_ENGINE, m_worldPostIntegrateListeners);
    collector->addArray("PstColLisPtr", hkStatisticsCollector::MEMORY_ENGINE, m_worldPostCollideListeners);
    collector->addArray("PstIntLisPtr", hkStatisticsCollector::MEMORY_ENGINE, m_islandPostIntegrateListeners);
    collector->addArray("CollLisPtr", hkStatisticsCollector::MEMORY_ENGINE, m_collisionListeners);
    collector->popDir();
    collector->endObject();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008998A0 XB1.2.1 0x827A35E8 PC1.2 0x006F1CF0 PC1.1 0x0074D0A0 PC1.0 0x0074D080 XB1.0 ?.
void hkWorld::activateRegion(const hkAabb& aabb)
{
    if (m_lockCount)
    {
        hkWorldOperation::ActivateRegion op;
        op.m_aabb = static_cast<hkAabb*>(hkMemory::getInstance().allocateChunk(sizeof(hkAabb), HK_MEMORY_CLASS_DYNAMICS));
        hkString::memCpy(op.m_aabb, &aabb, sizeof(hkAabb));
        m_pendingOperations->queueOperation(op);
        return;
    }
    hkArray<hkBroadPhaseHandlePair> pairs;
    m_broadPhase->querySingleAabb(aabb, pairs);
    for (int i = 0; i < pairs.getSize(); i++)
    {
        hkCollidable* collidable = static_cast<hkCollidable*>(static_cast<hkTypedBroadPhaseHandle*>(pairs[i].m_b)->getOwner());
        if (collidable->getType() == hkWorldObject::BROAD_PHASE_ENTITY)
        {
            hkEntity* entity = static_cast<hkEntity*>(collidable->getOwner());
            if (entity)
            {
                entity->activate();
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00899990 XB1.2.1 0x827A3730 PC1.2 0x006F1DE0 PC1.1 0x0074D190 PC1.0 0x0074D170 XB1.0 ?.
// HkWorld::attachActionToEntity; callers hkUnaryAction::setEntity, hkBinaryAction::setEntityB.
void hkWorld::attachActionToEntity(hkAction* action, hkEntity* entity)
{
    int index = entity->m_actions.indexOf(0);
    if (index >= 0) entity->m_actions[index] = action; else entity->m_actions.pushBack(action);
    hkSimulationIsland* island = action->m_island;
    if (island->isFixed() && !entity->m_fixed)
    {
        island->removeAction(action);
        entity->m_simulationIsland->addAction(action);
    }
    else if (entity->m_simulationIsland != island && !entity->m_fixed)
    {
        hkWorldOperationUtil::mergeIslands(this, entity, island->m_entities[0]);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089BE60 XB1.2.1 0x827A6998 PC1.2 0x006F42B0 PC1.1 0x0074F660 PC1.0 0x0074F640 XB1.0 ?.
// HkWorld::detachActionFromEntity; callers hkUnaryAction::setEntity, hkBinaryAction::setEntityB.
void hkWorld::detachActionFromEntity(hkAction* action, hkEntity* entity)
{
    entity->m_actions[entity->m_actions.indexOf(action)] = 0;
    entity->m_simulationIsland->m_splitCheckRequested = true;
    hkInplaceArray<hkEntity*, 4> entities;
    action->getEntities(entities);
    hkSimulationIsland* newIsland = 0;
    for (int i = 0; i < entities.getSize(); i++)
    {
        if (entities[i] != entity)
        {
            newIsland = entities[i]->m_simulationIsland;
            if (newIsland->m_storageIndex != 0xffff) break;
        }
    }
    if (newIsland != action->m_island)
    {
        action->m_island->removeAction(action);
        newIsland->addAction(action);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089CCC0 XB1.2.1 0x827A7CB0 PC1.2 0x006F5110 PC1.1 0x007504C0 PC1.0 0x007504A0 XB1.0 ?.
void hkWorld::removeAction(hkAction* action)
{
    if (m_lockCount)
    {
        hkWorldOperation::RemoveAction op;
        op.m_action = action;
        queueOperation(op);
        return;
    }
    removeActionImmediately(action);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089BAE0 XB1.2.1 0x827A64C0 PC1.2 0x006F3F30 PC1.1 0x0074F2E0 PC1.0 0x0074F2C0 XB1.0 ?.
hkAction* hkWorld::addAction(hkAction* action)
{
    if (m_lockCount)
    {
        hkWorldOperation::AddAction op;
        op.m_action = action;
        queueOperation(op);
        return 0;
    }
    if (action->m_memSizeAndFlags) action->m_referenceCount++;
    m_lockCount++;
    hkInplaceArray<hkEntity*, 4> entities;
    action->getEntities(entities);
    action->setWorld(this);
    hkEntity* first = 0;
    for (int i = 0; i < entities.getSize(); i++)
    {
        hkEntity* entity = entities[i];
        hkSimulationIsland* island = entity->getSimulationIsland();
        int index = entity->m_actions.indexOf(0);
        if (index >= 0) entity->m_actions[index] = action; else entity->m_actions.pushBack(action);
        if (island->m_storageIndex != 0xffff)
        {
            if (!first)
            {
                first = entities[i];
                island->addAction(action);
            }
            else
            {
                hkEntity* other = entities[i];
                if (first->getSimulationIsland() != other->getSimulationIsland()) hkWorldOperationUtil::mergeIslands(this, first, other);
            }
        }
    }
    if (!first) entities[0]->getSimulationIsland()->addAction(action);
    m_lockCount--;
    attemptToExecutePendingOperations();
    hkWorldCallbackUtil::fireActionAdded(this, action);
    return action;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089BCC0 XB1.2.1 0x827A6748 PC1.2 0x006F4110 PC1.1 0x0074F4C0 PC1.0 0x0074F4A0 XB1.0 ?.
void hkWorld::removeActionImmediately(hkAction* action)
{
    if (action->m_memSizeAndFlags) action->m_referenceCount++;
    m_lockCount++;
    hkWorldCallbackUtil::fireActionRemoved(this, action);
    hkSimulationIsland* island;
    {
        hkInplaceArray<hkEntity*, 4> entities;
        action->getEntities(entities);
        for (int i = 0; i < entities.getSize(); i++)
        {
            hkEntity* entity = entities[i];
            entity->m_actions[entity->m_actions.indexOf(action)] = 0;
        }
        island = action->m_island;
        island->removeAction(action);
        action->m_world = 0;
        if (action->m_memSizeAndFlags)
        {
            if (--action->m_referenceCount == 0) delete action;
        }
        hkWorld* world = island->m_world;
        if (island->m_dirtyListIndex == 0xffff)
        {
            island->m_dirtyListIndex = (hkUint16)world->m_dirtySimulationIslands.getSize();
            world->m_dirtySimulationIslands.pushBack(island);
        }
    }
    m_lockCount--;
    attemptToExecutePendingOperations();
    if (action->m_memSizeAndFlags)
    {
        if (--action->m_referenceCount == 0) delete action;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00899210 XB1.2.1 0x827A2C48 PC1.2 0x006F1670 PC1.1 0x0074CA00 PC1.0 0x0074CA10 XB1.0 ?.
void hkWorld::internal_executePendingOperations()
{
    HK_TIMER_BEGIN("PendingOps", HK_NULL);
    m_pendingOperationsCount = 0;
    m_pendingOperations->executeAllPending();
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089D340 XB1.2.1 0x827A84A8 PC1.2 0x006F5790 PC1.1 0x00750B40 PC1.0 0x00750B20 XB1.0 ?.
void hkWorld::setCollisionFilter(hkCollisionFilter* filter, hkBool runUpdateCollisionFilterOnWorld, hkUpdateCollisionFilterOnWorldMode updateMode, hkUpdateCollectionFilterMode updateShapeCollectionFilter)
{
    if (!filter)
    {
        filter = new hkNullCollisionFilter();
    }
    else
    {
        filter->addReference();
    }
    m_collisionFilter->removeReference();
    m_collisionFilter = filter;
    m_collisionInput->m_filter = filter;
    if (runUpdateCollisionFilterOnWorld)
    {
        updateCollisionFilterOnWorld(updateMode, updateShapeCollectionFilter);
    }
}

// Custom register convention (edi = phantom, esi = other collidable, stack = filter).
// Name src: TDU map.
// FUNCTION PC1.2.1 0x00898760 XB1.2.1 0x827A1D88 PC1.2 0x006F0BC0 PC1.1 0x0074BF10 PC1.0 0x0074BFB0 XB1.0 ?.
static void hkWorld_updateFilterOnSinglePhantom(hkPhantom* phantom, hkCollidable* other, const hkCollisionFilter* filter)
{
    hkBool added = phantom->isOverlappingCollidableAdded(other);
    if (filter->isCollisionEnabled(*phantom->getCollidable(), *other))
    {
        if (!added)
        {
            phantom->addOverlappingCollidable(other);
            if (other->getType() == hkWorldObject::BROAD_PHASE_PHANTOM)
            {
                static_cast<hkPhantom*>(other->getOwner())->addOverlappingCollidable(phantom->getCollidable());
            }
        }
    }
    else if (added)
    {
        phantom->removeOverlappingCollidable(other);
        if (other->getType() == hkWorldObject::BROAD_PHASE_PHANTOM)
        {
            static_cast<hkPhantom*>(other->getOwner())->removeOverlappingCollidable(phantom->getCollidable());
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089B390 XB1.2.1 0x827A5B30 PC1.2 0x006F37E0 PC1.1 0x0074EB90 PC1.0 0x0074EB70 XB1.0 ?.
void hkWorld::updateCollisionFilterOnPhantom(hkPhantom* phantom, hkUpdateCollectionFilterMode updateShapeCollectionFilter)
{
    if (m_lockCount)
    {
        hkWorldOperation::UpdateFilterOnPhantom op;
        op.m_phantom = phantom;
        op.m_updateShapeCollections = updateShapeCollectionFilter;
        queueOperation(op);
        return;
    }
    lockCriticalOperations();
    HK_TIMER_BEGIN_LIST("UpdateFilterOnPhantom", "broadphase");

    hkCollidable* phantomCollidable = &phantom->m_collidable;
    hkLocalArray<hkBroadPhaseHandlePair> pairsOut(m_broadPhaseQuerySize);
    m_broadPhase->reQuerySingleObject(phantomCollidable->getBroadPhaseHandle(), pairsOut);

    HK_TIMER_SPLIT_LIST("UpdateOverlaps");

    for (int i = 0; i < pairsOut.getSize(); i++)
    {
        if (pairsOut[i].m_b == phantomCollidable->getBroadPhaseHandle())
        {
            continue;
        }
        hkCollidable* collidable = static_cast<hkCollidable*>(static_cast<hkTypedBroadPhaseHandle*>(pairsOut[i].m_b)->getOwner());
        hkWorld_updateFilterOnSinglePhantom(phantom, collidable, m_collisionFilter);
    }

    if (updateShapeCollectionFilter)
    {
        HK_TIMER_SPLIT_LIST("collectionFilter");
        phantom->updateShapeCollectionFilter();
    }

    unlockAndAttemptToExecutePendingOperations();
    HK_TIMER_END_LIST();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089B630 XB1.2.1 0x827A5EC0 PC1.2 0x006F3A80 PC1.1 0x0074EE30 PC1.0 0x0074EE10 XB1.0 ?.
void hkWorld::updateCollisionFilterOnEntity(hkEntity* entity, hkUpdateCollisionFilterOnEntityMode mode, hkUpdateCollectionFilterMode updateShapeCollectionFilter)
{
    if (m_lockCount)
    {
        hkWorldOperation::UpdateFilterOnEntity op;
        op.m_entity = entity;
        op.m_collisionFilterUpdateMode = mode;
        op.m_updateShapeCollections = updateShapeCollectionFilter;
        queueOperation(op);
        return;
    }
    HK_TIMER_BEGIN_LIST("UpdateFilterOnEntity", "init");
    lockCriticalOperations();
    {
        hkInplaceArray<hkTypedBroadPhaseHandlePair, 128> newPairs;
        if (mode == HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK)
        {
            HK_TIMER_SPLIT_LIST("broadphase");
            m_broadPhase->reQuerySingleObject(entity->m_collidable.getBroadPhaseHandle(), reinterpret_cast<hkArray<hkBroadPhaseHandlePair>&>(newPairs));
            HK_TIMER_SPLIT_LIST("phantom");
            for (int i = 0; i < newPairs.getSize(); i++)
            {
                hkCollidable* other = static_cast<hkCollidable*>(newPairs[i].getElementB()->getOwner());
                if (other->getType() == hkWorldObject::BROAD_PHASE_PHANTOM)
                {
                    hkPhantom* phantom = static_cast<hkPhantom*>(other->getOwner());
                    if (phantom)
                    {
                        hkWorld_updateFilterOnSinglePhantom(phantom, &entity->m_collidable, m_collisionFilter);
                        if (updateShapeCollectionFilter)
                        {
                            phantom->updateShapeCollectionFilter();
                        }
                        newPairs.removeAt(i--);
                    }
                }
            }
            hkInplaceArray<hkTypedBroadPhaseHandlePair, 128> agentPairs;
            for (int i = 0; i < entity->m_collidable.m_collisionEntries.getSize(); i++)
            {
                hkTypedBroadPhaseHandlePair& pair = agentPairs.expandOne();
                pair.m_a = entity->m_collidable.m_collisionEntries[i].m_agentEntry->m_collidable[0]->getBroadPhaseHandle();
                pair.m_b = entity->m_collidable.m_collisionEntries[i].m_agentEntry->m_collidable[1]->getBroadPhaseHandle();
            }
            hkTypedBroadPhaseDispatcher::removeDuplicates(agentPairs, newPairs);
        }
        {
            HK_TIMER_SPLIT_LIST("checkAgts");
            int qt0 = entity->m_collidable.getBroadPhaseHandle()->m_objectQualityType;
            hkArray<hkLinkedCollidable::CollisionEntry>& collisionEntries = entity->m_collidable.m_collisionEntries;
            for (int i = 0; i < collisionEntries.getSize(); i++)
            {
                hkLinkedCollidable::CollisionEntry& entry = collisionEntries[i];
                if (!m_collisionFilter->isCollisionEnabled(entity->m_collidable, *entry.m_partner))
                {
                    goto removeAgentLabel;
                }
                {
                    {
                        int qt1 = entry.m_partner->getBroadPhaseHandle()->m_objectQualityType;
                        int collisionQuality = reinterpret_cast<const char*>(m_collisionDispatcher->m_collisionQualityTable)[qt0 * 8 + qt1];
                        if (collisionQuality == 0)
                        {
                            goto removeAgentLabel;
                        }
                    }
                }
                if (updateShapeCollectionFilter == HK_UPDATE_COLLECTION_FILTER_PROCESS_SHAPE_COLLECTIONS)
                {
                    hkAgentNnMachine_UpdateShapeCollectionFilter(entry.m_agentEntry, *m_collisionInput);
                }
                continue;
                {
                removeAgentLabel:
                    hkWorldAgentUtil::removeAgent(entry.m_agentEntry);
                    i--;
                    entity->getSimulationIsland()->m_splitCheckRequested = true;
                }
            }
        }
        if (newPairs.getSize() > 0)
        {
            HK_TIMER_SPLIT_LIST("addAgts");
            m_broadPhaseDispatcher->addPairs(newPairs.begin(), newPairs.getSize(), m_collisionFilter);
        }
        unlockAndAttemptToExecutePendingOperations();
    }
    HK_TIMER_END_LIST();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00898830 XB1.2.1 ? PC1.2 0x006F0C90 PC1.1 0x0074BFE0 PC1.0 0x0074C080 XB1.0 ?.
unsigned short hkNullContactMgr::addContactPoint(const hkCdBody&, const hkCdBody&, const hkProcessCollisionInput&, hkContactPoint&)
{
	return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00898840 XB1.2.1 ? PC1.2 0x006F0CA0 PC1.1 0x0074BFF0 PC1.0 0x0074C090 XB1.0 ?.
hkContactMgr::ToiAccept hkNullContactMgr::addToi(const hkCdBody&, const hkCdBody&, const hkProcessCollisionInput&, hkContactPoint&, float, float, hkContactPointMaterial&)
{
	return TOI_REJECT;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008DB120 XB1.2.1 ? PC1.2 F0x00733370 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
hkResult hkNullContactMgr::reserveContactPoints(int)
{
	return HK_SUCCESS;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x009266A0 XB1.2.1 ? PC1.2 F0x00742380 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void hkNullContactMgr::removeContactPoint(unsigned short)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008F7CC0 XB1.2.1 ? PC1.2 F0x0074FEC0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
void hkNullContactMgr::processContact(const hkCollidable&, const hkCollidable&, const hkProcessCollisionInput&, hkProcessCollisionData&)
{
}

// Empty shared stub.
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00918000 XB1.2.1 ? PC1.2 F0x007324A0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void hkNullContactMgr::cleanup()
{
}

// FUNCTION PC1.2.1 0x008DBBB0 XB1.2.1 ? PC1.2 0x00733DF0 PC1.1 0x007C47F0 PC1.0 0x007C4E10 XB1.0 ?.
// (shared by identical scalar deleting destructors of other class-0x1F objects, e.g. the contact-manager factories)

// ---- hkNullContactMgrFactory (vtable 0x00A96B58)

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008992F0 XB1.2.1 ? PC1.2 0x006F1750 PC1.1 0x0074CAE0 PC1.0 0x0074CAF0 XB1.0 ?.
hkContactMgr* hkNullContactMgrFactory::createContactMgr(const hkCollidable&, const hkCollidable&, const hkCollisionInput&)
{
	return &m_nullContactMgr;
}

// FUNCTION PC1.2.1 0x00899300 XB1.2.1 0x827A2DA8 PC1.2 0x006F1760 PC1.1 0x0074CAF0 PC1.0 0x0074CB00 XB1.0 ?.


// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008996C0 XB1.2.1 0x827A3348 PC1.2 0x006F1B10 PC1.1 0x0074CEC0 PC1.0 0x0074CEA0 XB1.0 ?.
hkBool hkWorld::removeEntity(hkEntity* entity)
{
    if (areCriticalOperationsLocked())
    {
        hkWorldOperation::RemoveEntity op;
        op.m_entity = entity;
        m_pendingOperations->queueOperation(op);
        return false;
    }
    lockCriticalOperations();
    HK_TIMER_BEGIN_LIST("RemEntity", "Broadphase");
    hkWorldOperationUtil::removeEntityBP(this, entity);
    if (m_simulationType >= hkWorldCinfo::SIMULATION_TYPE_CONTINUOUS)
    {
        hkWorldOperationUtil::removeToiEventsOfEntity(static_cast<hkContinuousSimulation*>(m_simulation), entity);
    }
    HK_TIMER_SPLIT_LIST("Callbacks");
    hkWorldCallbackUtil::fireEntityRemoved(this, entity);
    hkEntityCallbackUtil::fireEntityRemoved(entity);
    allowCriticalOperations(false);
    HK_TIMER_SPLIT_LIST("Island");
    hkWorldOperationUtil::removeEntitySI(this, entity);
    if (entity->m_memSizeAndFlags == 0) entity->deallocateInternalArrays();
    entity->removeReference();
    allowCriticalOperations(true);
    unlockAndAttemptToExecutePendingOperations();
    HK_TIMER_END_LIST();
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089AD80 XB1.2.1 0x827A52D8 PC1.2 0x006F31D0 PC1.1 0x0074E580 PC1.0 0x0074E560 XB1.0 ?.
hkWorld::~hkWorld()
{
    m_maintenanceMgr->removeReference();
    m_maintenanceMgr = HK_NULL;
    if (m_modifyConstraintCriticalSection)
    {
        delete m_modifyConstraintCriticalSection;
        m_modifyConstraintCriticalSection = HK_NULL;
    }
    if (m_memoryWatchDog)
    {
        m_memoryWatchDog->removeReference();
        m_memoryWatchDog = HK_NULL;
    }
    while (m_phantoms.getSize() > 0)
    {
        removePhantom(m_phantoms[0]);
    }
    while (m_activeSimulationIslands.getSize() > 0)
    {
        hkSimulationIsland* island = m_activeSimulationIslands[0];
        if (island->m_entities.getSize() == 0) break;
        removeEntity(island->m_entities[0]);
    }
    while (m_inactiveSimulationIslands.getSize() > 0)
    {
        removeEntity(m_inactiveSimulationIslands[0]->m_entities[0]);
    }
    if (!m_wantSimulationIslands)
    {
        hkWorldOperationUtil::removeIslandFromDirtyList(this, m_activeSimulationIslands.back());
        delete m_activeSimulationIslands.back();
        m_activeSimulationIslands.popBack();
    }
    removeEntity(m_fixedRigidBody);
    m_fixedRigidBody = HK_NULL;
    while (m_fixedIsland->m_entities.getSize() > 0)
    {
        removeEntity(m_fixedIsland->m_entities[0]);
    }
    hkWorldOperationUtil::removeIslandFromDirtyList(this, m_fixedIsland);
    delete m_fixedIsland;
    m_fixedIsland = HK_NULL;
    hkWorldCallbackUtil::fireWorldDeleted(this);
    m_broadPhase->removeReference();
    m_broadPhase = HK_NULL;
    m_collisionDispatcher->removeReference();
    m_collisionDispatcher = HK_NULL;
    delete m_broadPhaseDispatcher;
    if (m_broadPhaseBorder)
    {
        m_broadPhaseBorder->removeReference();
    }
    delete m_phantomBroadPhaseListener;
    delete m_entityEntityBroadPhaseListener;
    m_collisionFilter->removeReference();
    delete m_collisionInput->m_config;
    // hkProcessCollisionInput is a plain struct here: the game frees it by constant size (0x2c, class 0x1c) without a
    // size field.
    hkMemory::getInstance().deallocateChunk(m_collisionInput, sizeof(hkProcessCollisionInput), HK_MEMORY_CLASS_AGENT);
    m_simulation->removeReference();
    delete m_pendingOperations;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089BF50 XB1.2.1 0x827A6AF8 PC1.2 0x006F43A0 PC1.1 0x0074F750 PC1.0 0x0074F730 XB1.0 ?.
void hkWorld::updateCollisionFilterOnWorld(hkUpdateCollisionFilterOnWorldMode updateMode, hkUpdateCollectionFilterMode updateShapeCollectionFilter)
{
    if (areCriticalOperationsLocked())
    {
        hkWorldOperation::UpdateFilterOnWorld op;
        op.m_collisionFilterUpdateMode = updateMode;
        op.m_updateShapeCollections = updateShapeCollectionFilter;
        queueOperation(op);
        return;
    }
    blockExecutingPendingOperations(true);
    HK_TIMER_BEGIN("UpdateFilterOnWorld", HK_NULL);
    if (updateMode == HK_UPDATE_FILTER_ON_WORLD_FULL_CHECK)
    {
        {
        const hkArray<hkSimulationIsland*>& activeIslands = getActiveSimulationIslands();
        for (int i = 0; i < activeIslands.getSize(); ++i)
        {
            const hkArray<hkEntity*>& entities = activeIslands[i]->getEntities();
            for (int j = 0; j < entities.getSize(); j++)
            {
                hkEntity* entity = entities[j];
                updateCollisionFilterOnEntity(entity, HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK, updateShapeCollectionFilter);
            }
        }
        }
        for (int i = 0; i < m_inactiveSimulationIslands.getSize(); ++i)
        {
            const hkArray<hkEntity*>& entities = m_inactiveSimulationIslands[i]->getEntities();
            for (int j = 0; j < entities.getSize(); j++)
            {
                hkEntity* entity = entities[j];
                updateCollisionFilterOnEntity(entity, HK_UPDATE_FILTER_ON_ENTITY_FULL_CHECK, updateShapeCollectionFilter);
            }
        }
    }
    else
    {
        lockCriticalOperations();
        const hkArray<hkSimulationIsland*>* arrays[2] = { &getActiveSimulationIslands(), &m_inactiveSimulationIslands };
        for (int a = 0; a < 2; a++)
        {
            hkInplaceArray<hkAgentNnEntry*, 32> agentsToRemove;
            for (int i = 0; i < arrays[a]->getSize(); ++i)
            {
                hkSimulationIsland* island = (*arrays[a])[i];
                hkAgentNnTrack& track = island->m_agentTrack;

                agentsToRemove.clear();
                for (int s = 0; s < track.m_sectors.getSize(); )
                {
                    hkAgentNnSector* currentSector = track.m_sectors[s];
                    hkAgentNnEntry* entry = currentSector->getBegin();
                    s++;
                    hkAgentNnEntry* endEntry = (s == track.m_sectors.getSize()) ? hkAddByteOffset(entry, track.m_bytesUsedInLastSector) : hkAddByteOffset(entry, track.m_sectorSize);
                    for (; entry < endEntry; entry = hkAddByteOffset(entry, entry->m_size))
                    {
                        if (!getCollisionFilter()->isCollisionEnabled(*entry->m_collidable[0], *entry->m_collidable[1]))
                        {
                            goto removeAgentLabel;
                        }
                        {
                            hkCollidableQualityType qt0 = entry->m_collidable[0]->getQualityType();
                            hkCollidableQualityType qt1 = entry->m_collidable[1]->getQualityType();
                            int collisionQuality = getCollisionDispatcher()->getCollisionQualityIndex(qt0, qt1);
                            if (collisionQuality == hkCollisionDispatcher::COLLISION_QUALITY_INVALID)
                            {
                                goto removeAgentLabel;
                            }
                        }
                        if (updateShapeCollectionFilter == HK_UPDATE_COLLECTION_FILTER_PROCESS_SHAPE_COLLECTIONS)
                        {
                            hkAgentNnMachine_UpdateShapeCollectionFilter(entry, *getCollisionInput());
                        }
                        continue;
                        {
                        removeAgentLabel:
                            agentsToRemove.pushBack(entry);
                            island->m_splitCheckRequested = true;
                        }
                    }
                }
                while (agentsToRemove.getSize())
                {
                    hkAgentNnEntry* agent = agentsToRemove.back();
                    agentsToRemove.popBack();
                    hkWorldAgentUtil::removeAgent(agent);
                }
            }
        }
        m_lockCount--;
    }

    if (updateMode == HK_UPDATE_FILTER_ON_WORLD_FULL_CHECK)
    {
        for (int i = 0; i < m_phantoms.getSize(); i++)
        {
            hkPhantom* phantom = m_phantoms[i];
            updateCollisionFilterOnPhantom(phantom, updateShapeCollectionFilter);
        }
    }

    blockExecutingPendingOperations(false);
    attemptToExecutePendingOperations();
    HK_TIMER_END();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089C310 XB1.2.1 0x827A6F98 PC1.2 0x006F4760 PC1.1 0x0074FB10 PC1.0 0x0074FAF0 XB1.0 ?.
void hkWorld::addEntityBatch(hkEntity* const* entityBatch, int numEntities, hkEntityActivation initialActivationState)
{
    if (numEntities == 0)
    {
        return;
    }
    if (areCriticalOperationsLocked())
    {
        hkWorldOperation::AddEntityBatch op;
        op.m_entities = const_cast<hkEntity**>(entityBatch);
        op.m_numEntities = static_cast<hkUint16>(numEntities);
        op.m_activation = initialActivationState;
        queueOperation(op);
        return;
    }
    HK_TIMER_BEGIN_LIST("AddEntities", "init");
    lockCriticalOperations();
    hkLocalArray<hkBroadPhaseHandle*> collList(numEntities);
    hkLocalArray<hkAabb> aabbList(numEntities);
    bool islandUsed = false;
    hkSimulationIsland* island;
    if (m_wantSimulationIslands)
    {
        island = new hkSimulationIsland(this);
        if (initialActivationState == HK_ENTITY_ACTIVATION_DO_ACTIVATE)
        {
            island->m_storageIndex = static_cast<hkUint16>(getActiveSimulationIslands().getSize());
            island->m_splitCheckRequested = true;
            island->m_isInActiveIslandsArray = true;
            island->m_active = true;
        }
        else
        {
            island->m_storageIndex = static_cast<hkUint16>(m_inactiveSimulationIslands.getSize());
            island->m_splitCheckRequested = true;
            island->m_isInActiveIslandsArray = false;
            island->m_active = false;
        }
    }
    else
    {
        island = getActiveSimulationIslands()[0];
        island->m_entities.reserve(island->m_entities.getSize() + numEntities);
    }
    hkReal tolerance = getCollisionInput()->getTolerance() * .5f;
    for (int i = 0; i < numEntities; i++)
    {
        hkEntity* entity = entityBatch[i];
        entity->addReference();
        if (!entity->getCollidable()->getMotionState())
        {
            entity->m_collidable.setMotionState(entity->getMotionState());
        }
        hkMotionState* ms = static_cast<hkRigidBody*>(entity)->getRigidMotion()->getMotionState();
        hkSweptTransformUtil::setTimeInformation(hkTime(0.0f), 0.0f, *ms);
        entity->setWorld(this);
        if (entity->isFixed())
        {
            m_fixedIsland->internalAddEntity(entity);
        }
        else
        {
            islandUsed = true;
            island->internalAddEntity(entity);
        }
        hkCollidable* c = entity->getCollidable();
        const hkShape* shape = c->getShape();
        if (shape)
        {
            hkAabb& aabb = *aabbList.expandByUnchecked(1);
            c->getShape()->getAabb(c->getTransform(), tolerance, aabb);
            collList.pushBackUnchecked(c->getBroadPhaseHandle());
        }
    }
    if (m_wantSimulationIslands)
    {
        if (islandUsed)
        {
            hkArray<hkSimulationIsland*>& islands = (initialActivationState == HK_ENTITY_ACTIVATION_DO_ACTIVATE) ? m_activeSimulationIslands : m_inactiveSimulationIslands;
            islands.pushBack(island);
        }
        else
        {
            delete island;
        }
    }
    hkLocalArray<hkBroadPhaseHandlePair> pairsOut(m_broadPhaseQuerySize);
    HK_TIMER_SPLIT_LIST("Broadphase");
    m_broadPhase->addObjectBatch(collList, aabbList, pairsOut);
    HK_TIMER_SPLIT_LIST("CreateAgents");
    m_broadPhaseDispatcher->addPairs(static_cast<hkTypedBroadPhaseHandlePair*>(pairsOut.begin()), pairsOut.getSize(), getCollisionFilter());
    HK_TIMER_SPLIT_LIST("AddedCb");
    for (int i = 0; i < numEntities; i++)
    {
        hkEntity* entity = entityBatch[i];
        hkWorldCallbackUtil::fireEntityAdded(this, entity);
        hkEntityCallbackUtil::fireEntityAdded(entity);
    }
    unlockAndAttemptToExecutePendingOperations();
    HK_TIMER_END_LIST();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089C8E0 XB1.2.1 0x827A7790 PC1.2 0x006F4D30 PC1.1 0x007500E0 PC1.0 0x007500C0 XB1.0 ?.
void hkWorld::removeEntityBatch(hkEntity* const* entityBatch, int numEntities)
{
    if (numEntities < 1)
    {
        return;
    }
    if (m_lockCount)
    {
        hkWorldOperation::RemoveEntityBatch op;
        op.m_entities = const_cast<hkEntity**>(entityBatch);
        op.m_numEntities = static_cast<hkUint16>(numEntities);
        m_pendingOperations->queueOperation(op);
        return;
    }
    m_lockCount++;
    HK_TIMER_BEGIN_LIST("RemEntities", "Init+CallBck");
    hkLocalArray<hkBroadPhaseHandle*> handles(numEntities);
    {
        hkEntity* const* end = entityBatch + numEntities;
        for (hkEntity* const* it = entityBatch; it != end; ++it)
        {
            hkLinkedCollidable* collidable = &(*it)->m_collidable;
            if (collidable->getShape())
            {
                handles.pushBackUnchecked(collidable->getBroadPhaseHandle());
            }
        }
    }
    HK_TIMER_SPLIT_LIST("BroadPhase");
    {
        hkLocalArray<hkBroadPhaseHandlePair> removedPairs(m_broadPhaseQuerySize);
        m_broadPhase->removeObjectBatch(handles, removedPairs);
        HK_TIMER_SPLIT_LIST("DelAgents");
        m_broadPhaseDispatcher->removePairs(static_cast<hkTypedBroadPhaseHandlePair*>(removedPairs.begin()), removedPairs.getSize());
    }
    if (m_simulationType >= hkWorldCinfo::SIMULATION_TYPE_CONTINUOUS)
    {
        static_cast<hkContinuousSimulation*>(m_simulation)->removeToiEventsOfEntities(const_cast<hkEntity**>(entityBatch), numEntities);
    }
    HK_TIMER_SPLIT_LIST("RemoveCb");
    hkEntity* const* end = entityBatch + numEntities;
    for (hkEntity* const* it = entityBatch; it != end; ++it)
    {
        hkWorldCallbackUtil::fireEntityRemoved(this, *it);
        hkEntityCallbackUtil::fireEntityRemoved(*it);
        hkWorldOperationUtil::removeEntitySI(this, *it);
        if ((*it)->m_memSizeAndFlags == 0) (*it)->deallocateInternalArrays();
        (*it)->removeReference();
    }
    HK_TIMER_END_LIST();
    m_lockCount--;
    attemptToExecutePendingOperations();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089CD00 XB1.2.1 0x827A7D00 PC1.2 0x006F5150 PC1.1 0x00750500 PC1.0 0x007504E0 XB1.0 ?.
void hkWorld::addPhantomBatch(hkPhantom* const* phantomBatch, int numPhantoms)
{
    if (m_lockCount + m_lockCountForPhantoms)
    {
        hkWorldOperation::AddPhantomBatch op;
        op.m_phantoms = const_cast<hkPhantom**>(phantomBatch);
        op.m_numPhantoms = static_cast<hkUint16>(numPhantoms);
        m_pendingOperations->queueOperation(op);
        return;
    }
    m_lockCount++;
    hkLocalArray<hkBroadPhaseHandle*> handles(numPhantoms);
    hkLocalArray<hkAabb> aabbs(numPhantoms);
    aabbs.m_size = numPhantoms;
    handles.m_size = numPhantoms;
    for (int i = 0; i < numPhantoms; i++)
    {
        hkPhantom* phantom = phantomBatch[i];
        if (!phantom->m_collidable.getMotionState()) phantom->m_collidable.setMotionState(phantom->getMotionState());
        phantom->m_world = this;
        handles[i] = phantom->m_collidable.getBroadPhaseHandle();
        phantom->calcAabb(aabbs[i]);
        phantom->addReference();
        m_phantoms.pushBack(phantom);
        hkWorldCallbackUtil::firePhantomAdded(this, phantom);
        phantom->firePhantomAdded();
    }
    hkLocalArray<hkBroadPhaseHandlePair> newPairs(m_broadPhaseQuerySize);
    m_broadPhase->addObjectBatch(handles, aabbs, newPairs);
    m_broadPhaseDispatcher->addPairs(static_cast<hkTypedBroadPhaseHandlePair*>(newPairs.begin()), newPairs.getSize(), m_collisionFilter);
    m_lockCount--;
    attemptToExecutePendingOperations();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089D080 XB1.2.1 0x827A8138 PC1.2 0x006F54D0 PC1.1 0x00750880 PC1.0 0x00750860 XB1.0 ?.
void hkWorld::removePhantomBatch(hkPhantom* const* phantomBatch, int numPhantoms)
{
    if (m_lockCount + m_lockCountForPhantoms)
    {
        hkWorldOperation::RemovePhantomBatch op;
        op.m_phantoms = const_cast<hkPhantom**>(phantomBatch);
        op.m_numPhantoms = static_cast<hkUint16>(numPhantoms);
        m_pendingOperations->queueOperation(op);
        return;
    }
    m_lockCount++;
    hkLocalArray<hkBroadPhaseHandle*> handles(numPhantoms);
    for (int i = 0; i < numPhantoms; i++)
    {
        hkPhantom* phantom = phantomBatch[i];
        handles.pushBackUnchecked(phantom->m_collidable.getBroadPhaseHandle());
        hkWorldCallbackUtil::firePhantomRemoved(this, phantom);
        phantom->firePhantomRemoved();
    }
    {
        hkLocalArray<hkBroadPhaseHandlePair> removedPairs(m_broadPhaseQuerySize);
        m_broadPhase->removeObjectBatch(handles, removedPairs);
        m_broadPhaseDispatcher->removePairs(static_cast<hkTypedBroadPhaseHandlePair*>(removedPairs.begin()), removedPairs.getSize());
    }
    for (int i = 0; i < numPhantoms; i++)
    {
        hkPhantom* phantom = phantomBatch[i];
        phantom->m_world = 0;
        m_phantoms.removeAt(m_phantoms.indexOf(phantom));
        if (phantom->m_memSizeAndFlags == 0) phantom->deallocateInternalArrays();
        phantom->removeReference();
    }
    m_lockCount--;
    attemptToExecutePendingOperations();
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008993F0 XB1.2.1 0x827A2EF8 PC1.2 0x006F1840 PC1.1 0x0074CBF0 PC1.0 0x0074CBD0 XB1.0 ?.
static void hkWorld_setupContactMgrFactories(hkWorld* world, hkCollisionDispatcher* dispatcher)
{
    hkContactMgrFactory* simple = new hkSimpleConstraintContactMgr::Factory(world);
    hkContactMgrFactory* report = new hkReportContactMgr::Factory(world);
    hkContactMgrFactory* none = new hkNullContactMgrFactory();
    dispatcher->registerContactMgrFactoryWithAll(simple, 1);
    dispatcher->registerContactMgrFactoryWithAll(report, 2);
    dispatcher->registerContactMgrFactoryWithAll(none, 3);
    simple->removeReference();
    report->removeReference();
    none->removeReference();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkWorldDynamicsStepInfo::hkWorldDynamicsStepInfo() {}
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkPhantomBroadPhaseListener::hkPhantomBroadPhaseListener() {}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkProcessCollisionInput::hkProcessCollisionInput() {}
// ). The second argument is the Havok SDK version stamp (0x7595 expected). The six deactivation classes come from the
// constants in the loop.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089A230 XB1.2.1 0x827A44C8 PC1.2 0x006F2680 PC1.1 0x0074DA30 PC1.0 0x0074DA10 XB1.0 ?.
hkWorld::hkWorld(const hkWorldCinfo& info, unsigned int sdkVersion)
    : m_timeOfNextFrame(0.0f), m_timeOfLastPsi(0.0f), m_timeOfNextPsi(0.0f)
{
    m_pendingOperations = new hkWorldOperationQueue(this);
    m_pendingOperationQueues = 0;
    m_pendingOperationsCount = 0;
    m_lockCount = 0;
    m_lockCountForPhantoms = 0;
    m_blockExecutingPendingOperations = false;
    m_criticalOperationsAllowed = true;
    m_pendingOperationQueueCount = 1;
    m_modifyConstraintCriticalSection = 0;
    if (sdkVersion != 0x7595)
    {
        char buffer[512];
        hkOstream stream(buffer, sizeof(buffer), true);
        stream << "** Havok libs built with version [" << 0x7595 << "], used with code built with [" << sdkVersion << "]. **";
        hkError::getInstance().message(hkError::MESSAGE_ERROR, 0x53c94b42, buffer, ".\\world\\hkWorld.cpp", 0x859);
    }
    m_simulationType = hkWorldCinfo::SIMULATION_TYPE_INVALID;
    m_simulation = 0;
    m_gravity = info.m_gravity;
    m_shouldActivateOnRigidBodyTransformChange = info.m_shouldActivateOnRigidBodyTransformChange;
    m_toiCollisionResponseRotateNormal = info.m_toiCollisionResponseRotateNormal;
    m_highFrequencyDeactivationPeriod = info.m_highFrequencyDeactivationPeriod;
    m_lowFrequencyDeactivationPeriod = info.m_lowFrequencyDeactivationPeriod;

    hkSolverInfo& solver = m_dynamicsStepInfo.m_solverInfo;
    solver.m_one = 1.0f;
    solver.m_tau = info.m_solverTau;
    solver.m_damping = info.m_solverDamp;
    solver.m_frictionTau = info.m_solverTau * 0.5f;
    solver.m_contactRestingVelocity = info.m_contactRestingVelocity;
    solver.m_numSteps = info.m_solverIterations;
    solver.m_invNumSteps = 1.0f / info.m_solverIterations;
    hkReal gravityLength = info.m_gravity.length3();
    if (gravityLength == 0.0f) gravityLength = 9.81f;
    for (int i = 0; i < hkSolverInfo::DEACTIVATION_CLASSES_END; i++)
    {
        hkReal velocity, slow, scale;
        switch (i)
        {
            case 0:
            case 1: velocity = 1.1920929e-7f; slow = 0.0f; scale = 1000.0f; break;
            case 2: velocity = 0.01f; slow = 0.08f; scale = 0.1f; break;
            case 3: velocity = 0.017f; slow = 0.2f; scale = 0.1f; break;
            case 4: velocity = 0.02f; slow = 0.3f; scale = 0.1f; break;
            default: velocity = 0.025f; slow = 0.4f; scale = 0.05f; break;
        }
        hkSolverInfo::DeactivationInfo& d = solver.m_deactivationInfo[i];
        d.m_stepsToDeactivate = static_cast<unsigned int>(solver.m_numSteps * scale * (1.0f / 0.016f));
        hkReal linear = velocity * gravityLength;
        hkReal linearInv = 1.0f / linear;
        d.m_slowObjectVelocityMultiplier = 1.0f - slow * linearInv * gravityLength * solver.m_invNumSteps * 0.016f;
        d.m_linearVelocityThresholdInv = linearInv;
        d.m_angularVelocityThresholdInv = 1.0f / (linear * (0.1f * gravityLength));
        if (slow > 0.0f)
        {
            d.m_relativeSleepVelocityThreshold = solver.m_invNumSteps / slow * 0.016f;
        }
        else
        {
            d.m_relativeSleepVelocityThreshold = HK_REAL_MAX * 0.0625f;
        }
    }
    m_memoryWatchDog = info.m_memoryWatchDog;
    if (m_memoryWatchDog) reinterpret_cast<hkReferencedObject*>(m_memoryWatchDog)->addReference();
    m_wantSimulationIslands = info.m_enableSimulationIslands;
    m_wantDeactivation = info.m_enableDeactivation;
    if (!m_wantSimulationIslands && m_wantDeactivation) m_wantDeactivation = false;

    m_broadPhaseExtents[0] = info.m_broadPhaseWorldAabb.m_min;
    m_broadPhaseExtents[1] = info.m_broadPhaseWorldAabb.m_max;
    m_broadPhaseNumMarkers = info.m_broadPhaseNumMarkers;
    m_broadPhase = hkBroadPhase::m_defaultCreationFunction(m_broadPhaseExtents[0], m_broadPhaseExtents[1], info.m_broadPhaseNumMarkers);
    m_broadPhaseQuerySize = info.m_broadPhaseQuerySize;
    m_broadPhaseUpdateSize = m_broadPhaseQuerySize / 2;
    m_broadPhaseDispatcher = new hkTypedBroadPhaseDispatcher();
    m_phantomBroadPhaseListener = new hkPhantomBroadPhaseListener();
    m_entityEntityBroadPhaseListener = new hkEntityEntityBroadPhaseListener(this);
    m_broadPhaseDispatcher->setBroadPhaseListener(m_phantomBroadPhaseListener, hkWorldObject::BROAD_PHASE_ENTITY, hkWorldObject::BROAD_PHASE_PHANTOM);
    m_broadPhaseDispatcher->setBroadPhaseListener(m_phantomBroadPhaseListener, hkWorldObject::BROAD_PHASE_PHANTOM, hkWorldObject::BROAD_PHASE_ENTITY);
    m_broadPhaseDispatcher->setBroadPhaseListener(m_phantomBroadPhaseListener, hkWorldObject::BROAD_PHASE_PHANTOM, hkWorldObject::BROAD_PHASE_PHANTOM);
    m_broadPhaseDispatcher->setBroadPhaseListener(m_entityEntityBroadPhaseListener, hkWorldObject::BROAD_PHASE_ENTITY, hkWorldObject::BROAD_PHASE_ENTITY);

    hkContactMgrFactory* defaultFactory = new hkSimpleConstraintContactMgr::Factory(this);
    m_collisionDispatcher = new hkCollisionDispatcher(hkNullAgent::createNullAgent, defaultFactory);
    defaultFactory->removeReference();
    if (info.m_collisionFilter)
    {
        m_collisionFilter = info.m_collisionFilter;
        m_collisionFilter->addReference();
    }
    else
    {
        m_collisionFilter = new hkNullCollisionFilter();
    }
    m_collisionInput = new hkProcessCollisionInput();
    m_collisionInput->m_dispatcher = m_collisionDispatcher;
    m_collisionInput->m_tolerance = info.m_collisionTolerance;
    m_collisionInput->m_filter = m_collisionFilter;
    m_collisionInput->m_config = new hkCollisionAgentConfig();
    m_contactPointGeneration = info.m_contactPointGeneration;
    m_collisionInput->m_config->m_iterativeLinearCastEarlyOutDistance = info.m_iterativeLinearCastEarlyOutDistance;
    m_collisionInput->m_config->m_iterativeLinearCastMaxIterations = info.m_iterativeLinearCastMaxIterations;
    m_collisionInput->m_createPredictiveAgents = false;
    m_collisionInput->m_collisionQualityInfo = m_collisionDispatcher->getCollisionQualityInfo(hkCollisionDispatcher::COLLISION_QUALITY_PSI);
    hkWorld_setupContactMgrFactories(this, m_collisionDispatcher);

    hkWorldCinfo::SimulationType simulationType = static_cast<hkWorldCinfo::SimulationType>(static_cast<int>(info.m_simulationType));
    if (info.m_simulationType != m_simulationType)
    {
        delete m_simulation;
        m_simulationType = info.m_simulationType;
        switch (m_simulationType)
        {
            case hkWorldCinfo::SIMULATION_TYPE_DISCRETE: m_simulation = new hkDiscreteSimulation(); break;
            case hkWorldCinfo::SIMULATION_TYPE_HALFSTEP: m_simulation = new hkHalfstepSimulation(); break;
            case hkWorldCinfo::SIMULATION_TYPE_ASYNCHRONOUS: m_simulation = new hkAsynchronousSimulation(); break;
            case hkWorldCinfo::SIMULATION_TYPE_CONTINUOUS_HALFSTEP: m_simulation = new hkContinuousSimulation(1); break;
            case hkWorldCinfo::SIMULATION_TYPE_CONTINUOUS_ONE_THIRD_STEP: m_simulation = new hkContinuousSimulation(2); break;
            case hkWorldCinfo::SIMULATION_TYPE_BACKSTEP_SIMPLE: m_simulation = new hkBackstepSimulation(hkBackstepSimulation::SIMPLE); break;
            case hkWorldCinfo::SIMULATION_TYPE_BACKSTEP_NON_PENETRATING: m_simulation = new hkBackstepSimulation(hkBackstepSimulation::NON_PENETRATING); break;
            case hkWorldCinfo::SIMULATION_TYPE_MULTITHREADED:
                m_modifyConstraintCriticalSection = new hkCriticalSection(4000);
                m_simulation = new hkMultiThreadedSimulation(this);
                break;
            default:
                m_simulationType = hkWorldCinfo::SIMULATION_TYPE_CONTINUOUS;
                *reinterpret_cast<int*>(&const_cast<hkWorldCinfo&>(info).m_simulationType) = hkWorldCinfo::SIMULATION_TYPE_CONTINUOUS;
                // fall through
            case hkWorldCinfo::SIMULATION_TYPE_CONTINUOUS: m_simulation = new hkContinuousSimulation(0); break;
        }
    }
    hkReal collisionGravity = m_gravity.length3();
    if (collisionGravity == 0.0f) collisionGravity = 9.81f;
    {
    hkCollisionDispatcher::InitCollisionQualityInfo quality;
    quality.m_gravityLength = collisionGravity;
    quality.m_collisionTolerance = m_collisionInput->m_tolerance;
    quality.m_minDeltaTime = info.m_expectedMinPsiDeltaTime;
    quality.m_maxLinearVelocity = info.m_expectedMaxLinearVelocity;
    quality.m_wantContinuousCollisionDetection = info.m_simulationType >= hkWorldCinfo::SIMULATION_TYPE_CONTINUOUS;
    quality.m_enableNegativeManifoldTims = info.m_contactPointGeneration == hkWorldCinfo::CONTACT_POINT_REJECT_MANY;
    quality.m_enableNegativeToleranceToCreateNon4dContacts = info.m_contactPointGeneration >= hkWorldCinfo::CONTACT_POINT_REJECT_DUBIOUS;
    quality.m_defaultConstraintPriority = 1;
    quality.m_toiConstraintPriority = 2;
    quality.m_toiHigherConstraintPriority = 3;
    m_collisionDispatcher->initCollisionQualityInfo(quality);
    quality.m_toiForcedConstraintPriority = 4;
    }
    m_collisionInput->m_collisionQualityInfo = m_collisionDispatcher->getCollisionQualityInfo(hkCollisionDispatcher::COLLISION_QUALITY_PSI);

    m_fixedIsland = new hkSimulationIsland(this);
    m_fixedIsland->m_storageIndex = 0xffff;
    m_fixedIsland->m_active = false;
    m_fixedIsland->m_isInActiveIslandsArray = false;
    if (!m_wantSimulationIslands)
    {
        hkSimulationIsland* island = new hkSimulationIsland(this);
        m_activeSimulationIslands.pushBack(island);
        island->m_storageIndex = 0;
    }
    hkRigidBodyCinfo fixedInfo;
    fixedInfo.m_motionType = hkMotion::MOTION_FIXED;
    fixedInfo.m_mass = 0.0f;
    hkError::getInstance().setEnabled(0x7cdcd39f, false);
    m_fixedRigidBody = new hkRigidBody(fixedInfo);
    hkError::getInstance().setEnabled(0x7cdcd39f, true);
    addEntity(m_fixedRigidBody, HK_ENTITY_ACTIVATION_DO_ACTIVATE);
    m_fixedRigidBody->removeReference();
    m_dynamicsStepInfo.m_stepInfo.m_deltaTime = 0.0f;
    m_collisionInput->m_dynamicsInfo = &m_dynamicsStepInfo;
    if (info.m_broadPhaseBorderBehaviour != hkWorldCinfo::BROADPHASE_BORDER_DO_NOTHING)
    {
        m_broadPhaseBorder = new hkBroadPhaseBorder(this, info.m_broadPhaseBorderBehaviour);
    }
    else
    {
        m_broadPhaseBorder = 0;
    }
    m_maintenanceMgr = new hkDefaultWorldMaintenanceMgr();
    m_maintenanceMgr->init(this);
    if (info.m_simulationType != hkWorldCinfo::SIMULATION_TYPE_MULTITHREADED) m_multiThreadLock.disableChecks();
}

// FUNCTION PC1.2.1 0x00898870 XB1.2.1 0x827A1F48 PC1.2 0x006F0CD0 PC1.1 0x0074C000 PC1.0 F0x007BD6B0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00898850 XB1.2.1 ? PC1.2 0x006F0CB0 PC1.1 0x0066D680 PC1.0 0x0066D960 XB1.0 ?.

// FUNCTION PC1.2.1 0x0089B360 XB1.2.1 0x827A5AC8 PC1.2 0x006F37B0 PC1.1 0x0074EB60 PC1.0 0x0074EB40 XB1.0 ?.
