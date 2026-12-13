// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Misc/SceneGraph.cpp).
#include "BSShader/BSRenderedTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include <math.h>
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/BSFogProperty.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "TESShared/MessageHandler.h"
#include <stdio.h>
#include <string.h>
#include "TESShared/Message.h"
#include "TESShared/Renderer.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/TES.h"
#include "TESShared/TESObjectCELL.h"
#include <windows.h>

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009D9AC0 XB1.2.1 ? PC1.2 0x009D97E0 PC1.1 0x0099A2B0 PC1.0 0x009994D0 XB1.0 ?.
// DEST PC1.2.1 0x00A17300 XB1.2.1 ? PC1.2 0x00A17020 PC1.1 0x009EF620 PC1.0 0x009DDFD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B03144 XB1.2.1 ? PC1.2 0x00B03144 PC1.1 0x00AEAE14 PC1.0 0x00AD550C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bAutoViewDistance("bAutoViewDistance:Display", false);
// INIT PC1.2.1 0x009D9B20 XB1.2.1 ? PC1.2 0x009D9840 PC1.1 0x0099A2D0 PC1.0 0x009994F0 XB1.0 ?.
// DEST PC1.2.1 0x00A17330 XB1.2.1 ? PC1.2 0x00A17050 PC1.1 0x009EF630 PC1.0 0x009DDFE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0314C XB1.2.1 ? PC1.2 0x00B0314C PC1.1 0x00AEAE74 PC1.0 0x00AD556C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iAutoViewLowFrameRate("iAutoViewLowFrameRate:Display", 20);
// INIT PC1.2.1 0x009D9B80 XB1.2.1 ? PC1.2 0x009D98A0 PC1.1 0x0099A2F0 PC1.0 0x00999510 XB1.0 ?.
// DEST PC1.2.1 0x00A17360 XB1.2.1 ? PC1.2 0x00A17080 PC1.1 0x009EF640 PC1.0 0x009DDFF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B03154 XB1.2.1 ? PC1.2 0x00B03154 PC1.1 0x00AEAE54 PC1.0 0x00AD554C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iAutoViewHiFrameRate("iAutoViewHiFrameRate:Display", 40);
// INIT PC1.2.1 0x009D9BE0 XB1.2.1 ? PC1.2 0x009D9900 PC1.1 0x0099A310 PC1.0 0x00999530 XB1.0 ?.
// DEST PC1.2.1 0x00A17390 XB1.2.1 ? PC1.2 0x00A170B0 PC1.1 0x009EF650 PC1.0 0x009DE000 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0315C XB1.2.1 ? PC1.2 0x00B0315C PC1.1 0x00AEAE1C PC1.0 0x00AD5514 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iAutoViewMinDistance("iAutoViewMinDistance:Display", 2000);

// INIT PC1.2.1 0x009D98C0 XB1.2.1 ? PC1.2 0x009D95E0 PC1.1 0x0099A1F0 PC1.0 0x00999410 XB1.0 ?.
// DEST PC1.2.1 0x00A17210 XB1.2.1 ? PC1.2 0x00A16F30 PC1.1 0x009EF5D0 PC1.0 0x009DDF80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0311C XB1.2.1 ? PC1.2 0x00B0311C PC1.1 0x00AEAE6C PC1.0 0x00AD5564 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> SceneGraph::fNoLODFarDistanceMin("fNoLODFarDistanceMin:Display", 1.7e+03f);
// INIT PC1.2.1 0x009D9920 XB1.2.1 ? PC1.2 0x009D9640 PC1.1 0x0099A210 PC1.0 0x00999430 XB1.0 ?.
// DEST PC1.2.1 0x00A17240 XB1.2.1 ? PC1.2 0x00A16F60 PC1.1 0x009EF5E0 PC1.0 0x009DDF90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B03124 XB1.2.1 ? PC1.2 0x00B03124 PC1.1 0x00AEAE9C PC1.0 0x00AD5594 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> SceneGraph::fNoLODFarDistanceMax("fNoLODFarDistanceMax:Display", 1.024e+04f);
// INIT PC1.2.1 0x009D9980 XB1.2.1 ? PC1.2 0x009D96A0 PC1.1 0x0099A230 PC1.0 0x00999450 XB1.0 ?.
// DEST PC1.2.1 0x00A17270 XB1.2.1 ? PC1.2 0x00A16F90 PC1.1 0x009EF5F0 PC1.0 0x009DDFA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0312C XB1.2.1 ? PC1.2 0x00B0312C PC1.1 0x00AEAE4C PC1.0 0x00AD5544 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> SceneGraph::fNoLODFarDistancePct("fNoLODFarDistancePct:Display", 1.0f);
// INIT PC1.2.1 0x009D99E0 XB1.2.1 ? PC1.2 0x009D9700 PC1.1 0x0099A250 PC1.0 0x00999470 XB1.0 ?.
// DEST PC1.2.1 0x00A172A0 XB1.2.1 ? PC1.2 0x00A16FC0 PC1.1 0x009EF600 PC1.0 0x009DDFB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B03134 XB1.2.1 ? PC1.2 0x00B03134 PC1.1 0x00AEAE7C PC1.0 0x00AD5574 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> SceneGraph::fNearDistance("fNearDistance:Display", 1e+01f);
// INIT PC1.2.1 0x009D9A40 XB1.2.1 ? PC1.2 0x009D9760 PC1.1 0x0099A270 PC1.0 0x00999490 XB1.0 ?.
// DEST PC1.2.1 0x00A172D0 XB1.2.1 ? PC1.2 0x00A16FF0 PC1.1 0x009EF610 PC1.0 0x009DDFC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B0313C XB1.2.1 ? PC1.2 0x00B0313C PC1.1 0x00AEAE84 PC1.0 0x00AD557C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> SceneGraph::fDefaultFOV("fDefaultFOV:Display", 75.0f);

