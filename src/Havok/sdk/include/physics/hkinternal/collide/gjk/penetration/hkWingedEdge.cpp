// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkinternal/hkWingedEdge.obj).
// The vector arithmetic keeps the 3.1 operation order through the file-local helpers. init and
// findTriangleOnNearestPlane are emitted with hkConvexPenetrationUtil. Name src: TDU PDB.

#include <hkinternal/collide/gjk/penetration/hkWingedEdge.h>
#include <math.h>

// Name src: inferred.
// FUNCTION PC1.2.1 0x0093FB40 XB1.2.1 ? PC1.2 0x00797E70 PC1.1 F0x00832A70 PC1.0 F0x0071A910 XB1.0 ?.
hkWingedEdge::Vertex& hkWingedEdge::Vertex::operator=(const Vertex& other)
{
    m_position = other.m_position;
    m_pointAinA = other.m_pointAinA;
    // The B point is copied bitwise (four dword moves in the game).
    reinterpret_cast<hkUint32*>(&m_pointBinB)[0] = reinterpret_cast<const hkUint32*>(&other.m_pointBinB)[0];
    reinterpret_cast<hkUint32*>(&m_pointBinB)[1] = reinterpret_cast<const hkUint32*>(&other.m_pointBinB)[1];
    reinterpret_cast<hkUint32*>(&m_pointBinB)[2] = reinterpret_cast<const hkUint32*>(&other.m_pointBinB)[2];
    reinterpret_cast<hkUint32*>(&m_pointBinB)[3] = reinterpret_cast<const hkUint32*>(&other.m_pointBinB)[3];
    m_referee = other.m_referee;
    return *this;
}


// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00958E50 XB1.2.1 ? PC1.2 0x007B11E0 PC1.1 0x0084BE10 PC1.0 0x0084BD00 XB1.0 ?.
void hkWingedEdge::Triangle::calculateTriangleData()
{
	hkVector4 edge01;
	edge01.setSub4(m_edge[0].m_vertex->m_position, m_edge[1].m_vertex->m_position);
	hkVector4 edge12;
	edge12.setSub4(m_edge[1].m_vertex->m_position, m_edge[2].m_vertex->m_position);
	m_normal.setCross(edge01, edge12);
	m_normal.normalize3();
	m_distanceToOrigin = m_normal.dot3(m_edge[0].m_vertex->m_position);
}

