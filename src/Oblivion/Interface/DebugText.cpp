// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Interface/DebugText.cpp).
#include "TESShared/MessageHandler.h"
#include <deque>
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#ifdef VIBLIVION
#include "FpsUnlock.h"
#endif
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include <math.h>
#include <mbstring.h>
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "TESShared/Renderer.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"

// Specializations defined below, declared before first use (clang).
template <>
DebugText::DebugTextData* NiTPointerListBase<DFALL<DebugText::DebugTextData*>, DebugText::DebugTextData*>::Remove(
    DebugText::DebugTextData* const& element);

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009FACC0 XB1.2.1 ? PC1.2 0x009FA9E0 PC1.1 0x009C8A40 PC1.0 0x009B8F50 XB1.0 ?.
// DEST PC1.2.1 0x00A242B0 XB1.2.1 ? PC1.2 0x00A23FD0 PC1.1 0x009F95A0 PC1.0 0x009E7F20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B12DB4 XB1.2.1 ? PC1.2 0x00B12DB4 PC1.1 0x00AFA858 PC1.0 0x00AE1308 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iDebugTextFont("iDebugTextFont:Menu", 3);
// INIT PC1.2.1 0x009FAC60 XB1.2.1 ? PC1.2 0x009FA980 PC1.1 0x009C8A20 PC1.0 0x009B8F30 XB1.0 ?.
// DEST PC1.2.1 0x00A24280 XB1.2.1 ? PC1.2 0x00A23FA0 PC1.1 0x009F9590 PC1.0 0x009E7F10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B12DAC XB1.2.1 ? PC1.2 0x00B12DAC PC1.1 0x00AFA870 PC1.0 0x00AE1320 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> xDebugTextColor("rDebugTextColor:Menu", (SInt32)0xFFFBE9FF);

SettingT<INISettingCollection> bShowFPS("bShowFPS:Display", false);
static bool bPrintingFrameCounter;
struct FrameSample
{
    LONGLONG ticks;
    UInt32 frame;
};

// The counter in two halves around the bar, so the bar stays put as the numbers change width.
static void PrintFrameCounter(float afBarX, float afGap, float afY, const char* apFps, const char* apMs)
{
    Interface::Print(apFps, afBarX - afGap, afY, 3, -1);
    Interface::Print(apMs, afBarX, afY, 1, -1);
}

void DebugText::DrawFrameCounter()
{
    static float lastX, lastGap;
    static bool sampling;
    if (!bShowFPS.uValue.b && !sampling)
        return;

    static std::deque<FrameSample> history;
    static LARGE_INTEGER frequency;
    static LONGLONG lastRefresh;
    const float y = 26.0f;
    if (!bShowFPS.uValue.b)
    {
        if (lastX)
            PrintFrameCounter(lastX, lastGap, y, "", "");
        history.clear();
        lastX = 0;
        lastRefresh = 0;
        sampling = false;
        return;
    }

    NiRenderer* renderer = NiRenderer::GetRenderer();
    if (!renderer || Renderer::GetScreenWidth() <= 0 || Renderer::GetScreenHeight() <= 0)
        return;
    if (!frequency.QuadPart && !QueryPerformanceFrequency(&frequency))
        return;
    sampling = true;
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    // EndAndDisplayFrame advances this ID after a successful display on every renderer.
    const UInt32 frame = renderer->GetFrameID();
    if (!history.empty() && frame < history.back().frame)
        history.clear();
    if (history.empty() || history.back().frame != frame)
    {
        FrameSample sample = { now.QuadPart, frame };
        history.push_back(sample);
    }
    const LONGLONG cutoff = now.QuadPart - 3 * frequency.QuadPart;
    while (history.size() >= 2 && history[1].ticks <= cutoff)
        history.pop_front();
    if (history.size() < 2 || now.QuadPart - lastRefresh < frequency.QuadPart / 2)
        return;
    const double elapsedMs = (history.back().ticks - history.front().ticks) * 1000.0 / frequency.QuadPart;
    const UInt32 frames = frame - history.front().frame;
    if (elapsedMs <= 0 || !frames)
        return;
    lastRefresh = now.QuadPart;
    const double meanMs = elapsedMs / frames;
    char fps[40], ms[40];
    sprintf(fps, "%.1f FPS", 1000.0 / meanMs);
    sprintf(ms, "|  %.2f ms avg", meanMs);

    // The bar sits a widest frame time in from the right edge, two spaces after the FPS.
    Font* font = FontManager::Instance()->GetFont(3 - 1);
    float widest = 0.0f, spaced = 0.0f, unspaced = 0.0f, height = 0.0f;
    font->GetStringDimensions("|  888.88 ms avg", widest, height, -1, 2147483648.0f, false, 0);
    font->GetStringDimensions("|  |", spaced, height, -1, 2147483648.0f, false, 0);
    font->GetStringDimensions("||", unspaced, height, -1, 2147483648.0f, false, 0);
    const float aspectScale = 0.75f * Renderer::GetScreenWidth() / Renderer::GetScreenHeight();
    const float x = 640.0f + (InterfaceManager::GetScreenWidth() * 0.5f - 16.0f - widest) / aspectScale;
    const float gap = (spaced - unspaced) / aspectScale;
    if (lastX && (lastX != x || lastGap != gap))
        PrintFrameCounter(lastX, lastGap, y, "", "");
    bPrintingFrameCounter = true;
    PrintFrameCounter(x, gap, y, fps, ms);
    bPrintingFrameCounter = false;
    lastX = x;
    lastGap = gap;
}

