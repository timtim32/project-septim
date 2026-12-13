// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkMoppLongRayVirtualMachine.obj).

#define HK_DISABLE_MATH_CONSTRUCTORS
#include <hkbase/error/hkError.h>
#include <hkbase/stream/hkOstream.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/shape/collection/hkShapeCollection.h>
#include <hkcollide/shape/hkRayHitCollector.h>
#include <hkcollide/shape/hkRayShapeCollectionFilter.h>
#include <hkcollide/shape/hkShapeRayCastInput.h>
#include <hkcollide/shape/hkShapeRayCastOutput.h>
#include <hkinternal/collide/mopp/code/hkMoppCode.h>
#include <hkinternal/collide/mopp/machine/hkMoppLongRayVirtualMachine.h>

// The jump offset can be negative: don't zero-extend it into 64-bit pointer arithmetic.
#ifdef VIBLIVION
#define HK_MOPP_JUMP_DELTA(a, b) ((int)((a) - (b)))
#else
#define HK_MOPP_JUMP_DELTA(a, b) ((a) - (b))
#endif

// Name src: inferred.
// FUNCTION PC1.2.1 0x00944A90 XB1.2.1 ? PC1.2 0x0079CE10 PC1.1 0x00837A20 PC1.0 0x00837920 XB1.0 ?.
hkMoppLongRayVirtualMachineQueryInt& hkMoppLongRayVirtualMachineQueryInt::operator=(const hkMoppLongRayVirtualMachineQueryInt& source)
{
	m_offset = source.m_offset;
	m_shift = source.m_shift;
	m_scale = source.m_scale;
	m_primitiveOffset = source.m_primitiveOffset;
	m_properties[0] = source.m_properties[0];
	return *this;
}

extern "C" bool processFlyingColors(int component);
/* set once the MOPP keycode component (4) has been validated */
// GLOBAL PC1.2.1 0x00BA94E6 XB1.2.1 ? PC1.2 0x00B9DEE6 PC1.1 0x00B68752 PC1.0 0x00B4EAD2 XB1.0 ?. Name src: inferred
bool hkMoppLongRayVirtualMachine_licensed;

/* terminal: report the child shape through the filter and the output or collector */
// Name src: TDU map.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkMoppLongRayVirtualMachine::addHit(unsigned int key, const unsigned int properties[1])
{
	if (m_input.m_rayShapeCollectionFilter)
	{
		const hkRayShapeCollectionFilter* filter = m_input.m_rayShapeCollectionFilter;
		if (!filter->isCollisionEnabled(m_input, *m_collection, key))
		{
			return;
		}
	}
	hkShapeCollection::ShapeBuffer buffer;
	const hkShape* child = m_collection->getChildShape(key, buffer);
	if (m_output)
	{
		if (child->castRay(m_input, *m_output))
		{
			m_hitFound = true;
			m_hitFraction = m_output->m_hitFraction;
			m_output->m_shapeKey = key;
		}
	}
	else
	{
		hkCdBody body(m_body);
		body.setShape(child, key);
		child->castRayWithCollector(m_input, body, *m_collector);
		m_hitFraction = m_collector->m_earlyOutHitFraction;
	}
}

