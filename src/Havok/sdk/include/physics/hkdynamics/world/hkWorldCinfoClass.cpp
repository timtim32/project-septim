// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkWorldCinfoClass.obj).

#include <string.h>
#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkdynamics/world/hkWorldCinfo.h>

#ifndef VIBLIVION  /* x64 port: use the CRT's own declaration */
extern "C" void* HK_CALL memcpy(void*, const void*, unsigned int);
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkWorldCinfo::hkWorldCinfo(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag)
{
	if (flag.m_finishing)
	{
		if (0.0f == m_contactRestingVelocity)
		{
			const hkUint32 realMaxBits = 0x7f7fffff;
			memcpy(&m_contactRestingVelocity, &realMaxBits, sizeof(realMaxBits));
		}
	}
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x008A94E0 XB1.2.1 ? PC1.2 0x00701920 PC1.1 0x00750DC0 PC1.0 0x00750DA0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkWorldCinfo, hkWorldCinfo, hkWorldCinfo)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkWorldCinfo, hkWorldCinfo, hkWorldCinfo)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A12380 XB1.2.1 ? PC1.2 0x00A00500 PC1.1 0x009DDA20 PC1.0 0x009CC3D0 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkWorldCinfo, finishLoadedObjecthkWorldCinfo, getVtablehkWorldCinfo());

extern const hkClass hkAabbClass;
extern const hkClass hkCollisionFilterClass;
extern const hkClass hkReferencedObjectClass;
extern const hkClass hkWorldMemoryWatchDogClass;
extern const hkClass hkWorldCinfoClass;
extern const hkInternalClassEnum hkWorldCinfoEnums[];

