// File src: inferred.
#ifndef HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_HKCONSTRAINTINFO_H
#define HK_SDK_PHYSICS_HKDYNAMICS_CONSTRAINT_HKCONSTRAINTINFO_H
#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
struct hkInternalClassMember;

#ifdef VIBLIVION
// x64 port: getConstraintInfo uses 32-bit schema sizes (header 0x18, 2d friction 0x14), but schemas hold pointers,
// so every caller adds this slack (symmetric for add/sub). See hkSimpleContactConstraintData.cpp.
#define HK_CONSTRAINT_INFO_PTR64_SLACK 0x30
#define HK_CONSTRAINT_INFO_ADD_PTR64_SLACK(info) ((info).m_sizeOfSchemas += HK_CONSTRAINT_INFO_PTR64_SLACK)
#else
#define HK_CONSTRAINT_INFO_ADD_PTR64_SLACK(info) ((void)0)
#endif

// Type location src: TDU PDB.
// CLASS hkConstraintInfo. Name src: TDU PDB
struct hkConstraintInfo
{
public:
	HK_DECLARE_REFLECTION();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void clear() { m_maxSizeOfJacobians = 0; m_sizeOfJacobians = 0; m_sizeOfSchemas = 0; m_numSolverResults = 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void addHeader() { m_sizeOfSchemas += 0x18; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    HK_FORCE_INLINE void add(int schemaSize, int jacobianSize) { m_sizeOfSchemas += schemaSize; m_sizeOfJacobians += jacobianSize; m_numSolverResults++; }
    int m_maxSizeOfJacobians;  // +0x0. Name src: OR PDB
    int m_sizeOfJacobians;  // +0x4. Name src: OR PDB
    int m_sizeOfSchemas;  // +0x8. Name src: OR PDB
    int m_numSolverResults;  // +0xC. Name src: OR PDB
};


#endif