// The initial tetrahedron's edge wiring: per triangle three {vertex byte offset, twin triangle byte offset, twin edge
// byte offset} rows.
// GLOBAL PC1.2.1 0x00AA3878 XB1.2.1 0x820685E8 PC1.2 0x00A877A0 PC1.1 0x00A66850 PC1.0 0x00A55C40 XB1.0 ?. Name src: inferred
extern const int hkWingedEdge_tetrahedronTable[36] = { 0, 160, 32, 128, 240, 0, 64, 80, 0, 0, 0, 32, 64, 240, 32, 192, 160, 0, 0, 80, 32, 192, 240, 16, 128, 0, 0, 64, 0, 16, 128, 160, 16, 192, 80, 16 };

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00959480 XB1.2.1 0x82887830 PC1.2 0x007B1810 PC1.1 0x0084C440 PC1.0 0x0084C330 XB1.0 ?.
void hkWingedEdge::addTetrahedron()
{
	m_numTriangles = 4;
	const int* row = hkWingedEdge_tetrahedronTable;
	Triangle* first = m_triangles;
	Triangle* end = m_triangles + 4;
	for (Triangle* triangle = m_triangles; triangle != end; ++triangle)
	{
		triangle->m_edge[0].m_next = &triangle->m_edge[1];
		triangle->m_state = Triangle::HK_NOT_VISITED;
		triangle->m_edge[1].m_next = &triangle->m_edge[2];
		triangle->m_edge[2].m_next = &triangle->m_edge[0];
		for (Edge* edge = &triangle->m_edge[0]; edge < triangle->m_edge + 3; ++edge, row += 3)
		{
			edge->m_triangle = triangle;
#ifdef VIBLIVION  // the table holds 32-bit byte offsets (Vertex 0x40, Triangle 0x50, Edge 0x10): use them as indices
			edge->m_vertex = &m_vertex[row[0] / 0x40];
			edge->m_neighbour = &m_triangles[row[1] / 0x50].m_edge[row[2] / 0x10];
#else
			edge->m_vertex = (Vertex*)((char*)m_vertex + row[0]);
			edge->m_neighbour = (Edge*)((char*)&m_triangles[0].m_edge[0] + (row[2] + row[1]));
#endif
		}
	}
	Triangle* last = &m_triangles[3];
	last->calculateTriangleData();
	hkVector4 diff;
	diff.setSub4(m_vertex[0].m_position, m_vertex[1].m_position);
	if (diff.dot3(last->m_normal) > 0.0f)
	{
		m_triangles[2].m_edge[0].m_vertex = &m_vertex[1];
		m_triangles[1].m_edge[0].m_vertex = &m_vertex[1];
		first->m_edge[0].m_vertex = &m_vertex[1];
		last->m_edge[0].m_vertex = &m_vertex[0];
		m_triangles[1].m_edge[1].m_vertex = &m_vertex[0];
		first->m_edge[2].m_vertex = &m_vertex[0];
	}
	Triangle* t = first;
	for (int i = 4; i != 0; --i)
	{
		t->calculateTriangleData();
		++t;
	}
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00959090 XB1.2.1 0x82887578 PC1.2 0x007B1420 PC1.1 0x0084C050 PC1.0 0x0084BF40 XB1.0 ?.
void hkWingedEdge::find2ClosestMultiTriangles(hkWingedEdge& we0, hkWingedEdge& we1, hkVector4& directionOut, Triangle*& nearestTriangle0, Triangle*& nearestTriangle1)
{
	float bestMetric = 3.402823466e+38F;
	float bestNormalWeight0;
	float bestNormalWeight1;
	for (int indexA = we0.m_numTriangles - 1; indexA >= 0; --indexA)
	{
		Triangle& faceA = we0.m_triangles[indexA];
		if (faceA.m_distanceToOrigin * faceA.m_distanceToOrigin > bestMetric)
		{
			continue;
		}
		for (int indexB = we1.m_numTriangles - 1; indexB >= 1; --indexB)
		{
			Triangle& faceB = we1.m_triangles[indexB];
			if (faceB.m_distanceToOrigin * faceB.m_distanceToOrigin > bestMetric)
			{
				continue;
			}
			const float normalDot = faceA.m_normal.dot3(faceB.m_normal);
			if (normalDot < -0.5f)
			{
				continue;
			}
			const float distanceA = faceA.m_distanceToOrigin;
			const float distanceB = faceB.m_distanceToOrigin;
			const float residualA = distanceA - normalDot * distanceB;
			const float residualB = distanceB - normalDot * distanceA;
			float weightA;
			float weightB;
			float metric;
			if (residualA > HK_REAL_EPSILON)
			{
				if (residualB > HK_REAL_EPSILON)
				{
					float inner;
					float outer;
					if (residualA > residualB)
					{
						const float ratio = residualB / residualA;
						weightA = 1.0f / (normalDot * ratio + 1.0f);
						weightB = ratio * weightA;
						outer = weightA * distanceA;
						inner = outer * ratio;
					}
					else
					{
						const float ratio = residualA / residualB;
						weightB = 1.0f / (normalDot * ratio + 1.0f);
						weightA = ratio * weightB;
						inner = weightB * distanceB;
						outer = ratio * inner;
					}
					const float combined = outer + normalDot * inner;
					metric = inner * ((1.0f - normalDot * normalDot) * inner) + combined * combined;
				}
				else
				{
					if (distanceB > 0.0f)
					{
						weightA = 1.0f;
						weightB = 0.0f;
						metric = distanceA * distanceA;
					}
					else
					{
						weightA = 0.5f;
						weightB = 0.5f;
						metric = -(normalDot * normalDot);
					}
				}
			}
			else
			{
				if (distanceA > HK_REAL_EPSILON)
				{
					weightA = 0.0f;
					weightB = 1.0f;
					metric = distanceB * distanceB;
				}
				else
				{
					weightA = 0.5f;
					weightB = 0.5f;
					metric = -(normalDot * normalDot);
				}
			}
			if (metric < bestMetric)
			{
				bestNormalWeight0 = weightA;
				bestNormalWeight1 = weightB;
				nearestTriangle0 = &faceA;
				bestMetric = metric;
				nearestTriangle1 = &faceB;
			}
		}
	}
	directionOut.setMul4(bestNormalWeight0, nearestTriangle0->m_normal);
	directionOut.addMul4(bestNormalWeight1, nearestTriangle1->m_normal);
	directionOut.normalize3();
	directionOut(3) = sqrtf(0.0f > bestMetric ? 0.0f : bestMetric);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00958F40 XB1.2.1 0x82887420 PC1.2 0x007B12D0 PC1.1 0x0084BF00 PC1.0 0x0084BDF0 XB1.0 ?.
hkWingedEdge::Triangle* hkWingedEdge::findTriangleNearestOrigin(Triangle* triangleOnNearestPlane)
{
	resetTriangleAndVertexStates();
	Edge* skipEdge = HK_NULL;
	hkBool found = false;
	Triangle* triangle = triangleOnNearestPlane;
nextTriangle:
	if (!found)
	{
		triangle->m_state = Triangle::HK_FIND_NEAREST_TRIANGLE_VISITED;
		int i = 0;
		for (Edge* edge = &triangle->m_edge[0]; i < 3; ++i, ++edge)
		{
			if (edge == skipEdge)
			{
				continue;
			}
			const hkVector4& from = edge->m_vertex->m_position;
			const hkVector4& to = edge->m_next->m_vertex->m_position;
			hkVector4 direction;
			direction.setSub4(to, from);
			const float lengthSquared = direction.lengthSquared3();
			hkVector4 side;
			side.setCross(direction, triangle->m_normal);
			const float projected = side.dot3(from);
			if (projected * hkMath::fabs(projected) < lengthSquared * -9.9999994e-11f)
			{
				Triangle* neighbour = edge->m_neighbour->m_triangle;
				if (!(triangleOnNearestPlane->m_distanceToOrigin > 0.0f && triangleOnNearestPlane->m_distanceToOrigin * 0.9f > neighbour->m_distanceToOrigin))
				{
					skipEdge = triangle->m_edge[i].m_neighbour;
					triangle = neighbour;
					found = (neighbour->m_state == Triangle::HK_FIND_NEAREST_TRIANGLE_VISITED);
					break;
				}
			}
		}
		if (i != 3)
		{
			goto nextTriangle;
		}
	}
	return triangle;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00958A30 XB1.2.1 ? PC1.2 0x007B0DC0 PC1.1 0x0084B9F0 PC1.0 0x0084B8E0 XB1.0 ?.
hkWingedEdge::Triangle::TriangleState hkWingedEdge::Triangle::calcStateAndUpdateTolerance(const hkVector4& point, hkReal& toleranceBorder, hkReal& previousMinimumDistance) const
{
	hkVector4 offset; offset.setSub4(point, m_edge[0].m_vertex->m_position);
	const hkReal distance = m_normal.dot3(offset);
	TriangleState result = HK_VISIBLE;
	if (distance > toleranceBorder)
	{
		if (distance < previousMinimumDistance)
			previousMinimumDistance = distance;
	}
	else
	{
		float extended = distance + 1e-7f;
		if (extended > toleranceBorder)
			toleranceBorder = extended;
		result = HK_INVISIBLE;
	}
	if (toleranceBorder >= previousMinimumDistance)
		return HK_UNKNOWN;
	return result;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x009589E0 XB1.2.1 ? PC1.2 0x007B0D70 PC1.1 0x0084B9A0 PC1.0 0x0084B890 XB1.0 ?.
void hkWingedEdge::resetTriangleAndVertexStates()
{
	for (int i = 0; i < m_numTriangles; ++i)
		m_triangles[i].m_state = Triangle::HK_NOT_VISITED;
	for (int i = 0; i < m_numVertices; ++i)
		m_vertex[i].m_referee = HK_NULL;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00958BA0 XB1.2.1 ? PC1.2 0x007B0F30 PC1.1 0x0084BB60 PC1.0 0x0084BA50 XB1.0 ?.
void hkWingedEdge::allocateTriangles(hkArray<Triangle*>& triangles, int numTriangles)
{
	int freeIndex = m_numFreeTriangle - 1;
	while (numTriangles && freeIndex >= 0)
	{
		triangles.m_data[triangles.m_size] = m_freeTriangle[freeIndex];
		++triangles.m_size;
		--m_numFreeTriangle;
		--numTriangles;
		--freeIndex;
	}
	while (numTriangles > 0)
	{
		Triangle* triangle = &m_triangles[m_numTriangles];
		++m_numTriangles;
		triangles.m_data[triangles.m_size] = triangle;
		++triangles.m_size;
		--numTriangles;
	}
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00958AD0 XB1.2.1 0x82887038 PC1.2 0x007B0E60 PC1.1 0x0084BA90 PC1.0 0x0084B980 XB1.0 ?.
hkWingedEdge::WingedEdgeStatus hkWingedEdge::findVisibleTriangles(Triangle* initialTriangle, const hkVector4& pointOfView, int& chainLength, Edge*& edgeChain)
{
	WingedEdgeStatus result = HK_WINGED_EDGE_OK;
	for (int i = 0; i < 3; ++i)
	{
		Edge* edge = initialTriangle->m_edge[i].m_neighbour;
		Triangle* neighbour = edge->m_triangle;
		if (neighbour->m_state == Triangle::HK_NOT_VISITED)
		{
			Triangle::TriangleState state = neighbour->calcStateAndUpdateTolerance(pointOfView, m_toleranceBorder, m_previousMinimumDistance);
			neighbour->m_state = state;
			if (state == Triangle::HK_VISIBLE)
			{
				result = findVisibleTriangles(neighbour, pointOfView, chainLength, edgeChain);
				if (result == HK_WINGED_EDGE_FAIL)
					break;
			}
			else if (state == Triangle::HK_UNKNOWN)
			{
				result = HK_WINGED_EDGE_FAIL;
				break;
			}
		}
		if (neighbour->m_state == Triangle::HK_INVISIBLE)
		{
			edge->m_vertex->m_referee = edge;
			++chainLength;
			edgeChain = edge;
		}
	}
	initialTriangle->m_distanceToOrigin = 3.402823466e+38F;
	m_freeTriangle[m_numFreeTriangle] = initialTriangle;
	++m_numFreeTriangle;
	return result;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 0x00959410 XB1.2.1 0x828877A0 PC1.2 0x007B17A0 PC1.1 0x0084C3D0 PC1.0 0x0084C2C0 XB1.0 ?.
hkWingedEdge::WingedEdgeStatus hkWingedEdge::findVisibilityBoundaryEdges(Triangle* triangle, const hkVector4& point, int& numBoundaryEdges, Edge*& lastBoundaryEdge)
{
	lastBoundaryEdge = HK_NULL;
	numBoundaryEdges = 0;
	initialiseVibisilityTolerance();
	triangle->m_state = triangle->calcStateAndUpdateTolerance(point, m_toleranceBorder, m_previousMinimumDistance);
	if (triangle->m_state == Triangle::HK_VISIBLE)
		return findVisibleTriangles(triangle, point, numBoundaryEdges, lastBoundaryEdge);
	return HK_WINGED_EDGE_FAIL;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00958C20 XB1.2.1 0x828871E0 PC1.2 0x007B0FB0 PC1.1 0x0084BBE0 PC1.0 0x0084BAD0 XB1.0 ?.
hkWingedEdge::WingedEdgeStatus hkWingedEdge::initializePolytopeExpansion(hkArray<Triangle*>& triangles, int, Edge* lastBoundaryEdge, Vertex*& newVertex)
{
	Edge* boundaryEdge = lastBoundaryEdge;
	for (int triangleIndex = 0; triangleIndex < triangles.m_size; ++triangleIndex)
	{
		if (boundaryEdge == HK_NULL)
			return HK_WINGED_EDGE_FAIL;
		Triangle* triangle = triangles.m_data[triangleIndex];
		int nextIndex = triangleIndex + 1;
		Triangle* nextTriangle;
		if (nextIndex < triangles.m_size)
			nextTriangle = triangles.m_data[triangleIndex + 1];
		else
			nextTriangle = triangles.m_data[0];
		triangle->m_edge[0].m_triangle = triangle;
		triangle->m_edge[1].m_triangle = triangle;
		triangle->m_edge[2].m_triangle = triangle;
		triangle->m_edge[0].m_next = &triangle->m_edge[1];
		triangle->m_edge[1].m_next = &triangle->m_edge[2];
		triangle->m_edge[2].m_next = &triangle->m_edge[0];
		triangle->m_edge[0].m_vertex = boundaryEdge->m_next->m_vertex;
		triangle->m_edge[1].m_vertex = boundaryEdge->m_vertex;
		triangle->m_edge[2].m_vertex = newVertex;
		boundaryEdge->m_neighbour = &triangle->m_edge[0];
		triangle->m_edge[0].m_neighbour = boundaryEdge;
		nextTriangle->m_edge[1].m_neighbour = &triangle->m_edge[2];
		triangle->m_edge[2].m_neighbour = &nextTriangle->m_edge[1];
		hkVector4 edge01;
		edge01.setSub4(triangle->m_edge[0].m_vertex->m_position, triangle->m_edge[1].m_vertex->m_position);
		hkVector4 edge12;
		edge12.setSub4(triangle->m_edge[1].m_vertex->m_position, triangle->m_edge[2].m_vertex->m_position);
		triangle->m_normal.setCross(edge01, edge12);
		if (triangle->m_normal.lengthSquared3() == 0.0f)
			return HK_WINGED_EDGE_FAIL;
		triangle->m_normal.normalize3();
		triangle->m_distanceToOrigin = triangle->m_normal.dot3(triangle->m_edge[0].m_vertex->m_position);
		Vertex* nextBoundaryVertex = boundaryEdge->m_next->m_vertex;
		boundaryEdge = nextBoundaryVertex->m_referee;
		nextBoundaryVertex->m_referee = HK_NULL;
	}
	for (int triangleIndex = 0; triangleIndex < m_numTriangles; ++triangleIndex)
		m_triangles[triangleIndex].m_state = Triangle::HK_NOT_VISITED;
	for (int vertexIndex = 0; vertexIndex < m_numVertices; ++vertexIndex)
		m_vertex[vertexIndex].m_referee = HK_NULL;
	return lastBoundaryEdge == boundaryEdge ? HK_WINGED_EDGE_OK : HK_WINGED_EDGE_FAIL;
}

// Name src: TDU PDB. Was exact as a standalone donor port. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x009595A0 XB1.2.1 0x82887958 PC1.2 0x007B1930 PC1.1 0x0084C560 PC1.0 0x0084C450 XB1.0 ?.
hkWingedEdge::WingedEdgeStatus hkWingedEdge::patchInBoundaryToPointOfViewExpansion(int chainLength, Edge* edgeChain, Vertex* pointOfView)
{
	hkInplaceArray<Triangle*, MAX_TRIANGLES> triangles;
	allocateTriangles(triangles, chainLength);
	return initializePolytopeExpansion(triangles, chainLength, edgeChain, pointOfView);
}
