// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/physics/hkcollide/dispatch/hkcollisiondispatcher.h).

#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkbase/memory/hkMemory.h>
#include <hkbase/string/hkString.h>
#include <hkcollide/dispatch/agent3bridge/hkAgent3Bridge.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCdBodyPairCollector.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/agent/hkCollisionAgent.h>
#include <hkcollide/agent/hkCollisionInput.h>
#include <hkcollide/agent/hkCollisionQualityInfo.h>
#include <hkcollide/agent/hkContactMgr.h>
#include <hkcollide/agent/hkLinearCastCollisionInput.h>
#include <hkcollide/agent/hkProcessCollisionOutput.h>
#include <hkcollide/agent/null/hkNullAgent.h>
#include <hkcollide/dispatch/contactmgr/hkContactMgrFactory.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/hkShapeType.h>
#include <hkinternal/collide/agent3/hkAgent3.h>
#include <math.h>
#include <new>
#include <string.h>

// The agent3 table entry 0 the constructor installs. Name src: TDU PDB.
namespace hkNullAgent3
{
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008DA260 XB1.2.1 ? PC1.2 0x007324B0 PC1.1 0x007C3560 PC1.0 0x007C34E0 XB1.0 ?.
hkAgentData* HK_CALL create(const hkAgent3Input& input, hkAgentEntry* entry, hkAgentData* freeMemory)
{
	entry->m_streamCommand = hkAgent3::STREAM_NULL;
	return freeMemory;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008DA270 XB1.2.1 ? PC1.2 0x007324C0 PC1.1 0x007C3570 PC1.0 0x007C34F0 XB1.0 ?.
hkAgentData* HK_CALL process(const hkAgent3ProcessInput& input, hkAgentEntry* entry, hkAgentData* agentData, hkVector4* separatingNormalOut, hkProcessCollisionOutput& result)
{
	return agentData;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x00918000 XB1.2.1 ? PC1.2 F0x007324A0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void HK_CALL destroy(hkAgentEntry* entry, hkAgentData* agentData, hkContactMgr* mgr)
{
}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DA3E0 XB1.2.1 0x827F1768 PC1.2 0x00732630 PC1.1 0x007C36E0 PC1.0 0x007C3660 XB1.0 ?.
void hkCollisionDispatcher::setEnableChecks(hkBool enable)
{
    m_checkEnabled = enable;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DA510 XB1.2.1 0x827F1960 PC1.2 0x00732760 PC1.1 0x007C3810 PC1.0 0x007C3790 XB1.0 ?.
void hkCollisionDispatcher::disableDebugging()
{
    if (m_debugAgent2Table != 0)
    {
        hkMemory::getInstance().deallocate(m_debugAgent2Table);
        hkMemory::getInstance().deallocate(m_debugAgent2TablePred);
        hkMemory::getInstance().deallocate(m_debugAgent3Table);
        hkMemory::getInstance().deallocate(m_debugAgent3TablePred);
        m_debugAgent2Table = 0;
        m_debugAgent2TablePred = 0;
        m_debugAgent3Table = 0;
        m_debugAgent3TablePred = 0;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DA3F0 XB1.2.1 0x827F1770 PC1.2 0x00732640 PC1.1 0x007C36F0 PC1.0 0x007C3670 XB1.0 ?.
void hkCollisionDispatcher::registerContactMgrFactoryWithAll(hkContactMgrFactory* fac, int responseA)
{
    for (int i = 0; i < 8; i++)
    {
        fac->addReference();
        m_contactMgrFactory[i][responseA]->removeReference();
        m_contactMgrFactory[i][responseA] = fac;
        fac->addReference();
        m_contactMgrFactory[responseA][i]->removeReference();
        m_contactMgrFactory[responseA][i] = fac;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DA800 XB1.2.1 0x827F1C40 PC1.2 0x00732A50 PC1.1 0x007C3B00 PC1.0 0x007C3A80 XB1.0 ?.
void hkCollisionDispatcher::updateHasAlternateType(hkShapeType primaryType, hkShapeType alternateType, int depth)
{
    m_hasAlternateType[primaryType] |= m_hasAlternateType[alternateType];
    for (int i = 0; i < m_shapeInheritance.getSize(); i++)
    {
        const ShapeInheritance& si = m_shapeInheritance[i];
        if (si.m_alternateType == primaryType)
        {
            updateHasAlternateType(si.m_primaryType, si.m_alternateType, depth + 1);
        }
    }
}

// FUNCTION PC1.2.1 0x008DAD30 XB1.2.1 0x827F2280 PC1.2 0x00732F80 PC1.1 0x007C4030 PC1.0 0x007C3FB0 XB1.0 ?.
hkCollisionDispatcher::~hkCollisionDispatcher()
{
    disableDebugging();
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            hkContactMgrFactory* f = m_contactMgrFactory[i][j];
            if (f)
            {
                f->removeReference();
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DB020 XB1.2.1 0x827F2668 PC1.2 0x00733270 PC1.1 0x007C4320 PC1.0 0x007C42A0 XB1.0 ?.
void hkCollisionDispatcher::registerAlternateShapeType(hkShapeType primaryType, hkShapeType alternateType)
{
    for (int i = 0; i < m_shapeInheritance.getSize(); i++)
    {
        if (m_shapeInheritance[i].m_primaryType == primaryType && m_shapeInheritance[i].m_alternateType == alternateType)
        {
            m_shapeInheritance.removeAtAndCopy(i);
            i--;
        }
    }
    updateHasAlternateType(primaryType, alternateType, 0);
    ShapeInheritance& si = m_shapeInheritance.expandOne();
    si.m_primaryType = primaryType;
    si.m_alternateType = alternateType;
}

/* the scalar deleting destructor is emitted from the vtable; this helper only forces the vtable into the object */
// FUNCTION PC1.2.1 0x008DB0F0 XB1.2.1 0x827F2780 PC1.2 0x00733340 PC1.1 0x007C43F0 PC1.0 0x007C4370 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DAEB0 XB1.2.1 0x827F2480 PC1.2 0x00733100 PC1.1 0x007C41B0 PC1.0 0x007C4130 XB1.0 ?.
int hkCollisionDispatcher::registerAgent3(hkCollisionDispatcher::Agent3Funcs& f, hkShapeType typeA, hkShapeType typeB)
{
	m_agent3Registered = true;
#ifdef VIBLIVION  // 64-bit entry header (64/80 bytes) + agent data; entry sizes are stored in a byte (<= 255)
	m_agent3AgentSize = 0xC0;
	m_agent3SectorSize = 0x300;
#else
	m_agent3AgentSize = 0x80;
	m_agent3SectorSize = 0x200;
#endif

	Agent3FuncsIntern f3;
	static_cast<Agent3Funcs&>(f3) = f;
	f3.m_symmetric = hkAgent3::IS_SYMMETRIC;

	if (typeA != typeB && !f.m_ignoreSymmetricVersion)
	{
		f3.m_symmetric = hkAgent3::IS_NOT_SYMMETRIC_AND_FLIPPED;
		m_agent3Func[m_numAgent3Types] = f3;
		internalRegisterCollisionAgent(m_agent3Types, m_numAgent3Types, typeB, typeA, typeB, typeA, m_debugAgent3Table, 0);
		if (f3.m_isPredictive)
		{
			internalRegisterCollisionAgent(m_agent3TypesPred, m_numAgent3Types, typeA, typeB, typeA, typeB, m_debugAgent3TablePred, 0);
		}
		m_numAgent3Types++;
		f3.m_symmetric = hkAgent3::IS_NOT_SYMMETRIC;
	}

	m_agent3Func[m_numAgent3Types] = f3;
	internalRegisterCollisionAgent(m_agent3Types, m_numAgent3Types, typeA, typeB, typeA, typeB, m_debugAgent3Table, 0);
	if (f3.m_isPredictive)
	{
		internalRegisterCollisionAgent(m_agent3TypesPred, m_numAgent3Types, typeA, typeB, typeA, typeB, m_debugAgent3TablePred, 0);
	}
	return m_numAgent3Types++;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DADD0 XB1.2.1 0x827F2360 PC1.2 0x00733020 PC1.1 0x007C40D0 PC1.0 0x007C4050 XB1.0 ?.
void hkCollisionDispatcher::registerCollisionAgent(hkCollisionDispatcher::AgentFuncs& f, hkShapeType typeA, hkShapeType typeB)
{
	m_agent2Func[m_numAgent2Types] = f;
	internalRegisterCollisionAgent(m_agent3Types, 1, typeA, typeB, typeA, typeB, m_debugAgent3Table, 0);
	internalRegisterCollisionAgent(m_agent2Types, m_numAgent2Types, typeA, typeB, typeA, typeB, m_debugAgent2Table, 0);
	if (f.m_isPredictive)
	{
		internalRegisterCollisionAgent(m_agent3TypesPred, 1, typeA, typeB, typeA, typeB, m_debugAgent3TablePred, 0);
		internalRegisterCollisionAgent(m_agent2TypesPred, m_numAgent2Types, typeA, typeB, typeA, typeB, m_debugAgent2TablePred, 0);
	}
	m_numAgent2Types++;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DA470 XB1.2.1 0x827F1860 PC1.2 0x007326C0 PC1.1 0x007C3770 PC1.0 0x007C36F0 XB1.0 ?.
void hkCollisionDispatcher::calcStatistics(hkStatisticsCollector* collector) const
{
	collector->beginObject(HK_NULL, hkStatisticsCollector::MEMORY_INSTANCE, this);
	if (m_debugAgent2Table)
	{
		collector->addChunk("DebugTable", hkStatisticsCollector::MEMORY_ENGINE, m_debugAgent2Table, 0xc00);
		collector->addChunk("DebugTable", hkStatisticsCollector::MEMORY_ENGINE, m_debugAgent2TablePred, 0xc00);
		collector->addChunk("DebugTable", hkStatisticsCollector::MEMORY_ENGINE, m_debugAgent3Table, 0xc00);
		collector->addChunk("DebugTable", hkStatisticsCollector::MEMORY_ENGINE, m_debugAgent3TablePred, 0xc00);
	}
	collector->endObject();
}

const char* HK_CALL hkGetShapeTypeName(hkShapeType type);  // 0x0090BA40

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DA580 XB1.2.1 0x827F1A10 PC1.2 0x007327D0 PC1.1 0x007C3880 PC1.0 0x007C3800 XB1.0 ?.
// Fills the (typeA, typeB) cell of an agent type table; a shape type that
// is registered as an alternate of another is registered recursively for the primary type, and the wildcard type -1 covers every type (each wildcard
// lowers the priority). With checks enabled a more general registration over a more specialised one is reported (hkString::snprintf into a local buffer).

void hkCollisionDispatcher::internalRegisterCollisionAgent(unsigned char agentTypesTable[32][32], int agentType, hkShapeType typeA, hkShapeType typeB, hkShapeType origA, hkShapeType origB, DebugTable* debugTable, int depth)
{
	char buffer[1024];
	m_collisionAgentRegistered = true;
	for (int i = 0; i < m_shapeInheritance.m_size; i++)
	{
		const ShapeInheritance& si = m_shapeInheritance.m_data[i];
		if (si.m_alternateType == typeA || si.m_alternateType == typeB)
		{
			if (si.m_alternateType == typeA)
			{
				internalRegisterCollisionAgent(agentTypesTable, agentType, si.m_primaryType, typeB, origA, origB, debugTable, depth + 1);
			}
			else
			{
				internalRegisterCollisionAgent(agentTypesTable, agentType, typeA, si.m_primaryType, origA, origB, debugTable, depth + 1);
			}
		}
	}
	int a = typeA;
	int beginB = typeB;
	int endA = typeA + 1;
	int endB = typeB + 1;
	int priority = depth;
	if (typeA == HK_SHAPE_ALL)
	{
		a = HK_FIRST_SHAPE_TYPE;
		endA = 32;
		priority++;
	}
	if (typeB == HK_SHAPE_ALL)
	{
		beginB = HK_FIRST_SHAPE_TYPE;
		endB = 32;
		priority++;
	}
	for (; a < endA; a++)
	{
		for (int b = beginB; b < endB; b++)
		{
			agentTypesTable[a][b] = static_cast<unsigned char>(agentType);
			if (debugTable)
			{
				hkCollisionDispatcher::DebugEntry& entry = (*debugTable)[a][b];
				if (m_checkEnabled && priority > entry.m_priority)
				{
					const char* oldA = hkGetShapeTypeName(static_cast<hkShapeType>(entry.m_typeA));
					const char* oldB = hkGetShapeTypeName(static_cast<hkShapeType>(entry.m_typeB));
					const char* newA = hkGetShapeTypeName(typeA);
					const char* newB = hkGetShapeTypeName(typeB);
					hkString::snprintf(buffer, 1000, "Agent handling types <%s-%s> would override more specialized agent <%s-%s>\nMaybe the order of registering your collision agent is wrong, make sure you register your alternate type agents first", newA, newB, oldA, oldB);
				}
				entry.m_typeA = static_cast<char>(origA);
				entry.m_priority = static_cast<char>(priority);
				entry.m_typeB = static_cast<char>(origB);
			}
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DA870 XB1.2.1 0x827F1CD0 PC1.2 0x00732AC0 PC1.1 0x007C3B70 PC1.0 0x007C3AF0 XB1.0 ?.
// Builds the five hkCollisionQualityInfo records (psi, then the toi
// levels when continuous collision detection is wanted) and the (qualityA, qualityB) -> record index matrix.
void hkCollisionDispatcher::initCollisionQualityInfo(hkCollisionDispatcher::InitCollisionQualityInfo& input)
{
	m_expectedMinPsiDeltaTime = input.m_minDeltaTime;
	m_expectedMaxLinearVelocity = input.m_maxLinearVelocity;
	hkReal safe = input.m_minDeltaTime * input.m_minDeltaTime * input.m_gravityLength * 0.5f;
	hkCollisionQualityInfo& psi = m_collisionQualityInfo[1];
	psi.m_keepContact = input.m_collisionTolerance;
	psi.m_create4dContact = input.m_collisionTolerance;
	psi.m_manifoldTimDistance = input.m_collisionTolerance;
	if (input.m_enableNegativeManifoldTims)
	{
		psi.m_manifoldTimDistance = -2.0f * safe;
	}
	psi.m_createContact = input.m_collisionTolerance;
	if (input.m_enableNegativeToleranceToCreateNon4dContacts)
	{
		psi.m_createContact = safe * -1.0f;
	}
	psi.m_maxContraintViolation = 3.402823466e+38f;
	psi.m_useContinuousPhysics = false;
	psi.m_constraintPriority = input.m_defaultConstraintPriority;
	psi.m_minSeparation = -5.0e19f;
	psi.m_minExtraSeparation = -5.0e19f;
	psi.m_toiSeparation = -1.0e19f;
	psi.m_toiExtraSeparation = -1.0e19f;
	psi.m_minSafeDeltaTime = 1.0f;
	psi.m_minAbsoluteSafeDeltaTime = 1.0f;
	psi.m_minToiDeltaTime = 1.0f;
	psi.m_toiAccuracy = hkMath::fabs(psi.m_minExtraSeparation * 0.1f);
	m_collisionQualityInfo[5] = psi;
	m_collisionQualityInfo[2] = psi;
	m_collisionQualityInfo[3] = psi;
	m_collisionQualityInfo[4] = psi;
	hkCollisionQualityInfo& tmp = m_collisionQualityInfo[5];
	tmp.m_manifoldTimDistance = input.m_collisionTolerance;
	tmp.m_create4dContact = input.m_collisionTolerance;
	tmp.m_createContact = input.m_collisionTolerance;
	if (input.m_wantContinuousCollisionDetection)
	{
		hkCollisionQualityInfo& toi = m_collisionQualityInfo[2];
		toi.m_minSeparation = -0.6f;
		toi.m_minExtraSeparation = -0.19999998807907104f;
		toi.m_toiSeparation = -0.3f;
		toi.m_toiExtraSeparation = -0.13999998569488525f;
		toi.m_toiAccuracy = 0.042f;
		toi.m_maxContraintViolation = 0.19999998807907104f;
		toi.m_minSafeDeltaTime = 5.0f / input.m_maxLinearVelocity;
		toi.m_minAbsoluteSafeDeltaTime = 0.005f / input.m_maxLinearVelocity;
		toi.m_minToiDeltaTime = -0.19999998807907104f / input.m_maxLinearVelocity * -2.0f;
		toi.m_constraintPriority = input.m_toiConstraintPriority;
		toi.m_useContinuousPhysics = true;
	}
	if (input.m_wantContinuousCollisionDetection)
	{
		hkCollisionQualityInfo& toiHigher = m_collisionQualityInfo[3];
		toiHigher.m_minSeparation = -0.5f;
		toiHigher.m_minExtraSeparation = -1.0f / 6.0f;
		toiHigher.m_toiSeparation = -0.25f;
		toiHigher.m_toiExtraSeparation = -0.11666667f;
		toiHigher.m_toiAccuracy = 0.035f;
		toiHigher.m_maxContraintViolation = 1.0f / 6.0f;
		toiHigher.m_minSafeDeltaTime = 5.0f / input.m_maxLinearVelocity;
		toiHigher.m_minAbsoluteSafeDeltaTime = 0.005f / input.m_maxLinearVelocity;
		toiHigher.m_minToiDeltaTime = -1.0f / 6.0f / input.m_maxLinearVelocity * -1.0f;
		toiHigher.m_constraintPriority = input.m_toiHigherConstraintPriority;
		toiHigher.m_useContinuousPhysics = true;
	}
	m_collisionQualityInfo[4].m_keepContact = input.m_collisionTolerance;
	if (input.m_wantContinuousCollisionDetection)
	{
		hkCollisionQualityInfo& toiForced = m_collisionQualityInfo[4];
		toiForced.m_minSeparation = -0.4f;
		toiForced.m_minExtraSeparation = -0.031578947f;
		toiForced.m_toiSeparation = -0.2f;
		toiForced.m_toiExtraSeparation = -0.02210526168346405f;
		toiForced.m_toiAccuracy = 0.0066315792f;
		toiForced.m_maxContraintViolation = 0.031578947f;
		toiForced.m_minSafeDeltaTime = 5.0f / input.m_maxLinearVelocity;
		toiForced.m_minAbsoluteSafeDeltaTime = 0.005f / input.m_maxLinearVelocity;
		toiForced.m_minToiDeltaTime = -0.031578947f / input.m_maxLinearVelocity * -1.0f;
		toiForced.m_constraintPriority = input.m_toiForcedConstraintPriority;
		toiForced.m_useContinuousPhysics = true;
	}
	hkChar* table = reinterpret_cast<hkChar*>(&m_collisionQualityTable);
	for (int i = 0; i < sizeof(m_collisionQualityTable); ++i)
	{
		table[i] = COLLISION_QUALITY_PSI;
	}
	m_collisionQualityTable[1][3] = 1;
	m_collisionQualityTable[2][3] = 1;
	m_collisionQualityTable[3][1] = 1;
	m_collisionQualityTable[3][2] = 1;
	m_collisionQualityTable[3][3] = 1;
	m_collisionQualityTable[3][4] = 1;
	m_collisionQualityTable[3][5] = 1;
	m_collisionQualityTable[4][3] = 1;
	m_collisionQualityTable[4][4] = 1;
	m_collisionQualityTable[1][1] = 0;
	m_collisionQualityTable[1][2] = 0;
	m_collisionQualityTable[1][4] = 3;
	m_collisionQualityTable[1][5] = 4;
	m_collisionQualityTable[1][6] = 3;
	m_collisionQualityTable[2][1] = 0;
	m_collisionQualityTable[2][2] = 0;
	m_collisionQualityTable[2][4] = 2;
	m_collisionQualityTable[2][5] = 2;
	m_collisionQualityTable[2][6] = 2;
	m_collisionQualityTable[3][6] = 2;
	m_collisionQualityTable[4][1] = 3;
	m_collisionQualityTable[4][2] = 2;
	m_collisionQualityTable[4][5] = 2;
	m_collisionQualityTable[4][6] = 2;
	m_collisionQualityTable[5][1] = 4;
	m_collisionQualityTable[5][2] = 2;
	m_collisionQualityTable[5][4] = 2;
	m_collisionQualityTable[5][5] = 2;
	m_collisionQualityTable[5][6] = 2;
	m_collisionQualityTable[6][1] = 3;
	m_collisionQualityTable[6][2] = 2;
	m_collisionQualityTable[6][3] = 2;
	m_collisionQualityTable[6][4] = 2;
	m_collisionQualityTable[6][5] = 2;
	m_collisionQualityTable[6][6] = 2;
	m_collisionQualityTable[5][3] = 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DA280 XB1.2.1 0x827F1600 PC1.2 0x007324D0 PC1.1 0x007C3580 PC1.0 0x007C3500 XB1.0 ?.
// Installs the null agent2/agent3 entries and clears the type tables.
void hkCollisionDispatcher::resetCreationFunctions()
{
    m_numAgent2Types = 1;
    m_numAgent3Types = 1;
    for (int i = 0; i < 32; i++)
    {
        for (int j = 0; j < 32; j++)
        {
            if (m_debugAgent2Table)
            {
                (*m_debugAgent2Table)[i][j].m_priority = 100;
                (*m_debugAgent2TablePred)[i][j].m_priority = 100;
                (*m_debugAgent3Table)[i][j].m_priority = 100;
                (*m_debugAgent3TablePred)[i][j].m_priority = 100;
            }
            m_agent2Types[i][j] = 0;
            m_agent3Types[i][j] = 0;
            m_agent2TypesPred[i][j] = 0;
            m_agent3TypesPred[i][j] = 0;
        }
    }

    {
        AgentFuncs& f = m_agent2Func[0];
        f.m_createFunc = hkNullAgent::createNullAgent;
        f.m_getPenetrationsFunc = hkNullAgent::staticGetPenetrations;
        f.m_getClosestPointFunc = hkNullAgent::staticGetClosestPoints;
        f.m_linearCastFunc = hkNullAgent::staticLinearCast;
        f.m_isFlipped = false;
        f.m_isPredictive = true;
    }
    {
        Agent3FuncsIntern& f = m_agent3Func[0];
        f.m_createFunc = hkNullAgent3::create;
        f.m_destroyFunc = hkNullAgent3::destroy;
        f.m_cleanupFunc = 0;
        f.m_removePointFunc = 0;
        f.m_commitPotentialFunc = 0;
        f.m_createZombieFunc = 0;
        f.m_updateFilterFunc = 0;
        f.m_sepNormalFunc = 0;
        f.m_invalidateTimFunc = 0;
        f.m_warpTimeFunc = 0;
        f.m_processFunc = hkNullAgent3::process;
        f.m_symmetric = hkAgent3::IS_SYMMETRIC;
    }
    hkAgent3Bridge::registerAgent3(this);
    m_collisionAgentRegistered = false;

    if (m_debugAgent3Table)
    {
        for (int i = 0; i < 32; i++)
        {
            for (int j = 0; j < 32; j++)
            {
                (*m_debugAgent3Table)[i][j].m_priority = 100;
                (*m_debugAgent3TablePred)[i][j].m_priority = 100;
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008DAC20 XB1.2.1 0x827F2130 PC1.2 0x00732E70 PC1.1 0x007C3F20 PC1.0 0x007C3EA0 XB1.0 ?.
hkCollisionDispatcher::hkCollisionDispatcher(CreateFunc defaultCreateFunc, hkContactMgrFactory* defaultContactMgrFactory)
    : m_defaultCollisionAgent(defaultCreateFunc)
{
    m_debugAgent2Table = 0;
    m_debugAgent2TablePred = 0;
    m_debugAgent3Table = 0;
    m_debugAgent3TablePred = 0;
    m_collisionAgentRegistered = false;
    m_checkEnabled = true;
    m_numAgent3Types = 0;
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            m_contactMgrFactory[i][j] = defaultContactMgrFactory;
            if (defaultContactMgrFactory)
            {
                defaultContactMgrFactory->addReference();
            }
        }
    }
    for (int k = 0; k < 32; k++)
    {
        m_hasAlternateType[k] = 1 << k;
    }
    resetCreationFunctions();
#ifdef VIBLIVION  // 64-bit entry header (64/80 bytes) + agent data; entry sizes are stored in a byte (<= 255)
    m_agent3AgentSize = 0xC0;
    m_agent3SectorSize = 0x300;
#else
    m_agent3AgentSize = 0x80;
    m_agent3SectorSize = 0x200;
#endif
    m_agent3Registered = false;
}

#ifndef _MSC_VER
// The key function: Itanium emits hkCollisionAgent's vtable and typeinfo with it. No agent here linear casts
// through the base.
void hkCollisionAgent::linearCast(const hkCdBody&, const hkCdBody&, const hkLinearCastCollisionInput&, hkCdPointCollector&,
    hkCdPointCollector*)
{
}
#endif