// FUNCTION PC1.2.1 0x00411730 XB1.2.1 0x8211DC58 PC1.2 0x00411700 PC1.1 0x00411010 PC1.0 0x00411170 XB1.0 ?.











// INIT PC1.2.1 0x009D9AA0 XB1.2.1 0x829DB468 PC1.2 0x009D97C0 PC1.1 0x0099A290 PC1.0 0x009994B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33454 XB1.2.1 0x82AF1918 PC1.2 0x00B33454 PC1.1 0x00AEAEA8 PC1.0 0x00AD55A0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(SceneGraph, NiNode);

// FUNCTION PC1.2.1 0x00410FF0 XB1.2.1 ? PC1.2 0x00410FC0 PC1.1 0x004108F0 PC1.0 0x00410A50 XB1.0 ?.
SceneGraph::~SceneGraph()
{
    const char* pcName = m_pcName;
    SendProgramFlowMessage("SceneGraph '%s' Released.", pcName);
    spCamera = 0;
    delete pCuller;
    delete pVisArray;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00411100 XB1.2.1 0x8211DD20 PC1.2 0x004110D0 PC1.1 0x004109E0 PC1.0 0x00410B40 XB1.0 ?.
void SceneGraph::SetCameraScene()
{
    if (spCamera->GetParent() != GetAt(0))
    {
        ((NiNode*)GetAt(0))->AttachChild(spCamera, true);
        spCamera->Update(0.0f, true);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00411160 XB1.2.1 0x8211DDB8 PC1.2 0x00411130 PC1.1 0x00410A40 PC1.0 0x00410BA0 XB1.0 ?.
void SceneGraph::SetCameraFOV(float afFOV, bool abForce)
{
    if (!abForce && fCurrentFOV == afFOV)
        return;
    fCurrentFOV = afFOV;
    float theta = afFOV * 0.01745329238474369f * 0.5f;
    NiFrustum fr(false);
    fr.m_fFar = GetFarDistance();
    fr.m_fNear = SceneGraph::fNearDistance.uValue.f;
    spCamera->SetMaxFarNearRatio(fr.m_fFar / fr.m_fNear);
    double dAspect = (double)Renderer::GetScreenHeight() / Renderer::GetScreenWidth();
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
    float fTop;
    float fHeightByWidth = dAspect;
    if (bMenuSceneGraph)
    {
        float fTan = tan((double)theta);
        fr.m_fLeft = -fTan;
        fr.m_fRight = fTan;
        fTop = dAspect * fTan;
    }
    else
    {
        float fScale = 0.75f / fHeightByWidth;
        float fTan = tan((double)theta) * fScale;
        fr.m_fLeft = -fTan;
        fr.m_fRight = fTan;
        fTop = fTan * fHeightByWidth;
    }
    fr.m_fBottom = -fTop;
    fr.m_fTop = fTop;
#else
    if (bMenuSceneGraph)
    {
        float fHeightByWidth = dAspect;
        float fTan = tan((double)theta);
        float fNegTan = -fTan;
        fr.m_fLeft = fNegTan;
        fr.m_fRight = fTan;
        fr.m_fBottom = fNegTan * fHeightByWidth;
        fr.m_fTop = fHeightByWidth * fTan;
    }
    else
    {
        float fHeightByWidth = dAspect;
        float fScale = 0.75f / dAspect;
        float fTan = tan((double)theta);
        float fNegTan = -fTan;
        fr.m_fLeft = fNegTan * fScale;
        fr.m_fRight = fTan * fScale;
        fr.m_fBottom = fNegTan * fHeightByWidth * fScale;
        fr.m_fTop = fScale * (fHeightByWidth * fTan);
    }
#endif
    spCamera->SetViewFrustum(fr);
    spCamera->Update(0.0f, true);
    spCamera->SetLODAdjust(afFOV / SceneGraph::fDefaultFOV.uValue.f);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004112E0 XB1.2.1 ? PC1.2 0x004112B0 PC1.1 0x00410B50 PC1.0 0x00410CB0 XB1.0 ?.
void SceneGraph::UpdateCameraFOV()
{
    NiRect<float> port;
    port.m_left = 0.0f;
    port.m_right = 1.0f;
    port.m_top = 1.0f;
    port.m_bottom = 0.0f;
    spCamera->SetViewPort(port);
    SetCameraFOV(fCurrentFOV, true);
}

// Frame rate based view distance settings.
// GLOBAL PC1.2.1 0x00B03144 XB1.2.1 ? PC1.2 0x00B03144 PC1.1 0x00AEAE14 PC1.0 0x00AD550C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bAutoViewDistance;
// GLOBAL PC1.2.1 0x00B0314C XB1.2.1 ? PC1.2 0x00B0314C PC1.1 0x00AEAE74 PC1.0 0x00AD556C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iAutoViewLowFrameRate;
// GLOBAL PC1.2.1 0x00B03154 XB1.2.1 ? PC1.2 0x00B03154 PC1.1 0x00AEAE54 PC1.0 0x00AD554C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iAutoViewHiFrameRate;
// GLOBAL PC1.2.1 0x00B0315C XB1.2.1 ? PC1.2 0x00B0315C PC1.1 0x00AEAE1C PC1.0 0x00AD5514 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iAutoViewMinDistance;
#include "TESShared/BSTimer.h"
#include "TESShared/TESTerrainLODManager.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00411330 XB1.2.1 0x8211E0F0 PC1.2 0x00411300 PC1.1 0x00410BB0 PC1.0 0x00410D10 XB1.0 ?.
void SceneGraph::SetViewDistanceBasedOnFrameRate()
{
    if (bAutoViewDistance.uValue.b)
    {
        static float sfFarDistance = GetFarDistance();
        float fpercent = appTimer.GetSeconds();
        if (fpercent > 1.0f / iAutoViewLowFrameRate.uValue.i || fpercent < 1.0f / iAutoViewHiFrameRate.uValue.i)
        {
            float fmaxDist = GetFarDistance();
            float fminDist = (float)iAutoViewMinDistance.uValue.i;
            float fcalcDist = fminDist;
            fpercent = (1.0f / appTimer.GetSeconds() - iAutoViewLowFrameRate.uValue.i) / iAutoViewHiFrameRate.uValue.i;
            if (fpercent > 1.0f)
                fcalcDist = fmaxDist;
            else if (fpercent > 0.0f)
                fcalcDist = fminDist + fpercent * (fmaxDist - fminDist);
            float fdelta = fcalcDist - sfFarDistance;
            if (fabs(fdelta) > 10.0f)
            {
                NiCamera* pcamera = Main::spWorldRoot->spCamera;
                NiFrustum frustum = pcamera->GetViewFrustum();
                sfFarDistance = appTimer.GetSeconds() * fdelta + sfFarDistance;
                frustum.m_fFar = sfFarDistance;
                pcamera->SetViewFrustum(frustum);
            }
        }
    }
}

// Clip distance settings. Names unknown.

// Maps a value from a range to 0..1.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline float SceneGraph_Normalize(float afValue, float afMin, float afMax)
{
    return (afValue - afMin) / (afMax - afMin);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00410EE0 XB1.2.1 0x8211DFD0 PC1.2 0x00410EB0 PC1.1 0x00410840 PC1.0 0x004109A0 XB1.0 ?.
float SceneGraph::GetFarDistance()
{
    float ffar;
    if (this->bMenuSceneGraph)
        ffar = 20480.0f;
    else
    {
        if (TESTerrainLODManager::IsLandLODEnabled())
        {
            if (tes && tes->GetInterior() && tes->GetSky()->GetMode() == 1)
            {
                ffar = tes->GetInterior()->GetDataClipDist();
                if (ffar <= 0.0f || ffar > 283840.0f)
                    ffar = 283840.0f;
            }
            else
                ffar = 283840.0f;
        }
        else
        {
            if (tes && tes->GetInterior() && tes->GetSky()->GetMode() == 1)
            {
                ffar = tes->GetInterior()->GetDataClipDist();
                if (ffar <= 0.0f || ffar > *SceneGraph::fNoLODFarDistanceMax.GetFloatPtr())
                    ffar = *SceneGraph::fNoLODFarDistanceMax.GetFloatPtr();
            }
            else
                ffar = SceneGraph::fNoLODFarDistanceMax.uValue.f;
            float fMin = 0.0f;
            float fMax = 1.0f;
            ffar = SceneGraph::fNoLODFarDistanceMin.uValue.f + (ffar - SceneGraph::fNoLODFarDistanceMin.uValue.f) * ((SceneGraph::fNoLODFarDistancePct.uValue.f - fMin) / (fMax - fMin));
        }
    }
    return ffar;
}


// Args src: OR PDB.
// FUNCTION PC1.2.1 0x004114E0 XB1.2.1 0x8211DA10 PC1.2 0x004114B0 PC1.1 0x00410D30 PC1.0 0x00410E90 XB1.0 ?.
SceneGraph::SceneGraph(char* apSceneGraphName, bool abMenuSceneGraph, NiCamera* apCamera) : NiNode(0)
{
    SendProgramFlowMessage("SceneGraph '%s' Created. Camera name '%s'.", apSceneGraphName,
        apCamera ? apCamera->GetName() : "CreateNewCamera");
    bMenuSceneGraph = abMenuSceneGraph;
    pCuller = new NiCullingProcess(0);
    pVisArray = 0;
    char* message = messageInstance.GetMessage();
    sprintf(message, "%sRoot Node", apSceneGraphName);
    SetName(message);
    NiNode* pcameraRoot = new NiNode(0);
    sprintf(message, "%sRoot CameraNode", apSceneGraphName);
    pcameraRoot->SetName(message);
    AttachChild(pcameraRoot, true);
    if (apCamera)
        spCamera = apCamera;
    else
    {
        spCamera = new NiCamera;
        sprintf(message, "%sRoot Camera", apSceneGraphName);
        spCamera->SetName(message);
        NiRect<float> port(0.0f, 1.0f, 1.0f, 0.0f);
        spCamera->SetViewPort(port);
        float afRotate[9] = { 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f };
        spCamera->SetRotate(*(NiMatrix3*)afRotate);
        spCamera->m_fMinNearPlaneDist = 1.0f;
        NiCamera* pCamera = spCamera;
        pCamera->m_fMaxFarNearRatio = GetFarDistance() / SceneGraph::fNearDistance.uValue.f;
#ifdef VIBLIVION
        SetCameraFOV(bMenuSceneGraph ? 75.0f : SceneGraph::fDefaultFOV.uValue.f, true);   // the menu canvas is laid out for 75 degrees
#else
        SetCameraFOV(SceneGraph::fDefaultFOV.uValue.f, true);
#endif
    }
    SetCameraScene();
}

#ifndef XENON // the Xbox build compiles these messages out
// Name src: inferred.
// FUNCTION PC1.2.1 0x0040FEC0 XB1.2.1 - PC1.2 0x0040FE90 PC1.1 0x00404710 PC1.0 0x00404720 XB1.0 ?.
void SendProgramFlowMessage(const char* apFormat, ...)
{
    va_list args;
    va_start(args, apFormat);
    MessageHandler::VSend(M_PROGRAMFLOW, apFormat, args);
    va_end(args);
}
#endif

// Emits the vtable. Not in the game.
// Name src: inferred.
// FUNCTION PC1.2.1 F0x005645B0 XB1.2.1 ? PC1.2 F0x00405A80 PC1.1 F0x00557B50 PC1.0 F0x005581E0 XB1.0 ?.
NiAVObject* SceneGraph::GetFirstChildOutOfLine()
{
    return GetAt(0);
}