// FUNCTION PC1.2.1 0x00571F70 XB1.2.1 0x826176E0 PC1.2 0x00571E90 PC1.1 0x005651D0 PC1.0 0x005653B0 XB1.0 ?.

// INIT PC1.2.1 0x009FAD20 XB1.2.1 ? PC1.2 0x009FAA40 PC1.1 0x009C8A60 PC1.0 0x009B8F70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3A6A8 XB1.2.1 ? PC1.2 0x00B3A6A8 PC1.1 0x00AFA878 PC1.0 0x00AE1328 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(DebugTextExtraData, NiExtraData);

// FUNCTION PC1.2.1 0x00571630 XB1.2.1 ? PC1.2 0x00571550 PC1.1 0x00564970 PC1.0 0x00564B10 XB1.0 ?.
template class NiTListBase<DFALL<DebugText::DebugTextData *>,DebugText::DebugTextData *>;

// FUNCTION PC1.2.1 0x00571640 XB1.2.1 ? PC1.2 0x00571560 PC1.1 0x00564980 PC1.0 0x00564B20 XB1.0 ?.
template class NiTListBase<DFALL<DebugText::DebugTextData * >, DebugText::DebugTextData * >;

// FUNCTION PC1.2.1 0x00571790 XB1.2.1 ? PC1.2 0x005716B0 PC1.1 0x00564B30 PC1.0 0x00564D10 XB1.0 ?.
template class NiTPointerListBase<DFALL<DebugText::DebugTextData *>,DebugText::DebugTextData *>;

// FUNCTION PC1.2.1 0x005717F0 XB1.2.1 ? PC1.2 0x00571710 PC1.1 F0x00564B30 PC1.0 F0x00564D10 XB1.0 ?.
template class NiTList<DebugText::DebugTextData *>;

// FUNCTION PC1.2.1 0x00571800 XB1.2.1 ? PC1.2 0x00571720 PC1.1 0x00564B80 PC1.0 0x00564D60 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00571BD0 XB1.2.1 ? PC1.2 0x00571AF0 PC1.1 0x00564AB0 PC1.0 0x00564C90 XB1.0 ?.
DebugTextExtraData* DebugText::GetFloatingText(NiNode* apTarget, const char* apString, SInt32 aiHeight, SInt32& aiOldCenter)
{
    if (!apTarget)
        return 0;
    DebugTextExtraData* result = 0;
    for (UInt32 i = 0; i < apTarget->GetExtraDataSize(); )
    {
        NiExtraData* extra = apTarget->GetExtraDataAt((UInt16)i);
        i++;
        if (DebugTextExtraData::IsKindOf(extra))
        {
            DebugTextExtraData* data = (DebugTextExtraData*)extra;
            aiOldCenter = data->iOldCenter;
            result = data;
            if (aiHeight == data->iHeight)
                break;
            result = 0;
        }
    }
    return result;
}

