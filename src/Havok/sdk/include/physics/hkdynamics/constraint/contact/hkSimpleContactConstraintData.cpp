// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkdynamics/hkSimpleContactConstraintData.obj).

#include <hkcollide/agent/hkProcessCollisionInput.h>
#include <hkbase/htl/hkArray.h>
#include <hkbase/multithreaded/hkCriticalSection.h>
#include <hkconstraintsolver/accumulator/hkRigidAccumulator.h>
#include <hkconstraintsolver/accumulator/hkVelocityAccumulator.h>
#include <hkconstraintsolver/constraint/contact/hkContactPointProperties.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryIn.h>
#include <hkconstraintsolver/constraint/hkConstraintQueryOut.h>
#include <hkconstraintsolver/jacobian/hkJacobianSchema.h>
#include <hkdynamics/collide/hkCollisionListener.h>
#include <hkdynamics/constraint/response/hkSimpleCollisionResponse.h>
#include <hkdynamics/constraint/contact/hkDynamicsCpIdMgr.h>
#include <hkdynamics/constraint/contact/hkSimpleContactConstraintData.h>
#include <hkdynamics/constraint/hkConstraintInfo.h>
#include <hkdynamics/constraint/hkConstraintInstance.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/entity/util/hkEntityCallbackUtil.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/world/hkSimulationIsland.h>
#include <hkdynamics/world/hkWorld.h>
#include <hkdynamics/world/util/hkWorldCallbackUtil.h>
#include <hkmath/basetypes/hkContactPoint.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00925710 XB1.2.1 ? PC1.2 0x0077DA00 PC1.1 0x0081D400 PC1.0 0x0081D3A0 XB1.0 ?.
void hkSimpleContactConstraintData::getRuntimeInfo(hkBool, hkConstraintData::RuntimeInfo& infoOut) const
{
    infoOut.m_sizeOfExternalRuntime = 0;
    infoOut.m_numSolverResults = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00925730 XB1.2.1 0x8284CCF0 PC1.2 0x0077DA30 PC1.1 0x0081D430 PC1.0 0x0081D3C0 XB1.0 ?.
// HkSimpleContactConstraintData override, vtable slot +0x8.
void hkSimpleContactConstraintData::getConstraintInfo(hkConstraintInfo& info) const
{
    info.clear();
    info.addHeader();
    int numPoints = m_properties.getSize();
    info.m_maxSizeOfJacobians = numPoints * 0x30 + 0x80;
    info.m_sizeOfJacobians = (numPoints + 2) * 0x30;
    info.m_sizeOfSchemas = numPoints * 4 + 0x2C;
#ifdef VIBLIVION
    static_assert(sizeof(hkJacobianHeaderSchema) - 0x18 + sizeof(hkJacobian3dFrictionSchema) - 0x14 <= HK_CONSTRAINT_INFO_PTR64_SLACK,
        "64-bit schema slack too small");
#endif
    info.m_numSolverResults = numPoints + 2;
    if (numPoints >= 2)
    {
        info.m_sizeOfJacobians += 0x20;
        info.m_sizeOfSchemas += 4;
        info.m_numSolverResults++;
    }
}

// Name src: TDU PDB.
extern "C" void HK_CALL hkSimpleContactConstraintDataBuildJacobian(hkContactPoint* cp, int numPoints, hkContactPointProperties* props, hkSimpleContactConstraintDataInfo* info, const hkConstraintQueryIn& in, hkConstraintQueryOut& out);

/* Confirms the contact points added since the last step (flag bit 1 on the info, bit 0 on each point's material flags): fires the
   confirmed callbacks, then either seeds the restitution impulse or, for fast approaching points, solves the contact directly. */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00925790 XB1.2.1 0x8284CD58 PC1.2 0x0077DA90 PC1.1 0x0081D490 PC1.0 0x0081D420 XB1.0 ?.
void hkSimpleContactConstraintData::buildJacobian(const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
{
    const int numPoints = m_contactPoints.getSize();
    if (m_info.m_flags & 2)
    {
        hkContactPointProperties* p = m_properties.begin();
        hkContactPoint* cp = m_contactPoints.begin();
        for (int i = numPoints - 1; i >= 0; i--)
        {
            if (p->m_flags & 1)
            {
                hkConstraintInstance* instance = static_cast<hkConstraintInstance*>(in.m_constraintInstance);
                hkRigidBody* bodyA = static_cast<hkRigidBody*>(instance->m_entities[0]);
                hkRigidBody* bodyB = static_cast<hkRigidBody*>(instance->m_entities[1]);
                const hkRigidAccumulator* accA = static_cast<const hkRigidAccumulator*>(in.m_bodyA);
                const hkRigidAccumulator* accB = static_cast<const hkRigidAccumulator*>(in.m_bodyB);
                hkVector4 relA; relA.setSub4(cp->getPosition(), accA->getCenterOfMassInWorld());
                hkRigidMotion* motionA = bodyA->getRigidMotion();
                hkVector4 relB; relB.setSub4(cp->getPosition(), accB->getCenterOfMassInWorld());
                hkRigidMotion* motionB = bodyB->getRigidMotion();
                hkVector4 velA; velA.setCross(motionA->m_angularVelocity, relA); velA.setAdd4(velA, motionA->m_linearVelocity);
                hkVector4 velB; velB.setCross(motionB->m_angularVelocity, relB); velB.setAdd4(velB, motionB->m_linearVelocity);
                hkVector4 vel; vel.setSub4(velA, velB);
                const hkReal projectedVelocity = vel.dot3(cp->getNormal());

                hkContactPointConfirmedEvent event(hkContactPointAddedEvent::TYPE_MANIFOLD, *bodyA->getCollidable(), *bodyB->getCollidable(), cp, p, projectedVelocity);
                hkWorld* world = bodyA->getWorld();
                hkWorldCallbackUtil::fireContactPointConfirmed(world, event);
                hkEntityCallbackUtil::fireContactPointConfirmed(bodyA, event);
                hkEntityCallbackUtil::fireContactPointConfirmed(bodyB, event);

                const hkReal restitution = hkReal(p->m_restitution) * (1.0f / 128.0f);
                const hkReal tolerance = static_cast<const hkWorldDynamicsStepInfo*>(world->getCollisionInput()->m_dynamicsInfo)->m_solverInfo.m_contactRestingVelocity;
                if (event.m_projectedVelocity < -tolerance && restitution > 0.3f)
                {
                    hkSimpleConstraintUtilCollideParams params;
                    params.m_direction = cp->getNormal();
                    params.m_friction = p->getFriction();
                    params.m_restitution = restitution;
                    params.m_externalSeperatingVelocity = event.m_projectedVelocity;
                    params.m_extraSeparation = 0.0f;
                    params.m_rotateNormal = 0.0f;
                    hkSimpleCollisionResponse::SolveSingleOutput2 output;
                    hkSimpleCollisionResponse::solveSingleContact2(*cp, params, bodyA, bodyB, in.m_bodyA, in.m_bodyB, output);
                    p->m_impulseApplied = 0.0f;
                    p->m_internalDataA = cp->getDistance();
                }
                else
                {
                    // The game re-reads the motions after the callbacks; restitution re-derived from m_restitution
                    // (x87 CSE keeps it on the stack).
                    const hkReal invMassSum = bodyA->getRigidMotion()->getMassInv() + bodyB->getRigidMotion()->getMassInv() + 1e-10f;
                    p->m_impulseApplied = (hkReal(p->m_restitution) * (1.0f / 128.0f) + 1.0f) * (1.0f / invMassSum) * projectedVelocity * -0.2f;
                    hkReal d = hkReal(p->m_restitution) * in.m_substepDeltaTime * projectedVelocity * (1.0f / 128.0f);
                    d *= -1.3f;
                    p->m_internalSolverData = d;
                    p->m_internalDataA = d + cp->getDistance();
                }
                p->m_flags &= ~1;
            }
            cp++;
            p++;
        }
        m_info.m_flags &= ~2;
    }
    hkSimpleContactConstraintDataBuildJacobian(m_contactPoints.begin(), numPoints, m_properties.begin(), &m_info, in, out);
}

// Name src: OR PDB. Grows the owner's constraint info under the.
// FUNCTION PC1.2.1 0x00925AE0 XB1.2.1 0x8284D100 PC1.2 0x0077DDE0 PC1.1 0x0081D7E0 PC1.0 0x0081D770 XB1.0 ?.
// Grows the owner's constraint info under the
// world's constraint critical section, appends a point + properties pair and hands out a new id.
hkUint16 hkSimpleContactConstraintData::allocateContactPoint(hkContactPoint*& contactPointOut, hkContactPointProperties*& propertiesOut)
{
    hkConstraintInfo info;
    const int numProps = m_properties.getSize();
    info.m_sizeOfJacobians = 0;
    info.m_sizeOfSchemas = 0;
    info.m_numSolverResults = 0;
    info.m_maxSizeOfJacobians = numProps * 0x30 + 0xB0;
    if (numProps == 1)
    {
        info.m_sizeOfSchemas = 4;
        info.m_sizeOfJacobians = 0x20;
        info.m_numSolverResults = 1;
    }
    info.m_sizeOfSchemas += 4;
    info.m_sizeOfJacobians += 0x30;
    info.m_numSolverResults += 1;
    hkCriticalSection* cs = static_cast<hkSimulationIsland*>(m_constraint->getOwner())->m_world->m_modifyConstraintCriticalSection;
    if (cs)
    {
        cs->enter();
        m_constraint->getOwner()->addConstraintInfo(m_constraint, info);
        cs->leave();
    }
    else
    {
        m_constraint->getOwner()->addConstraintInfo(m_constraint, info);
    }
    m_info.m_flags |= 6;
    const int numPoints = m_contactPoints.getSize();
    hkContactPoint& cp = m_contactPoints.expandOne();
    hkContactPointProperties& props = m_properties.expandOne();
    props.m_impulseApplied = 0;
    props.m_internalSolverData = 0;
    props.m_flags = 1;
    if (numPoints > 0 && !((&props)[-1].m_flags & 2))
    {
        props.m_flags = 3;
    }
    contactPointOut = &cp;
    propertiesOut = &props;
    return hkUint16(m_idMgrA.newId(numPoints));
}

// Name src: OR PDB. Inverse of allocateContactPoint: removes the.
// FUNCTION PC1.2.1 0x00925C10 XB1.2.1 0x8284D298 PC1.2 0x0077DF10 PC1.1 0x0081D910 PC1.0 0x0081D8A0 XB1.0 ?.
// Inverse of allocateContactPoint: removes the
// point's properties, shrinks the arrays, renumbers the ids above it and gives back the constraint conInfo.
void hkSimpleContactConstraintData::freeContactPoint(hkUint16 id)
{
    hkConstraintInfo conInfo;
    int index = m_idMgrA.m_values[id];
    m_idMgrA.freeId(id);
    conInfo.m_maxSizeOfJacobians = 0;
    conInfo.m_sizeOfJacobians = 0;
    conInfo.m_sizeOfSchemas = 0;
    conInfo.m_numSolverResults = 0;
    if (m_properties.getSize() == 2)
    {
        conInfo.m_sizeOfSchemas = 4;
        conInfo.m_sizeOfJacobians = 0x20;
        conInfo.m_numSolverResults = 1;
    }
    m_properties.removeAtAndCopy(index);
    m_properties[index].m_flags &= ~2;
    m_contactPoints.popBack();
    m_properties.optimizeCapacity(1);
    m_contactPoints.optimizeCapacity(1);
    m_idMgrA.decrementValuesGreater(index);
    conInfo.m_sizeOfSchemas += 4;
    conInfo.m_sizeOfJacobians += 0x30;
    conInfo.m_numSolverResults += 1;
    hkCriticalSection* cs = static_cast<hkSimulationIsland*>(m_constraint->getOwner())->m_world->m_modifyConstraintCriticalSection;
    if (cs)
    {
        cs->enter();
        m_constraint->getOwner()->subConstraintInfo(m_constraint, conInfo);
        cs->leave();
    }
    else
    {
        m_constraint->getOwner()->subConstraintInfo(m_constraint, conInfo);
    }
    m_info.m_flags |= 5;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00925A80 XB1.2.1 0x8284D068 PC1.2 0x0077DD80 PC1.1 0x0081D780 PC1.0 0x0081D710 XB1.0 ?.
int hkDynamicsCpIdMgr::newId(int value)
{
    for (int i = m_values.getSize() - 1; i >= 0; --i)
    {
        if (m_values[i] == FREE_VALUE)
        {
            m_values[i] = hkUint8(value);
            return i;
        }
    }

    m_values.pushBack(hkUint8(value));
    return m_values.getSize() - 1;
}


#include <hkconstraintsolver/jacobian/hkJacobianElement.h>
// Type location src: inferred.
class hkJacobianBuilder
{
public:
	// Name src: TDU map.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE void HK_CALL addLastPosition(const hkVector4& position, const hkVector4& normal, hkVector4& positionSum, hkVector4& normalSum)
	{
		positionSum.add4(position);
		normalSum.add4(normal);
	}
	// Name src: TDU map.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE void HK_CALL buildAngularBegin(const hkRigidAccumulator* mA, const hkRigidAccumulator* mB, const hkVector4& direction, hk2AngJacobian& jac)
	{
		if (mA->m_matrixIsIdentity)
		{
			jac.m_angular[0] = direction;
		}
		else
		{
			jac.m_angular[0]._setRotatedDir(mA->getCoreFromWorldMatrix(), direction);
		}
		hkVector4 b; b.setNeg4(direction);
		if (mB->m_matrixIsIdentity)
		{
			jac.m_angular[1] = b;
		}
		else
		{
			jac.m_angular[1]._setRotatedDir(mB->getCoreFromWorldMatrix(), b);
		}
		hkVector4 y; y.setMul4(jac.m_angular[1], jac.m_angular[1]); y.mul4(mB->m_invMasses);
		hkVector4 x; x.setMul4(jac.m_angular[0], jac.m_angular[0]); x.mul4(mA->m_invMasses);
		x.add4(y);
		jac.getInvJacDiag() = 1.0f / (hkReal(x.horizontalAdd3()) + 1.1920929e-07f);
	}
	// Name src: TDU map.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE void HK_CALL buildLinearBegin(const hkRigidAccumulator* mA, const hkRigidAccumulator* mB, const hkVector4& position, const hkVector4& direction, hk1Lin2AngJacobian& jac)
	{
		jac.m_linear0 = direction;
		hkVector4 relA; relA.setSub4(position, mA->getCenterOfMassInWorld());
		hkVector4 relB; relB.setSub4(position, mB->getCenterOfMassInWorld());
		{
			hkVector4 a; a.setCross(relA, direction);
			if (mA->m_matrixIsIdentity)
			{
				jac.m_angular[0] = a;
			}
			else
			{
				jac.m_angular[0]._setRotatedDir(mA->getCoreFromWorldMatrix(), a);
			}
		}
		{
			hkVector4 a; a.setCross(direction, relB);
			if (mB->m_matrixIsIdentity)
			{
				jac.m_angular[1] = a;
			}
			else
			{
				jac.m_angular[1]._setRotatedDir(mB->getCoreFromWorldMatrix(), a);
			}
		}
		hkReal invMass = mB->m_invMasses(3) + mA->m_invMasses(3) + 1.1920929e-07f;
		{
			hkVector4 a; a.setMul4(jac.m_angular[0], jac.m_angular[0]); a.mul4(mA->m_invMasses);
			hkVector4 b; b.setMul4(jac.m_angular[1], jac.m_angular[1]); b.mul4(mB->m_invMasses);
			a.add4(b);
			invMass += hkReal(a.horizontalAdd3());
		}
		jac.getUserValue() = invMass;
		jac.getInvJacDiag() = 1.0f / invMass;
	}
	// Name src: TDU map.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE void HK_CALL mulInvJacDiag(hk2AngJacobian* jac, hkReal factor)
	{
		jac->getInvJacDiag() *= factor;
	}
	// Name src: TDU map.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE hkReal HK_CALL getInvJac01Optimized(const hkRigidAccumulator* mA, const hkRigidAccumulator* mB, hk1Lin2AngJacobian* jac, hkReal nonDiagFactor)
	{
		hkReal nonDiag = jac[1].getNonDiagOptimized(*mA, *mB, jac[0]);
		const hkReal d0 = jac[0].getUserValue();
		const hkReal d1 = jac[1].getUserValue();
		nonDiag *= nonDiagFactor;
		const hkReal invDet = 1.0f / (d1 * d0 - nonDiag * nonDiag);
		jac[0].getUserValue() = invDet * d1;
		jac[1].getUserValue() = invDet * d0;
		return -nonDiag * invDet;
	}
};


// Fixed perpendicular axes picked by hkSimpleContactConstraintDataInfo::m_index for the friction frame.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0094FEF0 XB1.2.1 ? PC1.2 0x007A8290 PC1.1 0x008434B0 PC1.0 0x008433B0 XB1.0 ?.
// Writes the contact schema header, then per point a normal jacobian
// (linear normal, angular parts of both bodies, effective mass) with its position error clamped against the previous step's distance;
// points flagged as pairs get a coupled two-point schema. With enough accumulated impulse, a 2D friction jacobian about the mean contact
// point follows (axes from the averaged normal and a fixed perpendicular), and with flag 4 an angular friction jacobian scaled by the
// mean contact radius.
extern "C" void HK_CALL hkSimpleContactConstraintDataBuildJacobian(hkContactPoint* cp, int numPoints, hkContactPointProperties* props, hkSimpleContactConstraintDataInfo* info, const hkConstraintQueryIn& in, hkConstraintQueryOut& out)
{
	const hkRigidAccumulator* accA = static_cast<const hkRigidAccumulator*>(in.m_bodyA);
	const hkRigidAccumulator* accB = static_cast<const hkRigidAccumulator*>(in.m_bodyB);
	hkJacobianHeaderSchema* header = static_cast<hkJacobianHeaderSchema*>(out.m_jacobianSchemas);
	header->initHeader(in.m_bodyA, in.m_bodyB, out.m_jacobians, props, sizeof(hkContactPointProperties));
	hkJacobianSchema* schema = header + 1;
	hk1Lin2AngJacobian* jac = out.m_jacobians->as1Lin2Ang();

	hkVector4 positionSum; positionSum.setZero4();
	hkVector4 normalSum; normalSum.setZero4();
	hkReal impulseSum = 0.0f;
	const hkReal invNumPoints = 1.0f / numPoints;
	int frictionSum = 0;

	const hkContactPoint* c = cp;
	hkContactPointProperties* pp = props;
	for (int i = numPoints - 1; i >= 0; i--)
	{
		hkJacobianBuilder::buildLinearBegin(accA, accB, c->getPosition(), c->getNormal(), *jac);

		hkContactPointProperties& p = *pp;
		frictionSum += p.getFriction8_8();
		impulseSum += p.m_impulseApplied;

		const hkReal previous = p.m_internalDataA;
		hkReal error = c->getDistance() - previous;
		const hkReal restingError = -p.m_internalSolverData - error;
		const hkReal maxStep = in.m_frameDeltaTime;
		const hkReal allowed0 = previous * -0.05f;
		const hkReal allowed = (allowed0 < maxStep) ? allowed0 : maxStep;
		hkReal newPrevious = allowed + previous;
		error -= allowed;
		if (allowed + allowed + 0.001f < restingError)
		{
			newPrevious -= restingError;
			error += restingError;
		}
		if (hkMath::fabs(error) < 1e-10f)
		{
			error = 0.0f;
		}
		p.m_internalDataA = newPrevious < 0.0f ? newPrevious : 0.0f;
		jac->getRHS() = (-error) * in.m_substepInvDeltaTime;

		hkJacobianBuilder::addLastPosition(c->getPosition(), c->getNormal(), positionSum, normalSum);

		if (!(p.m_flags & hkContactPointMaterial::CONTACT_USES_SOLVER_PATH2))
		{
			hkJacobianSingleContactSchema* single = static_cast<hkJacobianSingleContactSchema*>(schema);
			single->initSingleContact();
			schema = single + 1;
			jac++;
		}
		else
		{
			hkJacobianPairContactSchema* pair = reinterpret_cast<hkJacobianPairContactSchema*>(static_cast<hkJacobianSingleContactSchema*>(schema) - 1);
			jac--;
			pair->initPairContact(hkJacobianBuilder::getInvJac01Optimized(accA, accB, jac, 0.99f));
			schema = pair + 1;
			jac += 2;
		}
		c++;
		pp++;
	}

	hkReal frictionScale = (frictionSum * (1.0f / 256.0f)) * invNumPoints * impulseSum;
	if (frictionScale > 0.0f)
	{
	/* friction frame */
	hkVector4 normal;
	const hkReal invNum2 = invNumPoints * invNumPoints;
	const hkReal normalLen2 = normalSum.lengthSquared3();
	if (normalLen2 * invNum2 > 0.9999f)
	{
		normal = cp[0].getNormal();
	}
	else if (normalLen2 > 0.1f)
	{
		normal = normalSum;
		normal.normalize3();
	}
	else
	{
		normal = cp[0].getNormal();
		if (normal.lengthSquared3() < 0.9f)
		{
			frictionScale = 0.0f;
			normal.setZero4();
			normal(1) = 1.0f;
		}
	}
	hkVector4 t1;
	for (;;)
	{
		t1.setCross(hkTransform::getIdentity().getColumn(info->m_index), normal);
		if (t1.lengthSquared3() > 0.1f)
		{
			break;
		}
		hkVector4 absNormal; absNormal.setAbs4(normal);
		if (absNormal(0) < absNormal(1))
		{
			info->m_index = absNormal(0) < absNormal(2) ? 0 : 2;
		}
		else
		{
			info->m_index = absNormal(1) < absNormal(2) ? 1 : 2;
		}
		info->m_data[1] = 0;
		info->m_data[3] = 0;
	}
	t1.normalize3();
	hkVector4 t2; t2.setCross(normal, t1);
	hkVector4 center; center.setMul4(invNumPoints, positionSum);

	hkJacobian2dFrictionSchema* friction = static_cast<hkJacobian2dFrictionSchema*>(schema);
	{
		hkJacobianBuilder::buildLinearBegin(accA, accB, center, t2, *jac);
		jac->getRHS() = *reinterpret_cast<const float*>(&info->m_data[1]) * in.m_substepInvDeltaTime;
		jac++;
		hkJacobianBuilder::buildLinearBegin(accA, accB, center, t1, *jac);
		jac->getRHS() = *reinterpret_cast<const float*>(&info->m_data[3]) * in.m_substepInvDeltaTime;
		jac++;
		const hkReal invJac01 = hkJacobianBuilder::getInvJac01Optimized(accA, accB, jac - 2, 1.0f);
		friction->init2dFriction(invJac01, frictionScale * in.m_invNumSteps, reinterpret_cast<hkSolverResults*>(&info->m_data[0]), 8);
	}
	schema = friction + 1;
	if (numPoints > 1)
	{

		/* angular friction about the normal, scaled by the mean distance of the points from their center */
		float& radius = *reinterpret_cast<float*>(&info->m_data[6]);
		while (true)
		{
			if (!(info->m_flags & 4))
			{
				hk2AngJacobian& angJac = *reinterpret_cast<hk2AngJacobian*>(jac);
				hkJacobianBuilder::buildAngularBegin(accA, accB, normal, angJac);
				const hkReal f = 1.0f / radius;
				/* the 2D friction schema is widened in place to the 2D + angular schema */
				hkJacobian3dFrictionSchema* angular = reinterpret_cast<hkJacobian3dFrictionSchema*>(friction);
				angular->initAngular(radius);
				angJac.getAngularRhs() = *reinterpret_cast<const float*>(&info->m_data[5]) * in.m_substepInvDeltaTime;
				hkJacobianBuilder::mulInvJacDiag(&angJac, f);
				schema = angular + 1;
				jac = reinterpret_cast<hk1Lin2AngJacobian*>(&angJac + 1);
				break;
			}
			radius = 0.0f;
			const hkContactPoint* p = cp;
			for (int i = numPoints - 1; i >= 0; i--)
			{
				hkVector4 d; d.setSub4(p->getPosition(), center);
				radius += hkReal(d.length3());
				p++;
			}
			radius *= invNumPoints;
			if (radius < 1e-6f)
			{
				break;
			}
			info->m_flags &= ~4;
		}
	}
	}
	out.m_jacobians = reinterpret_cast<hkJacobianElement*>(jac);
	out.m_jacobianSchemas = schema;
}

// FUNCTION PC1.2.1 0x00925E00 XB1.2.1 0x8284D530 PC1.2 0x0077E100 PC1.1 0x0081DB00 PC1.0 0x0081DA90 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00925DA0 XB1.2.1 0x8284D4A0 PC1.2 0x0077E0A0 PC1.1 0x0081DAA0 PC1.0 0x0081DA30 XB1.0 ?.
hkSimpleContactConstraintData::hkSimpleContactConstraintData(hkConstraintInstance* constraint)
{
    m_constraint = constraint;
}

// Name src: EXE.
// FUNCTION PC1.2.1 F0x008DB120 XB1.2.1 ? PC1.2 F0x00733370 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
class hkSolverResults * hkSimpleContactConstraintData::getSolverResults(void *)
{
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008F5290 XB1.2.1 ? PC1.2 0x0077DA20 PC1.1 ? PC1.0 ? XB1.0 ?.
int hkSimpleContactConstraintData::getType() const
{
    return HK_CONSTRAINT_TYPE_CONTACT;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x008BC090 XB1.2.1 ? PC1.2 F0x00713740 PC1.1 F0x008460D0 PC1.0 F0x008059D0 XB1.0 ?.
hkBool hkSimpleContactConstraintData::isValid() const
{
    return true;
}
