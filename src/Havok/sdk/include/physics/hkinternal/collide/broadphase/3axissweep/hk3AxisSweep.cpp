// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hk3AxisSweep.obj).

#include <string.h>
#include <hkmath/linear/hkVector4Util.h>
#include <hkbase/htl/hkAlgorithm.h>
#include <hkbase/debugutil/hkMonitorStream.h>
#include <hkbase/debugutil/hkStatisticsCollector.h>
#include <hkbase/memory/hkLocalArray.h>
#include <hkinternal/collide/broadphase/3axissweep/hk3AxisSweep.h>
#include <hkinternal/collide/broadphase/hkBroadPhaseCastCollector.h>
#include <hkinternal/collide/broadphase/hkBroadPhaseHandle.h>
#include <hkmath/basetypes/hkAabb.h>
#if !defined(XENON)
#include <mmintrin.h>
#endif
#include <new>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E1040 XB1.2.1 0x827F9B88 PC1.2 0x007392E0 PC1.1 0x007C9440 PC1.0 0x007C9430 XB1.0 ?.
int hk3AxisSweep::getAabbCacheSize()
{
	return (m_nodes.getSize() - m_numMarkers) * 24 + 0x24;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E1E00 XB1.2.1 0x827FAC98 PC1.2 0x0073A0A0 PC1.1 0x007CA280 PC1.0 0x007CA270 XB1.0 ?.
void hk3AxisSweep::getAabb(hkBroadPhaseHandle* handle, hkAabb& aabbOut) const
{
	getAabbFromNode(m_nodes[handle->m_id], aabbOut);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E3960 XB1.2.1 0x827FCC20 PC1.2 0x0073BC00 PC1.1 0x007CBDE0 PC1.0 0x007CBDD0 XB1.0 ?.
void hk3AxisSweep::calcStatistics(hkStatisticsCollector* collector) const
{
	collector->beginObject("3AxisSweep", hkStatisticsCollector::MEMORY_ENGINE, this);
	collector->addArray("Nodes", hkStatisticsCollector::MEMORY_ENGINE, m_nodes);
	collector->addArray("Axis", hkStatisticsCollector::MEMORY_ENGINE, m_axis[0].m_endPoints);
	collector->addArray("Axis", hkStatisticsCollector::MEMORY_ENGINE, m_axis[1].m_endPoints);
	collector->addArray("Axis", hkStatisticsCollector::MEMORY_ENGINE, m_axis[2].m_endPoints);
	if (m_numMarkers != 0)
	{
		collector->addChunk("Markers", hkStatisticsCollector::MEMORY_ENGINE, m_markers, m_numMarkers * sizeof(hkBpMarker), 0);
	}
	for (int i = 0; i < m_numMarkers; i++)
	{
		const hkArray<hkUint16>& ids = m_markers[i].m_overlappingObjects;
		collector->addArray("Markers", hkStatisticsCollector::MEMORY_RUNTIME, ids);
	}
	collector->endObject();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E0E30 XB1.2.1 ? PC1.2 0x007390D0 PC1.1 0x007C9230 PC1.0 0x007C9220 XB1.0 ?.
void hk3AxisSweep::hkBpAxis::remove(int minPosition, int maxPosition)
{
	hkBpEndPoint* dst = m_endPoints.begin() + minPosition;
	hkBpEndPoint* end = m_endPoints.begin() + maxPosition - 1;
	while (dst < end)
	{
		*dst = dst[1];
		dst++;
	}
	end = m_endPoints.begin() + (m_endPoints.getSize() - 2);
	m_endPoints.m_size -= 2;
	while (dst < end)
	{
		*dst = dst[2];
		dst++;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E0C30 XB1.2.1 ? PC1.2 0x00738ED0 PC1.1 0x007C9030 PC1.0 0x007C9020 XB1.0 ?.
const hk3AxisSweep::hkBpEndPoint* hk3AxisSweep::hkBpAxis::find(const hkBpEndPoint* start, const hkBpEndPoint* end, hkUint16 value) const
{
	while (end - start > 16)
	{
		const hkBpEndPoint* mid = start + ((end - start) >> 1);
		if (mid->m_value < value)
		{
			start = mid;
		}
		else
		{
			end = mid;
		}
	}
	while (start->m_value < value)
	{
		start++;
	}
	return start;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E1440 XB1.2.1 0x827FA110 PC1.2 0x007396E0 PC1.1 0x007C98C0 PC1.0 0x007C98B0 XB1.0 ?.
void hk3AxisSweep::hkBpAxis::insert(hkBpNode* nodes, int nodeIndex, hkUint16 minPosition, hkUint16 maxPosition, hkUint16& minInsertPositionOut, hkUint16& maxInsertPositionOut)
{
	int newSize = m_endPoints.m_size + 2;
	int capacity = m_endPoints.getCapacity();
	if (capacity < newSize)
	{
		int doubled = capacity * 2;
		hkArrayUtil::_reserve(&m_endPoints, newSize < doubled ? doubled : newSize, sizeof(hkBpEndPoint));
	}
	hkBpEndPoint* p = m_endPoints.m_data + newSize - 3;
	m_endPoints.m_size = newSize;
	while (maxPosition <= p->m_value)
	{
		p[2] = p[0];
		p--;
	}
	p[2].m_value = maxPosition;
	p[2].m_nodeIndex = (hkUint16)nodeIndex;
	maxInsertPositionOut = (hkUint16)((p - m_endPoints.m_data) + 2);
	while (minPosition < p->m_value)
	{
		p[1] = p[0];
		p--;
	}
	p[1].m_value = minPosition;
	p[1].m_nodeIndex = (hkUint16)nodeIndex;
	minInsertPositionOut = (hkUint16)((p - m_endPoints.m_data) + 1);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x008E13A0 XB1.2.1 0x827FA030 PC1.2 0x00739640 PC1.1 0x007C9820 PC1.0 0x007C9810 XB1.0 ?.
void hk3AxisSweep::hkBpAxis::removeBatch(hkBpNode* nodes, int axisIndex, const hkFixedArray<int>& newIndices)
{
	hkBpEndPoint* dst = m_endPoints.m_data;
	int count = 0;
	hkBpEndPoint* end = m_endPoints.m_data + m_endPoints.m_size;
	for (hkBpEndPoint* src = m_endPoints.m_data; src < end; src++)
	{
		int newIndex = newIndices[src->m_nodeIndex];
		if (newIndex >= 0)
		{
			*dst = *src;
			dst->m_nodeIndex = (hkUint16)newIndex;
			int slot = dst->isMaxPoint() + axisIndex * 2;
			dst++;
			*hkAddByteOffset(reinterpret_cast<hkUint16*>(&nodes[newIndex]), hkBpNode::s_memberOffsets[slot]) = (hkUint16)count;
			count++;
		}
	}
	int capacity = m_endPoints.getCapacity();
	if (capacity < count)
	{
		int doubled = capacity * 2;
		hkArrayUtil::_reserve(&m_endPoints, count < doubled ? doubled : count, sizeof(hkBpEndPoint));
	}
	m_endPoints.m_size = count;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E0E90 XB1.2.1 0x827F99A8 PC1.2 0x00739130 PC1.1 0x007C9290 PC1.0 0x007C9280 XB1.0 ?.
void hk3AxisSweep::setBitsBasedOnXInterval(int numNodes, int x_value, const hkBpNode& queryNode, hkUint16 queryNodeIndex, hkUint32* bitField) const
{
	int lo = queryNode.min_x;
	int hi = queryNode.max_x;
	{
		hkVector4 zero; zero.setZero4();
		hkVector4* v = (hkVector4*)bitField;
		for (int i = numNodes >> 7; i >= 0; i--) { *(v++) = zero; }
	}
	const hkBpEndPoint* e = m_axis[0].m_endPoints.m_data + 1;
	if (m_numMarkers)
	{
		int m = x_value >> (16 - m_ld2NumMarkers);
		if (m > 0)
		{
			hkBpMarker* mk = &m_markers[m - 1];
			{
			    int nodeIndex = mk->m_nodeIndex; int w = nodeIndex >> 5; hkUint32 m = 1 << (nodeIndex & 31); bitField[w] ^= m; 
			}
			hkUint16* o = mk->m_overlappingObjects.m_data;
			for (int j = mk->m_overlappingObjects.m_size - 1; j >= 0; j--)
			{
				if (*o != queryNodeIndex)
				{
				    int nodeIndex = (*o); int w = nodeIndex >> 5; hkUint32 m = 1 << (nodeIndex & 31); bitField[w] ^= m; 
				}
				o++;
			}
			const hkBpNode* mo = &m_nodes.m_data[mk->m_nodeIndex];
			const hkBpEndPoint* s = m_axis[0].m_endPoints.m_data + mo->min_x + 1;
			const hkBpEndPoint* se = m_axis[0].m_endPoints.m_data + mo->max_x;
			for (; s < se; s++)
			{
				if (!s->isMaxPoint())
				{
				    int nodeIndex = s->m_nodeIndex; int w = nodeIndex >> 5; hkUint32 m = 1 << (nodeIndex & 31); bitField[w] &= ~m; 
				}
			}
			e = m_axis[0].m_endPoints.m_data + mo->min_x + 1;
		}
	}
	const hkBpEndPoint* end1 = m_axis[0].m_endPoints.m_data + lo;
	for (; e < end1; e++)
	{
	    int nodeIndex = e->m_nodeIndex; int w = nodeIndex >> 5; hkUint32 m = 1 << (nodeIndex & 31); bitField[w] ^= m; 
	}
	e++;
	const hkBpEndPoint* end2 = m_axis[0].m_endPoints.m_data + hi;
	for (; e < end2; e++)
	{
		if (!e->isMaxPoint())
		{
		    int nodeIndex = e->m_nodeIndex; int w = nodeIndex >> 5; hkUint32 m = 1 << (nodeIndex & 31); bitField[w] ^= m; 
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E1280 XB1.2.1 ? PC1.2 0x00739520 PC1.1 0x007C9700 PC1.0 0x007C96F0 XB1.0 ?.
void HK_FAST_CALL hk3AxisSweep::beginOverlapCheckMarker(hkBpMarker* markers, hkBpNode& a, int nodeIndexA, hkBpNode& b, hkArray<hkBroadPhaseHandlePair>& newPairs)
{
	if (!b.isMarker())
	{
		hk3AxisSweep::beginOverlap(a, b, newPairs);
	}
	else
	{
		b.getMarker(markers).m_overlappingObjects.pushBack((hkUint16)nodeIndexA);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E1310 XB1.2.1 ? PC1.2 0x007395B0 PC1.1 0x007C9790 PC1.0 0x007C9780 XB1.0 ?.
void HK_FAST_CALL hk3AxisSweep::endOverlapCheckMarker(hkBpMarker* markers, hkBpNode& a, int nodeIndexA, hkBpNode& b, hkArray<hkBroadPhaseHandlePair>& deletedPairs)
{
	if (!b.isMarker())
	{
		hk3AxisSweep::endOverlap(a, b, deletedPairs);
	}
	else
	{
		hkBpMarker& marker = b.getMarker(markers);
		int index = 0;
		for (int n = marker.m_overlappingObjects.getSize(); index < n; index++)
		{
			if (marker.m_overlappingObjects[index] == (hkUint16)nodeIndexA) goto found;
		}
		index = -1;
	found:
		marker.m_overlappingObjects.removeAt(index);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E1D90 XB1.2.1 0x827FAC08 PC1.2 0x0073A030 PC1.1 0x007CA210 PC1.0 0x007CA200 XB1.0 ?.
void hk3AxisSweep::getAllAabbs(hkArray<hkAabb>& allAabbs)
{
	allAabbs.reserveExactly(m_nodes.getSize());
	allAabbs.m_size = m_nodes.getSize();
	for (int i = 0; i < m_nodes.getSize(); i++)
	{
		getAabbFromNode(m_nodes[i], allAabbs[i]);
	}
}

namespace hkAlgorithm
{

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008E1200 XB1.2.1 0x827F9D08 PC1.2 0x007394A0 PC1.1 0x007C9600 PC1.0 0x007C95F0 XB1.0 ?.
	template void HK_CALL quickSortRecursive<hk3AxisSweep::ValueIntPair, less<hk3AxisSweep::ValueIntPair> >(hk3AxisSweep::ValueIntPair*, int, int, less<hk3AxisSweep::ValueIntPair>);
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008E1200 XB1.2.1 ? PC1.2 F0x007394A0 PC1.1 0x007C9680 PC1.0 0x007C9670 XB1.0 ?.
	template void HK_CALL quickSortRecursive<hk3AxisSweep::hkBpEndPoint, less<hk3AxisSweep::hkBpEndPoint> >(hk3AxisSweep::hkBpEndPoint*, int, int, less<hk3AxisSweep::hkBpEndPoint>);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E1060 XB1.2.1 0x827F9BA0 PC1.2 0x00739300 PC1.1 0x007C9460 PC1.0 0x007C9450 XB1.0 ?.
void hk3AxisSweep::getAabbFromNode(const hkBpNode& node, hkAabb& aabbOut) const
{
	hkVector4 minPoint;
	const hkReal invX = 1.0f / m_scale(0);
	minPoint(0) = hkReal(m_axis[0].m_endPoints.m_data[node.min_x].m_value) * invX;
	const hkReal invY = 1.0f / m_scale(1);
	minPoint(1) = hkReal(m_axis[1].m_endPoints.m_data[node.min_y].m_value) * invY;
	const hkReal invZ = 1.0f / m_scale(2);
	minPoint(2) = hkReal(m_axis[2].m_endPoints.m_data[node.min_z].m_value) * invZ;
	minPoint(3) = 0.0f;
	const hkVector4 offset = m_offsetLow;
	minPoint.sub4(offset);
	hkVector4 maxPoint; maxPoint.set(hkReal(m_axis[0].m_endPoints.m_data[node.max_x].m_value) * invX, hkReal(m_axis[1].m_endPoints.m_data[node.max_y].m_value) * invY, hkReal(m_axis[2].m_endPoints.m_data[node.max_z].m_value) * invZ, 0.0f);
	maxPoint.sub4(offset);
	aabbOut.m_min = minPoint;
	aabbOut.m_max = maxPoint;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E3A90 XB1.2.1 0x827FCE08 PC1.2 0x0073BD30 PC1.1 0x007CBF10 PC1.0 0x007CBF00 XB1.0 ?.
void hk3AxisSweep::shiftAllObjects(const hkVector4& shift, hkVector4& effectiveShift, hkArray<hkBroadPhaseHandle*>& objects)
{
	hkVector4 floatShift;
	memcpy(&floatShift, &shift, sizeof(floatShift));
	int intShift[3];
	for (int j = 0; j < 3; j++)
	{
		const hkReal f = m_scale(j) * floatShift(j);
		intShift[j] = hkMath::hkToIntFast(f) & ~1;
		floatShift(j) = hkReal(intShift[j]) / m_scale(j);
	}
	effectiveShift = floatShift;

	for (int axisIndex = 0; axisIndex < 3; axisIndex++)
	{
		hkBpAxis& axis = m_axis[axisIndex];
		const int delta = intShift[axisIndex];
		for (int i = 1; i < axis.m_endPoints.getSize() - 1; i++)
		{
			hkBpEndPoint& ep = axis.m_endPoints[i];
			int value = ep.m_value;
			if (value <= 1 || value >= 0xfffc)
			{
				continue;
			}
			int newValue = delta + value;
			if (newValue < 0)
			{
				newValue = value & 1;
				objects.pushBack(m_nodes[ep.m_nodeIndex].m_handle);
			}
			else if (newValue >= 0xfffc)
			{
				newValue = (value & 1) | 0xfffc;
				objects.pushBack(m_nodes[ep.m_nodeIndex].m_handle);
			}
			ep.m_value = hkUint16(newValue);
		}
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E1160 XB1.2.1 0x827F9610 PC1.2 0x00739400 PC1.1 0x007C9560 PC1.0 0x007C9550 XB1.0 ?.
void hk3AxisSweep::shiftBroadPhase(const hkVector4& shift, hkVector4& effectiveShift, hkArray<hkBroadPhaseHandle*>& objects)
{
	hkVector4 negatedShift;
	negatedShift.setNeg4(shift);
	hkVector4 result;
	shiftAllObjects(negatedShift, result, objects);
	m_offsetLow.add4(result);
	hkVector4 extent;
	extent.set(1.0f / m_scale(0), 1.0f / m_scale(1), 1.0f / m_scale(2), 0.0f);
	m_offsetHigh.setAdd4(m_offsetLow, extent);
	effectiveShift.setNeg4(result);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E5020 XB1.2.1 0x827FE760 PC1.2 0x0073D2C0 PC1.1 0x007CD4A0 PC1.0 0x007CD490 XB1.0 ?.
hkBroadPhase* HK_CALL hk3AxisSweep16CreateBroadPhase(const hkVector4& worldMin, const hkVector4& worldMax, int numMarkers)
{
	return new hk3AxisSweep(worldMin, worldMax, numMarkers);
}

// Name src: OR PDB.
template <int AXIS, int USE_MARKERS> void HK_CALL _updateAxis(hk3AxisSweep* sweep, hk3AxisSweep::hkBpNode* nodes, hk3AxisSweep::hkBpNode& node, unsigned int nodeIndex, unsigned int newMin, unsigned int newMax, hkArray<hkBroadPhaseHandlePair>& newPairs, hkArray<hkBroadPhaseHandlePair>& deletedPairs);


// Name src: TDU PDB. Reorders the nodes (node 0, the.
// FUNCTION PC1.2.1 0x008E61E0 XB1.2.1 0x827FFC18 PC1.2 0x0073E480 PC1.1 0x007CE660 PC1.0 0x007CE650 XB1.0 ?.
// Reorders the nodes (node 0, the sentinel, stays first) by their x min end point and renumbers every node index:
// handles, markers and all end points.
void hk3AxisSweep::defragment()
{
	const int numNodes = m_nodes.getSize();
	hkBpNode* nodes = hkAllocateStack<hkBpNode>(numNodes);
	hk3AxisSweep::ValueIntPair* order = hkAllocateStack<hk3AxisSweep::ValueIntPair>(numNodes);
	int* remap = hkAllocateStack<int>(numNodes);

	{
		for (int i = 0; i < m_nodes.getSize(); i++)
		{
			nodes[i] = m_nodes[i];
			order[i].m_value = m_axis[0].m_endPoints[m_nodes[i].min_x].m_value;
			order[i].m_oldIndex = (hkUint16)i;
		}
	}
	hkAlgorithm::quickSort(order + 1, numNodes - 1);
	{
		for (int i = 0; i < m_nodes.getSize(); i++)
		{
			remap[order[i].m_oldIndex] = i;
			m_nodes[i] = nodes[order[i].m_oldIndex];
		}
	}
	{
		for (int i = 1; i < m_nodes.getSize(); i++)
		{
			hkBpNode& node = m_nodes[i];
			if (!node.isMarker())
			{
				m_nodes[i].m_handle->m_id = i;
			}
			else
			{
				node.getMarker(m_markers).m_nodeIndex = (hkUint16)i;
			}
		}
	}
	{
		for (int m = 0; m < m_numMarkers; m++)
		{
			hkBpMarker& marker = m_markers[m];
			for (int j = marker.m_overlappingObjects.getSize() - 1; j >= 0; j--)
			{
				marker.m_overlappingObjects[j] = (hkUint16)remap[marker.m_overlappingObjects[j]];
			}
		}
	}
	{
		for (int axis = 0; axis < 3; axis++)
		{
			hkArray<hkBpEndPoint>& endPoints = m_axis[axis].m_endPoints;
			hkBpEndPoint* ep = endPoints.begin();
			for (int j = 0; j < endPoints.getSize(); j++)
			{
				ep[j].m_nodeIndex = (hkUint16)remap[ep[j].m_nodeIndex];
			}
		}
	}

	hkDeallocateStack(remap);
	hkDeallocateStack(order);
	hkDeallocateStack(nodes);
}

// Byte offsets of min_x, max_x, min_y, max_y, min_z, max_z.
const int hk3AxisSweep::hkBpNode::s_memberOffsets[] =
{
	HK_OFFSET_OF(hkBpNode, min_x), HK_OFFSET_OF(hkBpNode, max_x),
	HK_OFFSET_OF(hkBpNode, min_y), HK_OFFSET_OF(hkBpNode, max_y),
	HK_OFFSET_OF(hkBpNode, min_z), HK_OFFSET_OF(hkBpNode, max_z)
};

// GLOBAL PC1.2.1 0x00B2FC70 XB1.2.1 ? PC1.2 0x00B25A80 PC1.1 0x00AE6C40 PC1.0 0x00AD1630 XB1.0 ?. Name src: OR PDB
HK_ALIGN16(hkReal hk3AxisSweep::MaxVal[4]) = { 65532.0f, 65532.0f, 65532.0f, 65532.0f };

/* AABB -> 16 bit sweep coordinates: offset, scale, clip to [0, 65532] and take the integer from the float bits */
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hk3AxisSweep::convertAabbToInt(const hkAabb& aabb, hkBpAabb& aabbOut) const
{
	HK_ALIGN16(static const hkReal hk3AxisSweepMinVal[4]) = { 0.0f, 0.0f, 0.0f, 0.0f };
	const hkVector4& clipMin = reinterpret_cast<const hkVector4&>(hk3AxisSweepMinVal);
	const hkVector4& clipMax = reinterpret_cast<const hkVector4&>(MaxVal);
	hkIntUnion64 aabbMin;
	hkIntUnion64 aabbMax;
	hkVector4Util::convertToUint16WithClip(aabb.m_min, m_offsetLow, m_scale, clipMin, clipMax, aabbMin);
	hkVector4Util::convertToUint16WithClip(aabb.m_max, m_offsetHigh, m_scale, clipMin, clipMax, aabbMax);
	aabbOut.m_min[0] = aabbMin.u16[0] & 0xfffe;
	aabbOut.m_min[1] = aabbMin.u16[1] & 0xfffe;
	aabbOut.m_min[2] = aabbMin.u16[2] & 0xfffe;
	aabbOut.m_max[0] = aabbMax.u16[0] | 1;
	aabbOut.m_max[1] = aabbMax.u16[1] | 1;
	aabbOut.m_max[2] = aabbMax.u16[2] | 1;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hk3AxisSweep::convertVectorToInt(const hkVector4& vec, hkUint32* intsOut) const
{
	HK_ALIGN16(static const hkReal hk3AxisSweepMinVal[4]) = { 0.0f, 0.0f, 0.0f, 0.0f };
	const hkVector4& clipMax = reinterpret_cast<const hkVector4&>(MaxVal);
	const hkVector4& clipMin = reinterpret_cast<const hkVector4&>(hk3AxisSweepMinVal);
	hkIntUnion64 out;
	hkVector4Util::convertToUint16WithClip(vec, m_offsetLow, m_scale, clipMin, clipMax, out);
	intsOut[0] = out.u16[0];
	intsOut[1] = out.u16[1];
	intsOut[2] = out.u16[2];
	intsOut[3] = out.u16[3];
}

/* After inserting the new node's six end points every other node's end point indices above them move up (MMX, four words at once). */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E0A30 XB1.2.1 0x827F9218 PC1.2 0x00738CD0 PC1.1 0x007C8E30 PC1.0 0x007C8E20 XB1.0 ?.
void hk3AxisSweep::updateNodesAfterInsert(hkBpNode* nodes, int numNodes, hkBpNode& node)
{
	HK_ALIGN16(hkUint16 _protectPointerMask[4]);
	hkBpNode miNode;
	hkBpNode maNode;
	miNode.max_x = miNode.min_x = hkUint16(node.min_x - 1);
	miNode.max_y = miNode.min_y = hkUint16(node.min_y - 1);
	miNode.max_z = miNode.min_z = hkUint16(node.min_z - 1);
	maNode.max_x = maNode.min_x = hkUint16(node.max_x - 2);
	maNode.max_y = maNode.min_y = hkUint16(node.max_y - 2);
	maNode.max_z = maNode.min_z = hkUint16(node.max_z - 2);
	hk3AxisSweep::hkBpNode* n = nodes;
	hk3AxisSweep::hkBpNode* end = nodes + numNodes;
	if (n < end)
	{
#if defined(XENON) || defined(VIBLIVION)  /* x64 port: no MMX; scalar path works on the x64 node layout */
		// No MMX on Xenon: each end point index moves up once per bound below it, one field at a time.
		for (; n < end; n++)
		{
			n->min_x = hkUint16(n->min_x + (hkUint32(miNode.min_x - n->min_x) >> 31) + (hkUint32(maNode.min_x - n->min_x) >> 31));
			n->max_x = hkUint16(n->max_x + (hkUint32(miNode.max_x - n->max_x) >> 31) + (hkUint32(maNode.max_x - n->max_x) >> 31));
			n->min_y = hkUint16(n->min_y + (hkUint32(miNode.min_y - n->min_y) >> 31) + (hkUint32(maNode.min_y - n->min_y) >> 31));
			n->max_y = hkUint16(n->max_y + (hkUint32(miNode.max_y - n->max_y) >> 31) + (hkUint32(maNode.max_y - n->max_y) >> 31));
			n->min_z = hkUint16(n->min_z + (hkUint32(miNode.min_z - n->min_z) >> 31) + (hkUint32(maNode.min_z - n->min_z) >> 31));
			n->max_z = hkUint16(n->max_z + (hkUint32(miNode.max_z - n->max_z) >> 31) + (hkUint32(maNode.max_z - n->max_z) >> 31));
		}
#else
		__m64 mMinYZ = *reinterpret_cast<__m64*>(&miNode.min_y);
		__m64 mMinX = *reinterpret_cast<__m64*>(&miNode.min_x);
		__m64 mMaxYZ = *reinterpret_cast<__m64*>(&maNode.min_y);
		__m64 mMaxX = *reinterpret_cast<__m64*>(&maNode.min_x);
		_protectPointerMask[0] = 0xffff;
		_protectPointerMask[1] = 0xffff;
		_protectPointerMask[2] = 0;
		_protectPointerMask[3] = 0;
		do
		{
			__m64* px = reinterpret_cast<__m64*>(&n->min_x);
			__m64* pyz = reinterpret_cast<__m64*>(&n->min_y);
			__m64 x = *px;
			__m64 dx = _mm_add_pi16(_mm_cmpgt_pi16(x, mMinX), _mm_cmpgt_pi16(x, mMaxX));
			dx = _mm_and_si64(*reinterpret_cast<__m64*>(_protectPointerMask), dx);
			__m64 yz = *pyz;
			*pyz = _mm_sub_pi16(yz, _mm_add_pi16(_mm_cmpgt_pi16(yz, mMinYZ), _mm_cmpgt_pi16(yz, mMaxYZ)));
			*px = _mm_sub_pi16(*px, dx);
			n++;
		}
		while (n < end);
#endif
	}
#if !defined(XENON) && !defined(VIBLIVION)
	_mm_empty();
#endif
}

// Name src: Stonewall PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hk3AxisSweep::querySingleAabbAddObject(hkBroadPhaseHandle* object, int nodeIndex, const hkUint32* bits, hkBpNode& node, hkArray<hkBroadPhaseHandlePair>& newPairsOut) const
{
	hkBroadPhaseHandlePair pair;
	pair.m_a = object;
	const hkUint32* w = bits;
	const hkBpNode* base = m_nodes.begin();
	const hkUint32* end = bits + (m_nodes.getSize() >> 5) + 1;
	for (; w < end; w++)
	{
		const hkBpNode* other = base;
		hkUint32 b = *w;
		while (b)
		{
			if (!(b & 0xff))
			{
				other += 8;
				b >>= 8;
				continue;
			}
			if ((b & 1) && !node.yzDisjoint(*other))
			{
				if (!other->isMarker())
				{
					pair.m_b = other->m_handle;
					newPairsOut.pushBack(pair);
				}
				else
				{
					other->getMarker(m_markers).m_overlappingObjects.pushBack(hkUint16(nodeIndex));
				}
			}
			other++;
			b >>= 1;
		}
		base += 32;
	}
}

/* inserts the node's end points on the three axes, then reports every node (or marker) whose x interval overlaps and whose y / z
   intervals overlap too */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E1660 XB1.2.1 0x827FA400 PC1.2 0x00739900 PC1.1 0x007C9AE0 PC1.0 0x007C9AD0 XB1.0 ?.
void hk3AxisSweep::addObject(hkBroadPhaseHandle* object, const hkAabb& aabb, hkArray<hkBroadPhaseHandlePair>& newPairsOut)
{
	struct { hkUint32 m_min[4]; hkUint32 m_max[4]; } aabbInt;
	hkIntUnion64 aabbMin;
	hkIntUnion64 aabbMax;
	{
		HK_ALIGN16(static const hkReal hk3AxisSweepMinVal[4]) = { 0.0f, 0.0f, 0.0f, 0.0f };
		hkVector4Util::convertToUint16WithClip(aabb.m_min, m_offsetLow, m_scale, reinterpret_cast<const hkVector4&>(hk3AxisSweepMinVal), reinterpret_cast<const hkVector4&>(MaxVal), aabbMin);
		hkVector4Util::convertToUint16WithClip(aabb.m_max, m_offsetHigh, m_scale, reinterpret_cast<const hkVector4&>(hk3AxisSweepMinVal), reinterpret_cast<const hkVector4&>(MaxVal), aabbMax);
	}
	aabbInt.m_min[0] = aabbMin.u16[0] & 0xfffe;
	aabbInt.m_min[1] = aabbMin.u16[1] & 0xfffe;
	aabbInt.m_min[2] = aabbMin.u16[2] & 0xfffe;
	aabbInt.m_max[0] = aabbMax.u16[0] | 1;
	aabbInt.m_max[1] = aabbMax.u16[1] | 1;
	aabbInt.m_max[2] = aabbMax.u16[2] | 1;

	const int nodeIndex = m_nodes.getSize();
	hkBpNode& node = m_nodes.expandOne();
	hkBpNode* nodes = m_nodes.begin();
	m_axis[0].insert(nodes, nodeIndex, hkUint16(aabbInt.m_min[0]), hkUint16(aabbInt.m_max[0]), node.min_x, node.max_x);
	m_axis[1].insert(nodes, nodeIndex, hkUint16(aabbInt.m_min[1]), hkUint16(aabbInt.m_max[1]), node.min_y, node.max_y);
	m_axis[2].insert(nodes, nodeIndex, hkUint16(aabbInt.m_min[2]), hkUint16(aabbInt.m_max[2]), node.min_z, node.max_z);
	updateNodesAfterInsert(nodes, nodeIndex, node);
	node.m_handle = object;
	object->m_id = nodeIndex;

	const int numNodes = m_nodes.getSize();
	hkUint32* bits = static_cast<hkUint32*>(hkThreadMemory::s_instance->allocateStack(((numNodes >> 5) + 8) * 4));
	setBitsBasedOnXInterval(numNodes, aabbInt.m_min[0], node, hkUint16(nodeIndex), bits);
	querySingleAabbAddObject(object, nodeIndex, bits, node, newPairsOut);
	hkThreadMemory::s_instance->deallocateStack(bits);
}

/* After removing a node's six end points every other node's end point indices above them move down (MMX, four words at once). */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E0B30 XB1.2.1 0x827F9418 PC1.2 0x00738DD0 PC1.1 0x007C8F30 PC1.0 0x007C8F20 XB1.0 ?.
void hk3AxisSweep::updateNodesAfterDelete(hkBpNode* nodes, int numNodes, hkBpNode& node)
{
	HK_ALIGN16(hkUint16 _protectPointerMask[4]);
	hkBpNode miNode;
	hkBpNode maNode;
	miNode.max_x = miNode.min_x = node.min_x;
	miNode.max_y = miNode.min_y = node.min_y;
	miNode.max_z = miNode.min_z = node.min_z;
	maNode.max_x = maNode.min_x = node.max_x;
	maNode.max_y = maNode.min_y = node.max_y;
	maNode.max_z = maNode.min_z = node.max_z;
	hk3AxisSweep::hkBpNode* n = nodes;
	hk3AxisSweep::hkBpNode* end = nodes + numNodes;
	miNode.m_handle = reinterpret_cast<hkBroadPhaseHandle*>(-1);
	maNode.m_handle = reinterpret_cast<hkBroadPhaseHandle*>(-1);
	if (n < end)
	{
#if defined(XENON) || defined(VIBLIVION)  /* x64 port: no MMX; scalar path works on the x64 node layout */
		// No MMX on Xenon: each end point index moves down once per bound below it, one field at a time.
		for (; n < end; n++)
		{
			n->min_x = hkUint16(n->min_x - (hkUint32(miNode.min_x - n->min_x) >> 31) - (hkUint32(maNode.min_x - n->min_x) >> 31));
			n->max_x = hkUint16(n->max_x - (hkUint32(miNode.max_x - n->max_x) >> 31) - (hkUint32(maNode.max_x - n->max_x) >> 31));
			n->min_y = hkUint16(n->min_y - (hkUint32(miNode.min_y - n->min_y) >> 31) - (hkUint32(maNode.min_y - n->min_y) >> 31));
			n->max_y = hkUint16(n->max_y - (hkUint32(miNode.max_y - n->max_y) >> 31) - (hkUint32(maNode.max_y - n->max_y) >> 31));
			n->min_z = hkUint16(n->min_z - (hkUint32(miNode.min_z - n->min_z) >> 31) - (hkUint32(maNode.min_z - n->min_z) >> 31));
			n->max_z = hkUint16(n->max_z - (hkUint32(miNode.max_z - n->max_z) >> 31) - (hkUint32(maNode.max_z - n->max_z) >> 31));
		}
#else
		__m64 mMinYZ = *reinterpret_cast<__m64*>(&miNode.min_y);
		__m64 mMinX = *reinterpret_cast<__m64*>(&miNode.min_x);
		__m64 mMaxYZ = *reinterpret_cast<__m64*>(&maNode.min_y);
		__m64 mMaxX = *reinterpret_cast<__m64*>(&maNode.min_x);
		_protectPointerMask[0] = 0xffff;
		_protectPointerMask[1] = 0xffff;
		_protectPointerMask[2] = 0;
		_protectPointerMask[3] = 0;
		do
		{
			__m64* px = reinterpret_cast<__m64*>(&n->min_x);
			__m64* pyz = reinterpret_cast<__m64*>(&n->min_y);
			__m64 x = *px;
			__m64 dx = _mm_add_pi16(_mm_cmpgt_pi16(x, mMinX), _mm_cmpgt_pi16(x, mMaxX));
			dx = _mm_and_si64(*reinterpret_cast<__m64*>(_protectPointerMask), dx);
			__m64 yz = *pyz;
			*pyz = _mm_add_pi16(yz, _mm_add_pi16(_mm_cmpgt_pi16(yz, mMinYZ), _mm_cmpgt_pi16(yz, mMaxYZ)));
			*px = _mm_add_pi16(*px, dx);
			n++;
		}
		while (n < end);
#endif
	}
#if !defined(XENON) && !defined(VIBLIVION)
	_mm_empty();
#endif
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hk3AxisSweep::querySingleAabbRemoveObject(hkBroadPhaseHandle* object, int nodeIndex, const hkUint32* bits, hkBpNode& node, hkArray<hkBroadPhaseHandlePair>& delPairsOut) const
{
	hkBroadPhaseHandlePair pair;
	pair.m_a = object;
	const hkUint32* w = bits;
	const hkBpNode* base = &m_nodes[0];
	const hkUint32* last = bits + (m_nodes.getSize() >> 5) + 1;
	while (w < last)
	{
		const hkBpNode* other = base;
		hkUint32 b = *w;
		while (b)
		{
			if (!(b & 0xff))
			{
				other += 8;
				b >>= 8;
				continue;
			}
			if ((b & 1) && !(*other).yzDisjoint(node))
			{
				if (!other->isMarker())
				{
					pair.m_b = other->m_handle;
					delPairsOut.pushBack(pair);
				}
				else
				{
					hkBpMarker& m = other->getMarker(m_markers);
					m.m_overlappingObjects.removeAt(m.m_overlappingObjects.indexOf(hkUint16(nodeIndex)));
				}
			}
			other++;
			b >>= 1;
		}
		base += 32;
		w++;
	}
}

/* reports the pairs the node leaves, takes its end points out of the axes and moves the last node into its slot */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E19C0 XB1.2.1 0x827FA778 PC1.2 0x00739C60 PC1.1 0x007C9E40 PC1.0 0x007C9E30 XB1.0 ?.
void hk3AxisSweep::removeObject(hkBroadPhaseHandle* object, hkArray<hkBroadPhaseHandlePair>& delPairsOut)
{
	const unsigned int numNodes = m_nodes.getSize();
	const unsigned int nodeIndex = object->m_id;
	hkBpNode& node = m_nodes[nodeIndex];
	{
		hkLocalBuffer<hkUint32> bitStorage((numNodes >> 5) + 8);
		hkUint32* bits = bitStorage.begin();
		setBitsBasedOnXInterval(numNodes, m_axis[0].m_endPoints[node.min_x].m_value, node, hkUint16(nodeIndex), bits);
		querySingleAabbRemoveObject(object, nodeIndex, bits, node, delPairsOut);
		
	}

	hkBpNode* nodes = m_nodes.begin();
	m_axis[0].remove(node.min_x, node.max_x);
	m_axis[1].remove(node.min_y, node.max_y);
	m_axis[2].remove(node.min_z, node.max_z);
	updateNodesAfterDelete(nodes, numNodes, node);

	if (nodeIndex < numNodes - 1)
	{
		node = m_nodes[numNodes - 1];
		m_axis[0].m_endPoints[node.min_x].m_nodeIndex = hkUint16(nodeIndex);
		m_axis[0].m_endPoints[node.max_x].m_nodeIndex = hkUint16(nodeIndex);
		if (!node.isMarker())
		{
			m_axis[1].m_endPoints[node.min_y].m_nodeIndex = hkUint16(nodeIndex);
			m_axis[1].m_endPoints[node.max_y].m_nodeIndex = hkUint16(nodeIndex);
			m_axis[2].m_endPoints[node.min_z].m_nodeIndex = hkUint16(nodeIndex);
			m_axis[2].m_endPoints[node.max_z].m_nodeIndex = hkUint16(nodeIndex);
			node.m_handle->m_id = nodeIndex;
		}
		else
		{
			node.getMarker(m_markers).m_nodeIndex = hkUint16(nodeIndex);
		}
		if (m_numMarkers && !node.isMarker())
		{
			const hkBpEndPoint* zPoints = m_axis[0].m_endPoints.begin();
			int first = zPoints[node.min_x].m_value >> hkUint16(16 - m_ld2NumMarkers);
			if (first > 0 && m_nodes[m_markers[first - 1].m_nodeIndex].max_x > node.min_x)
			{
				first--;
			}
			const int last = (zPoints[node.max_x].m_value >> hkUint16(16 - m_ld2NumMarkers)) - 1;
			for (int i = first; i <= last; i++)
			{
				hkBpMarker& m = m_markers[i];
				m.m_overlappingObjects[m.m_overlappingObjects.indexOf(hkUint16(numNodes - 1))] = hkUint16(nodeIndex);
			}
		}
	}
	m_nodes.setSize(numNodes - 1);
}

/* reports one overlap found by the batch sweep: a plain pair (first node first), or the other object's index added to / removed from
   a marker's overlap list */
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hk3AxisSweep::addNodePair(const hkBpNode* other, const hkBpNode* node, hkArray<hkBroadPhaseHandlePair>& pairsOut, hkBool addMode) const
{
	if (other->yzDisjoint(*node))
	{
		return;
	}
	if (!node->isMarker())
	{
		if (!other->isMarker())
		{
			hkBroadPhaseHandlePair& pair = pairsOut.expandOne();
			pair.m_a = other->m_handle;
			pair.m_b = node->m_handle;
			return;
		}
		hkAlgorithm::swap(node, other);
	}
	const hkUint16 objectIndex = hkUint16(other - m_nodes.begin());
	hkBpMarker& marker = node->getMarker(m_markers);
	if (addMode)
	{
		marker.m_overlappingObjects.pushBack(objectIndex);
	}
	else
	{
		marker.m_overlappingObjects.removeAt(marker.m_overlappingObjects.indexOf(objectIndex));
	}
}

/* One sweep over the x end points: every node flagged in bitField is tested against all nodes open at its min point (flagged nodes
   only against unflagged ones once), so a batch add or remove reports each changed pair once. */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E4BC0 XB1.2.1 0x827FE208 PC1.2 0x0073CE60 PC1.1 0x007CD040 PC1.0 0x007CD030 XB1.0 ?.
void hk3AxisSweep::queryBatchAabbSub(hkUint32* bitField, hkArray<hkBroadPhaseHandlePair>& pairsOut, hkBool addMode) const
{
	hkInplaceArray<hkUint16, 256> openQueryNodes;
	hkInplaceArray<hkUint16, 256> openOtherNodes;
	const hkBpEndPoint* end = m_axis[0].m_endPoints.begin() + m_axis[0].m_endPoints.getSize() - 1;
	const hkBpEndPoint* ep = m_axis[0].m_endPoints.begin() + 1;
	for (; ep < end; ep++)
	{
		const int nodeIndex = ep->m_nodeIndex;
		const hkUint32 marked = (1 << (nodeIndex & 31)) & bitField[nodeIndex >> 5];
		if (ep->m_value & 1)
		{
			hkArray<hkUint16>& list = marked ? (hkArray<hkUint16>&)openQueryNodes : (hkArray<hkUint16>&)openOtherNodes;
			list.removeAt(list.indexOf(nodeIndex));
		}
		else
		{
			const hkBpNode* node = &m_nodes[nodeIndex];
			for (int i = 0; i < openQueryNodes.getSize(); i++)
			{
				const hkBpNode* other = &m_nodes[openQueryNodes[i]];
				addNodePair(other, node, pairsOut, addMode);
			}
			if (marked)
			{
				for (int i = 0; i < openOtherNodes.getSize(); i++)
				{
					const hkBpNode* other = &m_nodes[openOtherNodes[i]];
					addNodePair(other, node, pairsOut, addMode);
				}
				openQueryNodes.pushBack(nodeIndex);
			}
			else
			{
				openOtherNodes.pushBack(nodeIndex);
			}
		}
	}
}

/* reports the removed pairs in one batch sweep, compacts the node array (the removed nodes are tagged through their handle) and
   remaps the axes and marker overlap lists through the new node indices */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E5630 XB1.2.1 0x827FEDF0 PC1.2 0x0073D8D0 PC1.1 0x007CDAB0 PC1.0 0x007CDAA0 XB1.0 ?.
void hk3AxisSweep::removeObjectBatch(hkArray<hkBroadPhaseHandle*>& removeObjectList, hkArray<hkBroadPhaseHandlePair>& delPairsOut)
{
	const int numRemove = removeObjectList.getSize();
	int numNodes = m_nodes.getSize();
	{
		const int numBytes = numNodes >> 3;
		hkUint32* bits = static_cast<hkUint32*>(hkThreadMemory::s_instance->allocateStack(((numNodes >> 5) + 8) * 4));
		{
			hkVector4 zero; zero.setZero4();
			hkVector4* v = reinterpret_cast<hkVector4*>(bits);
			for (int i = numBytes >> 4; i >= 0; i--) { hkVector4* w = v; v++; *w = zero; }
		}
		for (int i = 0; i < numRemove; i++)
		{
			{
			    int w = int(removeObjectList[i]->m_id) >> 5; hkUint32 m = 1 << (removeObjectList[i]->m_id & 31); bits[w] ^= m; 
			}
		}
		queryBatchAabbSub(bits, delPairsOut, false);
		hkThreadMemory::s_instance->deallocateStack(bits);
	}

	int tag = 0;
	for (int i = 0; i < numRemove; i++)
	{
		m_nodes[removeObjectList[i]->m_id].m_handle = reinterpret_cast<hkBroadPhaseHandle*>(&tag);
		removeObjectList[i]->m_id = 0;
	}

	hkFixedArray<int> newIndices;
	newIndices.m_data = static_cast<int*>(hkThreadMemory::s_instance->allocateStack(numNodes * 4));
	int last = numNodes - 1;
	int i = 0;
	while (i <= last)
	{
		if (m_nodes[last].m_handle == reinterpret_cast<hkBroadPhaseHandle*>(&tag))
		{
			newIndices[last] = -1;
			last--;
			continue;
		}
		hkBpNode& node = m_nodes[i];
		if (node.m_handle == reinterpret_cast<hkBroadPhaseHandle*>(&tag))
		{
			node = m_nodes[last];
			newIndices[last] = i;
			newIndices[i] = -1;
			if (!node.isMarker())
			{
				node.m_handle->m_id = i;
			}
			else
			{
				node.getMarker(m_markers).m_nodeIndex = hkUint16(i);
			}
			last--;
		}
		else
		{
			newIndices[i] = i;
		}
		i++;
	}
	m_nodes.setSize(last + 1);
	m_axis[0].removeBatch(m_nodes.begin(), 0, newIndices);
	m_axis[1].removeBatch(m_nodes.begin(), 1, newIndices);
	m_axis[2].removeBatch(m_nodes.begin(), 2, newIndices);

	if (m_numMarkers)
	{
		const int delta = numRemove * 2;
		for (int m = 0; m < m_numMarkers; m++)
		{
			hkBpMarker& marker = m_markers[m];
			hkBpNode& markerNode = m_nodes[marker.m_nodeIndex];
			markerNode.max_y = hkUint16(markerNode.max_y - delta);
			markerNode.max_z = hkUint16(markerNode.max_z - delta);
			for (int k = 0; k < marker.m_overlappingObjects.getSize(); k++)
			{
				marker.m_overlappingObjects[k] = hkUint16(newIndices[marker.m_overlappingObjects[k]]);
			}
		}
	}
	hkThreadMemory::s_instance->deallocateStack(newIndices.m_data);
}

/* merges the sorted new end points (appended after the old ones) into the axis, keeping the node end point indices in step */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E0C90 XB1.2.1 0x827F96D8 PC1.2 0x00738F30 PC1.1 0x007C9090 PC1.0 0x007C9080 XB1.0 ?.
void hk3AxisSweep::hkBpAxis::mergeBatch(hkBpNode* nodes, int numOld, int numNew, int axisIndex, hkBpEndPoint* temp)
{
	for (int i = 0; i < numOld; i++)
	{
		temp[i] = m_endPoints[i];
	}
	const hkBpEndPoint* src = temp + 1;
	const hkBpEndPoint* newP = m_endPoints.begin() + numOld;
	hkBpEndPoint* dst = m_endPoints.begin() + 1;
	const hkBpEndPoint* srcEnd = temp + numOld - 1;
	const hkBpEndPoint* newEnd = m_endPoints.begin() + numOld + numNew;
	while (src->m_value < newP->m_value)
	{
		src++;
		dst++;
	}
	if (src < srcEnd && newP < newEnd)
	{
		for (;;)
		{
			if (src->m_value < newP->m_value)
			{
				*dst = *src++;
				*hkAddByteOffset(reinterpret_cast<hkUint16*>(&nodes[dst->m_nodeIndex]), hk3AxisSweep::hkBpNode::s_memberOffsets[axisIndex * 2 + (dst->m_value & 1)]) = hkUint16((int(dst - m_endPoints.begin())));
				dst++;
				if (src >= srcEnd) break;
			}
			else
			{
				*dst = *newP;
				*hkAddByteOffset(reinterpret_cast<hkUint16*>(&nodes[dst->m_nodeIndex]), hk3AxisSweep::hkBpNode::s_memberOffsets[axisIndex * 2 + (dst->m_value & 1)]) = hkUint16((int(dst - m_endPoints.begin())));
				newP++;
				dst++;
				if (newP >= newEnd) break;
			}
		}
	}
	for (; newP < newEnd; newP++)
	{
		*dst = *newP;
		*hkAddByteOffset(reinterpret_cast<hkUint16*>(&nodes[dst->m_nodeIndex]), hk3AxisSweep::hkBpNode::s_memberOffsets[axisIndex * 2 + (dst->m_value & 1)]) = hkUint16((int(dst - m_endPoints.begin())));
		dst++;
	}
	for (; src <= srcEnd; src++)
	{
		*dst = *src;
		*hkAddByteOffset(reinterpret_cast<hkUint16*>(&nodes[dst->m_nodeIndex]), hk3AxisSweep::hkBpNode::s_memberOffsets[axisIndex * 2 + (dst->m_value & 1)]) = hkUint16((int(dst - m_endPoints.begin())));
		dst++;
	}
}

/* appends the new nodes and their end points, sorts and merges the end points per axis, then reports the new pairs in one sweep */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E5130 XB1.2.1 0x827FE8A0 PC1.2 0x0073D3D0 PC1.1 0x007CD5B0 PC1.0 0x007CD5A0 XB1.0 ?.
void hk3AxisSweep::addObjectBatch(hkArray<hkBroadPhaseHandle*>& addObjectList, hkArray<hkAabb>& addAabbList, hkArray<hkBroadPhaseHandlePair>& newPairs)
{
	if (addAabbList.getSize() < 1)
	{
		return;
	}
	const int oldNumNodes = m_nodes.getSize();
	const int numNew = addObjectList.getSize();
	m_nodes.expandBy(numNew);
	int oldNumEndPoints[3];
	oldNumEndPoints[0] = m_axis[0].m_endPoints.getSize();
	oldNumEndPoints[1] = m_axis[1].m_endPoints.getSize();
	oldNumEndPoints[2] = m_axis[2].m_endPoints.getSize();
	hkBpEndPoint* newEndPoints[3];
	newEndPoints[0] = m_axis[0].m_endPoints.expandBy(numNew * 2);
	newEndPoints[1] = m_axis[1].m_endPoints.expandBy(numNew * 2);
	newEndPoints[2] = m_axis[2].m_endPoints.expandBy(numNew * 2);
	for (int i = 0; i < numNew; i++)
	{
		const hkAabb& aabb = addAabbList[i];
		hkBpAabb aabbInt;
		convertAabbToInt(aabb, aabbInt);
		const int nodeIndex = oldNumNodes + i;
		hkBroadPhaseHandle* handle = addObjectList[i];
		m_nodes[nodeIndex].m_handle = handle;
		handle->m_id = nodeIndex;
		for (int a = 0; a < 3; a++)
		{
			newEndPoints[a][i * 2].m_value = hkUint16(aabbInt.m_min[a]);
			newEndPoints[a][i * 2].m_nodeIndex = hkUint16(nodeIndex);
			newEndPoints[a][i * 2 + 1].m_value = hkUint16(aabbInt.m_max[a]);
			newEndPoints[a][i * 2 + 1].m_nodeIndex = hkUint16(nodeIndex);
		}
	}
	hkBpNode* nodes = m_nodes.begin();
	const int numNewEndPoints = numNew * 2;
	for (int a = 0; a < 3; a++)
	{
		hkAlgorithm::quickSort(newEndPoints[a], numNewEndPoints, hkAlgorithm::less<hkBpEndPoint>());
	}
	{
		hkBpEndPoint* temp = static_cast<hkBpEndPoint*>(hkThreadMemory::s_instance->allocateStack(oldNumEndPoints[0] * sizeof(hkBpEndPoint)));
		for (int a = 0; a < 3; a++)
		{
			m_axis[a].mergeBatch(nodes, oldNumEndPoints[a], numNewEndPoints, a, temp);
		}
		hkThreadMemory::s_instance->deallocateStack(temp);
	}
	if (m_numMarkers)
	{
		for (int m = 0; m < m_numMarkers; m++)
		{
			hkBpNode& markerNode = m_nodes[m_markers[m].m_nodeIndex];
			markerNode.max_y = hkUint16(markerNode.max_y + numNewEndPoints);
			markerNode.max_z = hkUint16(markerNode.max_z + numNewEndPoints);
		}
	}
	{
		const int numNodes = m_nodes.getSize();
		const int numBytes = numNodes >> 3;
		hkUint32* bits = static_cast<hkUint32*>(hkThreadMemory::s_instance->allocateStack(((numNodes >> 5) + 8) * 4));
		{
			hkVector4 zero; zero.setZero4();
			hkVector4* v = reinterpret_cast<hkVector4*>(bits);
			for (int i = numBytes >> 4; i >= 0; i--) { *(v++) = zero; }
		}
		for (int i = 0; i < numNew; i++)
		{
			{
			    int w = (oldNumNodes + i) >> 5; hkUint32 m = 1 << ((oldNumNodes + i) & 31); bits[w] ^= m; 
			}
		}
		queryBatchAabbSub(bits, newPairs, true);
		hkThreadMemory::s_instance->deallocateStack(bits);
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <int AXIS, int USE_MARKERS>
void HK_CALL _updateAxis(hk3AxisSweep* sweep, hk3AxisSweep::hkBpNode* nodes, hk3AxisSweep::hkBpNode& node, unsigned int nodeIndex, unsigned int newMin, unsigned int newMax, hkArray<hkBroadPhaseHandlePair>& newPairs, hkArray<hkBroadPhaseHandlePair>& deletedPairs)
{
	typedef hk3AxisSweep::hkBpEndPoint hkBpEndPoint;
	typedef hk3AxisSweep::hkBpNode hkBpNode;
	enum { DISJOINT_MASK = AXIS == 0 ? 0x80008000u : 0x8000u };

	/* min moves down: passing the max point of another node starts an overlap */
	{
		unsigned int index = node.getMin(AXIS);
		hkBpEndPoint* e = sweep->m_axis[AXIS].m_endPoints.m_data + index;
		unsigned int value;
		while (newMin < (value = e[-1].m_value))
		{
			const unsigned int otherIndex = e[-1].m_nodeIndex;
			hkBpNode& other = nodes[otherIndex];
			e[0].m_value = hkUint16(value);
			e[0].m_nodeIndex = hkUint16(otherIndex);
			if (value & 1)
			{
				const hkUint32 overlapBits = AXIS == 0 ? node.getYZOverlapBits(other) :
						AXIS == 1 ? node.getXZOverlapBits(other) : node.getXYOverlapBits(other);
				other.getMax(AXIS) = hkUint16(index);
				if (!(overlapBits & DISJOINT_MASK))
				{
					if (USE_MARKERS)
						hk3AxisSweep::beginOverlapCheckMarker(sweep->m_markers, node, nodeIndex, other, newPairs);
					else
						hk3AxisSweep::beginOverlap(node, other, newPairs);
				}
			}
			else
			{
				other.getMin(AXIS) = hkUint16(index);
			}
			index--;
			e--;
			e[0].m_nodeIndex = nodeIndex;
		}
		node.getMin(AXIS) = hkUint16(index);
		e[0].m_value = hkUint16(newMin);
	}

	/* max moves up: passing the min point of another node starts an overlap */
	{
		hkBpEndPoint* e = sweep->m_axis[AXIS].m_endPoints.m_data + node.getMax(AXIS);
		short moved = 0;
		unsigned int value;
		while (newMax > (value = e[1].m_value))
		{
			e++;
			moved++;
			const unsigned int otherIndex = e[0].m_nodeIndex;
			hkBpNode& other = nodes[otherIndex];
			e[-1] = e[0];
			e[0].m_nodeIndex = nodeIndex;
			if (!(value & 1))
			{
				const hkUint32 overlapBits = AXIS == 0 ? node.getYZOverlapBits(other) :
						AXIS == 1 ? node.getXZOverlapBits(other) : node.getXYOverlapBits(other);
				other.getMin(AXIS)--;
				if (!(overlapBits & DISJOINT_MASK))
				{
					if (USE_MARKERS)
						hk3AxisSweep::beginOverlapCheckMarker(sweep->m_markers, node, nodeIndex, other, newPairs);
					else
						hk3AxisSweep::beginOverlap(node, other, newPairs);
				}
			}
			else
			{
				other.getMax(AXIS)--;
			}
		}
		node.getMax(AXIS) += moved;
	}

	/* max moves down: passing the min point of another node ends an overlap */
	{
		hkBpEndPoint* e = sweep->m_axis[AXIS].m_endPoints.m_data + node.getMax(AXIS);
		short moved = 0;
		unsigned int value = e[-1].m_value;
		while (newMax < value)
		{
			e--;
			moved--;
			hkBpNode& other = nodes[e[0].m_nodeIndex];
			e[1] = e[0];
			e[0].m_nodeIndex = nodeIndex;
			if (!(value & 1))
			{
				const hkUint32 overlapBits = AXIS == 0 ? node.getYZOverlapBits(other) :
						AXIS == 1 ? node.getXZOverlapBits(other) : node.getXYOverlapBits(other);
				other.getMin(AXIS)++;
				if (!(overlapBits & DISJOINT_MASK))
				{
					if (USE_MARKERS)
						hk3AxisSweep::endOverlapCheckMarker(sweep->m_markers, node, nodeIndex, other, deletedPairs);
					else
						hk3AxisSweep::endOverlap(node, other, deletedPairs);
				}
			}
			else
			{
				other.getMax(AXIS)++;
			}
			value = e[-1].m_value;
		}
		node.getMax(AXIS) += moved;
		e[0].m_value = hkUint16(newMax);
	}

	/* min moves up: passing the max point of another node ends an overlap */
	{
		hkBpEndPoint* e = sweep->m_axis[AXIS].m_endPoints.m_data + node.getMin(AXIS);
		unsigned int value = e[1].m_value;
		short moved = 0;
		while (newMin > value)
		{
			e++;
			hkBpNode& other = nodes[e[0].m_nodeIndex];
			moved++;
			e[-1] = e[0];
			e[0].m_nodeIndex = nodeIndex;
			if (value & 1)
			{
				const hkUint32 overlapBits = AXIS == 0 ? node.getYZOverlapBits(other) :
						AXIS == 1 ? node.getXZOverlapBits(other) : node.getXYOverlapBits(other);
				other.getMax(AXIS)--;
				if (!(overlapBits & DISJOINT_MASK))
				{
					if (USE_MARKERS)
						hk3AxisSweep::endOverlapCheckMarker(sweep->m_markers, node, nodeIndex, other, deletedPairs);
					else
						hk3AxisSweep::endOverlap(node, other, deletedPairs);
				}
			}
			else
			{
				other.getMin(AXIS)--;
			}
			value = e[1].m_value;
		}
		node.getMin(AXIS) += moved;
		e[0].m_value = hkUint16(newMin);
	}
}


// Name src: EXE.
// FUNCTION PC1.2.1 0x008E3C30 XB1.2.1 0x827FCFA0 PC1.2 0x0073BED0 PC1.1 0x007CC0B0 PC1.0 0x007CC0A0 XB1.0 ?.
template void HK_CALL _updateAxis<0, 1>(hk3AxisSweep* sweep, hk3AxisSweep::hkBpNode* nodes, hk3AxisSweep::hkBpNode& node, unsigned int nodeIndex, unsigned int newMin, unsigned int newMax, hkArray<hkBroadPhaseHandlePair>& newPairs, hkArray<hkBroadPhaseHandlePair>& deletedPairs);


// Name src: EXE.
// FUNCTION PC1.2.1 0x008E3E90 XB1.2.1 0x827FD308 PC1.2 0x0073C130 PC1.1 0x007CC310 PC1.0 0x007CC300 XB1.0 ?.
template void HK_CALL _updateAxis<1, 0>(hk3AxisSweep* sweep, hk3AxisSweep::hkBpNode* nodes, hk3AxisSweep::hkBpNode& node, unsigned int nodeIndex, unsigned int newMin, unsigned int newMax, hkArray<hkBroadPhaseHandlePair>& newPairs, hkArray<hkBroadPhaseHandlePair>& deletedPairs);

// Name src: EXE.
// FUNCTION PC1.2.1 0x008E4210 XB1.2.1 0x827FD6C0 PC1.2 0x0073C4B0 PC1.1 0x007CC690 PC1.0 0x007CC680 XB1.0 ?.
template void HK_CALL _updateAxis<2, 0>(hk3AxisSweep* sweep, hk3AxisSweep::hkBpNode* nodes, hk3AxisSweep::hkBpNode& node, unsigned int nodeIndex, unsigned int newMin, unsigned int newMax, hkArray<hkBroadPhaseHandlePair>& newPairs, hkArray<hkBroadPhaseHandlePair>& deletedPairs);

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x008E4590 XB1.2.1 0x827FDA78 PC1.2 0x0073C830 PC1.1 0x007CCA10 PC1.0 0x007CCA00 XB1.0 ?.
void hk3AxisSweep::updateAabbs(hkBroadPhaseHandle** objects, const hkAabb* aabbs, int numObjects, hkArray<hkBroadPhaseHandlePair>& addedPairsOut, hkArray<hkBroadPhaseHandlePair>& removedPairsOut)
{
	// Name src: TH1 PDB.
	hkBroadPhaseHandle** oEnd = objects + numObjects;
	for (hkBroadPhaseHandle** o = objects; o < oEnd; aabbs++, o++)
	{
		struct { hkUint32 m_min[4]; hkUint32 m_max[4]; } aabbInt;
		// The 16-bit corners go to two 8-byte unions.
		hkIntUnion64 aabbMin;
		hkIntUnion64 aabbMax;
		{
			HK_ALIGN16(static const hkReal hk3AxisSweepMinVal[4]) = { 0.0f, 0.0f, 0.0f, 0.0f };
			hkVector4Util::convertToUint16WithClip(aabbs->m_min, m_offsetLow, m_scale, reinterpret_cast<const hkVector4&>(hk3AxisSweepMinVal), reinterpret_cast<const hkVector4&>(MaxVal), aabbMin);
			hkVector4Util::convertToUint16WithClip(aabbs->m_max, m_offsetHigh, m_scale, reinterpret_cast<const hkVector4&>(hk3AxisSweepMinVal), reinterpret_cast<const hkVector4&>(MaxVal), aabbMax);
		}
		aabbInt.m_min[0] = aabbMin.u16[0] & 0xfffe;
		aabbInt.m_min[1] = aabbMin.u16[1] & 0xfffe;
		aabbInt.m_min[2] = aabbMin.u16[2] & 0xfffe;
		aabbInt.m_max[0] = aabbMax.u16[0] | 1;
		aabbInt.m_max[1] = aabbMax.u16[1] | 1;
		aabbInt.m_max[2] = aabbMax.u16[2] | 1;
		hkBpNode* nodes = m_nodes.begin();
		const unsigned int nodeIndex = (*o)->m_id;
		hkBpNode& node = nodes[nodeIndex];
		_updateAxis<0, 1>(this, nodes, node, nodeIndex, aabbInt.m_min[0], aabbInt.m_max[0], addedPairsOut, removedPairsOut);
		_updateAxis<1, 0>(this, nodes, node, nodeIndex, aabbInt.m_min[1], aabbInt.m_max[1], addedPairsOut, removedPairsOut);
		_updateAxis<2, 0>(this, nodes, node, nodeIndex, aabbInt.m_min[2], aabbInt.m_max[2], addedPairsOut, removedPairsOut);
	}
}

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void memclear16(void* dest, int numBytes)
{
	hkVector4 val;
	val.setZero4();
	hkVector4* p = static_cast<hkVector4*>(dest);
	for (int i = numBytes >> 4; i >= 0; --i)
	{
		*p++ = val;
	}
}

/* x axis into a bit field (starting from the closest marker), y / z end point indices by binary search, then a nibble-wise scan */
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hk3AxisSweep::querySingleAabbSub(hkBroadPhaseHandle* object, const hkUint32* bits, hkBpNode& query, hkBpQuerySingleType type, hkArray<hkBroadPhaseHandlePair>* pairsOut, hkArray<const hkBpNode*>* nodesOut) const
{
	const hkBpNode* base = &m_nodes[0];
	const hkUint32* w = bits;
	const hkUint32* wEnd = w + (m_nodes.getSize() >> 5) + 1;
	hkBroadPhaseHandlePair pair;
	pair.m_a = object;
	for (; w < wEnd; w++)
	{
		const hkBpNode* n = base;
		for (hkUint32 b = *w; b; b >>= 4)
		{
			if (b & 0xf)
			{
				if ((b & 1) && !n[0].yzDisjoint(query) && !n[0].isMarker())
				{
					if (type == HK_BP_REPORT_HANDLES)
					{
						pair.m_b = n[0].m_handle;
						pairsOut->pushBack(pair);
					}
					else
					{
						nodesOut->pushBackUnchecked(&n[0]);
					}
				}
				if ((b & 2) && !n[1].yzDisjoint(query) && !n[1].isMarker())
				{
					if (type == HK_BP_REPORT_HANDLES)
					{
						pair.m_b = n[1].m_handle;
						pairsOut->pushBack(pair);
					}
					else
					{
						nodesOut->pushBackUnchecked(&n[1]);
					}
				}
				if ((b & 4) && !n[2].yzDisjoint(query) && !n[2].isMarker())
				{
					if (type == HK_BP_REPORT_HANDLES)
					{
						pair.m_b = n[2].m_handle;
						pairsOut->pushBack(pair);
					}
					else
					{
						nodesOut->pushBackUnchecked(&n[2]);
					}
				}
				if ((b & 8) && !n[3].yzDisjoint(query) && !n[3].isMarker())
				{
					if (type == HK_BP_REPORT_HANDLES)
					{
						pair.m_b = n[3].m_handle;
						pairsOut->pushBack(pair);
					}
					else
					{
						nodesOut->pushBackUnchecked(&n[3]);
					}
				}
			}
			n += 4;
		}
		base += 32;
	}
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static HK_FORCE_INLINE void staticFlipBit(hkUint32* bits, int index)
{
	const int word = index >> 5;
	const hkUint32 mask = 1u << (index & 31);
	bits[word] ^= mask;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static HK_FORCE_INLINE void staticClearBit(hkUint32* bits, int index)
{
	const int word = index >> 5;
	const hkUint32 mask = 1u << (index & 31);
	bits[word] &= ~mask;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hk3AxisSweep::_querySingleAabb(const hkAabb& aabb, hkBpQuerySingleType type, hkArray<hkBroadPhaseHandlePair>* pairsOut, hkArray<const hkBpNode*>* nodesOut) const
{
	HK_TIMER_BEGIN_LIST("querySingleAabb", "marker");
	const int numNodes = m_nodes.getSize();
	hkUint32* bits = static_cast<hkUint32*>(hkThreadMemory::s_instance->allocateStack(((numNodes >> 5) + 8) * 4));
	memclear16(bits, numNodes >> 3);
	hkBpAabb aabbInt;
	convertAabbToInt(aabb, aabbInt);

	const hkBpEndPoint* e = m_axis[0].m_endPoints.begin() + 1;
	if (m_numMarkers)
	{
		const int m = int(aabbInt.m_min[0]) >> (16 - m_ld2NumMarkers);
		if (m > 0)
		{
			const hkBpMarker& marker = m_markers[m - 1];
			staticFlipBit(bits, marker.m_nodeIndex);
			const hkUint16* o = marker.m_overlappingObjects.begin();
			for (int j = marker.m_overlappingObjects.getSize() - 1; j >= 0; j--)
			{
				staticFlipBit(bits, *o);
				o++;
			}
			const hkBpNode& markerNode = m_nodes[marker.m_nodeIndex];
			const hkBpEndPoint* s = m_axis[0].m_endPoints.begin() + markerNode.min_x + 1;
			const hkBpEndPoint* end = m_axis[0].m_endPoints.begin() + markerNode.max_x;
			for (; s < end; s++)
			{
				if (!(s->m_value & 1))
				{
					staticClearBit(bits, s->m_nodeIndex);
				}
			}
			e = m_axis[0].m_endPoints.begin() + markerNode.min_x + 1;
		}
	}
	while (e->m_value < aabbInt.m_min[0])
	{
		staticFlipBit(bits, e->m_nodeIndex);
		e++;
	}
	while (e->m_value < aabbInt.m_max[0])
	{
		if (!(e->m_value & 1))
		{
			staticFlipBit(bits, e->m_nodeIndex);
		}
		e++;
	}

	HK_TIMER_SPLIT_LIST("yz-Axis");
	hkBpNode query;
	{
		const hkBpAxis& yAxis = m_axis[1];
		const hkBpEndPoint* b1 = &yAxis.m_endPoints[0];
		const hkBpEndPoint* e1 = yAxis.m_endPoints.end() - 2;
		const hkBpEndPoint* minY = yAxis.find(b1 + 1, e1, hkUint16(aabbInt.m_min[1]));
		query.min_y = hkUint16(minY - b1);
		const hkBpEndPoint* maxY = yAxis.find(b1 + 1, e1, hkUint16(aabbInt.m_max[1]));
		query.max_y = hkUint16(maxY - 1 - b1);
		const hkBpAxis& zAxis = m_axis[2];
		const hkBpEndPoint* b2 = &zAxis.m_endPoints[0];
		const hkBpEndPoint* e2 = zAxis.m_endPoints.end() - 2;
		const hkBpEndPoint* minZ = zAxis.find(b2 + 1, e2, hkUint16(aabbInt.m_min[2]));
		query.min_z = hkUint16(minZ - b2);
		const hkBpEndPoint* maxZ = zAxis.find(b2 + 1, e2, hkUint16(aabbInt.m_max[2]));
		query.max_z = hkUint16(maxZ - 1 - b2);
	}

	HK_TIMER_SPLIT_LIST("ScanBitfield");
	querySingleAabbSub(HK_NULL, bits, query, type, pairsOut, nodesOut);
	hkThreadMemory::s_instance->deallocateStack(bits);
	HK_TIMER_END_LIST();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E1E20 XB1.2.1 0x827FACB0 PC1.2 0x0073A0C0 PC1.1 0x007CA2A0 PC1.0 0x007CA290 XB1.0 ?.
void hk3AxisSweep::querySingleAabb(const hkAabb& aabb, hkArray<hkBroadPhaseHandlePair>& pairsOut) const
{
	_querySingleAabb(aabb, HK_BP_REPORT_HANDLES, &pairsOut, HK_NULL);
}

/* reports every non-marker node overlapping an object already in the broadphase */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E14E0 XB1.2.1 0x827FA248 PC1.2 0x00739780 PC1.1 0x007C9960 PC1.0 0x007C9950 XB1.0 ?.
void hk3AxisSweep::reQuerySingleObject(hkBroadPhaseHandle* object, hkArray<hkBroadPhaseHandlePair>& pairsOut) const
{
	const int numNodes = m_nodes.getSize();
	hkUint32* bits = static_cast<hkUint32*>(hkThreadMemory::s_instance->allocateStack(((numNodes >> 5) + 8) * 4));
	hkUint32* w = bits;
	const unsigned int id = object->m_id;
	const hkBpNode& node = m_nodes[id];
	setBitsBasedOnXInterval(numNodes, m_axis[0].m_endPoints[node.min_x].m_value, node, hkUint16(id), bits);
	const hkBpNode* base = m_nodes.begin();
	hkUint32* bitsEnd = bits + (m_nodes.getSize() >> 5) + 1;
	for (; w < bitsEnd; w++)
	{
		hkUint32 b = *w;
		const hkBpNode* other = base;
		while (b)
		{
			if (!(b & 0xff))
			{
				other += 8;
				b >>= 8;
				continue;
			}
			if ((b & 1) && !(*other).yzDisjoint(node) && !other->isMarker())
			{
				hkBroadPhaseHandlePair pair;
				pair.m_a = object;
				pair.m_b = other->m_handle;
				pairsOut.pushBack(pair);
			}
			other++;
			b >>= 1;
		}
		base += 32;
	}
	hkThreadMemory::s_instance->deallocateStack(bits);
}

/* Runs the single AABB query and stores, per axis, the sorted end points of every overlapping object (between 0 / 0xfffc sentinels)
   so later casts against the same AABB can skip the full sweep. */

// Name src: Havok.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hk3AxisSweep::calcAabbCacheInternal(const hkArray<const hkBpNode*>& overlaps, char* aabbCacheOut)
{
	hkBpAxis* cache = reinterpret_cast<hkBpAxis*>(aabbCacheOut);
	hkBpEndPoint* storage = reinterpret_cast<hkBpEndPoint*>(cache + 3);
	const int capacity = overlaps.getSize() * 2 + 2;
	new (&cache[0]) hkBpAxis(storage, capacity);
	new (&cache[1]) hkBpAxis(storage + capacity, capacity);
	new (&cache[2]) hkBpAxis(storage + capacity * 2, capacity);
	hkBpEndPoint ep;
	ep.m_value = 0;
	ep.m_nodeIndex = 0;
	cache[0].m_endPoints.pushBackUnchecked(ep);
	cache[1].m_endPoints.pushBackUnchecked(ep);
	cache[2].m_endPoints.pushBackUnchecked(ep);
	const hkBpNode* const* o = overlaps.begin();
	for (int i = overlaps.getSize() - 1; i >= 0; i--, o++)
	{
		cache[0].m_endPoints.pushBackUnchecked(m_axis[0].m_endPoints[(*o)->min_x]);
		cache[0].m_endPoints.pushBackUnchecked(m_axis[0].m_endPoints[(*o)->max_x]);
		cache[1].m_endPoints.pushBackUnchecked(m_axis[1].m_endPoints[(*o)->min_y]);
		cache[1].m_endPoints.pushBackUnchecked(m_axis[1].m_endPoints[(*o)->max_y]);
		cache[2].m_endPoints.pushBackUnchecked(m_axis[2].m_endPoints[(*o)->min_z]);
		cache[2].m_endPoints.pushBackUnchecked(m_axis[2].m_endPoints[(*o)->max_z]);
	}
	for (int a = 0; a < 3; a++)
	{
		hkArray<hkBpEndPoint>& endPoints = cache[a].m_endPoints;
		hkAlgorithm::quickSort(endPoints.begin() + 1, endPoints.getSize() - 1, hkAlgorithm::less<hkBpEndPoint>());
	}
	ep.m_value = 0xfffc;
	ep.m_nodeIndex = 0;
	cache[0].m_endPoints.pushBackUnchecked(ep);
	cache[1].m_endPoints.pushBackUnchecked(ep);
	cache[2].m_endPoints.pushBackUnchecked(ep);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E5950 XB1.2.1 0x827FF1C8 PC1.2 0x0073DBF0 PC1.1 0x007CDDD0 PC1.0 0x007CDDC0 XB1.0 ?.
void hk3AxisSweep::calcAabbCache(const hkAabb& aabb, char* aabbCacheOut)
{
	hkLocalArray<const hkBpNode*> overlaps(m_nodes.getSize());
	_querySingleAabb(aabb, HK_BP_REPORT_NODES, HK_NULL, &overlaps);

	calcAabbCacheInternal(overlaps, aabbCacheOut);
}


/* Ray casts through the sweep: one byte per node holds, per axis, whether the ray start lies inside the node's interval (low nibble)
   and whether the walking point currently does (high nibble). Nodes containing the start are reported first, then every ray walks
   the three axes in parameter order (a 3D DDA over the end points) and reports each node it enters. */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E24A0 XB1.2.1 0x827FB448 PC1.2 0x0073A740 PC1.1 0x007CA920 PC1.0 0x007CA910 XB1.0 ?.
void hk3AxisSweep::castRay(const hkCastRayInput& input, hkBroadPhaseCastCollector* collectorBase, int collectorStriding) const
{
	hkUint32 fromInt[4];
	convertVectorToInt(input.m_from, fromInt);
	HK_TIMER_BEGIN_LIST("hk3AxisSweep", "memory");
	hkLocalBuffer<hkUint8> bitStorage(m_nodes.getSize() + 16);
	hkUint8* bitField = bitStorage.begin();
	memclear16(bitField, m_nodes.getSize());
	HK_TIMER_SPLIT_LIST("bitfield");

	const hkBpEndPoint* start[3];
	{
		const hkBpAxis* axes = input.m_aabbCacheInfo ? reinterpret_cast<const hkBpAxis*>(input.m_aabbCacheInfo) : &m_axis[0];
		int mask = 0x11;
		const hkBpAxis* axis = axes;
		for (int a = 0; a < 3; axis++, a++)
		{
			const int size = axis->m_endPoints.getSize();
			const hkBpEndPoint* begin = axis->m_endPoints.begin();
			const hkBpEndPoint* p;
			if (fromInt[a] < begin[size >> 1].m_value)
			{
				const hkBpEndPoint* endP = begin + size - 4;
				for (p = begin + 1; p < endP && p[3].m_value <= fromInt[a]; p += 4)
				{
					bitField[p[0].m_nodeIndex] ^= mask;
					bitField[p[1].m_nodeIndex] ^= mask;
					bitField[p[2].m_nodeIndex] ^= mask;
					bitField[p[3].m_nodeIndex] ^= mask;
				}
				while (p->m_value <= fromInt[a])
				{
					bitField[p->m_nodeIndex] ^= mask;
					p++;
				}
			}
			else
			{
				const hkBpEndPoint* endP = begin + 4;
				for (p = begin + size - 2; p >= endP && p[-3].m_value > fromInt[a]; p -= 4)
				{
					bitField[p[0].m_nodeIndex] ^= mask;
					bitField[p[-1].m_nodeIndex] ^= mask;
					bitField[p[-2].m_nodeIndex] ^= mask;
					bitField[p[-3].m_nodeIndex] ^= mask;
				}
				while (p->m_value > fromInt[a])
				{
					bitField[p->m_nodeIndex] ^= mask;
					p--;
				}
				p++;
			}
			start[a] = p;
			mask <<= 1;
		}
	}
	HK_TIMER_SPLIT_LIST("StartOverlaps");

	hkLocalBuffer<hkReal> fractions(input.m_numCasts);
	hkReal* hitFraction = fractions.begin();
	for (int i = 0; i < input.m_numCasts; i++)
	{
		hitFraction[i] = 1.0f;
	}
	{
		const int numNodes = m_nodes.getSize();
		const hkBpNode* node = m_nodes.begin();
		const hkUint32* w = reinterpret_cast<const hkUint32*>(bitField);
		const hkUint32* wEnd = w + (numNodes >> 2) + 1;
		while (w < wEnd)
		{
			if (((w[0] + 0x01010101) & 0x08080808) == 0)
			{
				if (((w[1] + 0x01010101) & 0x08080808) == 0)
				{
					if (((w[2] + 0x01010101) & 0x08080808) == 0)
					{
						node += 12;
						w += 3;
						continue;
					}
					node += 8;
					w += 2;
					continue;
				}
				node += 4;
				w += 1;
				continue;
			}
			if (reinterpret_cast<const hkUint8*>(w)[0] == 0x77 && !node[0].isMarker())
			{
				hkBroadPhaseCastCollector* collector = collectorBase;
				for (int c = 0; c < input.m_numCasts; c++)
				{
					hitFraction[c] = hkMath::min2(hitFraction[c], collector->addBroadPhaseHandle(node[0].m_handle, c));
					collector = hkAddByteOffset(collector, collectorStriding);
				}
			}
			if (reinterpret_cast<const hkUint8*>(w)[1] == 0x77 && !node[1].isMarker())
			{
				hkBroadPhaseCastCollector* collector = collectorBase;
				for (int c = 0; c < input.m_numCasts; c++)
				{
					hitFraction[c] = hkMath::min2(hitFraction[c], collector->addBroadPhaseHandle(node[1].m_handle, c));
					collector = hkAddByteOffset(collector, collectorStriding);
				}
			}
			if (reinterpret_cast<const hkUint8*>(w)[2] == 0x77 && !node[2].isMarker())
			{
				hkBroadPhaseCastCollector* collector = collectorBase;
				for (int c = 0; c < input.m_numCasts; c++)
				{
					hitFraction[c] = hkMath::min2(hitFraction[c], collector->addBroadPhaseHandle(node[2].m_handle, c));
					collector = hkAddByteOffset(collector, collectorStriding);
				}
			}
			if (reinterpret_cast<const hkUint8*>(w)[3] == 0x77 && !node[3].isMarker())
			{
				hkBroadPhaseCastCollector* collector = collectorBase;
				for (int c = 0; c < input.m_numCasts; c++)
				{
					hitFraction[c] = hkMath::min2(hitFraction[c], collector->addBroadPhaseHandle(node[3].m_handle, c));
					collector = hkAddByteOffset(collector, collectorStriding);
				}
			}
			node += 4;
			w++;
		}
	}
	bitField[0] = 0x88;
	HK_TIMER_SPLIT_LIST("Walk");

	{
		hkBroadPhaseCastCollector* collector = collectorBase;
		const int numNodes = m_nodes.getSize();
		for (int c = 0; c < input.m_numCasts; c++)
		{
			hkReal fraction = hitFraction[c];
			const hkBpEndPoint* cur[3];
			cur[0] = start[0];
			cur[1] = start[1];
			cur[2] = start[2];
			hkVector4 to; memcpy(&to, reinterpret_cast<const char*>(input.m_toBase) + input.m_toStriding * c, sizeof(to));
			hkVector4 dir; dir.setSub4(to, input.m_from);
			hkVector4 invDir;
			hkVector4 offset;
			int step[3];
			for (int a = 0; a < 3; a++)
			{
				const hkReal d = dir(a) * m_scale(a);
				const hkReal absD = hkMath::fabs(d);
				const hkReal s = (m_offsetLow(a) + input.m_from(a)) * m_scale(a);
				if (absD < s * 1.192092896e-07f || absD < (to(a) + m_offsetLow(a)) * m_scale(a) * 1.192092896e-07f)
				{
					invDir(a) = 0.0f;
					offset(a) = -2.0f;
				}
				else
				{
					step[a] = sizeof(hkBpEndPoint);
					const hkReal inv = 1.0f / d;
					if (d < 0.0f)
					{
						step[a] = -int(sizeof(hkBpEndPoint));
						cur[a]--;
					}
					invDir(a) = inv;
					offset(a) = (s - m_intToFloatFloorCorrection) * inv;
				}
			}
			hkReal next[3];
			next[0] = hkReal(cur[0]->m_value) * invDir(0) - offset(0);
			next[1] = hkReal(cur[1]->m_value) * invDir(1) - offset(1);
			next[2] = hkReal(cur[2]->m_value) * invDir(2) - offset(2);
			for (;;)
			{
				int k;
				if (next[0] < next[1])
				{
					k = (next[0] < next[2]) ? 0 : 2;
				}
				else
				{
					k = (next[1] < next[2]) ? 1 : 2;
				}
				if (next[k] > fraction)
				{
					break;
				}
				hkUint16 value;
				do
				{
					const int nodeIndex = cur[k]->m_nodeIndex;
					const hkUint8 b = bitField[nodeIndex] ^= hkUint8(0x10 << k);
					if (b >= 0x70)
					{
						if (nodeIndex == 0)
						{
							next[k] = 2.0f;
							goto nextAxis;
						}
						const hkBpNode& node = m_nodes[nodeIndex];
						if (!node.isMarker())
						{
							const hkReal f = collector->addBroadPhaseHandle(node.m_handle, c);
							if (!(fraction < f)) fraction = f;
						}
					}
					value = cur[k]->m_value;
					cur[k] = hkAddByteOffsetConst(cur[k], step[k]);
				}
				while (value == cur[k]->m_value);
				next[k] = hkReal(cur[k]->m_value) * invDir(k) - offset(k);
nextAxis:;
			}
			if (c < input.m_numCasts - 1)
			{
				hkUint32* w = reinterpret_cast<hkUint32*>(bitField);
				for (; w < reinterpret_cast<hkUint32*>(bitField) + (numNodes >> 2) + 1; w += 2)
				{
					hkUint32 first = w[0] & 0x0f0f0f0f;
					hkUint32 second = w[1] & 0x0f0f0f0f;
					first |= first << 4;
					second |= second << 4;
					w[0] = first;
					w[1] = second;
				}
			}
			collector = hkAddByteOffset(collector, collectorStriding);
		}
	}
	HK_TIMER_END_LIST();
}

/* Linear AABB cast: the bit field marks per axis whether a node overlaps the start box; the leading face of the moving box enters
   nodes (reported when all three axes overlap) and the trailing face leaves them, both walked in parameter order. */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E2F20 XB1.2.1 0x827FC050 PC1.2 0x0073B1C0 PC1.1 0x007CB3A0 PC1.0 0x007CB390 XB1.0 ?.
void hk3AxisSweep::castAabb(const hkCastAabbInput& input, hkBroadPhaseCastCollector& collector) const
{
	hkVector4 aabbMin; aabbMin.setSub4(input.m_from, input.m_halfExtents);
	hkVector4 aabbMax; aabbMax.setAdd4(input.m_from, input.m_halfExtents);
	hkUint32 maxInt[4];
	hkUint32 minInt[4];
	convertVectorToInt(aabbMin, minInt);
	convertVectorToInt(aabbMax, maxInt);
	HK_TIMER_BEGIN_LIST("hk3AxisSweep", "bitfield");
	hkLocalBuffer<hkUint8> storage(m_nodes.getSize() + 16);
	hkUint8* bitField = storage.begin();
	memclear16(bitField, m_nodes.getSize());

	const hkBpEndPoint* ep[2][3];
	{
		const hkBpAxis* axes = input.m_aabbCacheInfo ? reinterpret_cast<const hkBpAxis*>(input.m_aabbCacheInfo) : &m_axis[0];
		int mask = 1;
		const hkBpAxis* axis = axes;
		for (int a = 0; a < 3; axis++, a++)
		{
			const int size = axis->m_endPoints.getSize();
			const hkBpEndPoint* begin = axis->m_endPoints.begin();
			const hkBpEndPoint* p;
			if (minInt[a] < begin[size >> 1].m_value)
			{
				const hkBpEndPoint* endP = begin + size - 4;
				for (p = begin + 1; p < endP && p[3].m_value <= minInt[a]; p += 4)
				{
					bitField[p[0].m_nodeIndex] ^= mask;
					bitField[p[1].m_nodeIndex] ^= mask;
					bitField[p[2].m_nodeIndex] ^= mask;
					bitField[p[3].m_nodeIndex] ^= mask;
				}
				while (p->m_value <= minInt[a])
				{
					bitField[p->m_nodeIndex] ^= mask;
					p++;
				}
				ep[1][a] = p;
				while (p->m_value <= maxInt[a])
				{
					bitField[p->m_nodeIndex] ^= hkUint8(((p->m_value & 1) - 1) & mask);
					p++;
				}
				ep[0][a] = p;
			}
			else
			{
				const hkBpEndPoint* endP = begin + 4;
				p = begin + size - 2;
				for (; p >= endP && p[-3].m_value > maxInt[a]; p -= 4)
				{
					bitField[p[0].m_nodeIndex] ^= mask;
					bitField[p[-1].m_nodeIndex] ^= mask;
					bitField[p[-2].m_nodeIndex] ^= mask;
					bitField[p[-3].m_nodeIndex] ^= mask;
				}
				while (p->m_value > maxInt[a])
				{
					bitField[p->m_nodeIndex] ^= mask;
					p--;
				}
				ep[0][a] = p + 1;
				while (p->m_value > minInt[a])
				{
					bitField[p->m_nodeIndex] ^= hkUint8(-(p->m_value & 1) & mask);
					p--;
				}
				ep[1][a] = p + 1;
			}
			mask <<= 1;
		}
	}
	HK_TIMER_SPLIT_LIST("StartOverlaps");

	hkReal hitFraction = 1.0f;
	{
		const int numNodes = m_nodes.getSize();
		const hkUint32* wEnd = reinterpret_cast<const hkUint32*>(bitField) + (numNodes >> 2) + 1;
		const hkBpNode* node = m_nodes.begin();
		for (const hkUint32* w = reinterpret_cast<const hkUint32*>(bitField); w < wEnd; w++, node += 4)
		{
			if (((*w + 0x01010101) & 0x08080808) == 0) continue;
			if (reinterpret_cast<const hkUint8*>(w)[0] == 7 && !node[0].isMarker())
			{
				hitFraction = hkMath::min2(hitFraction, collector.addBroadPhaseHandle(node[0].m_handle, 0));
			}
			if (reinterpret_cast<const hkUint8*>(w)[1] == 7 && !node[1].isMarker())
			{
				hitFraction = hkMath::min2(hitFraction, collector.addBroadPhaseHandle(node[1].m_handle, 0));
			}
			if (reinterpret_cast<const hkUint8*>(w)[2] == 7 && !node[2].isMarker())
			{
				hitFraction = hkMath::min2(hitFraction, collector.addBroadPhaseHandle(node[2].m_handle, 0));
			}
			if (reinterpret_cast<const hkUint8*>(w)[3] == 7 && !node[3].isMarker())
			{
				hitFraction = hkMath::min2(hitFraction, collector.addBroadPhaseHandle(node[3].m_handle, 0));
			}
		}
	}
	HK_TIMER_SPLIT_LIST("Walk");

	hkVector4 dir; dir.setSub4(input.m_to, input.m_from);
	hkVector4 trailOffset;
	hkVector4 invDir;
	hkVector4 leadOffset;
	int step[3];
	int trailFlip[3];
	int leadFlip[3];
	for (int a = 0; a < 3; a++)
	{
		const hkReal d = dir(a) * m_scale(a);
		const hkReal absD = hkMath::fabs(d);
		if (d > 0.0f)
		{
			step[a] = sizeof(hkBpEndPoint);
			trailFlip[a] = 0;
			leadFlip[a] = 1;
		}
		else
		{
			step[a] = -int(sizeof(hkBpEndPoint));
			hkAlgorithm::swap(ep[1][a], ep[0][a]);
			hkAlgorithm::swap(aabbMin(a), aabbMax(a));
			hkAlgorithm::swap(minInt[a], maxInt[a]);
			ep[1][a]--;
			ep[0][a]--;
			trailFlip[a] = 1;
			leadFlip[a] = 0;
		}
		if (absD < (aabbMin(a) + m_offsetLow(a)) * m_scale(a) * 1.192092896e-07f || absD < (input.m_to(a) + m_offsetLow(a)) * m_scale(a) * 1.192092896e-07f)
		{
			invDir(a) = 0.0f;
			trailOffset(a) = -2.0f;
			leadOffset(a) = -2.0f;
		}
		else
		{
			const hkReal inv = 1.0f / d;
			invDir(a) = inv;
			trailOffset(a) = ((aabbMin(a) + m_offsetLow(a)) * m_scale(a) - m_intToFloatFloorCorrection) * inv;
			leadOffset(a) = ((aabbMax(a) + m_offsetLow(a)) * m_scale(a) - m_intToFloatFloorCorrection) * inv;
		}
	}
	{
		hkVector4 trailT;
		hkVector4 leadT;
		trailT(0) = hkReal(ep[1][0]->m_value) * invDir(0) - trailOffset(0);
		trailT(1) = hkReal(ep[1][1]->m_value) * invDir(1) - trailOffset(1);
		trailT(2) = hkReal(ep[1][2]->m_value) * invDir(2) - trailOffset(2);
		leadT(0) = hkReal(ep[0][0]->m_value) * invDir(0) - leadOffset(0);
		leadT(1) = hkReal(ep[0][1]->m_value) * invDir(1) - leadOffset(1);
		leadT(2) = hkReal(ep[0][2]->m_value) * invDir(2) - leadOffset(2);

		bitField[0] = 8;
		int ti = ((trailT(0) < trailT(1)) ? ((trailT(0) < trailT(2)) ? 0 : 2) : ((trailT(1) < trailT(2)) ? 1 : 2));
		int li = ((leadT(0) < leadT(1)) ? ((leadT(0) < leadT(2)) ? 0 : 2) : ((leadT(1) < leadT(2)) ? 1 : 2));
		for (;;)
		{
			hkReal& leadMin = leadT(li);
			hkReal& trailMin = trailT(ti);
			if (leadMin < trailMin)
			{
				if (leadMin > hitFraction) break;
				for (;;)
				{
					const hkBpEndPoint* p = ep[0][li];
					const int nodeIndex = p->m_nodeIndex;
					const hkUint8 b = bitField[nodeIndex] ^= hkUint8(((p->m_value & 1) ^ hkUint8(leadFlip[li])) << li);
					if (b >= 7)
					{
						if (nodeIndex == 0)
						{
							leadMin = 2.0f;
							break;
						}
						const hkBpNode& node = m_nodes[nodeIndex];
						if (!node.isMarker())
						{
							hitFraction = hkMath::min2(hitFraction, collector.addBroadPhaseHandle(node.m_handle, 0));
						}
					}
					const hkBpEndPoint* next = reinterpret_cast<const hkBpEndPoint*>(reinterpret_cast<const char*>(p) + step[li]);
					ep[0][li] = next;
					if (p->m_value != next->m_value)
					{
						leadMin = hkReal(next->m_value) * invDir(li) - leadOffset(li);
						break;
					}
				}
				li = ((leadT(0) < leadT(1)) ? ((leadT(0) < leadT(2)) ? 0 : 2) : ((leadT(1) < leadT(2)) ? 1 : 2));
			}
			else
			{
				if (trailMin > hitFraction) break;
				const hkUint8 flip = hkUint8(trailFlip[ti]);
				for (;;)
				{
					const hkBpEndPoint* p = ep[1][ti];
					const int nodeIndex = p->m_nodeIndex;
					const hkUint8 b = bitField[nodeIndex] ^= hkUint8(((p->m_value & 1) ^ flip) << ti);
					if (b > 8)
					{
						trailMin = 2.0f;
						break;
					}
					const hkBpEndPoint* next = reinterpret_cast<const hkBpEndPoint*>(reinterpret_cast<const char*>(p) + step[ti]);
					ep[1][ti] = next;
					if (p->m_value == next->m_value)
					{
						continue;
					}
					trailMin = hkReal(next->m_value) * invDir(ti) - trailOffset(ti);
					break;
				}
				ti = ((trailT(0) < trailT(1)) ? ((trailT(0) < trailT(2)) ? 0 : 2) : ((trailT(1) < trailT(2)) ? 1 : 2));
			}
		}
	}
	HK_TIMER_END_LIST();
}

/* The constructor maps the world extents onto the 16-bit integer range and adds the sentinel node 0 (end points 0 / 0xfffd) and one
   marker node for every power-of-two slice of the x axis. The bisection finds where 11.0 maps after float-bits rounding, so casts can
   undo the rounding. */
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008E4730 XB1.2.1 0x827FDC00 PC1.2 0x0073C9D0 PC1.1 0x007CCBB0 PC1.0 0x007CCBA0 XB1.0 ?.
hk3AxisSweep::hk3AxisSweep(const hkVector4& worldMin, const hkVector4& worldMax, int numMarkers)
{
	if (numMarkers == 0)
	{
		numMarkers = 1;
	}
	int ld2 = -1;
	for (; numMarkers > 0; numMarkers >>= 1)
	{
		ld2++;
	}
	m_nodes.reserve(255);
	m_offsetHigh.setZero4();
	m_scale.setAll(1.0f);
	m_offsetLow.setZero4();
	{
		hkReal lo = 10.0f;
		hkReal hi = 11.0f;
		for (int i = 23; i != 0; i--)
		{
			const hkReal mid = (hi + lo) * 0.5f;
			hkVector4 v; v.setAll(1.0f + mid);
			hkUint32 r[4];
			convertVectorToInt(v, r);
			if ((r[0] | 1) < 12)
			{
				lo = mid;
			}
			else
			{
				hi = mid;
			}
		}
		m_intToFloatFloorCorrection = (hi + lo) * 0.5f - 11.0f;
	}
	hkVector4 span; span.setSub4(worldMax, worldMin);
	m_scale.setAll(65532.0f);
	hkVector4 inv; inv.set(1.0f / span(0), 1.0f / span(1), 1.0f / span(2), 0.0f);
	m_scale.mul4(inv);
	m_offsetLow.setNeg4(worldMin);
	m_offsetHigh.setAddMul4(m_offsetLow, span, 1.525972e-05f);
	m_scale(3) = 0.0f;
	m_offsetLow(3) = 0.0f;
	m_offsetHigh(3) = 0.0f;

	hkBpNode& sentinel = m_nodes.expandOne();
	sentinel.min_z = 0;
	sentinel.min_y = 0;
	sentinel.min_x = 0;
	const int numSlices = 1 << ld2;
	m_axis[0].m_endPoints.reserve(numSlices * 2 + 510);
	m_axis[1].m_endPoints.reserve(512);
	m_axis[2].m_endPoints.reserve(512);
	{
		hkBpEndPoint ep;
		ep.m_nodeIndex = 0;
		ep.m_value = 0;
		m_axis[0].m_endPoints.pushBackUnchecked(ep);
		m_axis[1].m_endPoints.pushBackUnchecked(ep);
		m_axis[2].m_endPoints.pushBackUnchecked(ep);
	}

	m_ld2NumMarkers = ld2;
	m_numMarkers = numSlices - 1;
	m_markers = HK_NULL;
	if (m_numMarkers)
	{
		m_markers = static_cast<hkBpMarker*>(hkMemory::getInstance().allocate(m_numMarkers * sizeof(hkBpMarker), HK_MEMORY_CLASS_BROAD_PHASE));
	}
	for (int i = 0; i < m_numMarkers; i++)
	{
		hkBpMarker* marker = new (&m_markers[i]) hkBpMarker;
		hkBpEndPoint ep;
		ep.m_nodeIndex = hkUint16(m_nodes.getSize());
		ep.m_value = hkUint16((i + 1) << (16 - m_ld2NumMarkers));
		marker->m_nodeIndex = ep.m_nodeIndex;
		marker->m_value = ep.m_value;
		hkBpNode& node = m_nodes.expandOne();
		node.min_x = hkUint16(m_axis[0].m_endPoints.getSize());
		m_axis[0].m_endPoints.pushBackUnchecked(ep);
		ep.m_value |= 1;
		node.max_x = hkUint16(m_axis[0].m_endPoints.getSize());
		m_axis[0].m_endPoints.pushBackUnchecked(ep);
		node.m_handle = reinterpret_cast<hkBroadPhaseHandle*>(hkUlong(i * sizeof(hkBpMarker)) | 1);
		node.min_z = 0;
		node.min_y = 0;
		node.max_z = 1;
		node.max_y = 1;
	}
	sentinel.max_x = hkUint16(m_axis[0].m_endPoints.getSize());
	sentinel.max_y = hkUint16(m_axis[1].m_endPoints.getSize());
	sentinel.max_z = hkUint16(m_axis[2].m_endPoints.getSize());
	{
		hkBpEndPoint ep;
		ep.m_nodeIndex = 0;
		ep.m_value = 0xfffd;
		m_axis[0].m_endPoints.pushBackUnchecked(ep);
		m_axis[1].m_endPoints.pushBackUnchecked(ep);
		m_axis[2].m_endPoints.pushBackUnchecked(ep);
	}
}

// FUNCTION PC1.2.1 0x008E6460 XB1.2.1 0x827FFFB0 PC1.2 0x0073E700 PC1.1 0x007CE8E0 PC1.0 0x007CE8D0 XB1.0 ?.

// FUNCTION PC1.2.1 0x008E5050 XB1.2.1 0x827FE7B8 PC1.2 0x0073D2F0 PC1.1 0x007CD4D0 PC1.0 0x007CD4C0 XB1.0 ?.
hk3AxisSweep::~hk3AxisSweep() throw()
{
	for (int i = 0; i < m_numMarkers; i++)
	{
		m_markers[i].m_overlappingObjects.~hkArray<hkUint16>();
	}
	hkMemory::getInstance().deallocate(m_markers);
}

hkBroadPhase::createBroadPhaseFunc hkBroadPhase::m_defaultCreationFunction = hk3AxisSweep16CreateBroadPhase;
