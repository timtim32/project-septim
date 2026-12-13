// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkMoppAabbCastVirtualMachine.obj).

#include <hkbase/error/hkError.h>
#include <hkbase/stream/hkOstream.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCdPointCollector.h>
#include <hkcollide/agent/hkLinearCastCollisionInput.h>
#include <hkcollide/agent/hkShapeCollectionFilter.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>
#include <hkcollide/shape/Mopp/hkMoppBvTreeShape.h>
#include <hkinternal/collide/mopp/code/hkMoppCode.h>
#include <hkinternal/collide/mopp/machine/hkMoppAabbCastVirtualMachine.h>

// The jump offset can be negative: don't zero-extend it into 64-bit pointer arithmetic.
#ifdef VIBLIVION
#define HK_MOPP_JUMP_DELTA(a, b) ((int)((a) - (b)))
#else
#define HK_MOPP_JUMP_DELTA(a, b) ((a) - (b))
#endif

extern "C" bool processFlyingColors(int component);
/* set once the MOPP keycode component (4) has been validated */
// GLOBAL PC1.2.1 0x00BA9429 XB1.2.1 0x82AED8D4 PC1.2 0x00B9DE29 PC1.1 0x00B68695 PC1.0 0x00B4EA15 XB1.0 ?. Name src: inferred
bool hkMoppAabbCastVirtualMachine_licensed;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00940A30 XB1.2.1 0x8286A990 PC1.2 0x00798D60 PC1.1 0x00833960 PC1.0 0x008338A0 XB1.0 ?.
void hkMoppAabbCastVirtualMachine::aabbCast(const hkAabbCastInput& input, hkCdPointCollector& castCollector, hkCdPointCollector* startCollector)
{
	if (!hkMoppAabbCastVirtualMachine_licensed && !(hkMoppAabbCastVirtualMachine_licensed = processFlyingColors(4)))
	{
		return;
	}
	m_input = &input;
	m_code = static_cast<const hkMoppBvTreeShape*>(input.m_moppBody->getShape())->m_code;
	m_castCollector = &castCollector;
	m_startPointCollector = startCollector;
	m_castObjectType = input.m_castBody->getShape()->getType();
	m_earlyOutFraction = 1.0f;
	m_refEarlyOutFraction = 1.0f;
	const hkMoppCode* code = m_code;
	const unsigned char* data = code->m_data.begin();

	hkMoppAabbCastVirtualMachineQueryInt query;
	query.m_FtoBoffset.setZero4();
	m_ItoFScale = 1.0f / code->m_info.getScale();
	const hkReal scale = code->m_info.getScale() * (1.0f / 65536.0f);
	query.m_FtoBScale = scale;
	query.m_extents.setMul4(scale, input.m_extents);
	query.m_extentsSum3 = hkReal(input.m_extents.horizontalAdd3()) * 3.0f;

	hkMoppAabbCastVirtualMachineQueryFloat fQuery;
	fQuery.m_rayEnds[0].setSub4(input.m_from, code->m_info.m_offset);
	fQuery.m_rayEnds[1].setSub4(input.m_to, code->m_info.m_offset);
	fQuery.m_rayEnds[0].mul4(scale);
	fQuery.m_rayEnds[1].mul4(scale);
	query.m_primitiveOffset = 0;
	query.m_shift = 0;
	query.m_properties[0] = 0;
	queryRayOnTree(&query, data, &fQuery);
}

/* ray end interpolation: (1 - t) * a + t * b */
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkMoppAabbCastVirtualMachine::addHit(unsigned int key, const unsigned int properties[1])
{
	const hkAabbCastInput* input = m_input;
	const hkLinearCastCollisionInput& collisionInput = *input->m_collisionInput;
	const hkShapeCollection* collection = static_cast<const hkBvTreeShape*>(input->m_moppBody->getShape())->m_shapeCollection;
	if (!collisionInput.m_filter->isCollisionEnabled(collisionInput, *input->m_castBody, *input->m_moppBody, *collection, key))
	{
		return;
	}
	hkShapeCollection::ShapeBuffer buffer;
	const hkShape* childShape = collection->getChildShape(key, buffer);
	hkCdBody childBody;
	childBody.m_parent = input->m_moppBody;
	childBody.setMotionState(input->m_moppBody->getMotionState());
	childBody.setShape(childShape);
	childBody.m_shapeKey = key;
	hkCollisionDispatcher::LinearCastFunc linearCast = collisionInput.m_dispatcher->getLinearCastFunc(m_castObjectType, childShape->getType());
	linearCast(*input->m_castBody, childBody, collisionInput, *m_castCollector, m_startPointCollector);
	m_earlyOutFraction = m_castCollector->getEarlyOutDistance();
}

