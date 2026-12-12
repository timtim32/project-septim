// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSFadeNode.h).

#ifndef GAMEBRYO_BSFADENODE_H
#define GAMEBRYO_BSFADENODE_H

#ifndef GENERATED_SKELETONS_H
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "TESShared/TESObject.h"

class NiExtraData;
#endif

// Type location src: OR PDB.
// CLASS BSFadeNode. Name src: EXE
class BSFadeNode : public NiNode
{
    friend class Main;
    friend class Actor;
    friend class TESObjectCELL;
protected:
    // GLOBAL PC1.2.1 0x00B0727C XB1.2.1 ? PC1.2 0x00B0727C PC1.1 0x00AC892B PC1.0 0x00AB332B XB1.0 ?. Name src: OR PDB
    static bool bFadeEnabled;
#ifdef TES4_PTR64
    // Sun shadow cascades (Main::RenderSunShadows): with fading off, nodes the world camera at this position has faded
    // out are skipped, so objects that are not drawn cast no shadow; the others draw whole. Null otherwise.
    static const NiCamera* pShadowViewCamera;
#endif
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetLastFadePercent();
    // FUNCTION PC1.2.1 0x004A0F30 XB1.2.1 ? PC1.2 0x004A0DB0 PC1.1 0x00498E80 PC1.0 0x00498F80 XB1.0 ?.
    BSFadeNode();
    // Builds a fade node from the children of a node.
    // Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A12E0 XB1.2.1 0x821CE528 PC1.2 0x004A1160 PC1.1 0x00499500 PC1.0 0x00499590 XB1.0 ?.
    BSFadeNode(NiNode* apNode);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~BSFadeNode() {}

    // Sets the fade defaults and creates the shared fade alpha property once.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A07E0 XB1.2.1 0x821CE980 PC1.2 0x004A0660 PC1.1 0x00498B00 PC1.0 0x00498C00 XB1.0 ?.
    void Init();
    // Releases the shared fade alpha property.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A08E0 XB1.2.1 ? PC1.2 0x004A0760 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void Shutdown();

    static NiPointer<NiAlphaProperty> spFadeAlpha;

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x004A01F0 XB1.2.1 0x821CF338 PC1.2 0x004A0070 PC1.1 0x00498740 PC1.0 0x00498830 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A0F90 XB1.2.1 0x821CEA38 PC1.2 0x004A0E10 PC1.1 0x00498ED0 PC1.0 0x00498FD0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(BSFadeNode* pDest, NiCloningProcess& arCloneData);
public:
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A1050 XB1.2.1 0x821CEAF8 PC1.2 0x004A0ED0 PC1.1 0x00499800 PC1.0 0x00499890 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* strings);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsFadeNode() { return true; }
    // Skips the update of a faded-out node that nothing keeps awake.
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A0D50 XB1.2.1 0x821CF098 PC1.2 0x004A0BD0 PC1.1 0x00498BF0 PC1.0 0x00498CF0 XB1.0 ?.
    virtual void UpdateSelectedDownwardPass(float afTime);
    // Name src: Gamebryo 2.3.0.1. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A0920 XB1.2.1 0x821CEC70 PC1.2 0x004A07A0 PC1.1 0x00498F80 PC1.0 0x00499080 XB1.0 ?.
    virtual void OnVisible(NiCullingProcess& arCuller);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A02A0 XB1.2.1 ? PC1.2 0x004A0120 PC1.1 0x00498750 PC1.0 0x00498840 XB1.0 ?.
    void SetRange(float afNearDist, float afFarDist);
    // Whether the node is within its far fade distance of a camera.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x004A0300 XB1.2.1 ? PC1.2 0x004A0180 PC1.1 0x004987D0 PC1.0 0x004988C0 XB1.0 ?.
    bool ShouldUpdate(class NiCamera* apCamera, float afScale);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A01B0 XB1.2.1 ? PC1.2 0x004A0030 PC1.1 0x004987B0 PC1.0 0x004988A0 XB1.0 ?.
    void SetLODMultType(NiBSLODNode::ENUM_LOD_MULT aeMultType);

    // Inline only.
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetCurrentFade() const { return fLastFade; }

protected:
    bool bNodeEnabled;                // DC. Name src: OR PDB
public:
    UInt8 padDD[3];                      // DD. Name src: inferred
protected:
    float fNearDistSqr;                // E0. Name src: OR PDB
    float fFarDistSqr;                 // E4. Name src: OR PDB
    float fLastFade;               // E8. Name src: OR PDB
    UInt8 cMultType;            // EC. Name src: OR PDB
public:
    UInt8 padED[3];                      // ED. Name src: inferred
};

// Maximum alpha of a fading node ("MAL" extra data).
// Type location src: OR PDB.
// CLASS FadeNodeMaxAlphaExtraData. Name src: EXE
class FadeNodeMaxAlphaExtraData : public NiFloatExtraData
{
public:
    // FUNCTION PC1.2.1 0x005E1570 XB1.2.1 ? PC1.2 0x005E1400 PC1.1 0x005D1B50 PC1.0 0x005D1CE0 XB1.0 ?.
    FadeNodeMaxAlphaExtraData(float maxAlpha);
    // FUNCTION PC1.2.1 0x004A01E0 XB1.2.1 ? PC1.2 0x004A0060 PC1.1 0x00498730 PC1.0 0x00498820 XB1.0 ?.
    FadeNodeMaxAlphaExtraData();

    // FUNCTION PC1.2.1 0x004A0270 XB1.2.1 0x821CE400 PC1.2 0x004A00F0 PC1.1 0x00498A60 PC1.0 0x00498B60 XB1.0 ?.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x004A0260 XB1.2.1 0x821CF3C0 PC1.2 0x004A00E0 PC1.1 0x00498720 PC1.0 0x00498810 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A1180 XB1.2.1 0x821CF210 PC1.2 0x004A1000 PC1.1 0x00499930 PC1.0 0x004999C0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A0400 XB1.2.1 0x821CF2B0 PC1.2 0x004A0280 PC1.1 0x00498CF0 PC1.0 0x00498DF0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

    // Inlined NiIsKindOf of this class.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool IsKindOf(NiExtraData* extra)
    {
        if (!extra)
            return false;
        for (const NiRTTI* rtti = extra->GetRTTI(); rtti; rtti = rtti->GetBaseRTTI())
        {
            if (rtti == &ms_RTTI)
                return true;
        }
        return false;
    }
};

#endif
