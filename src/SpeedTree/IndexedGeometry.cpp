// File src: OR PDB (W:/Altar/Oblivion/Sources/SpeedTree/IndexedGeometry.cpp).
///////////////////////////////////////////////////////////////////////  
//         Name: IndexedGeometry.cpp
//
//  *** INTERACTIVE DATA VISUALIZATION (IDV) PROPRIETARY INFORMATION ***
//
//      Copyright (c) 2001-2004 IDV, Inc.
//      All Rights Reserved.
//
//      IDV, Inc.
//      1233 Washington St. Suite 610
//      Columbia, SC 29201
//      Voice: (803) 799-1699
//      Fax:   (803) 931-0320
//      Web:   http://www.idvinc.com
//
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Interactive Data Visualization and may not 
//  be copied or disclosed except in accordance with the terms of that 
//  agreement.

#pragma warning (disable : 4786)
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include <math.h>
#include "SDK/FaceGen/binaryFile.hpp"
#include "SpeedTree/Debug.h"
#include "SpeedTree/Endian.h"
#include "SpeedTree/IndexedGeometry.h"
#include "SpeedTree/UpVector.h"
#include "SpeedTree/WindEngine.h"
#include <stdlib.h>
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FaceGen/BSFaceGenMorphData.h"
#include "SDK/FaceGen/FanControls.hpp"
#include <time.h>
using namespace std;

///////////////////////////////////////////////////////////////////////  
//  CIndexedGeometry::CIndexedGeometry definition

// Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00795FB0 XB1.2.1 ? PC1.2 0x00937B70 PC1.1 0x00946230 PC1.0 0x00945FC0 XB1.0 ?.
CIndexedGeometry::CIndexedGeometry(CWindEngine* pWindEngine, bool bRetainTexCoords) :
    m_bRetainTexCoords(bRetainTexCoords),
    m_bValid(true),
    m_eWindMethod(CSpeedTreeRT::WIND_NONE),
    m_pWindEngine(pWindEngine),
    m_nNumLodLevels(0),
    m_bVertexWeighting(false),
    m_bManualLighting(false),
    m_nVertexCounter(0),
    m_nStripCounter(0),
    m_nVertexSize(0),
    m_pVertexWindComputed(NULL),
    m_nVertexCounterLodLevel(0)
{
    st_assert(pWindEngine);
}

///////////////////////////////////////////////////////////////////////  
//  CIndexedGeometry::~CIndexedGeometry definition

// Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00797270 XB1.2.1 0x826AE088 PC1.2 0x00938E80 PC1.1 0x00946790 PC1.0 0x00946520 XB1.0 ?.
CIndexedGeometry::~CIndexedGeometry( )
{
    delete[] m_pVertexWindComputed;
    m_pVertexWindComputed = NULL;

    DeleteIndexData( );
}

