// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSTimer.h).
#ifndef TESSHARED_BSTIMER_H
#define TESSHARED_BSTIMER_H

#include "Types.h"

// Frame timer driven by GetTickCount. Field names unknown.
// Type location src: OR PDB.
// CLASS BSTimer. Name src: OR PDB
class BSTimer
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSTimer(UInt32 auiTime) { Init(auiTime); }
private:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0047D150 XB1.2.1 ? PC1.2 0x0047CF80 PC1.1 0x00475F50 PC1.0 0x00475FE0 XB1.0 ?.
    void Init(UInt32 auiTime);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0047D170 XB1.2.1 ? PC1.2 0x0047CFA0 PC1.1 0x00475E10 PC1.0 0x00475EA0 XB1.0 ?.
    void Update(UInt32 aiTime);
    // Name src: OR PDB
    void Update();
#ifdef VIBLIVION
    // Update() timed by QueryPerformanceCounter, not 15.6 ms GetTickCount. GetTime() still uses GetTickCount.
    void UpdateHiRes();
    // The development tools' world hold (vibctl freeze world): while held the frame delta is 0 and GetTime() and the
    // FaceGen times stand still; the release moves iFirstTime on by the held time, so nothing jumps.
    void SetHold(bool abHold);
    bool QHeld() const { return bHold; }
#endif
    // iFPSClamp (Main.cpp InitTES) and Repro.cpp (@fps).
    void SetClampMs(float afMs) { fClamp = afMs; }
    float QClampMs() const { return fClamp; }
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0047D120 XB1.2.1 0x821A8E58 PC1.2 0x0047CF50 PC1.1 0x00475F20 PC1.0 0x00475FB0 XB1.0 ?.
    void Disable();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0047D0F0 XB1.2.1 0x821A8DF0 PC1.2 0x0047CF20 PC1.1 0x00475EF0 PC1.0 0x00475F80 XB1.0 ?.
    void Enable();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QEnabled();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClampAt(UInt32 auiFramesPerSecond)
    {
        if (auiFramesPerSecond)
            fClamp = 1000.0f / auiFramesPerSecond;
        else
            fClamp = 0.0f;
    }

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetSeconds() { return fDelta; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetTime() { return iLastTime; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetStartTime() { return iFirstTime; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetTimeSeconds() const { return iLastTime * 0.001f; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetStartTimeSeconds() const { return iFirstTime * 0.001f; }

protected:
    UInt8 cDisableCounter;           // 00 nested Disable() calls. Name src: OR PDB
    float fClamp;                   // 04. Name src: OR PDB
    float fClampRemainder;          // 08. Name src: OR PDB
public:  // read directly by the frame loop callers
    float fDelta;                   // 0C. Name src: OR PDB
protected:
    UInt32 iLastTime;                   // 10. Name src: OR PDB
    UInt32 iFirstTime;              // 14 Name src: OR PDB. Name src: OR PDB
#ifdef VIBLIVION
    bool bHold = false;             // SetHold
    UInt32 iHoldStart = 0;          // GetTickCount() when the hold began
#endif
};

extern BSTimer appTimer;

#endif
