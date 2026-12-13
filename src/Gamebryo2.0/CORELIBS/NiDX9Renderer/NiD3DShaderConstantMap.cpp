// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DShaderConstantMap.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMapEntry.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtility.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAmbientLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBooleanExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColorExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDirectionalLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatsExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiIntegerExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSCMExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSpotLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTextureEffect.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include <math.h>
#include <string.h>

// GLOBAL PC1.2.1 0x00B329E4 XB1.2.1 0x82A664F0 PC1.2 0x00B2BDB0 PC1.1 0x00AE8290 PC1.0 0x00AD2C80 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const char* NiD3DShaderConstantMap::ms_pcTimeExtraDataName = "NDL_UpdateTime";


// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x0074A8C0 XB1.2.1 ? PC1.2 0x008BEC00 PC1.1 0x0075F570 PC1.0 0x0075FDF0 XB1.0 ?.
template <>
void NiTArray<NiPointer<NiD3DShaderConstantMapEntry> >::SetSize(unsigned int maxSize)
{
    if (maxSize == m_usMaxSize)
        return;

    unsigned short i;
    if (maxSize < m_usSize)
    {
        for (i = static_cast<unsigned short>(maxSize); i < m_usSize; ++i)
        {
            if (m_pBase[i] != NiPointer<NiD3DShaderConstantMapEntry>(0))
            {
                m_pBase[i] = NiPointer<NiD3DShaderConstantMapEntry>(0);
                --m_usESize;
            }
        }
        m_usSize = static_cast<unsigned short>(maxSize);
    }

    NiPointer<NiD3DShaderConstantMapEntry>* pSaveBase = m_pBase;
    m_usMaxSize = static_cast<unsigned short>(maxSize);
    if (maxSize > 0)
    {
        m_pBase = new NiPointer<NiD3DShaderConstantMapEntry>[m_usMaxSize];
        for (i = 0; i < m_usSize; ++i)
            m_pBase[i] = pSaveBase[i];
        for (i = m_usSize; i < m_usMaxSize; ++i)
            m_pBase[i] = NiPointer<NiD3DShaderConstantMapEntry>(0);
    }
    else
        m_pBase = 0;
    delete[] pSaveBase;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x009A9670 XB1.2.1 ? PC1.2 0x008BEB30 PC1.1 0x009347B0 PC1.0 0x009342B0 XB1.0 ?.
template <>
void NiTArray<NiPointer<NiD3DShaderConstantMapEntry> >::SetAt(
    unsigned int index, const NiPointer<NiD3DShaderConstantMapEntry>& element)
{
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00A27C10 XB1.2.1 ? PC1.2 0x00A27180 PC1.1 0x009FB4F0 PC1.0 0x009E9E80 XB1.0 ?.
    static NiPointer<NiD3DShaderConstantMapEntry> null;
    if (index >= m_usSize)
    {
        m_usSize = static_cast<unsigned short>(index + 1);
        if (element != null)
            ++m_usESize;
    }
    else if (element != null)
    {
        if (m_pBase[index] == null)
            ++m_usESize;
    }
    else
    {
        if (m_pBase[index] != null)
            --m_usESize;
    }
    m_pBase[index] = element;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x009A9A00 XB1.2.1 ? PC1.2 0x008BF0C0 PC1.1 0x00934B30 PC1.0 0x00934630 XB1.0 ?.
template <>
unsigned int NiTArray<NiPointer<NiD3DShaderConstantMapEntry> >::AddFirstEmpty(
    const NiPointer<NiD3DShaderConstantMapEntry>& element)
{
    if (element == NiPointer<NiD3DShaderConstantMapEntry>(0))
        return 0xffffffff;

    for (unsigned short i = 0; i < m_usSize; i++)
    {
        if (m_pBase[i] == NiPointer<NiD3DShaderConstantMapEntry>(0))
        {
            m_pBase[i] = element;
            m_usESize++;
            return i;
        }
    }

    unsigned int uiSize = m_usSize;
    if (uiSize >= GetAllocatedSize())
        SetSize(uiSize + m_usGrowBy);
    SetAt(uiSize, element);
    return uiSize;
}

// INIT PC1.2.1 0x00A163C0 XB1.2.1 ? PC1.2 0x00A058C0 PC1.1 0x009EEC60 PC1.0 0x009DD5D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BAA944 XB1.2.1 ? PC1.2 0x00BA3D74 PC1.1 0x00B6D9A0 PC1.0 0x00B53D00 XB1.0 ?. Name src: inferred
const NiRTTI NiD3DShaderConstantMap::ms_ucTypeToken("NiD3DShaderConstantMap", 0);

namespace
{
    enum { OK = 0, ERR_NOT_FOUND = 0x80000010, ERR_DUPLICATE = 0x80000020,
        ERR_INSERT = 0x80000030, ERR_MAPPING = 0x80000040,
        ERR_OBJECT_DATA = 0x80000060 };
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool InvertOperatorMatrix(float* matrix)
    {
        float augmented[4][8];
        for (UInt32 row = 0; row < 4; ++row)
            for (UInt32 column = 0; column < 8; ++column)
                augmented[row][column] = column < 4 ? matrix[row * 4 + column] :
                    (column - 4 == row ? 1.0f : 0.0f);
        for (UInt32 pivot = 0; pivot < 4; ++pivot)
        {
            UInt32 best = pivot;
            for (UInt32 row = pivot + 1; row < 4; ++row)
                if (fabs(augmented[row][pivot]) > fabs(augmented[best][pivot])) best = row;
            if (fabs(augmented[best][pivot]) < 1.0e-8f) return false;
            for (UInt32 column = 0; best != pivot && column < 8; ++column)
            {
                const float value = augmented[pivot][column];
                augmented[pivot][column] = augmented[best][column];
                augmented[best][column] = value;
            }
            const float divisor = augmented[pivot][pivot];
            for (UInt32 column = 0; column < 8; ++column) augmented[pivot][column] /= divisor;
            for (UInt32 row = 0; row < 4; ++row) if (row != pivot)
            {
                const float factor = augmented[row][pivot];
                for (UInt32 column = 0; column < 8; ++column)
                    augmented[row][column] -= factor * augmented[pivot][column];
            }
        }
        for (UInt32 row = 0; row < 4; ++row)
            for (UInt32 column = 0; column < 4; ++column)
                matrix[row * 4 + column] = augmented[row][column + 4];
        return true;
    }

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void MultiplyOperatorMatrices(float* result, const float* left,
        const float* right)
    {
        float product[16];
        for (UInt32 row = 0; row < 4; ++row)
            for (UInt32 column = 0; column < 4; ++column)
            {
                float value = 0.0f;
                for (UInt32 index = 0; index < 4; ++index)
                    value += left[row * 4 + index] * right[index * 4 + column];
                product[row * 4 + column] = value;
            }
        memcpy(result, product, sizeof(product));
    }

}

const float NiD3DShaderConstantMap::ms_fDirLightDistance = -1048576.0;

// GLOBAL PC1.2.1 0x00BAA898 XB1.2.1 ? PC1.2 0x00BA3B58 PC1.1 0x00B6D7C0 PC1.0 0x00B53B38 XB1.0 ?. Name src: Gamebryo 2.3.0.1
float NiD3DShaderConstantMap::ms_afObjectData[16];

NiD3DShaderConstantMap::PredefinedMapping NiD3DShaderConstantMap::ms_akObjectMappings[22] =
{
    { 1, "Dimmer" },
    { 2, "UndimmedAmbient" },
    { 3, "UndimmedDiffuse" },
    { 4, "UndimmedSpecular" },
    { 5, "Ambient" },
    { 6, "Diffuse" },
    { 7, "Specular" },
    { 8, "WorldPosition" },
    { 9, "ModelPosition" },
    { 10, "WorldDirection" },
    { 11, "ModelDirection" },
    { 12, "WorldTransform" },
    { 13, "ModelTransform" },
    { 14, "SpotAttenuation" },
    { 15, "Attenuation" },
    { 16, "WorldProjectionMatrix" },
    { 17, "ModelProjectionMatrix" },
    { 18, "WorldProjectionTranslation" },
    { 19, "ModelProjectionTranslation" },
    { 20, "WorldClippingPlane" },
    { 21, "ModelClippingPlane" },
    { 22, "TexCoordGen" },
};
UInt32 NiD3DShaderConstantMap::ms_uiObjectMappingCount = 22;

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x009A55C0 XB1.2.1 0x829D1B70 PC1.2 0x008B02B0 PC1.1 0x008B34C0 PC1.0 0x008B2A80 XB1.0 ?.
bool NiD3DShaderConstantMap::LookUpObjectMapping(const char* pcMapping,
    unsigned int& uiMappingID)
{
    for (unsigned int ui = 0; ui < ms_uiObjectMappingCount; ui++)
    {
        const PredefinedMapping* pkMapping = &ms_akObjectMappings[ui];

        if (_stricmp(pcMapping, pkMapping->m_pszMappingName) == 0)
        {
            uiMappingID = pkMapping->m_uiMappingID;
            return true;
        }
    }
    return false;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x009A5610 XB1.2.1 0x829D1BE8 PC1.2 0x008B0300 PC1.1 0x008B3510 PC1.0 0x008B2AD0 XB1.0 ?.
NiShaderAttributeDesc::AttributeType NiD3DShaderConstantMap::LookUpObjectMappingType(unsigned int uiMapping,
    unsigned int& uiRegCount, unsigned int& uiFloatCount)
{
    uiRegCount = 1;
    uiFloatCount = 4;
    switch (uiMapping)
    {
    case 1:
    case 22:
        uiFloatCount = 1;
        return NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
    case 10: case 11: case 14: case 15: case 18: case 19: case 20: case 21:
        return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
#endif
    case 12:
    case 13:
        uiRegCount = 4;
        uiFloatCount = 16;
        return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
    case 16:
    case 17:
        uiRegCount = 3;
        uiFloatCount = 12;
        return NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1: the POINT4 case block is laid out after the matrix cases.
    case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
    case 10: case 11: case 14: case 15: case 18: case 19: case 20: case 21:
        return NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
#endif
    }
    return NiShaderAttributeDesc::ATTRIB_TYPE_UNDEFINED;
}


// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x009A8290 XB1.2.1 0x829D7168 PC1.2 0x008B35A0 PC1.1 0x008B6600 PC1.0 0x008B5BE0 XB1.0 ?.
NiDynamicEffect* NiD3DShaderConstantMap::GetDynamicEffectForObject(
    const NiDynamicEffectState* pkEffectState, UInt32 eObjectType,
    unsigned int uiObjectIndex)
{
    NiDynamicEffect* pkDynEffect = NULL;
    if (pkEffectState)
    {
        switch (eObjectType)
        {
        case 1:
        case 2:
        case 3:
        case 4:
            {
                unsigned int uiIndex = 0;
                NiDynEffectStateIter kIter =
                    pkEffectState->GetLightHeadPos();
                while (kIter)
                {
                    NiLight* pkLight = pkEffectState->GetNextLight(kIter);
                    if (IsObjectLightType(pkLight, eObjectType)
                        && uiIndex++ == uiObjectIndex)
                    {
                        pkDynEffect = pkLight;
                        break;
                    }
                }
                break;
            }
        case 5:
            pkDynEffect = pkEffectState->GetEnvironmentMap();
            break;
        case 6:
            {
                NiDynEffectStateIter kIter =
                    pkEffectState->GetProjShadowHeadPos();
                for (unsigned int uiIndex = 0; kIter; uiIndex++)
                {
                    NiTextureEffect* pkProjShadow =
                        pkEffectState->GetNextProjShadow(kIter);
                    if (uiIndex == uiObjectIndex)
                    {
                        pkDynEffect = pkProjShadow;
                        break;
                    }
                }
                break;
            }
        case 7:
            {
                unsigned int uiIndex = 0;
                NiDynEffectStateIter kIter =
                    pkEffectState->GetProjLightHeadPos();
                while (kIter)
                {
                    NiTextureEffect* pkProjLight =
                        pkEffectState->GetNextProjLight(kIter);
                    if (uiIndex++ == uiObjectIndex)
                    {
                        pkDynEffect = pkProjLight;
                        break;
                    }
                }
                break;
            }
        case 8:
            pkDynEffect = pkEffectState->GetFogMap();
            break;
        }
    }
    return pkDynEffect;
}

#define SCM_NOINLINE 
// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x009A4770 XB1.2.1 0x829D18A8 PC1.2 0x008AF370 PC1.1 0x008B26C0 PC1.0 0x008B1B70 XB1.0 ?.
static SCM_NOINLINE void SCMFillDataArray(float* pfData, const D3DMATRIX& kMatrix)
{
    pfData[0] = kMatrix._11;
    pfData[1] = kMatrix._12;
    pfData[2] = kMatrix._13;
    pfData[3] = kMatrix._14;
    pfData[4] = kMatrix._21;
    pfData[5] = kMatrix._22;
    pfData[6] = kMatrix._23;
    pfData[7] = kMatrix._24;
    pfData[8] = kMatrix._31;
    pfData[9] = kMatrix._32;
    pfData[10] = kMatrix._33;
    pfData[11] = kMatrix._34;
    pfData[12] = kMatrix._41;
    pfData[13] = kMatrix._42;
    pfData[14] = kMatrix._43;
    pfData[15] = kMatrix._44;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x009A66F0 XB1.2.1 0x829D42E8 PC1.2 0x008B1410 PC1.1 0x008B4730 PC1.0 0x008B3CF0 XB1.0 ?.
bool NiD3DShaderConstantMap::GetDynamicEffectData(void* pvData,
    unsigned int uiDataSize, UInt32 eMapping, NiDynamicEffect* pkDynEffect,
    NiGeometry* pkGeometry, const NiSkinInstance* pkSkin,
    const void* pkPartition, NiGeometryBufferData* pkBuffData,
    const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects,
    const void* pvWorld, const void* pvWorldBound, unsigned int uiPass)
{
    const NiTransform& kWorld = *(const NiTransform*)pvWorld;
    const NiBound& kWorldBound = *(const NiBound*)pvWorldBound;

    float* pfData = (float*) pvData;

    D3DMATRIX kIdentMatrix;
    memset(&kIdentMatrix, 0, sizeof(kIdentMatrix));
    kIdentMatrix._11 = kIdentMatrix._22 = kIdentMatrix._33 = kIdentMatrix._44
        = 1.0f;

    switch (eMapping)
    {
    case SCM_OBJ_DIMMER:
        if (pkDynEffect)
        {
            assert(NiLight::IsKindOf(&NiLight::ms_RTTI, pkDynEffect));

            pfData[0] = ((NiLight*) pkDynEffect)->GetDimmer();
            pfData[1] = 0.0f;
            pfData[2] = 0.0f;
            pfData[3] = 0.0f;
            return true;
        }
        else
        {
            pfData[0] = 0.0f;
            pfData[1] = 0.0f;
            pfData[2] = 0.0f;
            pfData[3] = 0.0f;
            return false;
        }
    case SCM_OBJ_UNDIMMEDAMBIENT:
        if (pkDynEffect)
        {
            assert(NiLight::IsKindOf(&NiLight::ms_RTTI, pkDynEffect));

            const NiColor& kColor = ((NiLight*)
                pkDynEffect)->GetAmbientColor();
            pfData[0] = kColor.r;
            pfData[1] = kColor.g;
            pfData[2] = kColor.b;
            pfData[3] = 1.0f;
            return true;
        }
        else
        {
            pfData[0] = 0.0f;
            pfData[1] = 0.0f;
            pfData[2] = 0.0f;
            pfData[3] = 1.0f;
            return false;
        }
    case SCM_OBJ_UNDIMMEDDIFFUSE:
        if (pkDynEffect)
        {
            assert(NiLight::IsKindOf(&NiLight::ms_RTTI, pkDynEffect));

            const NiColor& kColor = ((NiLight*)
                pkDynEffect)->GetDiffuseColor();
            pfData[0] = kColor.r;
            pfData[1] = kColor.g;
            pfData[2] = kColor.b;
            pfData[3] = 1.0f;
            return true;
        }
        else
        {
            pfData[0] = 0.0f;
            pfData[1] = 0.0f;
            pfData[2] = 0.0f;
            pfData[3] = 1.0f;
            return false;
        }
    case SCM_OBJ_UNDIMMEDSPECULAR:
        if (pkDynEffect)
        {
            assert(NiLight::IsKindOf(&NiLight::ms_RTTI, pkDynEffect));

            const NiColor& kColor = ((NiLight*)
                pkDynEffect)->GetSpecularColor();
            pfData[0] = kColor.r;
            pfData[1] = kColor.g;
            pfData[2] = kColor.b;
            pfData[3] = 1.0f;
            return true;
        }
        else
        {
            pfData[0] = 0.0f;
            pfData[1] = 0.0f;
            pfData[2] = 0.0f;
            pfData[3] = 1.0f;
            return false;
        }
    case SCM_OBJ_AMBIENT:
        if (pkDynEffect)
        {
            assert(NiLight::IsKindOf(&NiLight::ms_RTTI, pkDynEffect));

            NiColor kColor = ((NiLight*) pkDynEffect)->GetAmbientColor();
            kColor *= ((NiLight*) pkDynEffect)->GetDimmer();
            pfData[0] = kColor.r;
            pfData[1] = kColor.g;
            pfData[2] = kColor.b;
            pfData[3] = 1.0f;
            return true;
        }
        else
        {
            pfData[0] = 0.0f;
            pfData[1] = 0.0f;
            pfData[2] = 0.0f;
            pfData[3] = 1.0f;
            return false;
        }
    case SCM_OBJ_DIFFUSE:
        if (pkDynEffect)
        {
            assert(NiLight::IsKindOf(&NiLight::ms_RTTI, pkDynEffect));

            NiColor kColor = ((NiLight*) pkDynEffect)->GetDiffuseColor();
            kColor *= ((NiLight*) pkDynEffect)->GetDimmer();
            pfData[0] = kColor.r;
            pfData[1] = kColor.g;
            pfData[2] = kColor.b;
            pfData[3] = 1.0f;
            return true;
        }
        else
        {
            pfData[0] = 0.0f;
            pfData[1] = 0.0f;
            pfData[2] = 0.0f;
            pfData[3] = 1.0f;
            return false;
        }
    case SCM_OBJ_SPECULAR:
        if (pkDynEffect)
        {
            assert(NiLight::IsKindOf(&NiLight::ms_RTTI, pkDynEffect));

            NiColor kColor = ((NiLight*) pkDynEffect)->GetSpecularColor();
            kColor *= ((NiLight*) pkDynEffect)->GetDimmer();
            pfData[0] = kColor.r;
            pfData[1] = kColor.g;
            pfData[2] = kColor.b;
            pfData[3] = 1.0f;
            return true;
        }
        else
        {
            pfData[0] = 0.0f;
            pfData[1] = 0.0f;
            pfData[2] = 0.0f;
            pfData[3] = 1.0f;
            return false;
        }
    case SCM_OBJ_WORLDPOSITION:
        if (pkDynEffect)
        {
            if (NiRTTI::IsExactKindOf(&NiDirectionalLight::ms_RTTI, pkDynEffect))
            {
                NiPoint3 kPosition = ((NiDirectionalLight*)
                    pkDynEffect)->GetWorldDirection() *
                    ms_fDirLightDistance;
                pfData[0] = kPosition.x;
                pfData[1] = kPosition.y;
                pfData[2] = kPosition.z;
                pfData[3] = 1.0f;
            }
            else
            {
                pfData[0] = pkDynEffect->GetWorldTranslate().x;
                pfData[1] = pkDynEffect->GetWorldTranslate().y;
                pfData[2] = pkDynEffect->GetWorldTranslate().z;
                pfData[3] = 1.0f;
            }
            return true;
        }
        else
        {
            pfData[0] = 0.0f;
            pfData[1] = 0.0f;
            pfData[2] = 0.0f;
            pfData[3] = 1.0f;
            return false;
        }
    case SCM_OBJ_MODELPOSITION:
        if (pkDynEffect)
        {
            NiTransform kInvWorld;
            kWorld.Invert(kInvWorld);

            NiPoint3 kPosition;
            if (NiRTTI::IsExactKindOf(&NiDirectionalLight::ms_RTTI, pkDynEffect))
            {
                kPosition = kInvWorld * (((NiDirectionalLight*)
                    pkDynEffect)->GetWorldDirection() *
                    ms_fDirLightDistance);
            }
            else
            {
                kPosition = kInvWorld * pkDynEffect->GetWorldTranslate();
            }

            pfData[0] = kPosition.x;
            pfData[1] = kPosition.y;
            pfData[2] = kPosition.z;
            pfData[3] = 1.0f;
            return true;
        }
        else
        {
            pfData[0] = 0.0f;
            pfData[1] = 0.0f;
            pfData[2] = 0.0f;
            pfData[3] = 1.0f;
            return false;
        }
    case SCM_OBJ_WORLDDIRECTION:
        if (pkDynEffect)
        {
            assert(NiLight::IsKindOf(&NiLight::ms_RTTI, pkDynEffect));

            NiPoint3 kDirection;
            if (NiRTTI::IsExactKindOf(&NiPointLight::ms_RTTI, pkDynEffect))
            {
                // Get the normalized vector from the light to the
                // center of the bounding volume of the rendered object
                // in world space.
                kDirection = kWorldBound.GetCenter() -
                    pkDynEffect->GetWorldTranslate();
                kDirection.Unitize();
            }
            else if (NiRTTI::IsExactKindOf(&NiDirectionalLight::ms_RTTI, pkDynEffect))
            {
                kDirection = ((NiDirectionalLight*)
                    pkDynEffect)->GetWorldDirection();
            }
            else
            {
                assert(NiSpotLight::IsExactKindOf(&NiSpotLight::ms_RTTI, pkDynEffect));
                kDirection = ((NiSpotLight*)
                    pkDynEffect)->GetWorldDirection();
            }

            pfData[0] = kDirection.x;
            pfData[1] = kDirection.y;
            pfData[2] = kDirection.z;
            pfData[3] = 1.0f;
            return true;
        }
        else
        {
            pfData[0] = 1.0f;
            pfData[1] = 0.0f;
            pfData[2] = 0.0f;
            pfData[3] = 1.0f;
            return false;
        }
    case SCM_OBJ_MODELDIRECTION:
        if (pkDynEffect)
        {
            assert(NiLight::IsKindOf(&NiLight::ms_RTTI, pkDynEffect));

            NiPoint3 kDirection;
            if (NiRTTI::IsExactKindOf(&NiPointLight::ms_RTTI, pkDynEffect))
            {
                // Get the normalized vector from the light to the
                // center of the bounding volume of the rendered object
                // in world space.
                kDirection = kWorldBound.GetCenter() -
                    pkDynEffect->GetWorldTranslate();
                kDirection.Unitize();
            }
            else if (NiRTTI::IsExactKindOf(&NiDirectionalLight::ms_RTTI, pkDynEffect))
            {
                kDirection = ((NiDirectionalLight*)
                    pkDynEffect)->GetWorldDirection();
            }
            else
            {
                assert(NiSpotLight::IsExactKindOf(&NiSpotLight::ms_RTTI, pkDynEffect));
                kDirection = ((NiSpotLight*)
                    pkDynEffect)->GetWorldDirection();
            }

            // Convert direction vector to rendered object's model space.
            kDirection = kWorld.m_Rotate.Transpose() * kDirection;

            pfData[0] = kDirection.x;
            pfData[1] = kDirection.y;
            pfData[2] = kDirection.z;
            pfData[3] = 1.0f;
            return true;
        }
        else
        {
            pfData[0] = 1.0f;
            pfData[1] = 0.0f;
            pfData[2] = 0.0f;
            pfData[3] = 1.0f;
            return false;
        }
    case SCM_OBJ_WORLDTRANSFORM:
        if (pkDynEffect)
        {
            D3DMATRIX kMatrix;
            kMatrix._14 = kMatrix._24 = kMatrix._34 = 0.0f;
            kMatrix._44 = 1.0f;
            if (NiRTTI::IsExactKindOf(&NiDirectionalLight::ms_RTTI, pkDynEffect))
            {
                NiPoint3 kTranslate = ((NiDirectionalLight*)
                    pkDynEffect)->GetWorldDirection() *
                    ms_fDirLightDistance;
                NiD3DUtility::GetD3DFromNi(kMatrix,
                    pkDynEffect->GetWorldRotate(), kTranslate,
                    pkDynEffect->GetWorldScale());
            }
            else
            {
                NiD3DUtility::GetD3DFromNi(kMatrix,
                    pkDynEffect->GetWorldTransform());
            }
            SCMFillDataArray(pfData, kMatrix);
            return true;
        }
        else
        {
            SCMFillDataArray(pfData, kIdentMatrix);
            return false;
        }
    case SCM_OBJ_MODELTRANSFORM:
        if (pkDynEffect)
        {
            NiTransform kInvWorld;
            kWorld.Invert(kInvWorld);

            D3DMATRIX kMatrix;
            kMatrix._14 = kMatrix._24 = kMatrix._34 = 0.0f;
            kMatrix._44 = 1.0f;
            if (NiRTTI::IsExactKindOf(&NiDirectionalLight::ms_RTTI, pkDynEffect))
            {
                NiTransform kDynEffectWorld =
                    pkDynEffect->GetWorldTransform();
                kDynEffectWorld.m_Translate = ((NiDirectionalLight*)
                    pkDynEffect)->GetWorldDirection() *
                    ms_fDirLightDistance;
                NiD3DUtility::GetD3DFromNi(kMatrix, kInvWorld *
                    kDynEffectWorld);
            }
            else
            {
                NiD3DUtility::GetD3DFromNi(kMatrix, kInvWorld *
                    pkDynEffect->GetWorldTransform());
            }
            SCMFillDataArray(pfData, kMatrix);
            return true;
        }
        else
        {
            SCMFillDataArray(pfData, kIdentMatrix);
            return false;
        }
    case SCM_OBJ_SPOTATTENUATION:
        if (pkDynEffect)
        {
            if (NiRTTI::IsExactKindOf(&NiSpotLight::ms_RTTI, pkDynEffect))
            {
                pfData[0] = 
                    1.0f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                pfData[1] = cosf(((NiSpotLight*)pkDynEffect)->GetSpotAngle() * NI_PI / 180.0f);
#else
                pfData[1] = cosf(((NiSpotLight*)pkDynEffect)->GetSpotAngle() * NI_PI / 180.0);
#endif
                pfData[2] = ((NiSpotLight*)
                    pkDynEffect)->GetSpotExponent();
                pfData[3] = 0.0f;
            }
            else
            {
                pfData[0] = -1.0f;
                pfData[1] = -1.0f;
                pfData[2] = 0.0f;
                pfData[3] = 0.0f;
            }
            return true;
        }
        else
        {
            pfData[0] = -1.0f;
            pfData[1] = -1.0f;
            pfData[2] = 0.0f;
            pfData[3] = 0.0f;
            return false;
        }
    case SCM_OBJ_ATTENUATION:
        if (pkDynEffect)
        {
            if (NiRTTI::IsObjectOfRTTIType(&NiPointLight::ms_RTTI, pkDynEffect))
            {
                pfData[0] = ((NiPointLight*)
                    pkDynEffect)->GetConstantAttenuation();
                pfData[1] = ((NiPointLight*)
                    pkDynEffect)->GetLinearAttenuation();
                pfData[2] = ((NiPointLight*)
                    pkDynEffect)->GetQuadraticAttenuation();
                pfData[3] = 0.0f;
            }
            else
            {
                pfData[0] = 1.0f;
                pfData[1] = 0.0f;
                pfData[2] = 0.0f;
                pfData[3] = 0.0f;
            }
            return true;
        }
        else
        {
            pfData[0] = 1.0f;
            pfData[1] = 0.0f;
            pfData[2] = 0.0f;
            pfData[3] = 0.0f;
            return false;
        }
    case SCM_OBJ_WORLDPROJECTIONMATRIX:
        if (pkDynEffect)
        {
            assert(NiTextureEffect::IsKindOf(&NiTextureEffect::ms_RTTI, pkDynEffect));

            D3DMATRIX kMatrix;
            kMatrix._14 = kMatrix._24 = kMatrix._34 = 0.0f;
            kMatrix._44 = 1.0f;
            NiD3DUtility::GetD3DFromNi(kMatrix, ((NiTextureEffect*)
                pkDynEffect)->GetWorldProjectionMatrix(), NiPoint3::ZERO,
                1.0f);
            SCMFillDataArray(pfData, kMatrix);
            return true;
        }
        else
        {
            SCMFillDataArray(pfData, kIdentMatrix);
            return false;
        }
    case SCM_OBJ_MODELPROJECTIONMATRIX:
        if (pkDynEffect)
        {
            assert(NiTextureEffect::IsKindOf(&NiTextureEffect::ms_RTTI, pkDynEffect));

            D3DMATRIX kMatrix;
            kMatrix._14 = kMatrix._24 = kMatrix._34 = 0.0f;
            kMatrix._44 = 1.0f;
            NiD3DUtility::GetD3DFromNi(kMatrix,
                kWorld.m_Rotate.Transpose() * ((NiTextureEffect*)
                pkDynEffect)->GetWorldProjectionMatrix(), NiPoint3::ZERO,
                1.0f);
            SCMFillDataArray(pfData, kMatrix);
            return true;
        }
        else
        {
            SCMFillDataArray(pfData, kIdentMatrix);
            return false;
        }
    case SCM_OBJ_WORLDPROJECTIONTRANSLATION:
        if (pkDynEffect)
        {
            assert(NiTextureEffect::IsKindOf(&NiTextureEffect::ms_RTTI, pkDynEffect));

            const NiPoint3& kTranslation = ((NiTextureEffect*)
                pkDynEffect)->GetWorldProjectionTranslation();

            pfData[0] = kTranslation.x;
            pfData[1] = kTranslation.y;
            pfData[2] = kTranslation.z;
            pfData[3] = 1.0f;
            return true;
        }
        else
        {
            pfData[0] = 0.0f;
            pfData[1] = 0.0f;
            pfData[2] = 0.0f;
            pfData[3] = 1.0f;
            return false;
        }
    case SCM_OBJ_MODELPROJECTIONTRANSLATION:
        if (pkDynEffect)
        {
            assert(NiTextureEffect::IsKindOf(&NiTextureEffect::ms_RTTI, pkDynEffect));

            NiTransform kInvWorld;
            kWorld.Invert(kInvWorld);

            NiPoint3 kTranslation = ((NiTextureEffect*)
                pkDynEffect)->GetWorldProjectionTranslation();
            kTranslation = kInvWorld * kTranslation;

            pfData[0] = kTranslation.x;
            pfData[1] = kTranslation.y;
            pfData[2] = kTranslation.z;
            pfData[3] = 1.0f;
            return true;
        }
        else
        {
            pfData[0] = 0.0f;
            pfData[1] = 0.0f;
            pfData[2] = 0.0f;
            pfData[3] = 1.0f;
            return false;
        }
    case SCM_OBJ_WORLDCLIPPINGPLANE:
        if (pkDynEffect)
        {
            assert(NiTextureEffect::IsKindOf(&NiTextureEffect::ms_RTTI, pkDynEffect));

            NiTextureEffect* pkTexEffect = (NiTextureEffect*) pkDynEffect;
            if (pkTexEffect->GetClippingPlaneEnable())
            {
                const NiPlane& kPlane =
                    pkTexEffect->GetWorldClippingPlane();
                pfData[0] = kPlane.GetNormal().x;
                pfData[1] = kPlane.GetNormal().y;
                pfData[2] = kPlane.GetNormal().z;
                pfData[3] = kPlane.GetConstant();
            }
            else
            {
                pfData[0] = 0.0f;
                pfData[1] = 0.0f;
                pfData[2] = 0.0f;
                pfData[3] = 0.0f;
            }
            return true;
        }
        else
        {
            pfData[0] = 1.0f;
            pfData[1] = 0.0f;
            pfData[2] = 0.0f;
            pfData[3] = 0.0f;
            return false;
        }
    case SCM_OBJ_MODELCLIPPINGPLANE:
        if (pkDynEffect)
        {
            assert(NiTextureEffect::IsKindOf(&NiTextureEffect::ms_RTTI, pkDynEffect));

            NiTextureEffect* pkTexEffect = (NiTextureEffect*) pkDynEffect;
            if (pkTexEffect->GetClippingPlaneEnable())
            {
                NiTransform kInvWorld;
                kWorld.Invert(kInvWorld);

                NiPlane kPlane = pkTexEffect->GetWorldClippingPlane();
                NiPoint3 kNormal = kInvWorld.m_Rotate *
                    kPlane.GetNormal();
                NiPoint3 kPoint = kInvWorld * (kPlane.GetNormal() *
                    kPlane.GetConstant());
                float fConstant = kNormal * kPoint;

                pfData[0] = kNormal.x;
                pfData[1] = kNormal.y;
                pfData[2] = kNormal.z;
                pfData[3] = fConstant;
            }
            else
            {
                pfData[0] = 0.0f;
                pfData[1] = 0.0f;
                pfData[2] = 0.0f;
                pfData[3] = 0.0f;
            }
            return true;
        }
        else
        {
            pfData[0] = 1.0f;
            pfData[1] = 0.0f;
            pfData[2] = 0.0f;
            pfData[3] = 0.0f;
            return false;
        }
    case SCM_OBJ_TEXCOORDGEN:
        if (pkDynEffect)
        {
            assert(NiTextureEffect::IsKindOf(&NiTextureEffect::ms_RTTI, pkDynEffect));

            float fTexCoordGen = 0.0f;
            switch (((NiTextureEffect*)
                pkDynEffect)->GetCoordGenType())
            {
            case NiTextureEffect::WORLD_PARALLEL:
                // D3DTSS_TCI_CAMERASPACEPOSITION
                fTexCoordGen = 2.0f;
                break;
            case NiTextureEffect::WORLD_PERSPECTIVE:
                // D3DTSS_TCI_CAMERASPACEPOSITION
                fTexCoordGen = 2.0f;
                break;
            case NiTextureEffect::SPHERE_MAP:
                // D3DTSS_TCI_CAMERASPACEREFLECTIONVECTOR
                fTexCoordGen = 3.0f;
                break;
            case NiTextureEffect::SPECULAR_CUBE_MAP:
                // D3DTSS_TCI_CAMERASPACEREFLECTIONVECTOR
                fTexCoordGen = 3.0f;
                break;
            case NiTextureEffect::DIFFUSE_CUBE_MAP:
                // D3DTSS_TCI_CAMERASPACENORMAL
                fTexCoordGen = 1.0f;
                break;
            default:
                break;
            }

            pfData[0] = fTexCoordGen;
            pfData[1] = 0.0f;
            pfData[2] = 0.0f;
            pfData[3] = 0.0f;
            return true;
        }
        else
        {
            pfData[0] = 0.0f;
            pfData[1] = 0.0f;
            pfData[2] = 0.0f;
            pfData[3] = 0.0f;
            return false;
        }
    default:
        break;
    }

    memset(pvData, 0, uiDataSize);
    return false;
}


// Name src: inferred.
// FUNCTION PC1.2.1 0x009A6670 XB1.2.1 0x829D41F0 PC1.2 0x008B1390 PC1.1 0x008B46B0 PC1.0 0x008B3C70 XB1.0 ?.
bool IsObjectLightType(NiDynamicEffect* effect, UInt32 type)
{
    if (!effect->GetSwitch()) return false;
    switch (type)
    {
    case 1: return !NiIsExactKindOf(NiAmbientLight, effect);
    case 2: return NiIsExactKindOf(NiPointLight, effect);
    case 3: return NiIsExactKindOf(NiDirectionalLight, effect);
    case 4: return NiIsExactKindOf(NiSpotLight, effect);
    default: return false;
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x009A8BD0 XB1.2.1 0x829D81F0 PC1.2 0x008BE090 PC1.1 0x00933CF0 PC1.0 0x009337F0 XB1.0 ?.
void NiD3DShaderConstantMap::SetD3DRenderer(NiD3DRenderer* pkD3DRenderer)
{
    m_pkD3DRenderer = pkD3DRenderer;
    if (m_pkD3DRenderer)
    {
        D3DDevicePtr pkD3DDevice = m_pkD3DRenderer->m_pkD3DDevice9;
        if (m_pkD3DDevice)
            m_pkD3DDevice->Release();
        m_pkD3DDevice = pkD3DDevice;
        if (m_pkD3DDevice)
            m_pkD3DDevice->AddRef();
        m_pkD3DRenderState = m_pkD3DRenderer->m_pkD3DRenderState;
    }
    else
    {
        if (m_pkD3DDevice)
            m_pkD3DDevice->Release();
        m_pkD3DDevice = 0;
        m_pkD3DRenderState = 0;
    }
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009A46A0 XB1.2.1 0x829D05F0 PC1.2 0x008AF2A0 PC1.1 0x008B6830 PC1.0 0x008B5E10 XB1.0 ?.
NiD3DShaderConstantMap::NiD3DShaderConstantMap(NiD3DRenderer* pkRenderer) :
    m_pkD3DDevice(NULL), 
    m_pkD3DRenderer(NULL), 
    m_pkD3DRenderState(NULL), 
    m_eUsage(NiD3DShaderConstantMap::SCM_USAGE_VERTEX), 
    m_bModified(true),
    m_eLastError(NISHADERERR_OK),
    m_pkLastShaderProgram(NULL)
{
    SetD3DRenderer(pkRenderer);
    m_aspEntries.RemoveAll();
}

// Locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x009A9900 XB1.2.1 0x829D8278 PC1.2 0x008BEFC0 PC1.1 0x00934A40 PC1.0 0x00934540 XB1.0 ?.
NiD3DShaderConstantMap::~NiD3DShaderConstantMap()
{
    assert(m_pkD3DRenderer);

    // We need to release any entries which are global
    for (unsigned int ui = 0; ui < m_aspEntries.GetAllocatedSize(); ui++)
    {
        NiPointer<NiD3DShaderConstantMapEntry> spEntry = m_aspEntries.GetAt(ui);
        if (spEntry && spEntry->IsGlobal())
            NiD3DShaderFactory::ReleaseGlobalShaderConstant(spEntry->GetKey());
    }
    m_aspEntries.RemoveAll();
    SetD3DRenderer(0);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x009A4720 XB1.2.1 ? PC1.2 0x008AF320 PC1.1 0x008B2720 PC1.0 0x008B1BD0 XB1.0 ?.
const void* NiD3DShaderConstantMap::GetType() const
{
    return &ms_ucTypeToken;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x009A8660 XB1.2.1 0x829D83A0 PC1.2 0x008BDB00 PC1.1 0x009337C0 PC1.0 0x009332C0 XB1.0 ?.
NiD3DShaderConstantMap::Error NiD3DShaderConstantMap::AddEntry(const char* pszKey,
    UInt32 uiFlags, UInt32 uiExtra, UInt32 uiShaderRegister, UInt32 uiRegisterCount,
    const char* pszVariableName, UInt32 uiDataSize, UInt32 uiDataStride,
    const void* pvDataSource, bool bCopyData)
{
    m_eLastError = OK;
    if (GetEntry(pszKey)) return m_eLastError = ERR_DUPLICATE;
    UInt32 map = uiFlags & NiD3DShaderConstantMapEntry::SCME_MAP_MASK;
    if (map == NiD3DShaderConstantMapEntry::SCME_MAP_ATTRIBUTE)
        m_eLastError = AddAttributeEntry(pszKey, uiFlags, uiExtra, uiShaderRegister,
            uiRegisterCount, pszVariableName, uiDataSize, uiDataStride, pvDataSource, bCopyData);
    else if (map == NiD3DShaderConstantMapEntry::SCME_MAP_CONSTANT)
        m_eLastError = AddConstantEntry(pszKey, uiFlags, uiExtra, uiShaderRegister,
            uiRegisterCount, pszVariableName, uiDataSize, uiDataStride, pvDataSource, bCopyData);
    else if (map == NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED)
        m_eLastError = AddPredefinedEntry(pszKey, uiExtra, uiShaderRegister, pszVariableName);
    else if (map == NiD3DShaderConstantMapEntry::SCME_MAP_GLOBAL)
        m_eLastError = AddGlobalEntry(pszKey, uiFlags, uiExtra, uiShaderRegister,
            uiRegisterCount, pszVariableName, uiDataSize, uiDataStride, pvDataSource, bCopyData);
    else if (map == NiD3DShaderConstantMapEntry::SCME_MAP_OPERATOR)
        m_eLastError = AddOperatorEntry(pszKey, uiFlags, uiExtra, uiShaderRegister,
            uiRegisterCount, pszVariableName);
    else if (map == NiD3DShaderConstantMapEntry::SCME_MAP_OBJECT)
        m_eLastError = AddObjectEntry(pszKey, uiShaderRegister, pszVariableName,
            uiExtra, NiD3DShaderConstantMapEntry::GetObjectType(uiFlags));
    else
        m_eLastError = ERR_MAPPING;
    return m_eLastError;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009A8800 XB1.2.1 0x829D8668 PC1.2 0x008BDCA0 PC1.1 0x00933950 PC1.0 0x00933450 XB1.0 ?.
NiD3DShaderConstantMap::Error NiD3DShaderConstantMap::AddPredefinedEntry(const char* pszKey, UInt32 uiExtra, UInt32 uiShaderRegister, const char* pszVariableName)
{
    // 
    NiD3DShaderConstantMapEntry* pkEntry = new NiD3DShaderConstantMapEntry();
    assert(pkEntry);

    pkEntry->SetKey(pszKey);
    pkEntry->SetExtra(uiExtra);
    pkEntry->SetShaderRegister(uiShaderRegister);
    pkEntry->SetVariableName(pszVariableName);

    // Set the flags to just the DEFINED type. The setup predefined call
    // will fill in the position masks
    pkEntry->SetFlags(NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED);

    // Look-up and set the data.
    m_eLastError = SetupPredefinedEntry(pkEntry);

    // Insert it!
    if (m_eLastError == NISHADERERR_OK)
    {
        m_eLastError = InsertEntry(pkEntry);
    }
    else
    {
        delete pkEntry;
    }

    return m_eLastError;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009A8890 XB1.2.1 0x829D8740 PC1.2 0x008BDD30 PC1.1 0x009339D0 PC1.0 0x009334D0 XB1.0 ?.
NiD3DShaderConstantMap::Error NiD3DShaderConstantMap::AddAttributeEntry(const char* pszKey, UInt32 uiFlags, UInt32 uiExtra, UInt32 uiShaderRegister, UInt32 uiRegisterCount, const char* pszVariableName, UInt32 uiDataSize, UInt32 uiDataStride, const void* pvDataSource, bool bCopyData)
{
    // 
    NiD3DShaderConstantMapEntry* pkEntry = new NiD3DShaderConstantMapEntry();
    assert(pkEntry);

    // Attributes will have to be retrieved from the geoemtry each time they
    // are set...
    pkEntry->SetKey(pszKey);

    // Make sure the flags are set correctly
    // Clear the old map
    uiFlags &= ~NiD3DShaderConstantMapEntry::SCME_MAP_MASK;
    // Set the confirmed one
    uiFlags |= NiD3DShaderConstantMapEntry::SCME_MAP_ATTRIBUTE;

    pkEntry->SetFlags(uiFlags);

    pkEntry->SetExtra(uiExtra);
    pkEntry->SetShaderRegister(uiShaderRegister);
    pkEntry->SetRegisterCount(uiRegisterCount);
    pkEntry->SetVariableName(pszVariableName);

    if (pvDataSource)
    {
        pkEntry->SetData(uiDataSize, uiDataStride, (void*)pvDataSource, 
            bCopyData);
    }

    // Insert it!
    m_eLastError = InsertEntry(pkEntry);
    if (m_eLastError != NISHADERERR_OK)
    {
        delete pkEntry;
    }

    return m_eLastError;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x009A8C40 XB1.2.1 0x829D91D8 PC1.2 0x008BE100 PC1.1 0x00933D50 PC1.0 0x00933850 XB1.0 ?.
NiD3DShaderConstantMap::Error NiD3DShaderConstantMap::AddConstantEntry(const char* pszKey, UInt32 uiFlags, UInt32 uiExtra, UInt32 uiShaderRegister, UInt32 uiRegisterCount, const char* pszVariableName, UInt32 uiDataSize, UInt32 uiDataStride, const void* pvDataSource, bool bCopyData)
{
    // 
    NiD3DShaderConstantMapEntry* pkEntry = new NiD3DShaderConstantMapEntry();
    assert(pkEntry);

    // 
    pkEntry->SetKey(pszKey);

    // Make sure the flags are set correctly
    // Clear the old map
    uiFlags &= ~NiD3DShaderConstantMapEntry::SCME_MAP_MASK;
    // Set the confirmed one
    uiFlags |= NiD3DShaderConstantMapEntry::SCME_MAP_CONSTANT;

    if (uiDataSize == 2 * sizeof(float))
        uiFlags |= NiShaderAttributeDesc::ATTRIB_TYPE_POINT2;
    else if (uiDataSize == 3 * sizeof(float))
        uiFlags |= NiShaderAttributeDesc::ATTRIB_TYPE_POINT3;
    else if (uiDataSize == 4 * sizeof(float))
        uiFlags |= NiShaderAttributeDesc::ATTRIB_TYPE_POINT4;
    else if (uiDataSize == 8 * sizeof(float))
        uiFlags |= NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
    else if (uiDataSize == 9 * sizeof(float))
        uiFlags |= NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3;
    else if (uiDataSize == 12 * sizeof(float))
        uiFlags |= NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;
    else if (uiDataSize == 16 * sizeof(float))
        uiFlags |= NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4;

    pkEntry->SetFlags(uiFlags);

    // 2.0: dword-strided non-bool/non-int constants take the program type
    // as their extra value (1 = vertex, 2 = pixel).
    if (!(uiDataSize & 3) && uiDataStride == 4 &&
        !pkEntry->IsBool() && !pkEntry->IsUnsignedInt())
    {
        if (IsExactType(&NiD3DSCM_Vertex::ms_ucTypeToken, this))
            uiExtra = 1;
        else if (IsExactType(&NiD3DSCM_Pixel::ms_ucTypeToken, this))
            uiExtra = 2;
    }

    pkEntry->SetExtra(uiExtra);
    pkEntry->SetShaderRegister(uiShaderRegister);
    pkEntry->SetRegisterCount(uiRegisterCount);
    pkEntry->SetVariableName(pszVariableName);

    pkEntry->SetData(uiDataSize, uiDataStride, (void*)pvDataSource, 
        bCopyData);

    // Insert it!
    m_eLastError = InsertEntry(pkEntry);
    if (m_eLastError != NISHADERERR_OK)
    {
        delete pkEntry;
    }

    return m_eLastError;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x009A8940 XB1.2.1 0x829D8828 PC1.2 0x008BDDE0 PC1.1 0x00933A70 PC1.0 0x00933570 XB1.0 ?.
NiD3DShaderConstantMap::Error NiD3DShaderConstantMap::AddGlobalEntry(const char* pszKey, UInt32 uiFlags, UInt32 uiExtra, UInt32 uiShaderRegister, UInt32 uiRegisterCount, const char* pszVariableName, UInt32 uiDataSize, UInt32 uiDataStride, const void* pvDataSource, bool bCopyData)
{
    // 
    NiD3DShaderConstantMapEntry* pkEntry = new NiD3DShaderConstantMapEntry();
    assert(pkEntry);

    // 
    pkEntry->SetKey(pszKey);

    pkEntry->SetExtra(uiExtra);
    // Make sure the flags are set correctly
    // Clear the old map
    uiFlags &= ~NiD3DShaderConstantMapEntry::SCME_MAP_MASK;
    // Set the confirmed one
    uiFlags |= NiD3DShaderConstantMapEntry::SCME_MAP_GLOBAL;
    pkEntry->SetFlags(uiFlags);

    pkEntry->SetShaderRegister(uiShaderRegister);
    pkEntry->SetRegisterCount(uiRegisterCount);
    pkEntry->SetVariableName(pszVariableName);

    pkEntry->SetData(uiDataSize, uiDataStride, (void*)pvDataSource, 
        bCopyData);

    // Insert it!
    m_eLastError = InsertEntry(pkEntry);
    if (m_eLastError != NISHADERERR_OK)
    {
        delete pkEntry;
    }
    else
    {
        // 2.0: global entries register their storage with the factory.
        if (!NiD3DShaderConstantMapEntry::ms_bAttributeTablesInitialized)
            NiD3DShaderConstantMapEntry::InitializeAttributeTables();
        NiShaderFactory::RegisterGlobalShaderConstant(pszKey,
            (NiShaderAttributeDesc::AttributeType)
                NiD3DShaderConstantMapEntry::ms_auiAttributeTypeMap[uiFlags & 0xFF],
            uiDataSize, (void*)pvDataSource);
    }

    return m_eLastError;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009A8A50 XB1.2.1 0x829D8988 PC1.2 0x008BDEF0 PC1.1 0x00933B50 PC1.0 0x00933650 XB1.0 ?.
NiD3DShaderConstantMap::Error NiD3DShaderConstantMap::AddOperatorEntry(const char* pszKey, UInt32 uiFlags, UInt32 uiExtra, UInt32 uiShaderRegister, UInt32 uiRegisterCount, const char* pszVariableName)
{
    // 
    NiD3DShaderConstantMapEntry* pkEntry = new NiD3DShaderConstantMapEntry();
    assert(pkEntry);

    // 
    pkEntry->SetKey(pszKey);

    // Make sure the flags are set correctly
    // Clear the old map
    uiFlags &= ~NiD3DShaderConstantMapEntry::SCME_MAP_MASK;
    // Set the confirmed one
    uiFlags |= NiD3DShaderConstantMapEntry::SCME_MAP_OPERATOR;
    pkEntry->SetFlags(uiFlags);

    pkEntry->SetExtra(uiExtra);
    pkEntry->SetShaderRegister(uiShaderRegister);
    pkEntry->SetRegisterCount(uiRegisterCount);
    pkEntry->SetVariableName(pszVariableName);

    // Insert it!
    m_eLastError = InsertEntry(pkEntry);
    if (m_eLastError != NISHADERERR_OK)
    {
        delete pkEntry;
    }

    return m_eLastError;
}

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x009A8AE0 XB1.2.1 0x829D8A48 PC1.2 0x008BDF80 PC1.1 0x00933BD0 PC1.0 0x009336D0 XB1.0 ?.
NiD3DShaderConstantMap::Error NiD3DShaderConstantMap::AddObjectEntry(
    const char* pszKey, UInt32 uiShaderRegister, const char* pszVariableName,
    UInt32 uiObjectIndex, UInt32 eObjectType)
{
    NiD3DShaderConstantMapEntry* pkEntry = new NiD3DShaderConstantMapEntry();
    pkEntry->SetKey(pszKey);
    pkEntry->SetShaderRegister(uiShaderRegister);
    pkEntry->SetVariableName(pszVariableName);
    pkEntry->SetExtra(uiObjectIndex);
    pkEntry->SetFlags(NiD3DShaderConstantMapEntry::ms_ausObjectFlagMap[eObjectType] |
        NiD3DShaderConstantMapEntry::SCME_MAP_OBJECT);

    m_eLastError = SetupObjectEntry(pkEntry);

    // Insert it!
    if (m_eLastError == NISHADERERR_OK)
    {
        m_eLastError = InsertEntry(pkEntry);
        return m_eLastError;
    }
    delete pkEntry;
    return m_eLastError;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009A8DD0 XB1.2.1 0x829D8BE0 PC1.2 0x008BE290 PC1.1 0x00933EA0 PC1.0 0x009339A0 XB1.0 ?.
NiD3DShaderConstantMapEntry* NiD3DShaderConstantMap::GetEntry(const char* pszKey)
{
    NiD3DShaderConstantMapEntry* pkEntry = 0;
    bool bFound = false;

    unsigned int uiSize = m_aspEntries.GetSize();
    for (unsigned int ui = 0; ui < uiSize; ui++)
    {
        pkEntry = m_aspEntries.GetAt(ui);
        if (pkEntry)
        {
            if (stricmp(pszKey, pkEntry->GetKey()) == 0)
            {
                bFound = true;
                break;
            }
        }
    }

    if (!bFound)
        return 0;

    return pkEntry;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009A8E20 XB1.2.1 0x829D8C68 PC1.2 0x008BE2E0 PC1.1 0x00933EF0 PC1.0 0x009339F0 XB1.0 ?.
NiD3DShaderConstantMapEntry* NiD3DShaderConstantMap::GetEntryAtIndex(UInt32 uiIndex)
{
    return m_aspEntries.GetAt(uiIndex);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009A9620 XB1.2.1 0x829D8FA8 PC1.2 0x008BEAE0 PC1.1 0x00934760 PC1.0 0x00934260 XB1.0 ?.
UInt32 NiD3DShaderConstantMap::GetEntryIndex(const char* pszKey)
{
    NiD3DShaderConstantMapEntry* pkEntry;
    unsigned int uiSize = m_aspEntries.GetSize();
    for (unsigned int ui = 0; ui < uiSize; ui++)
    {
        pkEntry = m_aspEntries.GetAt(ui);
        if (pkEntry)
        {
            if (stricmp(pszKey, pkEntry->GetKey()) == 0)
            {
                return ui;
            }
        }
    }

    return 0xffffffff;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x009A9740 XB1.2.1 0x829D8B38 PC1.2 0x008BEE00 PC1.1 0x00934880 PC1.0 0x00934380 XB1.0 ?.
NiD3DShaderConstantMap::Error NiD3DShaderConstantMap::RemoveEntry(const char* pszKey)
{
    unsigned int uiIndex = GetEntryIndex(pszKey);
    if (uiIndex != 0xffffffff)
    {
        NiD3DShaderConstantMapEntry* pkEntry = m_aspEntries.m_pBase[uiIndex];
        if (pkEntry && pkEntry->IsGlobal())
            NiShaderFactory::ReleaseGlobalShaderConstant(pszKey);
        m_aspEntries.SetAt(uiIndex, 0);
    }
    else
        m_eLastError = NID3DERR_ENTRYNOTFOUND;

    return m_eLastError;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x009A97B0 XB1.2.1 ? PC1.2 0x008BEE70 PC1.1 0x009348F0 PC1.0 0x009343F0 XB1.0 ?.
void NiD3DShaderConstantMap::SortByEnabled()
{
    UInt32 firstInactive = 0xFFFFFFFF;
    NiPointer<NiD3DShaderConstantMapEntry> entry;
    UInt32 size = m_aspEntries.m_usSize;
    if (size <= 1)
        return;
#ifdef VIBLIVION
    // Runs per shader per frame: skip when already partitioned (no NiPointer refcount traffic).
    {
        bool bSeenInactive = false, bSorted = true;
        for (UInt32 i = 0; i < size && bSorted; ++i)
        {
            NiD3DShaderConstantMapEntry* p = m_aspEntries.m_pBase[i];
            if (!p)
                continue;
            if (!p->m_bActive)
                bSeenInactive = true;
            else if (bSeenInactive)
                bSorted = false;
        }
        if (bSorted)
            return;
    }
#endif
    for (UInt32 i = 0; i < size; ++i)
    {
        entry = m_aspEntries.m_pBase[i];
        if (!entry)
            continue;
        if (entry->m_bActive == true)
        {
            if (firstInactive < i)
            {
                m_aspEntries.SetAt(i, m_aspEntries.m_pBase[firstInactive]);
                m_aspEntries.SetAt(firstInactive, entry);
                for (++firstInactive; firstInactive < size; ++firstInactive)
                {
                    entry = m_aspEntries.m_pBase[firstInactive];
                    if (!entry->m_bActive)
                        break;
                }
                if (firstInactive >= size)
                    return;
            }
        }
        else if (firstInactive > i)
            firstInactive = i;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x009A9AD0 XB1.2.1 ? PC1.2 0x008BF190 PC1.1 0x00934BF0 PC1.0 0x009346F0 XB1.0 ?.
NiD3DShaderConstantMap::Error NiD3DShaderConstantMap::InsertEntry(NiD3DShaderConstantMapEntry* pkEntry)
{
    if (m_aspEntries.AddFirstEmpty(pkEntry) == 0xffffffff)
    {
        // FAILED
        m_eLastError = NID3DERR_ENTRYNOTADDED;
    }

    return m_eLastError;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x009A8E30 XB1.2.1 0x829D8C78 PC1.2 0x008BE2F0 PC1.1 0x00933F00 PC1.0 0x00933A00 XB1.0 ?.
NiD3DShaderConstantMap::Error NiD3DShaderConstantMap::SetShaderConstants(NiD3DShaderProgram* pkShaderProgram,NiGeometry* pkGeometry,const NiSkinInstance* pkSkin,const void* pkPartition,NiGeometryBufferData* pkBuffData,const NiPropertyState* pkState,const NiDynamicEffectState* pkEffects,const void* kWorld,const void* kWorldBound,UInt32 uiPass,bool bGlobal)
{
    m_pkLastShaderProgram = pkShaderProgram;
    bool success = true;
    NiSCMExtraData* pkShaderData = static_cast<NiSCMExtraData*>(
        pkGeometry->GetExtraData(NiD3DShader::m_pcNDLShaderMapName));
    for (UInt32 i = 0; i < m_aspEntries.m_usSize; ++i)
    {
        NiD3DShaderConstantMapEntry* entry = m_aspEntries.m_pBase[i];
        if (!entry) continue;
        if (!entry->m_bActive) break;
        if (entry->m_uiShaderRegister == 0xFFFFFFFF &&
            entry->m_pszVariableName == 0)
            continue;
        Error error = 0;
        UInt32 mapping = entry->m_uiFlags &
            NiD3DShaderConstantMapEntry::SCME_MAP_MASK;
        if (mapping == NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED)
        {
            error = SetDefinedConstant(pkShaderProgram, entry, pkGeometry, pkSkin,
                pkPartition, pkBuffData, pkState, pkEffects, kWorld, kWorldBound, uiPass);
        }
        else if (mapping == NiD3DShaderConstantMapEntry::SCME_MAP_CONSTANT)
        {
            if (entry->m_uiExtra == 1)
            {
                error = FAILED(m_pkD3DDevice->SetVertexShaderConstantF(
                    entry->GetShaderRegister(),
                    (const float*)entry->GetDataSource(),
                    entry->GetRegisterCount()));
            }
            else if (entry->m_uiExtra == 2)
            {
                error = FAILED(m_pkD3DDevice->SetPixelShaderConstantF(
                    entry->GetShaderRegister(),
                    (const float*)entry->GetDataSource(),
                    entry->GetRegisterCount()));
            }
            else
            {
                error = SetConstantConstant(pkShaderProgram, entry, uiPass);
            }
        }
        else if (mapping == NiD3DShaderConstantMapEntry::SCME_MAP_ATTRIBUTE)
        {
            error = SetAttributeConstant(pkShaderProgram, entry, pkGeometry, pkSkin, pkPartition,
                pkBuffData, pkState, pkEffects, kWorld, kWorldBound, uiPass, bGlobal,
                pkShaderData);
        }
        else if (mapping == NiD3DShaderConstantMapEntry::SCME_MAP_GLOBAL)
        {
            error = SetGlobalConstant(pkShaderProgram, entry, uiPass);
        }
        else if (mapping == NiD3DShaderConstantMapEntry::SCME_MAP_OPERATOR)
        {
            error = SetOperatorConstant(pkShaderProgram, entry, pkGeometry, pkSkin, pkState,
                pkEffects, kWorld, kWorldBound, uiPass);
        }
        else if (mapping == NiD3DShaderConstantMapEntry::SCME_MAP_OBJECT)
        {
            error = SetObjectConstant(pkShaderProgram, entry, pkGeometry, pkSkin, pkPartition,
                pkBuffData, pkState, pkEffects, kWorld, kWorldBound, uiPass);
        }
        else
            success = false;
        if (error) success = false;
    }
    return !success;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x009A92E0 XB1.2.1 0x829D96B8 PC1.2 0x008BE7A0 PC1.1 0x009343C0 PC1.0 0x00933EC0 XB1.0 ?.
const void* NiD3DShaderConstantMap::MapConstantValue(
    NiD3DShaderConstantMapEntry* pkEntry)
{
    static UInt32 integerValue[4];
    static float vectorValue[4];
    static float matrixValue[16];
    UInt32 count = pkEntry->m_uiDataSize / pkEntry->m_uiDataStride;
    UInt32 type = pkEntry->GetAttributeType();
    switch (count)
    {
    case 1:
        if (type == 1)
        {
            // Bool constants have their own one-dword static, apart from integerValue.
            static UInt32 boolValue;
            boolValue = *static_cast<UInt8*>(pkEntry->m_pvDataSource);
            return &boolValue;
        }
        if (type == 3)
        {
            integerValue[0] = *static_cast<UInt32*>(pkEntry->m_pvDataSource);
            integerValue[1] = integerValue[2] = integerValue[3] = integerValue[0];
            return integerValue;
        }
        vectorValue[0] = *static_cast<float*>(pkEntry->m_pvDataSource);
        vectorValue[1] = vectorValue[2] = vectorValue[3] = vectorValue[0];
        return vectorValue;
    case 2:
    {
        if (type == 3)
        {
            const UInt32* integerSource =
                static_cast<const UInt32*>(pkEntry->m_pvDataSource);
            UInt32 first = integerSource[0];
            integerValue[0] = first;
            UInt32 second = integerSource[1];
            integerValue[1] = second;
            integerValue[3] = second;
            integerValue[2] = first;
            return integerValue;
        }
        const float* source = static_cast<const float*>(pkEntry->m_pvDataSource);
        vectorValue[0] = source[0]; vectorValue[1] = source[1];
        vectorValue[2] = vectorValue[0]; vectorValue[3] = vectorValue[1];
        return vectorValue;
    }
    case 3:
    {
        if (type == 3)
        {
            const UInt32* integerSource =
                static_cast<const UInt32*>(pkEntry->m_pvDataSource);
            integerValue[0] = integerSource[0];
            integerValue[1] = integerSource[1];
            integerValue[2] = integerSource[2];
            integerValue[3] = 1;
            return integerValue;
        }
        const float* source = static_cast<const float*>(pkEntry->m_pvDataSource);
        vectorValue[0] = source[0]; vectorValue[1] = source[1];
        vectorValue[2] = source[2]; vectorValue[3] = 1.0f;
        return vectorValue;
    }
    case 4:
        return pkEntry->m_pvDataSource;
    case 8:
    {
        const float* source = static_cast<const float*>(pkEntry->m_pvDataSource);
        matrixValue[0] = source[0]; matrixValue[1] = source[1];
        matrixValue[2] = source[2]; matrixValue[3] = source[3];
        matrixValue[4] = source[4]; matrixValue[5] = source[5];
        matrixValue[6] = source[6]; matrixValue[7] = source[7];
        matrixValue[8] = matrixValue[9] = matrixValue[10] = 0.0f;
        matrixValue[11] = 0.0f;
        matrixValue[12] = matrixValue[13] = matrixValue[14] = matrixValue[15] = 0.0f;
        return matrixValue;
    }
    case 9:
    {
        const float* source = static_cast<const float*>(pkEntry->m_pvDataSource);
        matrixValue[0] = source[0]; matrixValue[1] = source[1];
        matrixValue[2] = source[2]; matrixValue[3] = 0.0f;
        matrixValue[4] = source[3]; matrixValue[5] = source[4];
        matrixValue[6] = source[5]; matrixValue[7] = 0.0f;
        matrixValue[8] = source[6]; matrixValue[9] = source[7];
        matrixValue[10] = source[8]; matrixValue[11] = 0.0f;
        matrixValue[12] = matrixValue[13] = matrixValue[14] = matrixValue[15] = 0.0f;
        return matrixValue;
    }
    case 12:
    {
        const float* source = static_cast<const float*>(pkEntry->m_pvDataSource);
        matrixValue[0] = source[0]; matrixValue[1] = source[1];
        matrixValue[2] = source[2]; matrixValue[3] = source[3];
        matrixValue[4] = source[4]; matrixValue[5] = source[5];
        matrixValue[6] = source[6]; matrixValue[7] = source[7];
        matrixValue[8] = source[8]; matrixValue[9] = source[9];
        matrixValue[10] = source[10]; matrixValue[11] = source[11];
        matrixValue[12] = matrixValue[13] = matrixValue[14] = matrixValue[15] = 0.0f;
        return matrixValue;
    }
    case 16:
        return pkEntry->m_pvDataSource;
    }
    if (pkEntry->m_uiDataStride == 4 && !(count & 3))
        return pkEntry->m_pvDataSource;
    return 0;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x009A9040 XB1.2.1 0x829D93D0 PC1.2 0x008BE500 PC1.1 0x00934130 PC1.0 0x00933C30 XB1.0 ?.
const void* NiD3DShaderConstantMap::MapAttributeValue(NiD3DShaderConstantMapEntry* pkEntry,NiExtraData* pkExtra)
{
    static UInt32 integerValue[4];
    static float vectorValue[4];
    static float matrixValue[16];
    if (pkEntry->GetAttributeType() == NiD3DShaderConstantMapEntry::ATTRIB_TYPE_BOOL)
    {
        integerValue[0] = static_cast<NiBooleanExtraData*>(pkExtra)->GetValue();
        return integerValue;
    }
    if (pkEntry->GetAttributeType() == NiD3DShaderConstantMapEntry::ATTRIB_TYPE_STRING)
        return 0;
    if (pkEntry->GetAttributeType() == NiD3DShaderConstantMapEntry::ATTRIB_TYPE_UNSIGNEDINT)
    {
        integerValue[0] = static_cast<NiIntegerExtraData*>(pkExtra)->GetValue();
        integerValue[1] = integerValue[2] = integerValue[3] = integerValue[0];
        return integerValue;
    }
    if (pkEntry->IsFloat())
    {
        const float value = static_cast<NiFloatExtraData*>(pkExtra)->GetValue();
        vectorValue[0] = vectorValue[1] = vectorValue[2] = vectorValue[3] = value;
        return vectorValue;
    }
    NiFloatsExtraData* floats = static_cast<NiFloatsExtraData*>(pkExtra);
    if (pkEntry->IsPoint2())
    {
        unsigned int uiSize;
        float* pfValue;
        floats->GetArray(uiSize, pfValue);
        vectorValue[0] = pfValue[0]; vectorValue[1] = pfValue[1];
        vectorValue[2] = pfValue[0]; vectorValue[3] = pfValue[1];
        return vectorValue;
    }
    if (pkEntry->IsPoint3())
    {
        unsigned int uiSize;
        float* pfValue;
        floats->GetArray(uiSize, pfValue);
        vectorValue[0] = pfValue[0]; vectorValue[1] = pfValue[1];
        vectorValue[2] = pfValue[2]; vectorValue[3] = 1.0f;
        return vectorValue;
    }
    if (pkEntry->IsPoint4())
    {
        unsigned int uiSize;
        float* pfValue;
        floats->GetArray(uiSize, pfValue);
        vectorValue[0] = pfValue[0]; vectorValue[1] = pfValue[1];
        vectorValue[2] = pfValue[2]; vectorValue[3] = pfValue[3];
        return vectorValue;
    }
    if (pkEntry->IsMatrix3())
    {
        unsigned int uiSize;
        float* pfValue;
        floats->GetArray(uiSize, pfValue);
        matrixValue[0] = pfValue[0]; matrixValue[1] = pfValue[1]; matrixValue[2] = pfValue[2];
        matrixValue[3] = 0.0f;
        matrixValue[4] = pfValue[3]; matrixValue[5] = pfValue[4]; matrixValue[6] = pfValue[5];
        matrixValue[7] = 0.0f;
        matrixValue[8] = pfValue[6]; matrixValue[9] = pfValue[7]; matrixValue[10] = pfValue[8];
        matrixValue[11] = 0.0f;
        return matrixValue;
    }
    if (pkEntry->IsMatrix4())
    {
        unsigned int uiSize;
        float* pfValue;
        floats->GetArray(uiSize, pfValue);
        return pfValue;
    }
    if (pkEntry->IsColor())
    {
        NiColorExtraData* pkColorED = static_cast<NiColorExtraData*>(pkExtra);
        vectorValue[0] = pkColorED->GetRed(); vectorValue[1] = pkColorED->GetGreen();
        vectorValue[2] = pkColorED->GetBlue(); vectorValue[3] = pkColorED->GetAlpha();
        return vectorValue;
    }
    pkEntry->IsTexture();
    return 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiD3DShaderConstantMap::Error NiD3DShaderConstantMap::EvaluateOperator(
    NiD3DShaderConstantMapEntry* entry, void* geometry, const void* skin,
    const void* state, float* result, UInt32& resultCount)
{
    const UInt32 extra = entry->GetExtra();
    NiD3DShaderConstantMapEntry* operands[2] = {
        GetEntryAtIndex(extra & NiD3DShaderConstantMapEntry::SCME_OPERATOR_ENTRY1_MASK),
        GetEntryAtIndex((extra & NiD3DShaderConstantMapEntry::SCME_OPERATOR_ENTRY2_MASK) >>
            NiD3DShaderConstantMapEntry::SCME_OPERATOR_ENTRY2_SHIFT)
    };
    if (!operands[0] || !operands[1]) return 1;

    float values[2][16] = {{0}};
    UInt32 counts[2] = {0, 0};
    for (UInt32 operand = 0; operand < 2; ++operand)
    {
        NiD3DShaderConstantMapEntry* sourceEntry = operands[operand];
        const UInt32 mapping = sourceEntry->GetFlags() &
            NiD3DShaderConstantMapEntry::SCME_MAP_MASK;
        const void* source = 0;
        if (mapping == NiD3DShaderConstantMapEntry::SCME_MAP_DEFINED)
        {
            const UInt32 id = sourceEntry->GetInternal();
            const bool pixel = m_eUsage == SCM_USAGE_PIXEL;
            if (!pixel && id >= 1 && id <= 24)
            {
                NiD3DRenderer* renderer =
                    static_cast<NiD3DRenderer*>(m_pkD3DRenderer);
                if (!renderer) return 0x80000010;
                const UInt32 base = ((id - 1) % 12) + 1;
                float* matrix = values[operand];
                if (base <= 2)
                    memcpy(matrix, renderer->GetD3DProj(), 16 * sizeof(float));
                else if (base <= 4)
                    memcpy(matrix, renderer->GetD3DView(), 16 * sizeof(float));
                else if (base <= 6)
                    memcpy(matrix, renderer->GetD3DWorld(), 16 * sizeof(float));
                else if (base <= 8)
                    MultiplyOperatorMatrices(matrix, renderer->GetD3DWorld(),
                        renderer->GetD3DView());
                else if (base <= 10)
                    MultiplyOperatorMatrices(matrix, renderer->GetD3DView(),
                        renderer->GetD3DProj());
                else
                {
                    float worldView[16];
                    MultiplyOperatorMatrices(worldView, renderer->GetD3DWorld(),
                        renderer->GetD3DView());
                    MultiplyOperatorMatrices(matrix, worldView,
                        renderer->GetD3DProj());
                }
                if ((base & 1) == 0 && !InvertOperatorMatrix(matrix))
                    return 0x80000040;
                if (id >= 13)
                    for (UInt32 row = 0; row < 4; ++row)
                        for (UInt32 column = row + 1; column < 4; ++column)
                        {
                            const float value = matrix[row * 4 + column];
                            matrix[row * 4 + column] = matrix[column * 4 + row];
                            matrix[column * 4 + row] = value;
                        }
                counts[operand] = 16;
                continue;
            }
            if (!pixel && id >= 25 && id <= 32)
            {
                const NiSkinInstance* skinInstance =
                    static_cast<const NiSkinInstance*>(skin);
                if (!skinInstance ||
                    !skinInstance->GetSkinToWorldWorldToSkinMatrix())
                    return 0x80000010;
                NiD3DRenderer* renderer =
                    static_cast<NiD3DRenderer*>(m_pkD3DRenderer);
                float* matrix = values[operand];
                float combined[16];
                memcpy(matrix, skinInstance->GetSkinToWorldWorldToSkinMatrix(),
                    16 * sizeof(float));
                MultiplyOperatorMatrices(combined, matrix, renderer->GetD3DView());
                memcpy(matrix, combined, sizeof(combined));
                if (id >= 29)
                {
                    MultiplyOperatorMatrices(combined, matrix,
                        renderer->GetD3DProj());
                    memcpy(matrix, combined, sizeof(combined));
                }
                if ((id == 26 || id == 28 || id == 30 || id == 32) &&
                    !InvertOperatorMatrix(matrix)) return 0x80000040;
                if (id == 27 || id == 28 || id == 31 || id == 32)
                    for (UInt32 row = 0; row < 4; ++row)
                        for (UInt32 column = row + 1; column < 4; ++column)
                        {
                            const float value = matrix[row * 4 + column];
                            matrix[row * 4 + column] = matrix[column * 4 + row];
                            matrix[column * 4 + row] = value;
                        }
                counts[operand] = 16;
                continue;
            }
            if (!pixel && id >= 37 && id <= 68)
            {
                const NiPropertyState* propertyState =
                    static_cast<const NiPropertyState*>(state);
                NiTexturingProperty* texturing = propertyState ?
                    propertyState->GetTexturing() : 0;
                NiTexturingProperty::Map* map = 0;
                const UInt32 group = (id - 37) / 4;
                if (texturing)
                {
                    if (group == 0) map = texturing->GetMapAt(0);
                    else if (group == 1) map = texturing->GetMapAt(5);
                    else if (group == 2) map = texturing->GetMapAt(2);
                    else if (group == 3) map = texturing->GetMapAt(3);
                    else if (group == 4) map = texturing->GetMapAt(4);
                    else if (group == 5) map = texturing->GetMapAt(5);
                    else if (group == 6)
                        map = texturing->GetMapAt(6 + sourceEntry->GetExtra());
                    else map = texturing->GetShaderMap(sourceEntry->GetExtra());
                }
                const NiTextureTransform* transform = map ?
                    map->GetTextureTransform() : 0;
                const NiMatrix3* source = transform ? transform->GetMatrix() : 0;
                float* matrix = values[operand];
                memset(matrix, 0, 16 * sizeof(float));
                if (source)
                {
                    matrix[0] = source->GetEntry(0, 0);
                    matrix[4] = source->GetEntry(0, 1);
                    matrix[12] = source->GetEntry(0, 2);
                    matrix[1] = source->GetEntry(1, 0);
                    matrix[5] = source->GetEntry(1, 1);
                    matrix[13] = source->GetEntry(1, 2);
                }
                else matrix[0] = matrix[5] = matrix[10] = matrix[15] = 1.0f;
                const UInt32 variant = (id - 37) & 3;
                if ((variant == 1 || variant == 3) &&
                    !InvertOperatorMatrix(matrix)) return 0x80000040;
                if (variant == 2 || variant == 3)
                    for (UInt32 row = 0; row < 4; ++row)
                        for (UInt32 column = row + 1; column < 4; ++column)
                        {
                            const float value = matrix[row * 4 + column];
                            matrix[row * 4 + column] = matrix[column * 4 + row];
                            matrix[column * 4 + row] = value;
                        }
                counts[operand] = 16;
                continue;
            }
            const UInt32 taylorSin = pixel ? 1 : 80;
            const UInt32 taylorCos = pixel ? 2 : 81;
            const UInt32 timeFirst = pixel ? 3 : 82;
            const UInt32 timeLast = pixel ? 7 : 86;
            const UInt32 materialFirst = pixel ? 8 : 73;
            const UInt32 materialLast = pixel ? 12 : 77;
            counts[operand] = 4;
            if (id == taylorSin || id == taylorCos)
            {
                source = sourceEntry->GetDataSource();
                if (!source) return 0x80000010;
                memcpy(values[operand], source, 4 * sizeof(float));
                continue;
            }
            if (id >= timeFirst && id <= timeLast)
            {
                if (!geometry) return 1;
                NiExtraData* timeData = static_cast<NiGeometry*>(geometry)->
                    GetExtraData("NDL_UpdateTime");
                if (!timeData) return 0x80000010;
                const float time = static_cast<NiFloatExtraData*>(timeData)->GetValue();
                const UInt32 kind = id - timeFirst;
                if (kind == 4)
                {
                    values[operand][0] = time;
                    values[operand][1] = sinf(time);
                    values[operand][2] = cosf(time);
                    values[operand][3] = tanf(time);
                }
                else
                {
                    const float value = kind == 0 ? time : (kind == 1 ? sinf(time) :
                        (kind == 2 ? cosf(time) : tanf(time)));
                    for (UInt32 i = 0; i < 4; ++i) values[operand][i] = value;
                }
                continue;
            }
            if (id >= materialFirst && id <= materialLast)
            {
                const NiPropertyState* propertyState =
                    static_cast<const NiPropertyState*>(state);
                NiMaterialProperty* material = propertyState ?
                    propertyState->GetMaterial() : 0;
                if (!material) return 0x80000010;
                const UInt32 kind = id - materialFirst;
                if (kind == 4)
                    for (UInt32 i = 0; i < 4; ++i)
                        values[operand][i] = material->GetShineness();
                else
                {
                    const NiColor* color = kind == 0 ? &material->GetDiffuseColor() :
                        (kind == 1 ? &material->GetAmbientColor() :
                        (kind == 2 ? &material->GetSpecularColor() : &material->GetEmittance()));
                    values[operand][0] = color->r;
                    values[operand][1] = color->g;
                    values[operand][2] = color->b;
                    values[operand][3] = material->GetAlpha();
                }
                continue;
            }
            return 0x80000040;
        }
        if (mapping == NiD3DShaderConstantMapEntry::SCME_MAP_ATTRIBUTE)
        {
            if (!geometry) return 1;
            NiExtraData* extraData = static_cast<NiGeometry*>(geometry)->GetExtraData(
                sourceEntry->GetKey());
            source = extraData ? MapAttributeValue(sourceEntry, extraData) : 0;
        }
        else if (mapping == NiD3DShaderConstantMapEntry::SCME_MAP_CONSTANT ||
            mapping == NiD3DShaderConstantMapEntry::SCME_MAP_GLOBAL)
            source = MapConstantValue(sourceEntry);
        else
            return 0x80000040;
        if (!source) return 0x80000010;

        const UInt32 type = sourceEntry->GetFlags() & 0xFF;
        counts[operand] = type == 9 ? 16 : (type == 8 ? 12 :
            (type == 5 ? 2 : (type == 6 ? 3 : (type == 7 || type == 10 ? 4 : 1))));
        if (type == 1 || type == 3)
        {
            const UInt32* integers = static_cast<const UInt32*>(source);
            for (UInt32 i = 0; i < counts[operand]; ++i)
                values[operand][i] = static_cast<float>(integers[i]);
        }
        else
            memcpy(values[operand], source, counts[operand] * sizeof(float));
        if (counts[operand] == 12) values[operand][15] = 1.0f;
    }

    resultCount = counts[0] > counts[1] ? counts[0] : counts[1];
    const UInt32 operation = extra & NiD3DShaderConstantMapEntry::SCME_OPERATOR_MASK;
    if (operation == NiD3DShaderConstantMapEntry::SCME_OPERATOR_MULTIPLY &&
        counts[0] >= 12 && counts[1] >= 12)
    {
        resultCount = 16;
        for (UInt32 row = 0; row < 4; ++row)
            for (UInt32 column = 0; column < 4; ++column)
            {
                float value = 0.0f;
                for (UInt32 index = 0; index < 4; ++index)
                    value += values[0][row * 4 + index] *
                        values[1][index * 4 + column];
                result[row * 4 + column] = value;
            }
    }
    else
    {
        for (UInt32 i = 0; i < resultCount; ++i)
        {
            const float left = values[0][counts[0] == 1 ? 0 : i];
            const float right = values[1][counts[1] == 1 ? 0 : i];
            if (operation == NiD3DShaderConstantMapEntry::SCME_OPERATOR_MULTIPLY)
                result[i] = left * right;
            else if (operation == NiD3DShaderConstantMapEntry::SCME_OPERATOR_DIVIDE)
                result[i] = right != 0.0f ? left / right : 0.0f;
            else if (operation == NiD3DShaderConstantMapEntry::SCME_OPERATOR_ADD)
                result[i] = left + right;
            else if (operation == NiD3DShaderConstantMapEntry::SCME_OPERATOR_SUBTRACT)
                result[i] = left - right;
            else return 1;
        }
    }
    if ((extra & NiD3DShaderConstantMapEntry::SCME_OPERATOR_RESULT_INVERSE) && resultCount == 16 &&
        !InvertOperatorMatrix(result))
        return 0x80000040;
    if ((extra & NiD3DShaderConstantMapEntry::SCME_OPERATOR_RESULT_TRANSPOSE) && resultCount == 16)
        for (UInt32 row = 0; row < 4; ++row)
            for (UInt32 column = row + 1; column < 4; ++column)
            {
                const float value = result[row * 4 + column];
                result[row * 4 + column] = result[column * 4 + row];
                result[column * 4 + row] = value;
            }
    return 0;
}

// FUNCTION PC1.2.1 0x009A4730 XB1.2.1 0x829CF638 PC1.2 0x008AF330 PC1.1 0x008B68C0 PC1.0 0x008B5EA0 XB1.0 ?.

// FUNCTION PC1.2.1 0x009A4670 XB1.2.1 ? PC1.2 0x008AF270 PC1.1 0x008B6800 PC1.0 0x008B5DE0 XB1.0 ?.
template class NiTArray<NiPointer<NiD3DShaderConstantMapEntry> >;

// GLOBAL PC1.2.1 0x00BAA950 XB1.2.1 ? PC1.2 0x00BA3D80 PC1.1 0x00B6D870 PC1.0 0x00B53BD0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
D3DXALIGNEDMATRIX NiD3DShaderConstantMap::ms_kD3DMatResult;
// GLOBAL PC1.2.1 0x00BAA9E0 XB1.2.1 ? PC1.2 0x00BA3E10 PC1.1 0x00B6D8C0 PC1.0 0x00B53C20 XB1.0 ?. Name src: Gamebryo 1.2.2.6
D3DXALIGNEDMATRIX NiD3DShaderConstantMap::ms_kD3DMat[2];
// GLOBAL PC1.2.1 0x00BAAA60 XB1.2.1 ? PC1.2 0x00BA3E90 PC1.1 0x00B6D9A8 PC1.0 0x00B53D08 XB1.0 ?. Name src: Gamebryo 1.2.2.6
D3DXVECTOR4 NiD3DShaderConstantMap::ms_kD3DVector4Result;
// GLOBAL PC1.2.1 0x00BAAA70 XB1.2.1 ? PC1.2 0x00BA3EA0 PC1.1 0x00B6D940 PC1.0 0x00B53CA0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
D3DXVECTOR4 NiD3DShaderConstantMap::ms_kD3DVector4[2];

// GLOBAL PC1.2.1 0x00B329C4 XB1.2.1 ? PC1.2 0x00B2BD90 PC1.1 0x00AE8270 PC1.0 0x00AD2C60 XB1.0 ?. Name src: Gamebryo 1.2.2.6
float NiD3DShaderConstantMap::ms_vTaylorSin[4] =
    { 1.0f, -0.16161616f, 0.0083333f, -0.00019841f };
// GLOBAL PC1.2.1 0x00B329D4 XB1.2.1 ? PC1.2 0x00B2BDA0 PC1.1 0x00AE8280 PC1.0 0x00AD2C70 XB1.0 ?. Name src: Gamebryo 1.2.2.6
float NiD3DShaderConstantMap::ms_vTaylorCos[4] =
    { -0.5f, -0.041666666f, -0.0013888889f, 0.000024801587f };

// GLOBAL PC1.2.1 0x00BAA930 XB1.2.1 ? PC1.2 0x00BA3D60 PC1.1 0x00B6D850 PC1.0 0x00B53BB0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
BOOL NiD3DShaderConstantMap::ms_bMappingValue = false;
// GLOBAL PC1.2.1 0x00BAA934 XB1.2.1 ? PC1.2 0x00BA3D64 PC1.1 0x00B6D854 PC1.0 0x00B53BB4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
int NiD3DShaderConstantMap::ms_aiMappingValue[4] = {0, 0, 0, 0};
// GLOBAL PC1.2.1 0x00BAA990 XB1.2.1 ? PC1.2 0x00BA3DC0 PC1.1 0x00B6D8B0 PC1.0 0x00B53C10 XB1.0 ?. Name src: Gamebryo 1.2.2.6
float NiD3DShaderConstantMap::ms_vMappingValue[4];
// GLOBAL PC1.2.1 0x00BAA9A0 XB1.2.1 ? PC1.2 0x00BA3DD0 PC1.1 0x00B6D960 PC1.0 0x00B53CC0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
D3DXMATRIX NiD3DShaderConstantMap::ms_mMappingValue;