static const hkInternalClassEnumItem hkWorldCinfoSolverTypeEnumItems[] =
{
	{ 0, "SOLVER_TYPE_INVALID" },
	{ 1, "SOLVER_TYPE_2ITERS_SOFT" },
	{ 2, "SOLVER_TYPE_2ITERS_MEDIUM" },
	{ 3, "SOLVER_TYPE_2ITERS_HARD" },
	{ 4, "SOLVER_TYPE_4ITERS_SOFT" },
	{ 5, "SOLVER_TYPE_4ITERS_MEDIUM" },
	{ 6, "SOLVER_TYPE_4ITERS_HARD" },
	{ 7, "SOLVER_TYPE_8ITERS_SOFT" },
	{ 8, "SOLVER_TYPE_8ITERS_MEDIUM" },
	{ 9, "SOLVER_TYPE_8ITERS_HARD" },
	{ 10, "SOLVER_TYPE_MAX_ID" },
};
static const hkInternalClassEnumItem hkWorldCinfoSimulationTypeEnumItems[] =
{
	{ 0, "SIMULATION_TYPE_INVALID" },
	{ 1, "SIMULATION_TYPE_DISCRETE" },
	{ 2, "SIMULATION_TYPE_ASYNCHRONOUS" },
	{ 3, "SIMULATION_TYPE_HALFSTEP" },
	{ 4, "SIMULATION_TYPE_CONTINUOUS" },
	{ 5, "SIMULATION_TYPE_CONTINUOUS_HALFSTEP" },
	{ 6, "SIMULATION_TYPE_CONTINUOUS_ONE_THIRD_STEP" },
	{ 7, "SIMULATION_TYPE_BACKSTEP_SIMPLE" },
	{ 8, "SIMULATION_TYPE_BACKSTEP_NON_PENETRATING" },
	{ 9, "SIMULATION_TYPE_MULTITHREADED" },
};
static const hkInternalClassEnumItem hkWorldCinfoContactPointGenerationEnumItems[] =
{
	{ 0, "CONTACT_POINT_ACCEPT_ALWAYS" },
	{ 1, "CONTACT_POINT_REJECT_DUBIOUS" },
	{ 2, "CONTACT_POINT_REJECT_MANY" },
};
static const hkInternalClassEnumItem hkWorldCinfoBroadPhaseBorderBehaviourEnumItems[] =
{
	{ 0, "BROADPHASE_BORDER_ASSERT" },
	{ 1, "BROADPHASE_BORDER_FIX_ENTITY" },
	{ 2, "BROADPHASE_BORDER_REMOVE_ENTITY" },
	{ 3, "BROADPHASE_BORDER_DO_NOTHING" },
};
extern const hkInternalClassEnum hkWorldCinfoEnums[];
const hkInternalClassEnum hkWorldCinfoEnums[] =
{
	{ "SolverType", hkWorldCinfoSolverTypeEnumItems, 11 },
	{ "SimulationType", hkWorldCinfoSimulationTypeEnumItems, 10 },
	{ "ContactPointGeneration", hkWorldCinfoContactPointGenerationEnumItems, 3 },
	{ "BroadPhaseBorderBehaviour", hkWorldCinfoBroadPhaseBorderBehaviourEnumItems, 4 },
};
// GLOBAL PC1.2.1 0x00B30240 XB1.2.1 ? PC1.2 0x00B26050 PC1.1 0x00AE7110 PC1.0 0x00AD1B00 XB1.0 ?. Name src: OR PDB
extern const hkClassEnum* hkWorldCinfoSolverTypeEnum = reinterpret_cast<const hkClassEnum*>(&hkWorldCinfoEnums[0]);
// GLOBAL PC1.2.1 0x00B30244 XB1.2.1 ? PC1.2 0x00B26054 PC1.1 0x00AE7114 PC1.0 0x00AD1B04 XB1.0 ?. Name src: OR PDB
extern const hkClassEnum* hkWorldCinfoSimulationTypeEnum = reinterpret_cast<const hkClassEnum*>(&hkWorldCinfoEnums[1]);
// GLOBAL PC1.2.1 0x00B30248 XB1.2.1 ? PC1.2 0x00B26058 PC1.1 0x00AE7118 PC1.0 0x00AD1B08 XB1.0 ?. Name src: OR PDB
extern const hkClassEnum* hkWorldCinfoContactPointGenerationEnum = reinterpret_cast<const hkClassEnum*>(&hkWorldCinfoEnums[2]);
// GLOBAL PC1.2.1 0x00B3024C XB1.2.1 ? PC1.2 0x00B2605C PC1.1 0x00AE711C PC1.0 0x00AD1B0C XB1.0 ?. Name src: OR PDB
extern const hkClassEnum* hkWorldCinfoBroadPhaseBorderBehaviourEnum = reinterpret_cast<const hkClassEnum*>(&hkWorldCinfoEnums[3]);
static hkInternalClassMember hkWorldCinfoClass_Members[] =
{
	{ "gravity", HK_NULL, HK_NULL, hkClassMember::TYPE_VECTOR4, hkClassMember::TYPE_VOID, 0, 0, 0x10 },
	{ "broadPhaseQuerySize", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x20 },
	{ "contactRestingVelocity", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x24 },
	{ "broadPhaseBorderBehaviour", HK_NULL, hkWorldCinfoBroadPhaseBorderBehaviourEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_VOID, 0, 8, 0x28 },
	{ "broadPhaseWorldAabb", &hkAabbClass, HK_NULL, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, 0x30 },
	{ "collisionTolerance", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x50 },
	{ "collisionFilter", &hkCollisionFilterClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x54 },
	{ "expectedMaxLinearVelocity", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x58 },
	{ "expectedMinPsiDeltaTime", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x5C },
	{ "memoryWatchDog", &hkWorldMemoryWatchDogClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x60 },
	{ "broadPhaseNumMarkers", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x64 },
	{ "contactPointGeneration", HK_NULL, hkWorldCinfoContactPointGenerationEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_VOID, 0, 8, 0x68 },
	{ "solverTau", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x6C },
	{ "solverDamp", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x70 },
	{ "solverIterations", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x74 },
	{ "unusedPadding", HK_NULL, HK_NULL, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, 0x78 },
	{ "iterativeLinearCastEarlyOutDistance", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x7C },
	{ "iterativeLinearCastMaxIterations", HK_NULL, HK_NULL, hkClassMember::TYPE_INT32, hkClassMember::TYPE_VOID, 0, 0, 0x80 },
	{ "highFrequencyDeactivationPeriod", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x84 },
	{ "lowFrequencyDeactivationPeriod", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x88 },
	{ "shouldActivateOnRigidBodyTransformChange", HK_NULL, HK_NULL, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, 0x8C },
	{ "toiCollisionResponseRotateNormal", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x90 },
	{ "enableDeactivation", HK_NULL, HK_NULL, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, 0x94 },
	{ "simulationType", HK_NULL, hkWorldCinfoSimulationTypeEnum, hkClassMember::TYPE_ENUM, hkClassMember::TYPE_VOID, 0, 8, 0x95 },
	{ "enableSimulationIslands", HK_NULL, HK_NULL, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, 0x96 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A145B0 XB1.2.1 0x82A13690 PC1.2 0x00A02730 PC1.1 0x009EC4D0 PC1.0 0x009DAE80 XB1.0 ?.
const hkClass hkWorldCinfoClass("hkWorldCinfo", &hkReferencedObjectClass, 0xA0, HK_NULL, 0, reinterpret_cast<const hkClassEnum*>(hkWorldCinfoEnums), 4, reinterpret_cast<const hkClassMember*>(hkWorldCinfoClass_Members), 25, HK_NULL);
