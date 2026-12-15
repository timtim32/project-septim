// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSTimer.cpp).
#include "TESShared/BSTimer.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include <windows.h>
#include "TESShared/FaceGen/BSFaceGenNiNode.h"

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009DC2D0 XB1.2.1 ? PC1.2 0x009DBFF0 PC1.1 0x009A2450 PC1.0 0x0099C6B0 XB1.0 ?.
// DEST PC1.2.1 0x00A18690 XB1.2.1 ? PC1.2 0x00A183B0 PC1.1 0x009F01A0 PC1.0 0x009DEB50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06704 XB1.2.1 ? PC1.2 0x00B06704 PC1.1 0x00AEEAB0 PC1.0 0x00AD7ED0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fGlobalTimeMultiplier("fGlobalTimeMultiplier:General", 1.0f);

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0047D0F0 XB1.2.1 0x821A8DF0 PC1.2 0x0047CF20 PC1.1 0x00475EF0 PC1.0 0x00475F80 XB1.0 ?.
void BSTimer::Enable()
{
    if (cDisableCounter && --cDisableCounter == 0)
    {
        UInt32 itickCount = GetTickCount();
        iLastTime = itickCount - iLastTime;
        iFirstTime = itickCount - iFirstTime;
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0047D120 XB1.2.1 0x821A8E58 PC1.2 0x0047CF50 PC1.1 0x00475F20 PC1.0 0x00475FB0 XB1.0 ?.
void BSTimer::Disable()
{
    if (cDisableCounter++ == 0)
    {
        UInt32 itickCount = GetTickCount();
        iLastTime = itickCount - iLastTime;
        iFirstTime = itickCount - iFirstTime;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047D150 XB1.2.1 ? PC1.2 0x0047CF80 PC1.1 0x00475F50 PC1.0 0x00475FE0 XB1.0 ?.
void BSTimer::Init(UInt32 aiTime)
{
    cDisableCounter = 0;
    fClamp = 0.0f;
    fClampRemainder = 0.0f;
    fDelta = 0.0f;
    iLastTime = 0;
    iFirstTime = aiTime;
}

#ifdef VIBLIVION
// Update(GetTickCount()) with the frame delta from QueryPerformanceCounter. GetTickCount steps every ~15.6 ms,
// so above ~64 fps most frames read 0 ms, were forced to 1 ms (game time ran fast) and every 3rd-4th got a full tick.
void BSTimer::UpdateHiRes()
{
    static LARGE_INTEGER s_kFreq;
    static LARGE_INTEGER s_kLast;
    LARGE_INTEGER know;
    QueryPerformanceCounter(&know);
    if (!s_kFreq.QuadPart)
    {
        QueryPerformanceFrequency(&s_kFreq);
        s_kLast = know;
    }
    double dseconds = (double)(know.QuadPart - s_kLast.QuadPart) / (double)s_kFreq.QuadPart;
    s_kLast = know;
    if (bHold)
    {
        fDelta = 0.0f;
        iLastFaceGenTime = iCurrentFaceGenTime;
        return;
    }

    UInt32 iscaleTime = GetTickCount() - iFirstTime;
    iLastFaceGenTime = iCurrentFaceGenTime;
    iCurrentFaceGenTime = iscaleTime;
    if (QEnabled())
    {
        if (fClamp != 0.0f)
        {
            float fTotal = fClampRemainder + fClamp;
            UInt32 iclampTicks = (UInt32)fTotal;
            fClampRemainder = fTotal - (float)iclampTicks;
            iscaleTime = iLastTime + iclampTicks;
            fDelta = fClamp * 0.001f;
        }
        else
        {
            if (dseconds < 0.0)
                dseconds = 0.0;
            else if (dseconds > 0.166)
                dseconds = 0.166;
            fDelta = (float)dseconds;
        }
        iLastTime = iscaleTime;
        fDelta = fDelta * fGlobalTimeMultiplier.uValue.f;
    }
    else
        fDelta = 0.0f;
}

void BSTimer::SetHold(bool abHold)
{
    if (abHold == bHold)
        return;
    if (abHold)
        iHoldStart = GetTickCount();
    else if (QEnabled())
        iFirstTime += GetTickCount() - iHoldStart;
    else  // Disable keeps the difference to the tick count
        iFirstTime -= GetTickCount() - iHoldStart;
    bHold = abHold;
}
#endif

class INISettingCollection;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047D170 XB1.2.1 ? PC1.2 0x0047CFA0 PC1.1 0x00475E10 PC1.0 0x00475EA0 XB1.0 ?.
void BSTimer::Update(UInt32 aiTime)
{
#ifdef VIBLIVION
    if (bHold)
    {
        fDelta = 0.0f;
        iLastFaceGenTime = iCurrentFaceGenTime;
        return;
    }
#endif
    UInt32 iscaleTime = aiTime - iFirstTime;
    iLastFaceGenTime = iCurrentFaceGenTime;
    iCurrentFaceGenTime = iscaleTime;
    if (QEnabled())
    {
        if (fClamp != 0.0f)
        {
            float fTotal = fClampRemainder + fClamp;
            UInt32 iclampTicks = (UInt32)fTotal;
            fClampRemainder = fTotal - (float)iclampTicks;
            iscaleTime = iLastTime + iclampTicks;
            fDelta = fClamp * 0.001f;
        }
        else
        {
            UInt32 idelta = iscaleTime - iLastTime;
            if (!idelta)
                idelta = 1;
            else if ((float)idelta > 166.66667f)
                idelta = 166;
            fDelta = (float)idelta * 0.001f;
        }
        iLastTime = iscaleTime;
        fDelta = fDelta * fGlobalTimeMultiplier.uValue.f;
    }
    else
        fDelta = 0.0f;
}

// Main game timer.
// INIT PC1.2.1 0x009DC2A0 XB1.2.1 ? PC1.2 0x009DBFC0 PC1.1 0x009A2420 PC1.0 0x0099C680 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33E90 XB1.2.1 ? PC1.2 0x00B33E90 PC1.1 0x00AEEAB8 PC1.0 0x00AD7ED8 XB1.0 ?. Name src: OR PDB
BSTimer appTimer(GetTickCount());

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool BSTimer::QEnabled()
{
    return cDisableCounter == 0;
}