///////////////////////////////////////////////////////////////////////  
//  CIndexedGeometry::CombineStrips definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (+std::; +,FaceGenAlloc<unsigned short>; +,FaceGenAlloc<int>).
// FUNCTION PC1.2.1 0x007977D0 XB1.2.1 0x826AE650 PC1.2 0x009393E0 PC1.1 0x00947270 PC1.0 0x00947000 XB1.0 ?.
void CIndexedGeometry::CombineStrips(bool bToggleFaceOrdering)
{
    // no need to concat empty strips
    if (GetVertexCount( ) > 0)
    {
        // these will replace the class member variables m_pNumStrips, m_pStripLengths, and m_pStrips
        vector<std::vector<unsigned short, FaceGenAlloc<unsigned short> > > vCompositeStripLengths(m_nNumLodLevels);
        vector<vector<unsigned short*> > vCompositeStrips(m_nNumLodLevels);
        vector<int, FaceGenAlloc<int> > vCompositeTriangleCounts(m_nNumLodLevels);

        // for each LOD level, concat the strips together as one
        for (unsigned short usLod = 0; usLod < m_nNumLodLevels; ++usLod)
        {
            // how many indexes are there for this LOD?
            int nCompositeLength = 0;
			unsigned short usStrip;
            for (usStrip = 0; usStrip < GetNumStrips(usLod); ++usStrip)
                nCompositeLength += m_vStripLengths[usLod][usStrip];

            if (nCompositeLength > 0)
            {
                // more indices between the strips
                if (bToggleFaceOrdering)
                {
                    // need to stitch with different number of vertices for correct 2-sided lighting
                    for (usStrip = 0; usStrip < GetNumStrips(usLod) - 1; ++usStrip)
                    {
                        unsigned short usStripLength = m_vStripLengths[usLod][usStrip];
                        if (usStripLength % 2 == 0)
                            nCompositeLength += 2;
                        else
                            nCompositeLength += 3;
                    }
                }
                else
                {
                    // add four more indexes between each individual strip
                    int nNumStrips = GetNumStrips(usLod);
                    if (nNumStrips > 0)
                        nNumStrips--;
                    nCompositeLength += 2 * nNumStrips;
                }

                // make new composite strip
                unsigned short* pCompositeStrip = new unsigned short[nCompositeLength];
                unsigned short* pStripPointer = pCompositeStrip;
                for (usStrip = 0; usStrip < GetNumStrips(usLod); ++usStrip)
                {
                    // copy the strip
                    unsigned short usStripLength = m_vStripLengths[usLod][usStrip];
                    memcpy(pStripPointer, m_vStrips[usLod][usStrip], usStripLength * sizeof(unsigned short));
                    pStripPointer += usStripLength; 

                    // don't bridge if this is the last strip
                    if (usStrip < GetNumStrips(usLod) - 1)
                    {
                        if (bToggleFaceOrdering)
                        {
                            // need to stitch with different number of vertices for correct 2-sided lighting
                            if (usStripLength % 2 == 0)
                            {
                                // add last vertex again
                                *pStripPointer++ = m_vStrips[usLod][usStrip][usStripLength - 1];

                                // add first vertex of next strip
                                unsigned short x = m_vStrips[usLod][usStrip + 1][0];
                                *pStripPointer++ = x;
                            }
                            else
                            {
                                // add last vertex again, twice
                                *pStripPointer++ = m_vStrips[usLod][usStrip][usStripLength - 1];
                                *pStripPointer++ = m_vStrips[usLod][usStrip][usStripLength - 1];

                                // add first vertex of next strip 
                                unsigned short x = m_vStrips[usLod][usStrip + 1][0];
                                *pStripPointer++ = x;
                            }
                        }
                        else
                        {
                            // add last vertex again
                            *pStripPointer++ = m_vStrips[usLod][usStrip][usStripLength - 1];

                            // add first vertex of next strip
                            unsigned short x = m_vStrips[usLod][usStrip + 1][0];
                            *pStripPointer++ = x;
                        }
                    }
                }

                // force values to reflect single strip data
                vCompositeStripLengths[usLod].push_back(static_cast<unsigned short>(nCompositeLength));
                vCompositeStrips[usLod].push_back(pCompositeStrip);
                vCompositeTriangleCounts[usLod] = nCompositeLength - 2;
            }
            else
            {
                vCompositeStripLengths[usLod].clear( );
                vCompositeStrips[usLod].clear( );
                vCompositeTriangleCounts[usLod] = 0;
            }
        }

        // remove all of the old separate strips
        DeleteIndexData( );

        // replace member vars with new composite strip data
        m_vStripLengths = vCompositeStripLengths;
        m_vStrips = vCompositeStrips;
        m_vTriangleCounts = vCompositeTriangleCounts;
    }
}

///////////////////////////////////////////////////////////////////////  
//  CIndexedGeometry::ComputeExtents definition

// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007947A0 XB1.2.1 0x826AA530 PC1.2 0x00935FC0 PC1.1 0x009444C0 PC1.0 0x009441F0 XB1.0 ?.
void CIndexedGeometry::ComputeExtents(CRegion& cExtents) const
{
    unsigned short usVertexCount = GetVertexCount( );
    for (int i = 0; i < usVertexCount; ++i)
    {
        const float* pCoord = GetVertexCoord(i);
        CVec3 cCoord(pCoord[0], pCoord[1], pCoord[2]);

        // operator^ expands cExtents to include cCoord
        cExtents = cExtents ^ cCoord;
    }
}

///////////////////////////////////////////////////////////////////////  
//  CIndexedGeometry::SetNumLodLevels definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00798090 XB1.2.1 0x826AEF68 PC1.2 0x00939CA0 PC1.1 0x009477B0 PC1.0 0x00947540 XB1.0 ?.
void CIndexedGeometry::SetNumLodLevels(unsigned short nLevels)
{
    m_vStripLengths.clear( );
    m_vStrips.clear( );
    m_vTriangleCounts.clear( );

    m_nNumLodLevels = nLevels;

    m_vStripLengths.resize(nLevels);
    m_vStrips.resize(nLevels);
    m_vTriangleCounts.resize(nLevels);

    for (int i = 0; i < nLevels; ++i)
        m_vTriangleCounts[i] = 0;
}

///////////////////////////////////////////////////////////////////////  
//  CIndexedGeometry::Transform definition

// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (restructured).
// FUNCTION PC1.2.1 0x007948C0 XB1.2.1 0x826AA600 PC1.2 0x009360E0 PC1.1 0x00944590 PC1.0 0x009442C0 XB1.0 ?.
void CIndexedGeometry::Transform(const CTransform& cTransform)
{
    unsigned short usVertexCount = GetVertexCount( );
    for (int i = 0; i < usVertexCount; ++i)
    {
        // transform coordinates
        float* pCoord = const_cast<float*>(GetVertexCoord(i));
        // 1.0 x87 term order wants Set() rather than the 3-float ctor (0.793 -> 0.934).
        CVec3 cCoord;
        cCoord.Set(pCoord[0], pCoord[1], pCoord[2]);
        cCoord = cCoord * cTransform;
        memcpy(pCoord, cCoord.m_afData, 3 * sizeof(float));

        // orig coordinates are used as a basis for wind computations,
        // need to transform those too, if they are being used
        if (m_bVertexWeighting &&
            !m_vOrigCoords.empty( ))
        {
            float* pOrigCoord = const_cast<float*>(GetOrigVertexCoord(i));
            cCoord.Set(pOrigCoord[0], pOrigCoord[1], pOrigCoord[2]);
            cCoord = cCoord * cTransform;
            memcpy(pOrigCoord, cCoord.m_afData, 3 * sizeof(float));
        }
    }
}

///////////////////////////////////////////////////////////////////////  
//  CIndexedGeometry::AddStrip definition

// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00796100 XB1.2.1 0x826AC900 PC1.2 0x00937CC0 PC1.1 0x00945CF0 PC1.0 0x00945A40 XB1.0 ?.
void CIndexedGeometry::AddStrip(unsigned short nLodLevel, unsigned short* pStrip, unsigned short nStripLength)
{
    st_assert(nLodLevel < m_nNumLodLevels);
    st_assert(pStrip);

    // record strip length
    m_vStripLengths[nLodLevel].resize(m_nStripCounter + 1);
    m_vStripLengths[nLodLevel][m_nStripCounter] = nStripLength;

    // record strip pointer
    m_vStrips[nLodLevel].resize(m_nStripCounter + 1);
    m_vStrips[nLodLevel][m_nStripCounter] = pStrip;

    // record triangle count
    m_vTriangleCounts[nLodLevel] += nStripLength - 2;
}

///////////////////////////////////////////////////////////////////////  
//  CIndexedGeometry::AddVertexColor definition

// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00796230 XB1.2.1 ? PC1.2 0x00937DF0 PC1.1 0x00945D70 PC1.0 0x00945AC0 XB1.0 ?.
void CIndexedGeometry::AddVertexColor(const float* pColor)
{
    st_assert(pColor);

    // convert the 4-float value into a single unsigned int
    unsigned int ulColor = EndianSwap32(ColorFloatsToLong(pColor));

    // store new color
    m_vColors.push_back(ulColor);
}

///////////////////////////////////////////////////////////////////////  
//  CIndexedGeometry::AddVertexCoord definition

// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00796260 XB1.2.1 0x826ACB78 PC1.2 0x00937E20 PC1.1 0x00945DD0 PC1.0 0x00945B20 XB1.0 ?.
void CIndexedGeometry::AddVertexCoord(const float* pCoord)
{
    st_assert(pCoord);

    // adjust for current up vector
    float afNewCoord[3];
    Assign3d(afNewCoord, pCoord);

    // store new coordinate
    m_vCoords.push_back(afNewCoord[0]);
    m_vCoords.push_back(afNewCoord[1]);
    m_vCoords.push_back(afNewCoord[2]);

    // if using CPU-based wind we need to have a copy of the coordinates that are
    // unaffected by wind
    if (m_bVertexWeighting &&
        m_eWindMethod == CSpeedTreeRT::WIND_CPU)
    {
        m_vOrigCoords.push_back(afNewCoord[0]);
        m_vOrigCoords.push_back(afNewCoord[1]);
        m_vOrigCoords.push_back(afNewCoord[2]);
    }
}

///////////////////////////////////////////////////////////////////////  
//  CIndexedGeometry::AddVertexNormal definition
// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007962F0 XB1.2.1 0x826ACC30 PC1.2 0x00937EB0 PC1.1 0x00945E60 PC1.0 0x00945BB0 XB1.0 ?.
void CIndexedGeometry::AddVertexNormal(const float* pNormal)
{
    st_assert(pNormal);

    // store new normal
    m_vNormals.push_back(pNormal[0]);
    m_vNormals.push_back(pNormal[1]);
    m_vNormals.push_back(pNormal[2]);
}

///////////////////////////////////////////////////////////////////////  
//  CIndexedGeometry::AddVertexTexCoord0 definition

// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00796320 XB1.2.1 0x826ACC88 PC1.2 0x00937EE0 PC1.1 0x00945E90 PC1.0 0x00945BE0 XB1.0 ?.
void CIndexedGeometry::AddVertexTexCoord0(const float* pTexCoord, short sIndex)
{
    st_assert(pTexCoord);

    // texture coordinates are randomly accessed by the CFrondEngine class, so
    // we put some code here to compensate
    if (m_nVertexCounter == m_vTexCoords0.size( ) / 2)
    {
        m_vTexCoords0.resize(m_vTexCoords0.size( ) + 2);
        if (sIndex > -1 &&
            m_bRetainTexCoords)
        {
            m_vTexIndices0.resize(m_vTexIndices0.size( ) + 1);
            m_vOrigTexCoords0.resize(m_vOrigTexCoords0.size( ) + 2);
        }
    }

    // Copies of the texture coordinates and texture indices are used to facilitate functions
    // that exist solely for use in SpeedTreeCAD, SpeedTreeMAX, and SpeedTreeMAYA.  There's
    // pretty much no reason the end user will need to access these.
    if (sIndex > -1 &&
        m_bRetainTexCoords)
    {
        m_vTexIndices0[m_nVertexCounter] = static_cast<unsigned char>(sIndex);
        m_vOrigTexCoords0[m_nVertexCounter * 2] = pTexCoord[0];
        m_vOrigTexCoords0[m_nVertexCounter * 2 + 1] = pTexCoord[1];
    }

    // store the new texture coords
    m_vTexCoords0[m_nVertexCounter * 2] = pTexCoord[0];
    m_vTexCoords0[m_nVertexCounter * 2 + 1] = CSpeedTreeRT::GetTextureFlip( ) ? -pTexCoord[1] : pTexCoord[1];
}

///////////////////////////////////////////////////////////////////////  
//  CIndexedGeometry::AddVertexTexCoord1 definition

// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007964F0 XB1.2.1 0x826ACEB0 PC1.2 0x009380B0 PC1.1 0x00945FB0 PC1.0 0x00945D00 XB1.0 ?.
void CIndexedGeometry::AddVertexTexCoord1(const float* pTexCoord)
{
    st_assert(pTexCoord);

    // store the new texture coords
    m_vTexCoords1.push_back(pTexCoord[0]);
    if (CSpeedTreeRT::GetTextureFlip( ))
        m_vTexCoords1.push_back(-pTexCoord[1]);
    else
        m_vTexCoords1.push_back(pTexCoord[1]);
}

///////////////////////////////////////////////////////////////////////  
//  CIndexedGeometry::AddVertexWind definition

// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00796540 XB1.2.1 0x826ACF20 PC1.2 0x00938100 PC1.1 0x00946000 PC1.0 0x00945D50 XB1.0 ?.
void CIndexedGeometry::AddVertexWind(float fWindWeight, unsigned char ucWindMatrixIndex)
{
    // computed values are opposite of those needed by the app
    fWindWeight = 1.0f - fWindWeight;
    
    // chWindMatrixIndex spans a wide range of matrices, mod it down to size
    unsigned int nStartingMatrix = 0, nMatrixSpan = 1;
    m_pWindEngine->GetLocalMatrices(nStartingMatrix, nMatrixSpan);
    ucWindMatrixIndex = static_cast<unsigned char>(nStartingMatrix + ucWindMatrixIndex % nMatrixSpan);

    // store the attributes
    m_vWindWeights.push_back(fWindWeight);
    m_vWindMatrixIndices.push_back(ucWindMatrixIndex);
}

///////////////////////////////////////////////////////////////////////  
//  CIndexedGeometry::AddVertexTangent definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00796590 XB1.2.1 0x826ACF98 PC1.2 0x00938150 PC1.1 0x00946050 PC1.0 0x00945DA0 XB1.0 ?.
void CIndexedGeometry::AddVertexTangent(const float* pTangent)
{
    st_assert(pTangent);

    float afAdjustedTangent[3];
    Assign3d(afAdjustedTangent, pTangent);

    m_vTangents.push_back(afAdjustedTangent[0]);
    m_vTangents.push_back(afAdjustedTangent[1]);
    m_vTangents.push_back(afAdjustedTangent[2]);
}

///////////////////////////////////////////////////////////////////////  
//  CIndexedGeometry::AddVertexBinormal definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007965E0 XB1.2.1 0x826AD000 PC1.2 0x009381A0 PC1.1 0x009460A0 PC1.0 0x00945DF0 XB1.0 ?.
void CIndexedGeometry::AddVertexBinormal(const float* pBinormal)
{
    st_assert(pBinormal);

    float afAdjustedBinormal[3];
    Assign3d(afAdjustedBinormal, pBinormal);

    m_vBinormals.push_back(afAdjustedBinormal[0]);
    m_vBinormals.push_back(afAdjustedBinormal[1]);
    m_vBinormals.push_back(afAdjustedBinormal[2]);
}

