// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/PackageSchedule.h).
#ifndef TESSHARED_PACKAGESCHEDULE_H
#define TESSHARED_PACKAGESCHEDULE_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/TESCondition.h"
#include "TESShared/TESForm.h"

// When a package runs (PSDT).
// Type location src: OR PDB.
// CLASS PackageSchedule. Name src: OR PDB
class PackageSchedule
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    // FUNCTION PC1.2.1 0x00569D60 XB1.2.1 ? PC1.2 0x00569CE0 PC1.1 0x0055D4B0 PC1.0 0x0055DB00 XB1.0 ?.
    PackageSchedule();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00569D80 XB1.2.1 ? PC1.2 0x00569D00 PC1.1 0x0055D4D0 PC1.0 0x0055DB20 XB1.0 ?.
    PackageSchedule(PACK_SCHED_DATA* apPSData);
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    ~PackageSchedule();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00569DD0 XB1.2.1 ? PC1.2 0x00569D50 PC1.1 0x0055D500 PC1.0 0x0055DB50 XB1.0 ?.
    void Copy(PackageSchedule* apCopy);
    // Writes the PSDT subrecord.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00569DB0 XB1.2.1 ? PC1.2 0x00569D30 PC1.1 0x0055D570 PC1.0 0x0055DBC0 XB1.0 ?.
    void Save();
    // Returns true when the times differ.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00569E00 XB1.2.1 ? PC1.2 0x00569D80 PC1.1 0x0055D530 PC1.0 0x0055DB80 XB1.0 ?.
    bool Compare(PackageSchedule* apCompare);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    PSMONTH GetStartMonth() { return (PSMONTH)PSData.eMonth; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetStartMonth(PSMONTH aeMonth);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    PSDAYOFWEEK GetStartDayOfWeek() { return (PSDAYOFWEEK)PSData.eDayOfWeek; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetStartDayOfWeek(PSDAYOFWEEK aeDay);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char GetStartDate() { return PSData.cDate; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char GetStartTime() { return PSData.cTime; }

private:
    PACK_SCHED_DATA PSData;           // 00. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 GetDuration() { return PSData.iDuration; }
};

#endif // TESSHARED_PACKAGESCHEDULE_H