// Name src: TDU PDB. Walks the MOPP tree along the swept AABB, clipping the ray ends in fQuery at each split; terminals.
// FUNCTION PC1.2.1 0x0093FB80 XB1.2.1 0x828699E8 PC1.2 0x00797EB0 PC1.1 0x00832AB0 PC1.0 0x008329F0 XB1.0 ?.
// Walks the MOPP tree along the swept AABB, clipping the ray ends in fQuery at each split; terminals run the
// shape-collection filter and the dispatcher's linear-cast function for (cast shape, child shape). Name src: TDU PDB.
void hkMoppAabbCastVirtualMachine::queryRayOnTree(const hkMoppAabbCastVirtualMachineQueryInt* query, const unsigned char* PC, hkMoppAabbCastVirtualMachineQueryFloat* const fQuery)
{
	hkMoppAabbCastVirtualMachineQueryInt scaledQuery;
	const hkVector4* const rayEnds = fQuery->m_rayEnds;
	for (;;)
	{
		const unsigned int command = *PC;
		int axis = 999;
		hkReal lo, hi, from, to;
		int leftJump, rightJump;
		switch (command)
		{

		/* diagonal splits y+z, y-z, x+z, x-z, x+y, x-y; the minus forms are stored biased by 0xff */
		case 0x13:
		{
			const hkReal e = (query->m_extents(2) + query->m_extents(1)) * 2.0f;
			lo = hkReal(PC[2] << 1) - e;
			hi = hkReal(PC[1] << 1) + e;
			from = rayEnds[0](2) + rayEnds[0](1);
			to = rayEnds[1](2) + rayEnds[1](1);
			leftJump = 0;
			rightJump = PC[3];
			PC += 4;
			break;
		}
		case 0x14:
		{
			const hkReal e = (query->m_extents(2) + query->m_extents(1)) * 2.0f;
			lo = hkReal((PC[2] << 1) - 0xff) - e;
			hi = hkReal((PC[1] << 1) - 0xff) + e;
			from = rayEnds[0](1) - rayEnds[0](2);
			to = rayEnds[1](1) - rayEnds[1](2);
			leftJump = 0;
			rightJump = PC[3];
			PC += 4;
			break;
		}
		case 0x15:
		{
			const hkReal e = (query->m_extents(2) + query->m_extents(0)) * 2.0f;
			lo = hkReal(PC[2] << 1) - e;
			hi = hkReal(PC[1] << 1) + e;
			from = rayEnds[0](2) + rayEnds[0](0);
			to = rayEnds[1](2) + rayEnds[1](0);
			leftJump = 0;
			rightJump = PC[3];
			PC += 4;
			break;
		}
		case 0x16:
		{
			const hkReal e = (query->m_extents(2) + query->m_extents(0)) * 2.0f;
			lo = hkReal((PC[2] << 1) - 0xff) - e;
			hi = hkReal((PC[1] << 1) - 0xff) + e;
			from = rayEnds[0](0) - rayEnds[0](2);
			to = rayEnds[1](0) - rayEnds[1](2);
			leftJump = 0;
			rightJump = PC[3];
			PC += 4;
			break;
		}
		case 0x17:
		{
			const hkReal e = (query->m_extents(1) + query->m_extents(0)) * 2.0f;
			lo = hkReal(PC[2] << 1) - e;
			hi = hkReal(PC[1] << 1) + e;
			from = rayEnds[0](1) + rayEnds[0](0);
			to = rayEnds[1](1) + rayEnds[1](0);
			leftJump = 0;
			rightJump = PC[3];
			PC += 4;
			break;
		}
		case 0x18:
		{
			const hkReal e = (query->m_extents(1) + query->m_extents(0)) * 2.0f;
			lo = hkReal((PC[2] << 1) - 0xff) - e;
			hi = hkReal((PC[1] << 1) - 0xff) + e;
			from = rayEnds[0](0) - rayEnds[0](1);
			to = rayEnds[1](0) - rayEnds[1](1);
			leftJump = 0;
			rightJump = PC[3];
			PC += 4;
			break;
		}

		/* x+y+z, x+y-z, x-y+z, x-y-z; stored biased by 0x55 per minus term, widened by the extents sum */
		case 0x19:
		{
			const hkReal e = query->m_extentsSum3;
			lo = hkReal(PC[2] * 3) - e;
			hi = hkReal(PC[1] * 3) + e;
			from = rayEnds[0](2) + rayEnds[0](1) + rayEnds[0](0);
			to = rayEnds[1](2) + rayEnds[1](1) + rayEnds[1](0);
			leftJump = 0;
			rightJump = PC[3];
			PC += 4;
			break;
		}
		case 0x1a:
		{
			const hkReal e = query->m_extentsSum3;
			lo = hkReal((PC[2] - 0x55) * 3) - e;
			hi = hkReal((PC[1] - 0x55) * 3) + e;
			from = rayEnds[0](1) + rayEnds[0](0) - rayEnds[0](2);
			to = rayEnds[1](1) + rayEnds[1](0) - rayEnds[1](2);
			leftJump = 0;
			rightJump = PC[3];
			PC += 4;
			break;
		}
		case 0x1b:
		{
			const hkReal e = query->m_extentsSum3;
			lo = hkReal((PC[2] - 0x55) * 3) - e;
			hi = hkReal((PC[1] - 0x55) * 3) + e;
			from = rayEnds[0](0) - rayEnds[0](1) + rayEnds[0](2);
			to = rayEnds[1](0) - rayEnds[1](1) + rayEnds[1](2);
			leftJump = 0;
			rightJump = PC[3];
			PC += 4;
			break;
		}
		case 0x1c:
		{
			const hkReal e = query->m_extentsSum3;
			lo = hkReal((PC[2] - 0xaa) * 3) - e;
			hi = hkReal((PC[1] - 0xaa) * 3) + e;
			from = rayEnds[0](0) - rayEnds[0](1) - rayEnds[0](2);
			to = rayEnds[1](0) - rayEnds[1](1) - rayEnds[1](2);
			leftJump = 0;
			rightJump = PC[3];
			PC += 4;
			break;
		}

		/* single-plane split: left child holds coordinates up to PC[1]+1, right child from PC[1] */
		case 0x20: case 0x21: case 0x22:
			axis = command - 0x20;
			leftJump = 0;
			rightJump = PC[2];
			hi = hkReal(PC[1]) + 1.0f + query->m_extents(axis);
			lo = hkReal(PC[1]) - query->m_extents(axis);
			PC += 3;
			from = rayEnds[0](axis);
			to = rayEnds[1](axis);
			break;
		/* split with 16-bit jumps to both children */
		case 0x23: case 0x24: case 0x25:
			axis = command - 0x23;
			lo = hkReal(PC[2]) - query->m_extents(axis);
			rightJump = (PC[5] << 8) + PC[6];
			hi = hkReal(PC[1]) + query->m_extents(axis);
			from = rayEnds[0](axis);
			to = rayEnds[1](axis);
			leftJump = (PC[3] << 8) + PC[4];
			PC += 7;
			break;

		/* two-plane splits: PC[1] is the left child's max, PC[2] the right child's min, PC[3] the right offset */
		case 0x10: case 0x11: case 0x12:
			axis = command - 0x10;
			lo = hkReal(PC[2]) - query->m_extents(axis);
			hi = hkReal(PC[1]) + query->m_extents(axis);
			from = rayEnds[0](axis);
			to = rayEnds[1](axis);
			leftJump = 0;
			rightJump = PC[3];
			PC += 4;
			break;
		case 0x29: case 0x2a: case 0x2b:
		{
			/* 24-bit bounds in unscaled code space */
			axis = command - 0x29;
			const int loCode = read24(PC + 1);
			const int hiCode = read24(PC + 4);
			lo = hkReal(loCode) * m_ItoFScale * query->m_FtoBScale - query->m_FtoBoffset(axis) - query->m_extents(axis);
			hi = hkReal(hiCode) * m_ItoFScale * query->m_FtoBScale - query->m_FtoBoffset(axis) + query->m_extents(axis);
			PC += 7;
			goto cutClip;
		}
		case 0x26: case 0x27: case 0x28:
		{
			axis = command - 0x26;
			lo = hkReal(PC[1]) - query->m_extents(axis);
			hi = hkReal(PC[2]) + query->m_extents(axis);
			PC += 3;
cutClip:
		{
			const hkReal a = rayEnds[0](axis);
			const hkReal b = rayEnds[1](axis);
			int k;
			if (a < b)
			{
				if (b < lo || !(a <= hi))
				{
					return;
				}
				k = 0;
			}
			else
			{
				if (a < lo || !(b <= hi))
				{
					return;
				}
				k = 1;
			}
			hkVector4 p0; p0 = fQuery->m_rayEnds[0];
			hkVector4 p1; p1 = fQuery->m_rayEnds[1];
			const hkReal aHi = a - hi;
			const hkReal bHi = b - hi;
			if (aHi * bHi < 0.0f)
			{
				const hkReal t = aHi / (aHi - bHi);
				fQuery->m_rayEnds[1 - k].setInterpolate4(p0, p1, t);
			}
			const hkReal aLo = a - lo;
			const hkReal bLo = b - lo;
			if (bLo * aLo < 0.0f)
			{
				const hkReal t = aLo / (aLo - bLo);
				fQuery->m_rayEnds[k].setInterpolate4(p0, p1, t);
			}
			continue;
		}
		}

		case 5:
			PC += PC[1] + 2;
			continue;
		case 6:
			PC += (PC[1] << 8) + PC[2] + 3;
			continue;
		case 7:
			PC += read24(PC + 1) + 4;
			continue;

		case 1: case 2: case 3: case 4:
		{
			hkVector4 offset;
			offset.set(hkReal(PC[1]), hkReal(PC[2]), hkReal(PC[3]), 0.0f);
			const hkReal scale = hkReal(1 << command);
			fQuery->m_rayEnds[0].sub4(offset);
			fQuery->m_rayEnds[1].sub4(offset);
			fQuery->m_rayEnds[0].mul4(scale);
			fQuery->m_rayEnds[1].mul4(scale);
			scaledQuery.m_FtoBoffset.setAdd4(query->m_FtoBoffset, offset);
			scaledQuery.m_FtoBoffset.mul4(scale);
			scaledQuery.m_shift = query->m_shift + command;
			scaledQuery.m_FtoBScale = scale * query->m_FtoBScale;
			scaledQuery.m_extents.setMul4(scale, query->m_extents);
			scaledQuery.m_extentsSum3 = scale * query->m_extentsSum3;
			scaledQuery.m_properties[0] = query->m_properties[0];
			scaledQuery.m_primitiveOffset = query->m_primitiveOffset;
			query = &scaledQuery;
			PC += 4;
			continue;
		}
		case 9:
		{
			if (query != &scaledQuery)
			{
				scaledQuery = *query;
				query = &scaledQuery;
			}
			scaledQuery.m_primitiveOffset += PC[1];
			PC += 2;
			continue;
		}
		case 10:
		{
			if (query != &scaledQuery)
			{
				scaledQuery = *query;
				query = &scaledQuery;
			}
			scaledQuery.m_primitiveOffset += (PC[1] << 8) + PC[2];
			PC += 3;
			continue;
		}
		case 11:
		{
			if (query != &scaledQuery)
			{
				scaledQuery = *query;
				query = &scaledQuery;
			}
			scaledQuery.m_primitiveOffset = (((((PC[1] << 8) + PC[2]) << 8) + PC[3]) << 8) + PC[4];
			PC += 5;
			continue;
		}
		case 0x60: case 0x61: case 0x62: case 0x63:
			scaledQuery.m_properties[command - 0x60] = PC[1];
			PC += 2;
			goto copyQuery;
		case 0x64: case 0x65: case 0x66: case 0x67:
			scaledQuery.m_properties[command - 0x64] = (PC[1] << 8) + PC[2];
			PC += 3;
			goto copyQuery;
		case 0x68: case 0x69: case 0x6a: case 0x6b:
			scaledQuery.m_properties[command - 0x68] = (((((PC[1] << 8) + PC[2]) << 8) + PC[3]) << 8) + PC[4];
			PC += 5;
copyQuery:
		{
			if (query != &scaledQuery)
			{
				scaledQuery.m_FtoBoffset = query->m_FtoBoffset;
				scaledQuery.m_extents = query->m_extents;
				scaledQuery.m_extentsSum3 = query->m_extentsSum3;
				scaledQuery.m_shift = query->m_shift;
				scaledQuery.m_FtoBScale = query->m_FtoBScale;
				scaledQuery.m_primitiveOffset = query->m_primitiveOffset;
				query = &scaledQuery;
			}
			continue;
		}

		default:
		{
			// The game reports and then re-reads the same command (PC is not advanced).
			char buffer[512];
			hkOstream error(buffer, sizeof(buffer), true);
			error << "Unknown command.\n";
			hkError::getInstance().message(hkError::MESSAGE_ERROR, 0x1298fedd, buffer, ".\\collide\\mopp\\machine\\hkMoppAabbCastVirtualMachine.cpp", 0x1c7);
			continue;
		}
		case 0x50:
			addHit(PC[1] + query->m_primitiveOffset, query->m_properties);
			return;
		case 0x51:
			addHit((PC[1] << 8) + PC[2] + query->m_primitiveOffset, query->m_properties);
			return;
		case 0x52:
			addHit(read24(PC + 1) + query->m_primitiveOffset, query->m_properties);
			return;
		case 0x53:
			addHit((PC[1] << 24) + (PC[2] << 16) + (PC[3] << 8) + PC[4] + query->m_primitiveOffset, query->m_properties);
			return;

		case 0x30: case 0x31: case 0x32: case 0x33: case 0x34: case 0x35: case 0x36: case 0x37:
		case 0x38: case 0x39: case 0x3a: case 0x3b: case 0x3c: case 0x3d: case 0x3e: case 0x3f:
		case 0x40: case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47:
		case 0x48: case 0x49: case 0x4a: case 0x4b: case 0x4c: case 0x4d: case 0x4e: case 0x4f:
			addHit(command - 0x30 + query->m_primitiveOffset, query->m_properties);
			return;
		case 0:
			return;
		}

		/* split: both ray ends on one side -> that child only */
		if (to < lo && from < lo)
		{
			PC += leftJump;
			continue;
		}
		PC += rightJump;
		if (!(from <= hi) && !(to <= hi))
		{
			continue;
		}

		/* the ray crosses both children: visit the near one with a copy of the ray clipped to it, then clip
		   this ray to the far one; a closer hit found meanwhile shortens the ray end and may reject the far child */
		{
			const unsigned char* const left = PC + HK_MOPP_JUMP_DELTA(leftJump, rightJump);
			const unsigned char* const right = PC;
			const hkReal fromHi = from - hi;
			const hkReal fromLo = from - lo;
			const hkReal toHi = to - hi;
			const hkReal toLo = to - lo;
			hkMoppAabbCastVirtualMachineQueryFloat nearFloat;
			nearFloat.m_rayEnds[0] = fQuery->m_rayEnds[0];
			nearFloat.m_rayEnds[1] = fQuery->m_rayEnds[1];
			const bool ascending = fromHi < toHi;
			if (ascending)
			{
				if (toHi * fromHi < 0.0f)
				{
					const hkReal t = fromHi / (fromHi - toHi);
					nearFloat.m_rayEnds[1].setInterpolate4(nearFloat.m_rayEnds[0], nearFloat.m_rayEnds[1], t);
				}
				queryRayOnTree(query, left, &nearFloat);
				if (toLo * fromLo < 0.0f)
				{
					const hkReal t = fromLo / (fromLo - toLo);
					fQuery->m_rayEnds[0].setInterpolate4(fQuery->m_rayEnds[0], fQuery->m_rayEnds[1], t);
				}
				PC = right;
			}
			else
			{
				if (toLo * fromLo < 0.0f)
				{
					const hkReal t = fromLo / (fromLo - toLo);
					nearFloat.m_rayEnds[1].setInterpolate4(nearFloat.m_rayEnds[0], nearFloat.m_rayEnds[1], t);
				}
				queryRayOnTree(query, right, &nearFloat);
				if (toHi * fromHi < 0.0f)
				{
					const hkReal t = fromHi / (fromHi - toHi);
					fQuery->m_rayEnds[0].setInterpolate4(fQuery->m_rayEnds[0], fQuery->m_rayEnds[1], t);
				}
				PC = left;
			}

			if (m_earlyOutFraction < m_refEarlyOutFraction)
			{
				m_refEarlyOutFraction = m_earlyOutFraction;
				hkVector4 end;
				end.setInterpolate4(m_input->m_from, m_input->m_to, m_earlyOutFraction);
				end.sub4(m_code->m_info.m_offset);
				fQuery->m_rayEnds[1] = end;
				fQuery->m_rayEnds[1].mul4(query->m_FtoBScale);
				fQuery->m_rayEnds[1].sub4(query->m_FtoBoffset);
				if (axis < 3)
				{
					if (ascending ? (rayEnds[1](axis) < lo) : !(rayEnds[1](axis) <= hi))
					{
						return;
					}
				}
			}
		}
	}
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 F0x0093FB40 XB1.2.1 ? PC1.2 F0x00797E70 PC1.1 F0x00832A70 PC1.0 F0x0071A910 XB1.0 ?.

// FUNCTION PC1.2.1 F0x0093FB40 XB1.2.1 ? PC1.2 F0x00797E70 PC1.1 F0x00832A70 PC1.0 F0x0071A910 XB1.0 ?.
