// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Misc/calendar.h).
#ifndef GAME_CALENDAR_H
#define GAME_CALENDAR_H

#include "Types.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/TESCalendarDef.h"

template <class T> class BSStringT;

// Game clock.
// Type location src: OR PDB.
// CLASS Calendar. Name src: OR PDB
class Calendar
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00402BD0 XB1.2.1 ? PC1.2 0x00402BE0 PC1.1 0x00402AA0 PC1.0 0x004029E0 XB1.0 ?.
    float GetHour();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00402860 XB1.2.1 0x82112B08 PC1.2 0x00402870 PC1.1 0x004028A0 PC1.0 0x004027E0 XB1.0 ?.
    void InitGlobals();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004029D0 XB1.2.1 ? PC1.2 0x004029E0 PC1.1 0x004028F0 PC1.0 0x00402830 XB1.0 ?.
    float GetTimeScale();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00402BA0 XB1.2.1 ? PC1.2 0x00402BB0 PC1.1 0x00402A80 PC1.0 0x004029C0 XB1.0 ?.
    char GetDay();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00402B40 XB1.2.1 ? PC1.2 0x00402B50 PC1.1 0x00402A40 PC1.0 0x00402980 XB1.0 ?.
    UInt32 GetYear();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00402B80 XB1.2.1 ? PC1.2 0x00402B90 PC1.1 0x00402A60 PC1.0 0x004029A0 XB1.0 ?.
    CALENDAR_MONTH GetMonth();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00402C00 XB1.2.1 0x8255D780 PC1.2 0x00402C10 PC1.1 0x00402AC0 PC1.0 0x00402A00 XB1.0 ?.
    UInt32 GetDaysPassed();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00402C40 XB1.2.1 0x82112EF0 PC1.2 0x00402C50 PC1.1 0x00402AE0 PC1.0 0x00402A20 XB1.0 ?.
    DAYS_OF_THE_WEEK GetDayOfTheWeek();
    // Current season, 0-3 (spring, summer, fall, winter).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00402DC0 XB1.2.1 ? PC1.2 0x00402DD0 PC1.1 0x00402B60 PC1.0 0x00402AA0 XB1.0 ?.
    SEASON GetSeason();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00402C90 XB1.2.1 0x82112F50 PC1.2 0x00402CA0 PC1.1 0x00402B20 PC1.0 0x00402A60 XB1.0 ?.
    const char* GetDayOfWeekString();
    // Advances the clock by real seconds scaled by the timescale, rolling over days, months and years.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004029E0 XB1.2.1 0x82112D30 PC1.2 0x004029F0 PC1.1 0x00402900 PC1.0 0x00402840 XB1.0 ?.
    void Update(float afSeconds);
    // Date as "<month> <day>, 3E<year>".
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00402E50 XB1.2.1 0x82112C40 PC1.2 0x00402E60 PC1.1 0x00402D90 PC1.0 0x00402CF0 XB1.0 ?.
    BSStringT<char> GetDateString();

private:
    class TESGlobal* pGameYear;         // 00 GameYear. Name src: OR PDB
    class TESGlobal* pGameMonth;        // 04 GameMonth. Name src: OR PDB
    class TESGlobal* pGameDay;          // 08 GameDay. Name src: OR PDB
    class TESGlobal* pGameHour;         // 0C GameHour. Name src: OR PDB
    class TESGlobal* pGameDaysPassed;   // 10 GameDaysPassed. Name src: OR PDB
    class TESGlobal* pTimeScale;    // 14 TimeScale. Name src: OR PDB
#ifdef VIBLIVION
    double dGameHour;
    float fLastGameHour;
    bool bHasGameHour;
#endif
};

// GLOBAL PC1.2.1 0x00B332E0 XB1.2.1 ? PC1.2 0x00B332E0 PC1.1 0x00AEA974 PC1.0 0x00AD5064 XB1.0 ?. Name src: OR PDB
extern Calendar appCalendar;

#endif
