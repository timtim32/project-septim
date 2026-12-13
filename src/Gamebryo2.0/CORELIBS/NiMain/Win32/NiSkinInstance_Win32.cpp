// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/Win32/NiSkinInstance_Win32.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072AE60 XB1.2.1 0x82621608 PC1.2 0x008F6860 PC1.1 0x00766DA0 PC1.0 0x00767090 XB1.0 ?.
NiSkinInstance::~NiSkinInstance()
{
    delete[] m_ppkBones;

    NiRenderer::RemoveSkinInstance(this);
}

#define NiMatrixTimesPoint(result,mat,pt) {     result.x = (mat).GetEntry( 0,0 ) * (pt).x +                (mat).GetEntry( 0,1 ) * (pt).y +                (mat).GetEntry( 0,2 ) * (pt).z;      result.y = (mat).GetEntry( 1,0 ) * (pt).x +                (mat).GetEntry( 1,1 ) * (pt).y +                (mat).GetEntry( 1,2 ) * (pt).z;      result.z = (mat).GetEntry( 2,0 ) * (pt).x +                (mat).GetEntry( 2,1 ) * (pt).y +                (mat).GetEntry( 2,2 ) * (pt).z;  }

#define NiMatrixTimesPointPlusPoint(result,mat,pt0,pt1) {     result.x = (mat).GetEntry( 0,0 ) * (pt0).x +                         (mat).GetEntry( 0,1 ) * (pt0).y +                         (mat).GetEntry( 0,2 ) * (pt0).z + (pt1).x;     result.y = (mat).GetEntry( 1,0 ) * (pt0).x +                         (mat).GetEntry( 1,1 ) * (pt0).y +                         (mat).GetEntry( 1,2 ) * (pt0).z + (pt1).y;     result.z = (mat).GetEntry( 2,0 ) * (pt0).x +                         (mat).GetEntry( 2,1 ) * (pt0).y +                         (mat).GetEntry( 2,2 ) * (pt0).z + (pt1).z; }

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072AF20 XB1.2.1 0x826216F8 PC1.2 0x008F6920 PC1.1 0x00766E50 PC1.0 0x00767140 XB1.0 ?.
void NiSkinInstance::Deform(const NiPoint3* pkSrcVertex, const NiPoint3* pkSrcNormal, UInt32 uiVertices, NiPoint3* pkDstVertex, NiPoint3* pkDstNormal, NiPoint3* pkDstBinormal, NiPoint3* pkDstTangent, UInt32 uiStride) const
{
    assert(uiStride % sizeof(float) == 0);

    unsigned int i, j;
    NiTransform kWorldToSkin, kWorldToRootParent;
    m_pkRootParent->GetWorldTransform().Invert(kWorldToRootParent);
    kWorldToSkin = m_spSkinData->GetRootParentToSkin() * kWorldToRootParent;
    const NiSkinData::BoneData* pkBoneData = m_spSkinData->GetBoneData();
    unsigned int uiBones = m_spSkinData->GetBoneCount();

    if (pkSrcNormal == NULL || pkDstNormal == NULL)
    {
        // Positions only
        NiPoint3* pkV;

        if (uiStride == sizeof(pkDstVertex[0]))
        {
            memset(pkDstVertex, 0, sizeof(pkDstVertex[0]) * uiVertices);
        }
        else
        {
            pkV = pkDstVertex;

            for (i = 0; i < uiVertices; i++)
            {
                *pkV = NiPoint3::ZERO;
                pkV = (NiPoint3*) ((uintptr_t) pkV + uiStride);
            }
        }
        
        for (i = 0; i < uiBones; i++)
        {
            unsigned int uiBoneVerts = pkBoneData[i].m_usVerts;
            NiTransform kXform;
            
            kXform = kWorldToSkin * m_ppkBones[i]->GetWorldTransform() *
                pkBoneData[i].m_kSkinToBone;
            
            NiMatrix3 kScaledRotate = kXform.m_Rotate * kXform.m_fScale;

            const NiSkinData::BoneVertData* pkBoneVertData =
                pkBoneData[i].m_pkBoneVertData;
            
            for (j = 0; j < uiBoneVerts; j++)
            {
                unsigned short usVert = pkBoneVertData[j].m_usVert;
                assert(usVert < uiVertices);
                const float fWeight = (pkBoneVertData[j].m_fWeight);
                pkV = (NiPoint3*) ((uintptr_t) pkDstVertex + usVert *
                    uiStride);

                NiPoint3 kVertex;
                NiMatrixTimesPointPlusPoint(kVertex, kScaledRotate,
                    (pkSrcVertex[usVert]), kXform.m_Translate);

                // the following assembly is to perform: *pkV += fWeight*kVertex;

#ifdef VIBLIVION
                *pkV += fWeight * kVertex;  // x64 port: the x87 block below does exactly this
#else
                NiPoint3* pkVertex = &kVertex;

__asm
{
    mov eax, pkV;
    mov ecx, pkVertex;

    fld DWORD PTR [ecx];        v.x
    fmul fWeight;               w*v.x

    fld DWORD PTR [ecx+4];      v.y w*v.x
    fmul fWeight;               w*v.y w*v.x
    fxch;                       w*v.x w*v.y
    fadd DWORD PTR [eax];       x+w*v.x w*v.y

    fld DWORD PTR [ecx+8];      v.z x+w*v.x w*v.y
    fmul fWeight;               w*v.z x+w*v.x w*v.y
    fxch ST(2);                 w*v.y x+w*v.x w*v.z
    fadd DWORD PTR [eax+4];     y+w*v.y x+w*v.x w*v.z
    fxch;                       x+w*v.x y+w*v.y w*v.z
    fstp DWORD PTR [eax];       y+w*v.y w*v.z
    fxch;                       w*v.z y+w*v.y
    fadd DWORD PTR [eax+8];     z+w*v.z y+w*v.y
    fxch;                       y+w*v.y z+w*v.z
    fstp DWORD PTR [eax+4];     z+w*v.z
    fstp DWORD PTR [eax+8];     
}
#endif

            }
        }
    }
    else if (pkDstBinormal == NULL || pkDstTangent == NULL)
    {
        // Positions and normals only

        NiPoint3* pkV;
        NiPoint3* pkN;

        if (uiStride == sizeof(pkDstVertex[0]))
        {
            memset(pkDstVertex, 0, sizeof(pkDstVertex[0]) * uiVertices);
            memset(pkDstNormal, 0, sizeof(pkDstNormal[0]) * uiVertices);
        }
        else
        {
            pkV = pkDstVertex;
            pkN = pkDstNormal;

            for (i = 0; i < uiVertices; i++)
            {
                *pkV = NiPoint3::ZERO;
                pkV = (NiPoint3*) ((uintptr_t) pkV + uiStride);
                *pkN = NiPoint3::ZERO;
                pkN = (NiPoint3*) ((uintptr_t) pkN + uiStride);
            }
        }
        
        for (i = 0; i < uiBones; i++)
        {
            unsigned int uiBoneVerts = pkBoneData[i].m_usVerts;
            NiTransform kXform;
            
            kXform = kWorldToSkin * m_ppkBones[i]->GetWorldTransform() *
                pkBoneData[i].m_kSkinToBone;
            
            const NiSkinData::BoneVertData* pkBoneVertData =
                pkBoneData[i].m_pkBoneVertData;
            
            NiMatrix3 kScaledRotate = kXform.m_Rotate * kXform.m_fScale;

            for (j = 0; j < uiBoneVerts; j++)
            {
                unsigned short usVert = pkBoneVertData[j].m_usVert;
                assert(usVert < uiVertices);
                float fWeight = pkBoneVertData[j].m_fWeight;
             
                unsigned int uiOffset = usVert * uiStride;
                pkV = (NiPoint3*) ((uintptr_t) pkDstVertex + uiOffset);
                NiPoint3 kVertex;
                NiMatrixTimesPointPlusPoint(kVertex, kScaledRotate,
                    (pkSrcVertex[usVert]), kXform.m_Translate);
                pkN = (NiPoint3*) ((uintptr_t) pkDstNormal + uiOffset);
                NiPoint3 kNormal;
                NiMatrixTimesPoint(kNormal, kXform.m_Rotate, 
                    (pkSrcNormal[usVert]));
                
                *pkV += fWeight * kVertex;
                *pkN += fWeight * kNormal;
            }
        }
        
        NiPoint3::UnitizeVectors(pkDstNormal, uiVertices, uiStride);
    }
    else
    {
        // Positions, normals, binormals, and tangents

        const NiPoint3* pkSrcBinormal = pkSrcNormal + uiVertices;
        const NiPoint3* pkSrcTangent = pkSrcBinormal + uiVertices;

        NiPoint3* pkV;
        NiPoint3* pkN;
        NiPoint3* pkB;
        NiPoint3* pkT;

        if (uiStride == sizeof(pkDstVertex[0]))
        {
            memset(pkDstVertex, 0, sizeof(pkDstVertex[0]) * uiVertices);
            memset(pkDstNormal, 0, sizeof(pkDstNormal[0]) * uiVertices);
            memset(pkDstBinormal, 0, sizeof(pkDstBinormal[0]) * uiVertices);
            memset(pkDstTangent, 0, sizeof(pkDstTangent[0]) * uiVertices);
        }
        else
        {
            pkV = pkDstVertex;
            pkN = pkDstNormal;
            pkB = pkDstBinormal;
            pkT = pkDstTangent;

            for (i = 0; i < uiVertices; i++)
            {
                *pkV = NiPoint3::ZERO;
                pkV = (NiPoint3*) ((uintptr_t) pkV + uiStride);
                *pkN = NiPoint3::ZERO;
                pkN = (NiPoint3*) ((uintptr_t) pkN + uiStride);
                *pkB = NiPoint3::ZERO;
                pkB = (NiPoint3*) ((uintptr_t) pkB + uiStride);
                *pkT = NiPoint3::ZERO;
                pkT = (NiPoint3*) ((uintptr_t) pkT + uiStride);
            }
        }
        
        for (i = 0; i < uiBones; i++)
        {
            unsigned int uiBoneVerts = pkBoneData[i].m_usVerts;
            NiTransform kXform;
            
            kXform = kWorldToSkin * m_ppkBones[i]->GetWorldTransform() *
                pkBoneData[i].m_kSkinToBone;
            
            const NiSkinData::BoneVertData* pkBoneVertData =
                pkBoneData[i].m_pkBoneVertData;
            
            NiMatrix3 kScaledRotate = kXform.m_Rotate * kXform.m_fScale;

            for (j = 0; j < uiBoneVerts; j++)
            {
                unsigned short usVert = pkBoneVertData[j].m_usVert;
                assert(usVert < uiVertices);
                float fWeight = pkBoneVertData[j].m_fWeight;
             
                unsigned int uiOffset = usVert * uiStride;
                pkV = (NiPoint3*) ((uintptr_t) pkDstVertex + uiOffset);
                NiPoint3 kVertex;
                NiMatrixTimesPointPlusPoint(kVertex, kScaledRotate,
                    (pkSrcVertex[usVert]), kXform.m_Translate);
                pkN = (NiPoint3*) ((uintptr_t) pkDstNormal + uiOffset);
                NiPoint3 kNormal;
                NiMatrixTimesPoint(kNormal, kXform.m_Rotate, 
                    (pkSrcNormal[usVert]));
                pkB = (NiPoint3*) ((uintptr_t) pkDstBinormal + uiOffset);
                NiPoint3 kBinormal;
                NiMatrixTimesPoint(kBinormal, kXform.m_Rotate, 
                    (pkSrcBinormal[usVert]));
                pkT = (NiPoint3*) ((uintptr_t) pkDstTangent + uiOffset);
                NiPoint3 kTangent;
                NiMatrixTimesPoint(kTangent, kXform.m_Rotate, 
                    (pkSrcTangent[usVert]));
                
                *pkV += fWeight * kVertex;
                *pkN += fWeight * kNormal;
                *pkB += fWeight * kBinormal;
                *pkT += fWeight * kTangent;
            }
        }
        
        NiPoint3::UnitizeVectors(pkDstNormal, uiVertices, uiStride);
        NiPoint3::UnitizeVectors(pkDstBinormal, uiVertices, uiStride);
        NiPoint3::UnitizeVectors(pkDstTangent, uiVertices, uiStride);
    }
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0056CD20 XB1.2.1 ? PC1.2 0x0056CC40 PC1.1 0x005601A0 PC1.0 0x00560790 XB1.0 ?.
void NiSkinInstance::Deform(const NiGeometryData* pkModelData, NiPoint3* pkDstVertex, NiPoint3* pkDstNormal, NiPoint3* pkDstBinormal, NiPoint3* pkDstTangent, UInt32 uiStride) const
{
    Deform(pkModelData->GetVertices(), pkModelData->GetNormals(),
        pkModelData->GetVertexCount(), pkDstVertex, pkDstNormal, 
        pkDstBinormal, pkDstTangent, uiStride);
}