///////////////////////////////////////////////////////////////////////  
//  CIndexedGeometry::ResetStripCounter definition

// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00794A90 XB1.2.1 0x826AA800 PC1.2 0x009362B0 PC1.1 0x00944140 PC1.0 0x00943EA0 XB1.0 ?.
void CIndexedGeometry::ResetStripCounter(unsigned short nLodLevel)
{
//    st_assert(nLodLevel < m_nNumLodLevels);

    m_nVertexCounterLodLevel = nLodLevel; 
    m_nStripCounter = 0;
    m_vTriangleCounts[nLodLevel] = 0;
}

///////////////////////////////////////////////////////////////////////  
//  CIndexedGeometry::GetStrip definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
unsigned short* CIndexedGeometry::GetStrip(unsigned short nLodLevel, unsigned short& nStripLength) const
{
    st_assert(nLodLevel < m_nNumLodLevels);
    st_assert(m_nStripCounter < GetNumStrips(nLodLevel));

    nStripLength = m_vStripLengths[nLodLevel][m_nStripCounter];

    return m_vStrips[nLodLevel][m_nStripCounter];
}

///////////////////////////////////////////////////////////////////////  
//  CIndexedGeometry::GetStripsPointer definition

// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
unsigned short** CIndexedGeometry::GetStripsPointer(unsigned short nLodLevel) const
{
    st_assert(nLodLevel < m_nNumLodLevels);

    if (!m_vStrips[nLodLevel].empty())
        return const_cast<unsigned short**>(&(m_vStrips[nLodLevel][0]));

    return 0;
}

///////////////////////////////////////////////////////////////////////  
//  CIndexedGeometry::GetTriangleCount definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
unsigned int CIndexedGeometry::GetTriangleCount(unsigned short nLodLevel) const
{
    st_assert(nLodLevel < m_nNumLodLevels);

    return m_vTriangleCounts[nLodLevel];
}

///////////////////////////////////////////////////////////////////////  
//  CIndexedGeometry::ComputeWindEffect definition
//
//  This is the code for the CPU branch wind solution.  It takes two 
//  points per vertex: the original vertex, and that vertex multiplied
//  times the appropriate wind matrix, and then interpolates between them
//  based on the wind weight value (0.0 to 1.0).

// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00794AE0 XB1.2.1 0x826AA840 PC1.2 0x00936300 PC1.1 0x009441A0 PC1.0 0x00943F00 XB1.0 ?.
bool CIndexedGeometry::ComputeWindEffect(unsigned short nLodLevel)
{
    st_assert(m_bVertexWeighting);
    st_assert(m_pWindEngine);

    bool bGeometryUpdated = false;
    if (!IsValid( ))
    {
        unsigned short usVertexCount = GetVertexCount( );
        if (!m_pVertexWindComputed)
            m_pVertexWindComputed = new bool[usVertexCount];
        for (int i = 0; i < usVertexCount; ++i)
            m_pVertexWindComputed[i] = false; // makes sure we don't recompute any vertex

        CVec3 cFullWindEffect, cInterpWindEffect;
        for (int nStrip = 0; nStrip < GetNumStrips(nLodLevel); ++nStrip)
        {
            for (int nVertex = 0; nVertex < m_vStripLengths[nLodLevel][nStrip]; ++nVertex)
            {
                unsigned short nIndex = m_vStrips[nLodLevel][nStrip][nVertex];
                if (!m_pVertexWindComputed[nIndex])
                {
                    float fWeight = m_vWindWeights[nIndex];
                    float* pOrigCoord = &(m_vOrigCoords[0]) + 3 * nIndex;

                    cFullWindEffect.Set(pOrigCoord[0], pOrigCoord[1], pOrigCoord[2]);
                    unsigned short usWindGroup = m_vWindMatrixIndices[nIndex];
                    cFullWindEffect = cFullWindEffect * m_pWindEngine->GetWindMatrix(usWindGroup);
                    cInterpWindEffect.Set(VecInterpolate(pOrigCoord[0], cFullWindEffect[0], fWeight),
                                          VecInterpolate(pOrigCoord[1], cFullWindEffect[1], fWeight),
                                          VecInterpolate(pOrigCoord[2], cFullWindEffect[2], fWeight));

                    memcpy(&(m_vCoords[0]) + nIndex * 3, cInterpWindEffect.m_afData, 3 * sizeof(float));

                    m_pVertexWindComputed[nIndex] = true;
                }
            }
        }

        Validate( );
        bGeometryUpdated = true;
    }

    return bGeometryUpdated;
}

///////////////////////////////////////////////////////////////////////  
//  CIndexedGeometry::DeleteLodStrip definition

// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00794630 XB1.2.1 ? PC1.2 0x00935E50 PC1.1 0x009443C0 PC1.0 0x00944120 XB1.0 ?.
void CIndexedGeometry::DeleteLodStrip(unsigned short usLodLevel)
{
    st_assert(usLodLevel < m_nNumLodLevels);

    for (int i = 0; i < GetNumStrips(usLodLevel); ++i)
    {
        delete[] m_vStrips[usLodLevel][i];
        m_vStrips[usLodLevel][i] = NULL;
    }
}

///////////////////////////////////////////////////////////////////////  
//  CIndexedGeometry::DeleteIndexData definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007969B0 XB1.2.1 0x826AD420 PC1.2 0x009385C0 PC1.1 0x00946370 PC1.0 0x00946100 XB1.0 ?.
void CIndexedGeometry::DeleteIndexData(void)
{
    for (unsigned int i = 0; i < m_vStrips.size( ); ++i)
    {
        for (unsigned int j = 0; j < m_vStrips[i].size( ); ++j)
        {
            delete[] m_vStrips[i][j];
            m_vStrips[i][j] = NULL;
        }
        m_vStrips[i].clear( );
    }
    m_vStrips.clear( );
}

///////////////////////////////////////////////////////////////////////  
//  CIndexedGeometry::GetVertexCoord definition

// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00794730 XB1.2.1 0x826AA4C0 PC1.2 0x00935F50 PC1.1 0x00944440 PC1.0 0x009441A0 XB1.0 ?.
const float* CIndexedGeometry::GetVertexCoord(unsigned int nVertexIndex) const
{
    st_assert(nVertexIndex < m_vCoords.size( ) / 3);

    return &(m_vCoords[0]) + nVertexIndex * 3;
}

///////////////////////////////////////////////////////////////////////  
//  CIndexedGeometry::GetVertexTexCoord0 definition

// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00794760 XB1.2.1 0x826AA4F8 PC1.2 0x00935F80 PC1.1 0x00944450 PC1.0 0x009441B0 XB1.0 ?.
const float* CIndexedGeometry::GetVertexTexCoord0(unsigned int nVertexIndex) const
{
    st_assert(nVertexIndex < m_vTexCoords0.size( ) / 2);

    return &(m_vTexCoords0[nVertexIndex * 2]);
}

///////////////////////////////////////////////////////////////////////  
//  CIndexedGeometry::GetOrigVertexCoord definition

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const float* CIndexedGeometry::GetOrigVertexCoord(unsigned int nVertexIndex) const
{
    st_assert(nVertexIndex < m_vOrigCoords.size( ) / 3);

    return &(m_vOrigCoords[0]) + nVertexIndex * 3;
}

///////////////////////////////////////////////////////////////////////  
//  CIndexedGeometry::ChangeTexCoord definition

// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00796630 XB1.2.1 0x826AD068 PC1.2 0x009381F0 PC1.1 0x009460F0 PC1.0 0x00945E40 XB1.0 ?.
void CIndexedGeometry::ChangeTexCoord(unsigned char chChangedMapIndex, float* pNewTexCoords)
{
    st_assert(m_bRetainTexCoords);

    if (chChangedMapIndex == m_vTexIndices0[m_nVertexCounter])
    {
        float afTexCoords[2] = 
        {
            VecInterpolate(pNewTexCoords[2], pNewTexCoords[0], m_vOrigTexCoords0[m_nVertexCounter * 2]),
            VecInterpolate(pNewTexCoords[5], pNewTexCoords[1], m_vOrigTexCoords0[m_nVertexCounter * 2 + 1])
        };

        if (CSpeedTreeRT::GetTextureFlip( ))
            afTexCoords[1] = -afTexCoords[1];

        AddVertexTexCoord0(afTexCoords);
    }
}

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00788B10 XB1.2.1 0x8269C130 PC1.2 0x005571C0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00794E00 XB1.2.1 0x826AABE0 PC1.2 0x00936620 PC1.1 0x009440C0 PC1.0 0x00943DF0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00794E50 XB1.2.1 0x826AAC38 PC1.2 0x00936670 PC1.1 0x009440F0 PC1.0 0x00943E20 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00794E80 XB1.2.1 0x826AAC88 PC1.2 0x00936780 PC1.1 0x00944490 PC1.0 0x009441C0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00794EE0 XB1.2.1 ? PC1.2 0x009366D0 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00794F40 XB1.2.1 0x826AAD80 PC1.2 0x00936730 PC1.1 F0x009557F0 PC1.0 F0x0094FBA0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00794F90 XB1.2.1 ? PC1.2 0x009367B0 PC1.1 0x00944710 PC1.0 0x00944440 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x009CBF70 XB1.2.1 ? PC1.2 0x009D4C40 PC1.1 0x00997110 PC1.0 0x00996E30 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x009CBF90 XB1.2.1 ? PC1.2 0x009D4C60 PC1.1 0x00997120 PC1.0 0x00996E40 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00794E30 XB1.2.1 ? PC1.2 0x00936650 PC1.1 0x00944040 PC1.0 0x00943DD0 XB1.0 ?.


// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00795A40 XB1.2.1 0x826AC3F8 PC1.2 0x00937570 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A3620 XB1.2.1 0x826A1D18 PC1.2 0x00945580 PC1.1 0x009412D0 PC1.0 0x00941080 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00796730 XB1.2.1 0x826AD180 PC1.2 0x009382F0 PC1.1 0x00945B10 PC1.0 0x00945860 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00796790 XB1.2.1 0x826AD210 PC1.2 0x00938350 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// FUNCTION PC1.2.1 0x007974F0 XB1.2.1 0x826AE2C0 PC1.2 0x00939100 PC1.1 0x00947050 PC1.0 0x00946DE0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00797570 XB1.2.1 0x826AE2C0 PC1.2 0x00939180 PC1.1 0x009470B0 PC1.0 0x00946E40 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007945B0 XB1.2.1 0x826AA368 PC1.2 0x00935DD0 PC1.1 0x00944170 PC1.0 0x00943ED0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007975F0 XB1.2.1 0x826AE508 PC1.2 0x00939200 PC1.1 0x00947110 PC1.0 0x00946EA0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00796FE0 XB1.2.1 0x826ADDA0 PC1.2 0x00938BF0 PC1.1 0x00946B10 PC1.0 0x009468A0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007976E0 XB1.2.1 ? PC1.2 0x009392F0 PC1.1 0x009471C0 PC1.0 0x00946F50 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00796BC0 XB1.2.1 0x826AD678 PC1.2 0x009387D0 PC1.1 0x009465D0 PC1.0 0x00946360 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00796D10 XB1.2.1 0x826AD898 PC1.2 0x00938920 PC1.1 0x00946470 PC1.0 0x00946200 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00796E60 XB1.2.1 ? PC1.2 0x00938A70 PC1.1 0x009469B0 PC1.0 0x00946740 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00796F20 XB1.2.1 ? PC1.2 0x00938B30 PC1.1 0x00946A60 PC1.0 0x009467F0 XB1.0 ?.

// Template code the callers above emit, named by their call sites.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x0078D4E0 XB1.2.1 0x826A2D98 PC1.2 0x0092EC90 PC1.1 0x0093D910 PC1.0 0x0093D7B0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 F0x00790B90 XB1.2.1 ? PC1.2 F0x005573C0 PC1.1 F0x00949AF0 PC1.0 F0x009498B0 XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00795050 XB1.2.1 0x826AAEC0 PC1.2 0x009368A0 PC1.1 0x00944800 PC1.0 0x00944530 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007952B0 XB1.2.1 0x826AB618 PC1.2 0x00936B00 PC1.1 0x00944D10 PC1.0 0x00944A40 XB1.0 ?.

// FUNCTION PC1.2.1 0x00795480 XB1.2.1 0x826AB9A0 PC1.2 0x00936CD0 PC1.1 0x00945010 PC1.0 0x00944D40 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007956B0 XB1.2.1 0x826ABF38 PC1.2 0x00937220 PC1.1 0x00945640 PC1.0 0x00945370 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00795720 XB1.2.1 0x826ABFA0 PC1.2 0x00937290 PC1.1 0x009456F0 PC1.0 0x00945420 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007958D0 XB1.2.1 0x826AC1A8 PC1.2 0x00937400 PC1.1 0x00945780 PC1.0 0x009454B0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00795990 XB1.2.1 0x826AC2D0 PC1.2 0x009374C0 PC1.1 0x00945810 PC1.0 0x00945540 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00795C30 XB1.2.1 0x826AC4D8 PC1.2 0x009377A0 PC1.1 F0x00941730 PC1.0 F0x009414E0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00795CA0 XB1.2.1 0x826AC628 PC1.2 0x00937810 PC1.1 0x009453A0 PC1.0 0x009450D0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00795CE0 XB1.2.1 0x826AC680 PC1.2 0x00937850 PC1.1 0x00945360 PC1.0 0x00945090 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00795D20 XB1.2.1 ? PC1.2 0x00937890 PC1.1 0x009458C0 PC1.0 0x009455F0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00795D50 XB1.2.1 0x826AD360 PC1.2 0x009378F0 PC1.1 0x00945C60 PC1.0 0x009459B0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00795E00 XB1.2.1 0x826AC6D8 PC1.2 0x00937A50 PC1.1 F0x009458F0 PC1.0 F0x00945620 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007967F0 XB1.2.1 ? PC1.2 0x009383B0 PC1.1 0x00946210 PC1.0 0x00945FA0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00796820 XB1.2.1 ? PC1.2 0x009383E0 PC1.1 0x009461F0 PC1.0 F0x00945FA0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00796850 XB1.2.1 0x826AD2A0 PC1.2 0x00938410 PC1.1 0x0094CEC0 PC1.0 0x00945F40 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00796890 XB1.2.1 0x826AD300 PC1.2 0x00938450 PC1.1 F0x0094CEC0 PC1.0 F0x00945F40 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007968D0 XB1.2.1 ? PC1.2 0x00938490 PC1.1 0x00946760 PC1.0 0x009464F0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00796910 XB1.2.1 ? PC1.2 0x00938510 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00796940 XB1.2.1 ? PC1.2 0x00938540 PC1.1 0x009453E0 PC1.0 0x00945110 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x0079BF40 XB1.2.1 ? PC1.2 0x009379A0 PC1.1 0x0094B260 PC1.0 0x0094B000 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x0079EBB0 XB1.2.1 0x826B7230 PC1.2 0x00940AD0 PC1.1 0x00946DB0 PC1.0 0x00946B40 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A3280 XB1.2.1 0x8269EE08 PC1.2 0x00945280 PC1.1 0x00950920 PC1.0 0x00950710 XB1.0 ?.

