// File src: OR PDB (W:/Altar/Oblivion/Sources/SpeedTree/LibSpline_Source/IdvSpline.cpp).
//         Name: IdvSpline.cpp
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
#include "../Debug.h"
#include "../LibRandom_Source/IdvRandom.h"
#include <algorithm>
#include "Types.h"
#include <fstream>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitter.h"
#include <locale>
#include <map>
#include <math.h>
#include <new>
#include "SDK/FaceGen/binaryFile.hpp"
#include "SpeedTree/LibSpline_Source/IdvSpline.h"
#include <stdexcept>
#include <stdlib.h>
#include <streambuf>
#include <string>
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FaceGen/BSFaceGenMorphData.h"
#include "SDK/FaceGen/FanControls.hpp"
#include <time.h>
#include <vector>

using namespace std;
// INIT PC1.2.1 0x00A10C00 XB1.2.1 ? PC1.2 0x00A0C9B0 PC1.1 0x009EECA0 PC1.0 0x009DD650 XB1.0 ?.
// DEST PC1.2.1 0x00A26E30 XB1.2.1 0x82A227E0 PC1.2 0x00A275D0 PC1.1 0x009FB540 PC1.0 0x009E9ED0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B4296C XB1.2.1 0x82A87060 PC1.2 0x00BA69C8 PC1.1 0x00B6D9D8 PC1.0 0x00B53D48 XB1.0 ?. Name src: SpeedTreeRT 1.6.0
static map<string, CIdvBezierSpline*> g_mSplineCache;

///////////////////////////////////////////////////////////////////////  
//  CIdvBezierSpline::CIdvBezierSpline

// Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00785BE0 XB1.2.1 ? PC1.2 0x00926F40 PC1.1 0x00936AA0 PC1.0 0x00936940 XB1.0 ?.
CIdvBezierSpline::CIdvBezierSpline( ) :
    m_fMin(0.0f),
    m_fMax(1.0f),
    m_fVariance(0.0f)
{
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBezierSpline::CIdvBezierSpline

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
CIdvBezierSpline::CIdvBezierSpline(const string& strInput)
{
    CIdvBezierSpline* pLookup = g_mSplineCache[strInput];
    if (!pLookup)
    {
        Parse(strInput);
        CreateEvenlySpacedPoints(c_nNumEvalPoints);

        CIdvBezierSpline* pCachedCopy = new CIdvBezierSpline(*this);
        g_mSplineCache[strInput] = pCachedCopy;
    }
    else
        *this = *pLookup;
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBezierSpline::CIdvBezierSpline

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
CIdvBezierSpline::CIdvBezierSpline(const CIdvBezierSpline& cRight)
{
    *this = cRight;
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBezierSpline::CIdvBezierSpline

// Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00784B60 XB1.2.1 0x82697510 PC1.2 0x00925E50 PC1.1 0x00935900 PC1.0 0x009357A0 XB1.0 ?.
CIdvBezierSpline::~CIdvBezierSpline( )
{
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBezierSpline::ClearCache

// Name & args src: SpeedTreeRT 1.6.0. Locals src: FNV PDB. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00785D30 XB1.2.1 0x82699190 PC1.2 0x00927090 PC1.1 0x00936BF0 PC1.0 0x00936A90 XB1.0 ?.
void CIdvBezierSpline::ClearCache(void)
{
    for (map<string, CIdvBezierSpline*>::iterator i = g_mSplineCache.begin( ); i != g_mSplineCache.end( ); ++i)
    {
        delete i->second;
        i->second = NULL;
    }

    g_mSplineCache.clear( );
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBezierSpline::Evaluate

// Name & args & locals src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00784210 XB1.2.1 0x826969D8 PC1.2 0x00925380 PC1.1 0x009350E0 PC1.0 0x00934EF0 XB1.0 ?.
float CIdvBezierSpline::Evaluate(float fPercent) const
{
    float fValue = 0.0f;

    if (m_vEvenlySpacedPoints.size( ) == c_nNumEvalPoints)
    {
        // new way, interpolated
        int $TSS0 = int(fPercent * float(c_nNumEvalPoints - 1));
        if ($TSS0 == c_nNumEvalPoints - 1)
        {
            fValue = m_vEvenlySpacedPoints[$TSS0][1];
        }
        else
        {
            float fInterpPercent = (fPercent - ($TSS0 * c_fEvalPointSpacing)) / c_fEvalPointSpacing;
            fValue = VecInterpolate(m_vEvenlySpacedPoints[$TSS0][1], m_vEvenlySpacedPoints[$TSS0 + 1][1], fInterpPercent);
        }

        fValue = fValue * (m_fMax - m_fMin) + m_fMin;

        // GLOBAL PC1.2.1 0x00B42960 XB1.2.1 ? PC1.2 0x00BA69BC PC1.1 0x00B6D9CC PC1.0 0x00B53D3C XB1.0 ? `CIdvBezierSpline::Evaluate'::`10'::$S1. Name src: EXE
        // GLOBAL PC1.2.1 0x00B4295D XB1.2.1 ? PC1.2 0x00BA69B8 PC1.1 0x00B6D9C8 PC1.0 0x00B53D38 XB1.0 ? `CIdvBezierSpline::Evaluate'::`10'::cRandom. Name src: SpeedTreeRT
        // Name src: EXE.
        // FUNCTION PC1.2.1 0x00A26E10 XB1.2.1 ? PC1.2 0x00A275B0 PC1.1 0x009FB520 PC1.0 0x009E9EB0 XB1.0 ?.
        static CIdvRandom cRandom;
        fValue += static_cast<float>(cRandom.GetUniform(-m_fVariance, m_fVariance));
    }
    
    return fValue;
}

///////////////////////////////////////////////////////////////////////  
//  NextToken

// Name src: SpeedTreeRT 1.6.0. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static const char* NextToken(const char* pInput, char* pToken)
{
    while (isspace(*pInput))
        pInput++;
    sscanf(pInput, "%s", pToken);

    return pInput + strlen(pToken);
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBezierSpline::Parse

// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00786AF0 XB1.2.1 0x8269A070 PC1.2 0x00927E50 PC1.1 0x00937620 PC1.0 0x009374C0 XB1.0 ?.
void CIdvBezierSpline::Parse(const string& strInput)
{
    const char* pInput = strInput.c_str( );

    char szToken[256];
    pInput = NextToken(pInput, szToken);

    if (strcmp(szToken, "BezierSpline") == 0)
    {
        // get min, max, variance
        pInput = NextToken(pInput, szToken);
        m_fMin = static_cast<float>(atof(szToken));
        pInput = NextToken(pInput, szToken);
        m_fMax = static_cast<float>(atof(szToken));
        pInput = NextToken(pInput, szToken);
        m_fVariance = static_cast<float>(atof(szToken));

        // match '{'
        pInput = NextToken(pInput, szToken);
        if (szToken[0] == '{')
        {
            // for each control point, get x,y control point, x,y tangent, and
            // tangent length
            pInput = NextToken(pInput, szToken);
            int nNumControlPoints = atoi(szToken);
            for (int i = 0; i < nNumControlPoints; ++i)
            {
                float afControlPoint[2];
                pInput = NextToken(pInput, szToken);
                afControlPoint[0] = static_cast<float>(atof(szToken));
                pInput = NextToken(pInput, szToken);
                afControlPoint[1] = static_cast<float>(atof(szToken));

                float afTangent[2];
                pInput = NextToken(pInput, szToken);
                afTangent[0] = static_cast<float>(atof(szToken));
                pInput = NextToken(pInput, szToken);
                afTangent[1] = static_cast<float>(atof(szToken));

                float fTangentLength;
                pInput = NextToken(pInput, szToken);
                fTangentLength = static_cast<float>(atof(szToken));

                AddControlPoint(afControlPoint, afTangent, fTangentLength);
            }
            // the last token should be '}', but we ignore it
        }
    }
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBezierSpline::Save

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
string CIdvBezierSpline::Save(void) const
{
    string strOutput;

    strOutput = "BezierSpline ";
    strOutput += IdvFormatString("%g %g %g\n", m_fMin, m_fMax, m_fVariance);
    strOutput += "{\n";
        strOutput += IdvFormatString("\t%d\n", m_vControlPoints.size( ));
        for (unsigned int i = 0; i < m_vControlPoints.size( ); ++i)
            strOutput += IdvFormatString("\t%g %g %g %g %g\n", m_vControlPoints[i][0], m_vControlPoints[i][1], m_vControlPointTangents[i][0], m_vControlPointTangents[i][1], m_vControlPointTangentLengths[i]);
        strOutput += "\n";
    strOutput += "}\n";

    return strOutput;
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBezierSpline::ScaledVariance

// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00784370 XB1.2.1 0x82696BC8 PC1.2 0x009254E0 PC1.1 0x00935200 PC1.0 0x00935010 XB1.0 ?.
float CIdvBezierSpline::ScaledVariance(float fPercent) const
{
    float fValue = 0.0f;

    if (m_vEvenlySpacedPoints.size( ) == c_nNumEvalPoints)
    {
        int nClosest = int(fPercent * float(c_nNumEvalPoints - 1) + 0.5f);
        fValue = m_vEvenlySpacedPoints[nClosest][1];

        // GLOBAL PC1.2.1 0x00B42968 XB1.2.1 ? PC1.2 0x00BA69C4 PC1.1 0x00B6D9D4 PC1.0 0x00B53D44 XB1.0 ? `CIdvBezierSpline::ScaledVariance'::`5'::$S2. Name src: EXE
        // GLOBAL PC1.2.1 0x00B42964 XB1.2.1 ? PC1.2 0x00BA69C0 PC1.1 0x00B6D9D0 PC1.0 0x00B53D40 XB1.0 ? `CIdvBezierSpline::ScaledVariance'::`5'::cRandom. Name src: SpeedTreeRT
        // Name src: EXE.
        // FUNCTION PC1.2.1 0x00A26E20 XB1.2.1 ? PC1.2 0x00A275C0 PC1.1 0x009FB530 PC1.0 0x009E9EC0 XB1.0 ?.
        static CIdvRandom cRandom;
        fValue = static_cast<float>(cRandom.GetUniform(-m_fVariance * fValue, m_fVariance * fValue));
    }
    
    return fValue;
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBezierSpline::AddControlPoint

// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007860D0 XB1.2.1 0x826995C8 PC1.2 0x00927430 PC1.1 0x00936F80 PC1.0 0x00936E20 XB1.0 ?.
void CIdvBezierSpline::AddControlPoint(float afPoint[2], float afTangent[2], float fTangentLength)
{
    CVec cPoint(afPoint[0], afPoint[1]);
    CVec cTangent(afTangent[0], afTangent[1]);
    cTangent.Normalize( );
    
    if (!m_vControlPoints.empty( ))
    {
        unsigned int nLastEntry = m_vControlPoints.size( ) - 1;
        m_vSplinePoints.push_back(m_vControlPoints[nLastEntry] + (m_vControlPointTangents[nLastEntry] * m_vControlPointTangentLengths[nLastEntry]));
        m_vSplinePoints.push_back(cPoint - (cTangent * fTangentLength));
    }

    m_vControlPoints.push_back(cPoint);
    m_vSplinePoints.push_back(cPoint);
    m_vControlPointTangents.push_back(cTangent);
    m_vControlPointTangentLengths.push_back(fTangentLength);
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBezierSpline::CreateEvenlySpacedPoints

// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (+,FaceGenAlloc<CVec>).
// FUNCTION PC1.2.1 0x00786350 XB1.2.1 0x826997E0 PC1.2 0x009276B0 PC1.1 0x00937150 PC1.0 0x00936FF0 XB1.0 ?.
void CIdvBezierSpline::CreateEvenlySpacedPoints(unsigned int nNumPoints)
{
    vector<CVec, FaceGenAlloc<CVec> > vRawPoints;
    vRawPoints.resize(nNumPoints);

    for (unsigned int i = 0; i < nNumPoints; ++i)
        vRawPoints[i] = EvaluateRawPoint(float(i) / float(nNumPoints));

    m_vEvenlySpacedPoints.clear( );
    m_vEvenlySpacedPoints.resize(nNumPoints);
    unsigned int nIndex = 0;
    m_vEvenlySpacedPoints[0] = m_vControlPoints[0];
    //m_vEvenlySpacedPoints.push_back(m_vControlPoints[0]);
    for (unsigned int  i = 1; i < nNumPoints - 1; ++i)
    {
        float fPercent = float(i) / float(nNumPoints);
        for (unsigned int j = nIndex; j < nNumPoints - 1; ++j)
        {
            if (fPercent >= vRawPoints[j][0] &&
                fPercent < vRawPoints[j + 1][0])
            {
                nIndex = j;
                break;
            }
        }
        CVec cOut(fPercent, 0.0f, 0.0f, 0.0f, 0.0f);
        fPercent = (fPercent - vRawPoints[nIndex][0]) / (vRawPoints[nIndex + 1][0] - vRawPoints[nIndex][0]);
        cOut[1] = VecInterpolate(vRawPoints[nIndex][1], vRawPoints[nIndex + 1][1], fPercent);
        //m_vEvenlySpacedPoints.push_back(cOut);
        m_vEvenlySpacedPoints[i] = cOut;
    }
    //m_vEvenlySpacedPoints.push_back(m_vControlPoints[m_vControlPoints.size( ) - 1]);
    m_vEvenlySpacedPoints[nNumPoints - 1] = m_vControlPoints[m_vControlPoints.size( ) - 1];
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBezierSpline::EvaluateRawPoint

// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007844A0 XB1.2.1 0x82696CF8 PC1.2 0x00925610 PC1.1 0x009352F0 PC1.0 0x00935100 XB1.0 ?.
inline CVec CIdvBezierSpline::EvaluateRawPoint(float fPercent)
{
    CVec cValue(2);

    int nSize = m_vControlPoints.size( );
    if (nSize > 1)
    {
        // clip domain
        fPercent = __max(0.0f, fPercent);
        fPercent = __min(1.0f, fPercent);

        // scale percent to span number of control points
        fPercent *= nSize - 1;
        // fractional amount between control points
        float fFraction = fPercent - float(int(fPercent));

        bool bDetermined = false;
        for (int i = 0; i < nSize && !bDetermined; ++i)
        {   
            if (i == nSize - 1)
            {
                cValue = m_vControlPoints[i];
                bDetermined = true;
            }
            else if (fPercent >= float(i) && fPercent < float(i + 1))
            {
                cValue = SplineInterpolate(m_vSplinePoints[i * 3],
                                           m_vSplinePoints[i * 3 + 1], 
                                           m_vSplinePoints[i * 3 + 2], 
                                           m_vSplinePoints[i * 3 + 3], 
                                           fFraction);
                bDetermined = true;
            }
        }
    }

    return cValue;
}

///////////////////////////////////////////////////////////////////////  
//  CIdvBezierSpline::SplineInterpolate

// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00783E70 XB1.2.1 0x82696808 PC1.2 0x00924FE0 PC1.1 0x00934CA0 PC1.0 0x00934B00 XB1.0 ?.
inline CVec CIdvBezierSpline::SplineInterpolate(const CVec& cVec1, const CVec& cVec2, const CVec& cVec3, const CVec& cVec4, float x)
{
    float c12[2] = { VecInterpolate(cVec1[0], cVec2[0], x), VecInterpolate(cVec1[1], cVec2[1], x) };
    float c23[2] = { VecInterpolate(cVec2[0], cVec3[0], x), VecInterpolate(cVec2[1], cVec3[1], x) };
    float c34[2] = { VecInterpolate(cVec3[0], cVec4[0], x), VecInterpolate(cVec3[1], cVec4[1], x) };
    float c1223[2] = { VecInterpolate(c12[0], c23[0], x), VecInterpolate(c12[1], c23[1], x) };
    float c2334[2] = { VecInterpolate(c23[0], c34[0], x), VecInterpolate(c23[1], c34[1], x) };

    return CVec(VecInterpolate(c1223[0], c2334[0], x), VecInterpolate(c1223[1], c2334[1], x));
}

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00783E20 XB1.2.1 0x82696768 PC1.2 0x00924F90 PC1.1 0x00934C50 PC1.0 0x00934AB0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00784070 XB1.2.1 ? PC1.2 0x009251E0 PC1.1 0x00934DC0 PC1.0 0x00934C00 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00784090 XB1.2.1 ? PC1.2 0x00925200 PC1.1 0x00934DE0 PC1.0 0x00934C20 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007840B0 XB1.2.1 0x82696910 PC1.2 0x00925220 PC1.1 0x00934E00 PC1.0 0x00934C40 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007846D0 XB1.2.1 0x82696F38 PC1.2 0x00925840 PC1.1 0x00934F00 PC1.0 0x00934D40 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00784740 XB1.2.1 0x82696FE0 PC1.2 0x009258B0 PC1.1 0x00934F60 PC1.0 0x00934DA0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00784790 XB1.2.1 0x82697058 PC1.2 0x00925900 PC1.1 0x00934FC0 PC1.0 0x00934E00 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00784840 XB1.2.1 0x826971A0 PC1.2 0x009259B0 PC1.1 0x00935050 PC1.0 0x00934E60 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00784930 XB1.2.1 0x82697230 PC1.2 0x00925AA0 PC1.1 0x00935500 PC1.0 0x00935340 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00784FF0 XB1.2.1 0x82697B40 PC1.2 0x009262C0 PC1.1 0x00935DE0 PC1.0 0x00935C80 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x006F7620 XB1.2.1 0x825A1BF0 PC1.2 0x00821940 PC1.1 0x008B0FB0 PC1.0 0x008B0440 XB1.0 ?.

// FUNCTION PC1.2.1 0x00785CB0 XB1.2.1 0x82699120 PC1.2 0x00927010 PC1.1 0x00936B70 PC1.0 0x00936A10 XB1.0 ?.

// FUNCTION PC1.2.1 0x00784F20 XB1.2.1 ? PC1.2 0x00926210 PC1.1 0x00935CE0 PC1.0 0x00935B80 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007859E0 XB1.2.1 0x82698D08 PC1.2 0x00926D40 PC1.1 0x009368F0 PC1.0 0x00936790 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00786C60 XB1.2.1 0x8269A230 PC1.2 0x00927FC0 PC1.1 0x009377C0 PC1.0 0x00937660 XB1.0 ?.

// FUNCTION PC1.2.1 0x00786D60 XB1.2.1 0x8269A358 PC1.2 0x009280C0 PC1.1 0x00937880 PC1.0 0x00937720 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00799530 XB1.2.1 0x826B0878 PC1.2 0x0093B170 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00785880 XB1.2.1 0x82698B10 PC1.2 0x00926BE0 PC1.1 0x00936130 PC1.0 0x00935FD0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00785910 XB1.2.1 0x82698BF0 PC1.2 0x00926C70 PC1.1 0x00936830 PC1.0 0x009366D0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00785FA0 XB1.2.1 0x82699420 PC1.2 0x00927300 PC1.1 0x00936E00 PC1.0 0x00936CA0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007868F0 XB1.2.1 0x82699DB8 PC1.2 0x00927C50 PC1.1 0x00937440 PC1.0 0x009372E0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00784C30 XB1.2.1 0x82697670 PC1.2 0x00925F20 PC1.1 0x00935A00 PC1.0 0x009358A0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00785E00 XB1.2.1 ? PC1.2 0x00927160 PC1.1 0x00936C70 PC1.0 0x00936B10 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00785E90 XB1.2.1 0x82699288 PC1.2 0x009271F0 PC1.1 0x00936D00 PC1.0 0x00936BA0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00785F30 XB1.2.1 0x82699378 PC1.2 0x00927290 PC1.1 0x00936D90 PC1.0 0x00936C30 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007857D0 XB1.2.1 0x82698A08 PC1.2 0x00926B30 PC1.1 0x009367C0 PC1.0 0x00936660 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00785360 XB1.2.1 0x82698338 PC1.2 0x009267F0 PC1.1 0x00936370 PC1.0 0x00936210 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007856B0 XB1.2.1 0x826988B8 PC1.2 0x00926A10 PC1.1 0x009366E0 PC1.0 0x00936580 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00785050 XB1.2.1 0x82697BC0 PC1.2 0x00926320 PC1.1 0x00935E20 PC1.0 0x00935CC0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x00784A20 XB1.2.1 ? PC1.2 0x00925B90 PC1.1 0x00935640 PC1.0 0x009354B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00784AB0 XB1.2.1 ? PC1.2 0x00925DD0 PC1.1 0x009358F0 PC1.0 0x00935790 XB1.0 ?.

// Type location src: inferred.
struct StreambufFixture : std::basic_streambuf<char>
{
};

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F72A0 XB1.2.1 0x825A1638 PC1.2 0x00954AC0 PC1.1 - PC1.0 - XB1.0 ?.
// FUNCTION PC1.2.1 0x006F7340 XB1.2.1 0x825A1718 PC1.2 0x00954B60 PC1.1 0x0095E420 PC1.0 0x0095E280 XB1.0 ?.

// FUNCTION PC1.2.1 0x00784F80 XB1.2.1 0x82697498 PC1.2 0x00821980 PC1.1 0x008B1010 PC1.0 0x008B04C0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F7080 XB1.2.1 0x825A1228 PC1.2 0x009548A0 PC1.1 0x0095E350 PC1.0 0x0095E1B0 XB1.0 ?.

// FUNCTION PC1.2.1 0x006F7670 XB1.2.1 ? PC1.2 0x00930220 PC1.1 0x0095F88F PC1.0 0x0095F6FF XB1.0 ?.

// FUNCTION PC1.2.1 0x006F7DD0 XB1.2.1 0x82158848 PC1.2 0x0092A550 PC1.1 0x00939730 PC1.0 0x009395F0 XB1.0 ?.

// FUNCTION PC1.2.1 0x006F70F0 XB1.2.1 ? PC1.2 0x00954910 PC1.1 0x0095E530 PC1.0 0x0095E390 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F7130 XB1.2.1 0x825A1350 PC1.2 0x00954950 PC1.1 0x0095E560 PC1.0 0x0095E3C0 XB1.0 ?.
// FUNCTION PC1.2.1 0x006F6ED0 XB1.2.1 ? PC1.2 0x00954730 PC1.1 0x0095DF70 PC1.0 0x0095DDD0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F7440 XB1.2.1 ? PC1.2 0x00954C60 PC1.1 0x009652D3 PC1.0 0x00965143 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F83E0 XB1.2.1 0x825A2DC8 PC1.2 0x00955A60 PC1.1 0x0095F4C0 PC1.0 0x0095F330 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x006F7440 XB1.2.1 ? PC1.2 0x00954C60 PC1.1 0x009652D3 PC1.0 0x00965143 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x006F83E0 XB1.2.1 0x825A2DC8 PC1.2 0x00955A60 PC1.1 0x0095F4C0 PC1.0 0x0095F330 XB1.0 ?.

// FUNCTION PC1.2.1 0x006F73E0 XB1.2.1 0x825A1570 PC1.2 0x00954C00 PC1.1 0x0095E7E0 PC1.0 0x0095E650 XB1.0 ?.

// Template code the callers above emit, named by their call sites.
// FUNCTION PC1.2.1 0x006F7190 XB1.2.1 0x825A0F10 PC1.2 0x009549B0 PC1.1 0x0095E580 PC1.0 0x0095E3E0 XB1.0 ?.

// FUNCTION PC1.2.1 0x006F7240 XB1.2.1 ? PC1.2 0x00954A60 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x006F75E0 XB1.2.1 0x825A1BF0 PC1.2 0x00954E00 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x006F7AB0 XB1.2.1 0x825A22B0 PC1.2 0x009551A0 PC1.1 0x0095EF20 PC1.0 0x0095ED90 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F7660 XB1.2.1 0x825A1CC0 PC1.2 0x004143E0 PC1.1 0x004131E0 PC1.0 0x009390F0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x00784B30 XB1.2.1 ? PC1.2 0x0093B140 PC1.1 0x009446E0 PC1.0 0x00944410 XB1.0 ?.
#ifndef VIBLIVION
template float* std::vector<float, FaceGenAlloc<float> >::_Ufill(float*, size_t, const float&);
#endif