// Name src: TDU map.
// FUNCTION PC1.2.1 0x00944AC0 XB1.2.1 0x8286FB30 PC1.2 0x0079CE40 PC1.1 0x00837A50 PC1.0 0x00837950 XB1.0 ?.
void hkMoppLongRayVirtualMachine::queryRayOnTree(const hkMoppLongRayVirtualMachineQueryInt* query, const unsigned char* PC, hkMoppLongRayVirtualMachineQueryFloat* const fQuery)
{
	hkMoppLongRayVirtualMachineQueryInt scaledQuery;
	const hkVector4* const ray = fQuery->m_ray;
	if (!hkMoppLongRayVirtualMachine_licensed)
	{
		hkMoppLongRayVirtualMachine_licensed = processFlyingColors(4);
	}
	if (!hkMoppLongRayVirtualMachine_licensed)
	{
		return;
	}

	for (;;)
	{
		const unsigned int command = *PC;
		int axis = 999;
		hkReal lo, hi, from, to;
		unsigned int leftJump, rightJump;
		unsigned int key;
		switch (command)
		{
		/* diagonal splits y+z, y-z, x+z, x-z, x+y, x-y; the minus forms are stored biased by 0xff */
		case 0x13:
			hi = hkReal(PC[1] << 1);
			lo = hkReal(PC[2] << 1);
			from = ray[0](2) + ray[0](1);
			to = ray[1](2) + ray[1](1);
			goto split4;
		case 0x14:
			hi = hkReal((PC[1] << 1) - 0xff);
			lo = hkReal((PC[2] << 1) - 0xff);
			from = ray[0](1) - ray[0](2);
			to = ray[1](1) - ray[1](2);
			goto split4;
		case 0x15:
			hi = hkReal(PC[1] << 1);
			lo = hkReal(PC[2] << 1);
			from = ray[0](2) + ray[0](0);
			to = ray[1](2) + ray[1](0);
			goto split4;
		case 0x16:
			hi = hkReal((PC[1] << 1) - 0xff);
			lo = hkReal((PC[2] << 1) - 0xff);
			from = ray[0](0) - ray[0](2);
			to = ray[1](0) - ray[1](2);
			goto split4;
		case 0x17:
			hi = hkReal(PC[1] << 1);
			lo = hkReal(PC[2] << 1);
			from = ray[0](1) + ray[0](0);
			to = ray[1](1) + ray[1](0);
			goto split4;
		case 0x18:
			hi = hkReal((PC[1] << 1) - 0xff);
			lo = hkReal((PC[2] << 1) - 0xff);
			from = ray[0](0) - ray[0](1);
			to = ray[1](0) - ray[1](1);
			goto split4;

		/* x+y+z, x+y-z, x-y+z, x-y-z; stored biased by 0x55 per minus term */
		case 0x19:
			hi = hkReal(PC[1] * 3);
			lo = hkReal(PC[2] * 3);
			from = ray[0](2) + ray[0](1) + ray[0](0);
			to = ray[1](2) + ray[1](1) + ray[1](0);
			goto split4;
		case 0x1a:
			hi = hkReal((PC[1] - 0x55) * 3);
			lo = hkReal((PC[2] - 0x55) * 3);
			from = ray[0](1) + ray[0](0) - ray[0](2);
			to = ray[1](1) + ray[1](0) - ray[1](2);
			goto split4;
		case 0x1b:
			hi = hkReal((PC[1] - 0x55) * 3);
			lo = hkReal((PC[2] - 0x55) * 3);
			from = ray[0](0) - ray[0](1) + ray[0](2);
			to = ray[1](0) - ray[1](1) + ray[1](2);
			goto split4;
		case 0x1c:
			hi = hkReal((PC[1] - 0xaa) * 3);
			lo = hkReal((PC[2] - 0xaa) * 3);
			from = ray[0](0) - ray[0](1) - ray[0](2);
			to = ray[1](0) - ray[1](1) - ray[1](2);
			goto split4;

		/* single-plane split: left child holds coordinates up to PC[1]+1, right child from PC[1] */
		case 0x20: case 0x21: case 0x22:
			axis = command - 0x20;
			lo = hkReal(PC[1]);
			hi = lo + 1.0f;
			from = ray[0](axis);
			to = ray[1](axis);
			PC += 3;
			rightJump = PC[-1];
			leftJump = 0;
			break;
		/* split with 16-bit jumps to both children */
		case 0x23: case 0x24: case 0x25:
			axis = command - 0x23;
			hi = hkReal(PC[1]);
			lo = hkReal(PC[2]);
			from = ray[0](axis);
			to = ray[1](axis);
			leftJump = (PC[3] << 8) + PC[4];
			PC += 7;
			rightJump = (PC[-2] << 8) + PC[-1];
			break;

		/* two-plane splits: PC[1] is the left child's max, PC[2] the right child's min, PC[3] the right offset */
		case 0x10: case 0x11: case 0x12:
			axis = command - 0x10;
			hi = hkReal(PC[1]);
			lo = hkReal(PC[2]);
			from = ray[0](axis);
			to = ray[1](axis);
split4:
			PC += 4;
			rightJump = PC[-1];
			leftJump = 0;
			break;
		case 0x29: case 0x2a: case 0x2b:
		{
			/* 24-bit bounds in unscaled code space */
			axis = command - 0x29;
			const int loCode = read24(PC + 1);
			const int hiCode = read24(PC + 4);
			lo = (hkReal(loCode) * m_inverseScale) * query->m_scale - query->m_offset(axis);
			hi = (hkReal(hiCode) * m_inverseScale) * query->m_scale - query->m_offset(axis);
			PC += 7;
			goto cutClip;
		}
		case 0x26: case 0x27: case 0x28:
		{
			axis = command - 0x26;
			lo = hkReal(PC[1]);
			hi = hkReal(PC[2]);
			PC += 3;
cutClip:
		{
			const hkReal a = ray[0](axis);
			to = ray[1](axis);
			int k;
			if (a < to)
			{
				if (to < lo || a > hi)
				{
					return;
				}
				k = 0;
			}
			else
			{
				if (a < lo || to > hi)
				{
					return;
				}
				k = 1;
			}
			hkVector4 p0 = fQuery->m_ray[0];
			hkVector4 p1 = fQuery->m_ray[1];
			const hkReal aHi = a - hi;
			const hkReal bHi = to - hi;
			if (aHi * bHi < 0.0f)
			{
				const hkReal t = aHi / (aHi - bHi);
				fQuery->m_ray[1 - k].setInterpolate4(p0, p1, t);
			}
			const hkReal aLo = a - lo;
			const hkReal bLo = to - lo;
			if (bLo * aLo < 0.0f)
			{
				const hkReal t = aLo / (aLo - bLo);
				fQuery->m_ray[k].setInterpolate4(p0, p1, t);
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
			fQuery->m_ray[0].sub4(offset);
			fQuery->m_ray[1].sub4(offset);
			fQuery->m_ray[0].mul4(scale);
			fQuery->m_ray[1].mul4(scale);
			scaledQuery.m_offset.setAdd4(query->m_offset, offset);
			scaledQuery.m_offset.mul4(scale);
			scaledQuery.m_shift = query->m_shift + command;
			scaledQuery.m_scale = scale * query->m_scale;
			scaledQuery.m_properties[0] = query->m_properties[0];
			scaledQuery.m_primitiveOffset = query->m_primitiveOffset;
			query = &scaledQuery;
			PC += 4;
			continue;
		}
		case 9:
		{
			const unsigned int offset = PC[1];
			if (query != &scaledQuery)
			{
				scaledQuery = *query;
				query = &scaledQuery;
			}
			scaledQuery.m_primitiveOffset += offset;
			PC += 2;
			continue;
		}
		case 10:
		{
			const unsigned int offset = (PC[1] << 8) + PC[2];
			if (query != &scaledQuery)
			{
				scaledQuery = *query;
				query = &scaledQuery;
			}
			scaledQuery.m_primitiveOffset += offset;
			PC += 3;
			continue;
		}
		case 11:
		{
			const unsigned int offset = (((((PC[1] << 8) + PC[2]) << 8) + PC[3]) << 8) + PC[4];
			if (query != &scaledQuery)
			{
				scaledQuery = *query;
				query = &scaledQuery;
			}
			scaledQuery.m_primitiveOffset = offset;
			PC += 5;
			continue;
		}
		case 0x60: case 0x61: case 0x62: case 0x63:
			PC += 2;
			scaledQuery.m_properties[command - 0x60] = PC[-1];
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
			const unsigned int property = scaledQuery.m_properties[0];
			if (query != &scaledQuery)
			{
				scaledQuery = *query;
				query = &scaledQuery;
			}
			scaledQuery.m_properties[0] = property;
			continue;
		}

		default:
		{
			// The game reports and then re-reads the same command (PC is not advanced).
			char buffer[512];
			hkOstream error(buffer, sizeof(buffer), true);
			error << "Unknown command.\n";
			hkError::getInstance().message(hkError::MESSAGE_ERROR, 0x1298fedd, buffer, ".\\collide\\mopp\\machine\\hkMoppLongRayVirtualMachine.cpp", 0x1c9);
			continue;
		}
		case 0x50:
			key = PC[1];
			goto terminal;
		case 0x51:
			key = (PC[1] << 8) + PC[2];
			goto terminal;
		case 0x52:
			key = read24(PC + 1);
			goto terminal;
		case 0x53:
			key = (((PC[1] << 8) + PC[2]) << 16) + (PC[3] << 8) + PC[4];
			goto terminal;
		case 0x30: case 0x31: case 0x32: case 0x33: case 0x34: case 0x35: case 0x36: case 0x37:
		case 0x38: case 0x39: case 0x3a: case 0x3b: case 0x3c: case 0x3d: case 0x3e: case 0x3f:
		case 0x40: case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47:
		case 0x48: case 0x49: case 0x4a: case 0x4b: case 0x4c: case 0x4d: case 0x4e: case 0x4f:
			key = command - 0x30;
terminal:
		{
			key += query->m_primitiveOffset;
			addHit(key, query->m_properties);
			return;
		}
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
		if (from > hi && to > hi)
		{
			continue;
		}

		/* the ray crosses both children: visit the near one with a copy of the ray clipped to it, then clip
		   this ray to the far one; a hit found meanwhile shortens the ray end and may reject the far child */
		{
			const hkReal fromHi = from - hi;
			const hkReal fromLo = from - lo;
			const hkReal toHi = to - hi;
			const hkReal toLo = to - lo;
			hkMoppLongRayVirtualMachineQueryFloat nearRay;
			nearRay.m_ray[0] = fQuery->m_ray[0];
			nearRay.m_ray[1] = fQuery->m_ray[1];
			if (fromHi < toHi)
			{
				if (toHi * fromHi < 0.0f)
				{
					const hkReal t = fromHi / (fromHi - toHi);
					nearRay.m_ray[1].setInterpolate4(nearRay.m_ray[0], nearRay.m_ray[1], t);
				}
				queryRayOnTree(query, PC + HK_MOPP_JUMP_DELTA(leftJump, rightJump), &nearRay);
				if (toLo * fromLo < 0.0f)
				{
					const hkReal t = fromLo / (fromLo - toLo);
					fQuery->m_ray[0].setInterpolate4(fQuery->m_ray[0], fQuery->m_ray[1], t);
				}
				if (m_hitFraction < 1.0f)
				{
					hkVector4 end;
					end.setInterpolate4(m_input.m_from, m_input.m_to, m_hitFraction);
					end.sub4(m_code->m_info.m_offset);
					fQuery->m_ray[1] = end;
					fQuery->m_ray[1].mul4(query->m_scale);
					fQuery->m_ray[1].sub4(query->m_offset);
					if (axis < 3 && ray[1](axis) < lo)
					{
						return;
					}
				}
			}
			else
			{
				if (toLo * fromLo < 0.0f)
				{
					const hkReal t = fromLo / (fromLo - toLo);
					nearRay.m_ray[1].setInterpolate4(nearRay.m_ray[0], nearRay.m_ray[1], t);
				}
				queryRayOnTree(query, PC, &nearRay);
				if (toHi * fromHi < 0.0f)
				{
					const hkReal t = fromHi / (fromHi - toHi);
					fQuery->m_ray[0].setInterpolate4(fQuery->m_ray[0], fQuery->m_ray[1], t);
				}
				if (m_hitFraction < 1.0f)
				{
					hkVector4 end;
					end.setInterpolate4(m_input.m_from, m_input.m_to, m_hitFraction);
					end.sub4(m_code->m_info.m_offset);
					fQuery->m_ray[1] = end;
					fQuery->m_ray[1].mul4(query->m_scale);
					fQuery->m_ray[1].sub4(query->m_offset);
					if (axis < 3 && ray[1](axis) > hi)
					{
						return;
					}
				}
				PC += HK_MOPP_JUMP_DELTA(leftJump, rightJump);
			}
		}
	}
}


// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkMoppLongRayVirtualMachine::queryLongRaySub(const hkMoppCode* code, const hkShapeRayCastInput& input)
{
    const unsigned char* codeData = m_code->m_data.m_data;
    hkMoppLongRayVirtualMachineQueryInt query;
    query.m_offset.setZero4();
    m_inverseScale = 1.0f / m_code->m_info.getScale();
    hkMoppLongRayVirtualMachineQueryFloat scaledRay;
    const hkReal scale = m_code->m_info.getScale() * (1.0f / 65536.0f);
    query.m_scale = scale;
    scaledRay.m_ray[0].setSub4(input.m_from, code->m_info.m_offset);
    scaledRay.m_ray[1].setSub4(input.m_to, code->m_info.m_offset);
    scaledRay.m_ray[0].mul4(scale);
    scaledRay.m_ray[1].mul4(scale);
    m_input = input;
    m_hitFound = false;
    query.m_primitiveOffset = 0;
    query.m_shift = 0;
    query.m_properties[0] = 0;
    queryRayOnTree(&query, codeData, &scaledRay);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00945880 XB1.2.1 0x828709C8 PC1.2 0x0079DC00 PC1.1 0x00838810 PC1.0 0x00838710 XB1.0 ?.
hkBool hkMoppLongRayVirtualMachine::queryLongRay(const hkShapeCollection* collection, const hkMoppCode* code, const hkShapeRayCastInput& input, hkShapeRayCastOutput& output)
{
    m_collection = collection;
    m_code = code;
    m_output = &output;
    m_hitFraction = 1.0f;
    queryLongRaySub(code, input);
    return m_hitFound;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00945960 XB1.2.1 0x82870AE8 PC1.2 0x0079DCE0 PC1.1 0x008388F0 PC1.0 0x008387F0 XB1.0 ?.
void hkMoppLongRayVirtualMachine::queryLongRay(const hkShapeCollection* collection, const hkMoppCode* code, const hkShapeRayCastInput& input, const hkCdBody& body, hkRayHitCollector& collector)
{
    m_collection = collection;
    m_output = 0;
    m_body = &body;
    m_collector = &collector;
    m_hitFraction = collector.m_earlyOutHitFraction;
    m_code = code;
    queryLongRaySub(code, input);
}