// Template code the callers above emit, named by their call sites.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x0078C860 XB1.2.1 0x826A1C40 PC1.2 0x0092E010 PC1.1 0x0093B280 PC1.0 0x0093B120 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 F0x00790B90 XB1.2.1 ? PC1.2 F0x005573C0 PC1.1 F0x00949AF0 PC1.0 F0x009498B0 XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007950A0 XB1.2.1 0x826AB228 PC1.2 0x009368F0 PC1.1 0x00944850 PC1.0 0x00944580 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00795510 XB1.2.1 0x826ABA50 PC1.2 0x00936E90 PC1.1 0x00945220 PC1.0 0x00944F50 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00795630 XB1.2.1 ? PC1.2 0x00936FB0 PC1.1 - PC1.0 - XB1.0 ?.
#ifndef VIBLIVION
template void std::vector<unsigned short, FaceGenAlloc<unsigned short> >::swap(std::vector<unsigned short, FaceGenAlloc<unsigned short> >&);
#endif

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00795840 XB1.2.1 0x826AC0C8 PC1.2 0x00937370 PC1.1 F0x009412D0 PC1.0 F0x00941080 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00795AD0 XB1.2.1 ? PC1.2 0x00937600 PC1.1 0x00945990 PC1.0 0x009456C0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00795B80 XB1.2.1 ? PC1.2 0x009376B0 PC1.1 0x009458F0 PC1.0 0x00945620 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00795ED0 XB1.2.1 0x826B4200 PC1.2 0x0093DF60 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00796980 XB1.2.1 ? PC1.2 0x00940680 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x0079BE50 XB1.2.1 ? PC1.2 0x009378C0 PC1.1 0x0094A9B0 PC1.0 0x0094A770 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x0079E3C0 XB1.2.1 0x826AD3C0 PC1.2 0x009384D0 PC1.1 0x0094CF70 PC1.0 0x0094CCD0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 F0x00790B90 XB1.2.1 ? PC1.2 F0x005573C0 PC1.1 F0x00949AF0 PC1.0 F0x009498B0 XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00795260 XB1.2.1 0x826AB590 PC1.2 0x00936AB0 PC1.1 0x00944CC0 PC1.0 0x009449F0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 F0x00790B90 XB1.2.1 ? PC1.2 F0x005573C0 PC1.1 F0x00949AF0 PC1.0 F0x009498B0 XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A8E20 XB1.2.1 0x826C15D0 PC1.2 0x0094AD10 PC1.1 0x00955C00 PC1.0 0x009559C0 XB1.0 ?.
#ifndef VIBLIVION
template std::vector<int>::vector(size_type);
#endif

// FUNCTION PC1.2.1 0x007A3580 XB1.2.1 ? PC1.2 0x0093D050 PC1.1 0x00950C20 PC1.0 0x00950A10 XB1.0 ?.

// 1.0/1.1 unfolded template copies.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00944AE0 PC1.0 0x00944810 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x009450D0 PC1.0 0x00944E00 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00945460 PC1.0 0x00945190 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00945A90 PC1.0 0x009457C0 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00945AC0 PC1.0 0x009457F0 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00945BC0 PC1.0 0x00945910 XB1.0 ?.

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00947780 PC1.0 0x00947510 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00947750 PC1.0 0x009474E0 XB1.0 ?.

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x009461E0 PC1.0 0x00945F30 XB1.0 ?.