// FUNCTION PC1.2.1 0x00571C50 XB1.2.1 ? PC1.2 0x00571B70 PC1.1 0x00564BA0 PC1.0 0x00564D80 XB1.0 ?.
DebugTextExtraData::DebugTextExtraData(NiNode* apBillboard, const char* apText, SInt32 aiHeight, SInt32 aiOldCenter)
{
    pBillboard = apBillboard;
    xString.Set(apText, 0);
    iHeight = aiHeight;
    iOldCenter = aiOldCenter;
}

// FUNCTION PC1.2.1 0x00571E80 XB1.2.1 ? PC1.2 0x00571DA0 PC1.1 0x00564D50 PC1.0 0x00564F30 XB1.0 ?.
DebugText::DebugText()
{
    for (int i = 0; i < 200; i++)
        pDebugTextList[i].Reset();
}

// FUNCTION PC1.2.1 0x00572010 XB1.2.1 ? PC1.2 0x00571F30 PC1.1 0x005652D0 PC1.0 0x005654B0 XB1.0 ?.
DebugText::~DebugText()
{
    DeleteAllDebugText();
    NiTListIterator xelem = xFloatingTextList.GetHeadPos();
    if (xelem)
    {
        do
        {
            DebugText::DebugTextData* pitem = this->xFloatingTextList.GetNext(xelem);
            if (pitem->spNode->GetRefCount() > 2)
            {
                ((NiAVObject*)(NiRefObject*)pitem->spNode)->GetParent()->DetachChild((NiAVObject*)(NiRefObject*)pitem->spNode);
                pitem->spNode = 0;
            }
            delete xFloatingTextList.Remove(pitem);
        } while (xelem);
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <>
inline DebugText::DebugTextData* NiTPointerListBase<DFALL<DebugText::DebugTextData*>, DebugText::DebugTextData*>::Remove(
    DebugText::DebugTextData* const& element)
{
    NiTListIterator pos = FindPos(element);
    return pos ? RemovePos(pos) : element;
}

// GLOBAL PC1.2.1 0x00B12DAC XB1.2.1 ? PC1.2 0x00B12DAC PC1.1 0x00AFA870 PC1.0 0x00AE1320 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> xDebugTextColor;
// GLOBAL PC1.2.1 0x00B12DB4 XB1.2.1 ? PC1.2 0x00B12DB4 PC1.1 0x00AFA858 PC1.0 0x00AE1308 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iDebugTextFont;

// Creates a node holding a debug text at a screen position.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00571900 XB1.2.1 ? PC1.2 0x00571820 PC1.1 0x00564F10 PC1.0 0x005650F0 XB1.0 ?.
NiNode* DebugText::CreateDebugText(const char* apText, float afX, float afY, SInt32 aiJustify, SInt32 aiFont)
{
    if (!*apText)
        return 0;
    MenuConsole* pmc = MenuConsole::Instance(true);
    if (!bPrintingFrameCounter && (!pmc || !pmc->IsVisible()))
    {
#ifdef VIBLIVION
        if (!(UInt8)InterfaceManager::Instance(false, true)->IsDebugTextVisible() && !FpsUnlock::bStatsPrinting)
#else
        if (!(UInt8)InterfaceManager::Instance(false, true)->IsDebugTextVisible())
#endif
            return 0;
    }
    float faspectMult = 0.75f / ((float)Renderer::GetScreenHeight() / Renderer::GetScreenWidth());
    afX = (afX - 640.0f) * faspectMult;
    afY = (InterfaceManager::GetScreenHeight() - afY) - InterfaceManager::GetScreenHeight() * 0.5f;
    UInt32 istr_justify = 1;
    if (aiJustify == 3)
        istr_justify = 4;
    else if (aiJustify == 2)
        istr_justify = 2;
    SInt32 iwidth = 0;
    NiNode* pnode = new NiNode(0);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    UInt32 ir = (UInt8)(xDebugTextColor.uValue.u >> 24);
    UInt32 ig = (UInt16)(xDebugTextColor.uValue.u >> 16) & 0xFF;
    UInt32 ib = (xDebugTextColor.uValue.u >> 8) & 0xFF;
    UInt32 ia = xDebugTextColor.uValue.u & 0xFF;
    float fA = (float)ia / 255.0f;
    float fB = (float)ib / 255.0f;
    float fG = (float)ig / 255.0f;
    float fR = (float)ir / 255.0f;
    NiColorA xcolor;
    xcolor.r = fR;
    xcolor.g = fG;
    xcolor.b = fB;
    xcolor.a = fA;
#else
    UInt32 ir = (UInt8)(xDebugTextColor.uValue.u >> 24);
    UInt32 ig = (UInt8)(xDebugTextColor.uValue.u >> 16);
    UInt32 ib = (xDebugTextColor.uValue.u >> 8) & 0xFF;
    UInt32 ia = (UInt8)(xDebugTextColor.uValue.u >> 0);
    float fR = (float)ir / 255.0f;
    float fG = (float)ig / 255.0f;
    float fB = (float)ib / 255.0f;
    float fA = (float)ia / 255.0f;
    NiColorA xcolor;
    xcolor.r = fR;
    xcolor.g = fG;
    xcolor.b = fB;
    xcolor.a = fA;
#endif
    BSStringT<char> string(apText);
    SInt32 ifont = aiFont;
    if (!ifont)
        ifont = iDebugTextFont.uValue.u;
    NiPoint3 kZero;
    kZero.x = kZero.y = kZero.z = 0.0f;
    NiAVObject* ptri = FontManager::Instance()->GetFont(ifont - 1)->MakeString(
        kZero.x, kZero.y, kZero.z, string, iwidth, istr_justify, xcolor, true);
    NiPoint3 kOrigin(0.0f, 0.0f, 0.0f);
    ptri->SetTranslate(kOrigin);
    pnode->AttachChild(ptri, true);
    pnode->m_uFlags &= ~1;
    if (InterfaceManager::Instance(false, true)->GetDebugTextRoot())
        InterfaceManager::Instance(false, true)->GetDebugTextRoot()->AttachChild(pnode, true);
    pnode->SetTranslate(NiPoint3(afX, -5.0f, afY));
    pnode->UpdateProperties();
    pnode->UpdateEffects();
    pnode->Update(0.0f, true);
    return pnode;
}

#include "TESShared/BSTimer.h"

// Counts down the debug text lines and removes the expired ones.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00572170 XB1.2.1 ? PC1.2 0x00572090 PC1.1 0x00565440 PC1.0 0x00565620 XB1.0 ?.
void DebugText::Idle()
{
    if (Interface::GetMenuMode())
        return;
    DebugText* pme = Instance(true);
    for (int i = 0; i < 200; i++)
    {
        DebugText::DebugTextData* pLine = &pme->pDebugTextList[i];
        if (pLine->fDie > 0.0f)
        {
            pLine->fDie -= appTimer.GetSeconds();
            if (pLine->fDie <= 0.0f && pLine->spNode)
            {
                InterfaceManager* pInterface = InterfaceManager::Instance(false, true);
                ((NiNode*)pInterface->GetDebugTextRoot())->DetachChild((NiAVObject*)(NiRefObject*)pLine->spNode);
                pLine->spNode = 0;
                pLine->iJustify = 0;
                pLine->fX = 0.0f;
                pLine->fY = 0.0f;
                pLine->pText.Free();
                pLine->fDie = -1.0f;
            }
        }
    }
    NiTListIterator pos = pme->xFloatingTextList.GetHeadPos();
    while (pos)
    {
        DebugText::DebugTextData* pData = pme->xFloatingTextList.GetNext(pos);
        if (pData->spNode->GetRefCount() < 2)
        {
            delete pme->xFloatingTextList.Remove(pData);
        }
        else if (pData->fDie > 0.0f)
        {
            pData->fDie -= appTimer.GetSeconds();
            if (pData->fDie < 0.0f)
            {
                ((NiAVObject*)(NiRefObject*)pData->spNode)->GetParent()->DetachChild((NiAVObject*)(NiRefObject*)pData->spNode);
                pData->spNode = 0;
                delete pme->xFloatingTextList.Remove(pData);
            }
        }
    }
}

// The original stores no vtable before the base destructor.
// FUNCTION PC1.2.1 0x00571CE0 XB1.2.1 ? PC1.2 0x00571C00 PC1.1 0x005651F0 PC1.0 0x005653D0 XB1.0 ?.

// Defined with its annotation in InterfaceManager.cpp.
// GLOBAL PC1.2.1 0x00B3A6A4 XB1.2.1 ? PC1.2 0x00B3A6A4 PC1.1 0x00AFA82C PC1.0 0x00AE12DC XB1.0 ?. Name src: OR PDB
DebugText* DebugText::pInstance;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00571F90 XB1.2.1 ? PC1.2 0x00571EB0 PC1.1 0x00565250 PC1.0 0x00565430 XB1.0 ?.
DebugText* DebugText::Instance(bool abCreate)
{
    if (!pInstance && abCreate)
        pInstance = new DebugText;
    return pInstance;
}

// Copies the text of the debug line at a screen position.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00571660 XB1.2.1 ? PC1.2 0x00571580 PC1.1 0x005649A0 PC1.0 0x00564B80 XB1.0 ?.
bool DebugText::GetDebugText(char* apBuf, float afX, float afY, SInt32 aiJustify)
{
    for (int a = 0; a < 200; a++)
    {
        if (pDebugTextList[a].fX == afX && pDebugTextList[a].fY == afY && pDebugTextList[a].iJustify == aiJustify)
        {
            if (apBuf && this->pDebugTextList[a].pText.Length())
                _mbsnbcpy((unsigned char*)apBuf, (const unsigned char*)pDebugTextList[a].pText.m_data, 0x7FE);
            else
                *apBuf = 0;
            return true;
        }
    }
    *apBuf = 0;
    return false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00571720 XB1.2.1 ? PC1.2 0x00571640 PC1.1 0x00564A50 PC1.0 0x00564C30 XB1.0 ?.
const char* DebugText::GetDebugText(float afX, float afY, SInt32 aiJustify)
{
    for (int a = 0; a < 200; a++)
    {
        if (pDebugTextList[a].fX == afX && pDebugTextList[a].fY == afY && pDebugTextList[a].iJustify == aiJustify)
            return this->pDebugTextList[a].pText.m_data;
    }
    return 0;
}

// Compiled-out lock of the debug text.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00571820 XB1.2.1 ? PC1.2 0x00571740 PC1.1 0x00564E30 PC1.0 0x00565010 XB1.0 ?.
void DebugText::DeleteAllDebugText()
{
    SetDeviceThreadMode(3);
    for (int i = 0; i < 200; i++)
    {
        DebugText::DebugTextData* pLine = &pDebugTextList[i];
        if (pLine->spNode)
        {
            InterfaceManager* pManager = InterfaceManager::Instance(false, true);
            ((NiNode*)pManager->GetDebugTextRoot())->DetachChild((NiAVObject*)(NiRefObject*)pLine->spNode);
            pLine->spNode = 0;
            pLine->iJustify = 0;
            pLine->fX = 0.0f;
            pLine->fY = 0.0f;
            pLine->pText.Free();
            pLine->fDie = -1.0f;
        }
    }
    SetDeviceThreadMode(2);
}

SInt32 (Warning)(const char* apFormat, ...);

// Shows a debug text at a screen position, reusing the line already there with the same justification: the text
// is word wrapped and cut after aiMaxLines lines, and an empty text removes the line.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005723E0 XB1.2.1 ? PC1.2 0x00572300 PC1.1 0x005656A0 PC1.0 0x00565880 XB1.0 ?.
SInt32 DebugText::Print(const char* apText, float afX, float afY, SInt32 aiJustify, SInt32 aiLine_num,
                                      float afDie, SInt32 aiFont)
{
    if (!InterfaceManager::Instance(false, true)->GetDebugTextRoot())
        return 0;
    SetDeviceThreadMode(3);
    UInt32 uiEnd = 0;
    bool btext_is_the_same = false;
    SInt32 ifont = aiFont;
    if (!ifont)
        ifont = iDebugTextFont.uValue.u;
    BSStringT<char> string;
    if (!apText || !*apText)
        btext_is_the_same = true;
    else
    {
        string.Set(apText, 0);
        SInt32 iwidth = 0x4B0;
        SInt32 iheight = 0;
        FontManager::Instance()->GetFont(ifont - 1)->LineBreakText(string, iwidth, iheight, 0, '\n');
        if (aiLine_num > 0)
        {
            SInt32 iline_count = 0;
            UInt32 ilen = string.m_dataLen == 0xFFFF ? strlen(string.m_data) : string.m_dataLen;
            UInt32 i = 0;
            for (; i < ilen; i++)
            {
                if (iline_count >= aiLine_num - 1)
                    break;
                if (string[i] == '\n')
                    iline_count++;
            }
            if (i == ilen)
                return 0;
            UInt32 j = 0;
            for (char c = string[i]; c != '\n' && c; c = string[i])
            {
                string[j] = c;
                i++;
                j++;
            }
            if (string[i])
            {
                uiEnd = j;
                if (string[j])
                    while (string[++uiEnd])
                        ;
            }
            string[j] = 0;
        }
    }
    SInt32 a = 0;
    do
    {
        if (afX == pDebugTextList[a].fX && afY == pDebugTextList[a].fY && pDebugTextList[a].iJustify == aiJustify)
            break;
    }
    while (++a < 200);
    if (a == 200)
    {
        a = 0;
        do
        {
            if (!this->pDebugTextList[a].iJustify)
                break;
        }
        while (++a < 200);
        if (a == 200)
        {
            Warning("Too many unique debug text items. \n");
            SetDeviceThreadMode(2);
            return (UInt32)-1;
        }
    }
    else
    {
        if (!btext_is_the_same && pDebugTextList[a].spNode && !pDebugTextList[a].pText.CompareI(string.m_data))
        {
            SetDeviceThreadMode(2);
            return uiEnd;
        }
        if (pDebugTextList[a].spNode)
        {
            InterfaceManager* pManager = InterfaceManager::Instance(false, true);
            ((NiNode*)pManager->GetDebugTextRoot())->DetachChild((NiAVObject*)(NiRefObject*)pDebugTextList[a].spNode);
            pDebugTextList[a].spNode = 0;
        }
    }
    if (!btext_is_the_same)
        pDebugTextList[a].spNode = CreateDebugText(string.m_data, afX, afY, aiJustify, ifont);
    else
        pDebugTextList[a].spNode = 0;
    if (pDebugTextList[a].spNode)
    {
        pDebugTextList[a].pText = string;
        ((NiObjectNET*)(NiRefObject*)pDebugTextList[a].spNode)->SetName(string.m_data);
        pDebugTextList[a].fX = afX;
        pDebugTextList[a].iJustify = aiJustify;
        pDebugTextList[a].fY = afY;
        pDebugTextList[a].fDie = afDie;
    }
    else
    {
        pDebugTextList[a].fX = 0.0f;
        pDebugTextList[a].iJustify = 0;
        pDebugTextList[a].fDie = -1.0f;
    }
    SetDeviceThreadMode(2);
    return uiEnd;
}

// Shows a floating debug text over an object: refreshes the duration of an existing line, or builds a billboard
// with the text shape under the object, tags the object with a debug text extra data and adds a line.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00572850 XB1.2.1 ? PC1.2 0x00572770 PC1.1 0x00565AF0 PC1.0 0x00565CD0 XB1.0 ?.
bool DebugText::AddFloatingText(NiNode* apTarget, const char* apString, SInt32 aiHeight, float afDie)
{
    if (!apTarget)
        return false;
    bool breuse = false;
    SInt32 icenter = (SInt32)apTarget->GetWorldBound().GetCenter().z;
    DebugTextExtraData* pextra = GetFloatingText(apTarget, apString, aiHeight, icenter);
    NiBillboardNode* pbill;
    if (pextra)
    {
        NiTList<DebugText::DebugTextData*>& kList = DebugText::Instance(true)->xFloatingTextList;
        for (NiTListIterator pos = kList.GetHeadPos(); pos; )
        {
            DebugText::DebugTextData* pdata = DebugText::Instance(true)->xFloatingTextList.GetNext(pos);
            if (pdata->spNode == pextra->pBillboard)
            {
                pdata->fDie = afDie;
                return true;
            }
        }
        apTarget->DetachChild((NiAVObject*)pextra->pBillboard);
        pbill = new NiBillboardNode;
        pbill->SetName("FloatingText");
        breuse = true;
    }
    else
    {
        pbill = new NiBillboardNode;
        pbill->SetName("FloatingText");
        pextra = new DebugTextExtraData(pbill, apString, aiHeight, icenter);
    }
    icenter = pextra->iOldCenter + aiHeight;
    SInt32 iwidth = 10000;
    BSStringT<char> string(apString);
    NiPoint3 kZero;
    kZero.x = kZero.y = kZero.z = 0.0f;
    NiAVObject* ptext = FontManager::Instance()->GetFont(1)->MakeString(kZero.x, kZero.y, kZero.z, string,
        iwidth, 2, NiColorA::WHITE, false);
    if (!ptext)
        return false;
    pbill->AttachChild(ptext, true);
    pextra->xString = apString;
    NiMatrix3 xrot1;
    xrot1.MakeXRotation(1.5707964f);
    ptext->SetRotate(xrot1 * ptext->GetLocalTransform().m_Rotate);
    NiPoint3 kOffset;
    kOffset.x = 0.0f;
    kOffset.y = 0.0f;
    float fLine = (float)icenter;
    kOffset.z = fLine;
    pbill->SetTranslate(kOffset);
    xrot1.MakeXRotation(-1.5707964f);
    NiMatrix3 xrot2;
    xrot2.MakeYRotation(3.1415927f);
    pbill->SetRotate(xrot1 * xrot2 * pbill->GetLocalTransform().m_Rotate);
    pbill->SetScale(0.5f);
    pextra->pBillboard = (NiNode*)pbill;
    NiVertexColorProperty* pvertexColor = new NiVertexColorProperty;
    pvertexColor->SetSourceMode(NiVertexColorProperty::SOURCE_EMISSIVE);
    pvertexColor->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
    pbill->AttachProperty(pvertexColor);
    NiAlphaProperty* spAlphaProp = new NiAlphaProperty;
    spAlphaProp->SetAlphaBlending(true);
    spAlphaProp->SetNoSorter(false);
    pbill->AttachProperty(spAlphaProp);
    if (!breuse)
        apTarget->AddExtraData(pextra);
    apTarget->AttachChild(pbill, true);
    pbill->UpdateProperties();
    pbill->UpdateEffects();
    pbill->Update(0.0f, false);
    DebugText::DebugTextData* pdata = new DebugText::DebugTextData;
    pdata->fX = fLine;
    pdata->fY = fLine;
    pdata->fDie = afDie;
    pdata->pText = apString;
    pdata->spNode = pbill;
    DebugText::Instance(true)->xFloatingTextList.AddTail(pdata);
    return true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0046C0D0 XB1.2.1 ? PC1.2 F0x0057E200 PC1.1 F0x00861720 PC1.0 F0x006E13F0 XB1.0 ?.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00573D00 XB1.2.1 ? PC1.2 F0x004CD230 PC1.1 F0x00567AB0 PC1.0 F0x00861610 XB1.0 ?.
// Deletes the debug text manager.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00572D90 XB1.2.1 ? PC1.2 0x00572CB0 PC1.1 0x00566030 PC1.0 0x00566210 XB1.0 ?.
void DebugText::Free()
{
    if (pInstance)
    {
        delete pInstance;
        pInstance = 0;
    }
}
