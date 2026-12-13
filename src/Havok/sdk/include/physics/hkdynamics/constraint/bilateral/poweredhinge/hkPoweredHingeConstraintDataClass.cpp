// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkPoweredHingeConstraintDataClass.obj).

#include <string.h>
#include <hkbase/class/hkClass.h>
#include <hkbase/class/hkClassMember.h>
#include <hkbase/class/hkInternalClassMember.h>
#include <hkbase/class/hkTypeInfo.h>
#include <hkbase/hkBase.h>
#include <hkdynamics/constraint/bilateral/poweredhinge/hkPoweredHingeConstraintData.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkPoweredHingeConstraintData::hkPoweredHingeConstraintData(hkFinishLoadedObjectFlag flag) : hkLimitedHingeConstraintData(flag)
{
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00924910 XB1.2.1 ? PC1.2 0x0077CC00 PC1.1 0x00812680 PC1.0 0x008125D0 XB1.0 ?.
HK_REFLECTION_DEFINE_INTERNAL_FINISH(hkPoweredHingeConstraintData, hkPoweredHingeConstraintData, hkPoweredHingeConstraintData)

HK_REFLECTION_DEFINE_INTERNAL_VTABLE(hkPoweredHingeConstraintData, hkPoweredHingeConstraintData, hkPoweredHingeConstraintData)

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A13D60 XB1.2.1 ? PC1.2 0x00A01EE0 PC1.1 0x009EBC80 PC1.0 0x009DA630 XB1.0 ?.
HK_REFLECTION_DEFINE_COMMON(hkPoweredHingeConstraintData, finishLoadedObjecthkPoweredHingeConstraintData, getVtablehkPoweredHingeConstraintData());

extern const hkClass hkConstraintMotorClass;
extern const hkClass hkLimitedHingeConstraintDataClass;
extern const hkClass hkPoweredHingeConstraintDataClass;

const hkInternalClassMember hkPoweredHingeConstraintData::Members[] =
{
	{ "motorActive", HK_NULL, HK_NULL, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, 0x90 },
	{ "ignoreLimits", HK_NULL, HK_NULL, hkClassMember::TYPE_BOOL, hkClassMember::TYPE_VOID, 0, 0, 0x91 },
	{ "targetAngle", HK_NULL, HK_NULL, hkClassMember::TYPE_REAL, hkClassMember::TYPE_VOID, 0, 0, 0x94 },
	{ "motor", &hkConstraintMotorClass, HK_NULL, hkClassMember::TYPE_POINTER, hkClassMember::TYPE_STRUCT, 0, 0, 0x98 },
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x00A148B0 XB1.2.1 0x82A13CD0 PC1.2 0x00A02A30 PC1.1 0x009EC7D0 PC1.0 0x009DB180 XB1.0 ?.
const hkClass hkPoweredHingeConstraintDataClass("hkPoweredHingeConstraintData", &hkLimitedHingeConstraintDataClass, 0xA0, HK_NULL, 0, HK_NULL, 0, reinterpret_cast<const hkClassMember*>(hkPoweredHingeConstraintData::Members), 4, HK_NULL);

#ifdef VIBLIVION
#include <string.h>
#include <time.h>
#endif
#ifndef VIBLIVION  /* x64 port: use the CRT's own declaration */
extern "C" char* HK_CALL strncat(char*, const char*, unsigned int);
extern "C" long HK_CALL time(long*);
#endif

extern "C" void HK_CALL hkErrorMessage(const char* text);

extern const char* HK_KEYCODE;      /* "CLIENT_Ph_Bethesda_Oblivion..." */
extern const unsigned int HK_KEYVALUE;
extern const unsigned int hkKeycode_productKeys[3];
extern const char* hkComponentStrings[5];   /* "Constraint Solver", ... */

// Name src: inferred. Current time in seconds (CRT time(0) at 0x009999CF).
// FUNCTION PC1.2.1 0x0094FEE0 XB1.2.1 ? PC1.2 0x007A8280 PC1.1 0x008434A0 PC1.0 0x008433A0 XB1.0 ?.
int hkKeycode_getTime()
{
	return (int)time(HK_NULL);
}
