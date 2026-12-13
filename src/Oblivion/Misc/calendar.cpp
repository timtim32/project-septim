// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Misc/calendar.cpp).
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Misc/calendar.h"
#include <stdio.h>
#include "TESShared/BSString.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESQuest.h"

// GLOBAL PC1.2.1 0x00B332E0 XB1.2.1 ? PC1.2 0x00B332E0 PC1.1 0x00AEA974 PC1.0 0x00AD5064 XB1.0 ?. Name src: OR PDB
Calendar appCalendar;


// Value of a calendar global, or the default when it is missing.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline float Calendar_GetValue(TESGlobal* apGlobal, float afDefault)
{
    return apGlobal ? apGlobal->GetValue() : afDefault;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00402860 XB1.2.1 0x82112B08 PC1.2 0x00402870 PC1.1 0x004028A0 PC1.0 0x004027E0 XB1.0 ?.
void Calendar::InitGlobals()
{
    pGameYear = (TESGlobal*)TESForm::GetFormByNumericID(0x35);
    pGameMonth = (TESGlobal*)TESForm::GetFormByNumericID(0x36);
    pGameDay = (TESGlobal*)TESForm::GetFormByNumericID(0x37);
    pGameHour = (TESGlobal*)TESForm::GetFormByNumericID(0x38);
    pGameDaysPassed = (TESGlobal*)TESForm::GetFormByNumericID(0x39);
    pTimeScale = (TESGlobal*)TESForm::GetFormByNumericID(0x3A);
#ifdef VIBLIVION
    dGameHour = 0.0;
    fLastGameHour = 0.0f;
    bHasGameHour = false;
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004029D0 XB1.2.1 ? PC1.2 0x004029E0 PC1.1 0x004028F0 PC1.0 0x00402830 XB1.0 ?.
float Calendar::GetTimeScale()
{
    return pTimeScale->GetValue();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00402B40 XB1.2.1 ? PC1.2 0x00402B50 PC1.1 0x00402A40 PC1.0 0x00402980 XB1.0 ?.
UInt32 Calendar::GetYear()
{
    float fYear = pGameYear ? pGameYear->GetValue() : 427.0f;
    return (UInt32)fYear;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00402B80 XB1.2.1 ? PC1.2 0x00402B90 PC1.1 0x00402A60 PC1.0 0x004029A0 XB1.0 ?.
CALENDAR_MONTH Calendar::GetMonth()
{
    if (pGameMonth)
        return (CALENDAR_MONTH)((SInt8)this->pGameMonth->GetValue());
    return MONTH_LASTSEED;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00402BA0 XB1.2.1 ? PC1.2 0x00402BB0 PC1.1 0x00402A80 PC1.0 0x004029C0 XB1.0 ?.
char Calendar::GetDay()
{
    return Calendar_GetValue(pGameDay, 17.0f);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00402BD0 XB1.2.1 ? PC1.2 0x00402BE0 PC1.1 0x00402AA0 PC1.0 0x004029E0 XB1.0 ?.
float Calendar::GetHour()
{
    return Calendar_GetValue(pGameHour, 12.0f);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00402C00 XB1.2.1 0x8255D780 PC1.2 0x00402C10 PC1.1 0x00402AC0 PC1.0 0x00402A00 XB1.0 ?.
UInt32 Calendar::GetDaysPassed()
{
    float fDays = pGameDaysPassed ? pGameDaysPassed->GetValue() : 1.0f;
    return (UInt32)fDays;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00402C40 XB1.2.1 0x82112EF0 PC1.2 0x00402C50 PC1.1 0x00402AE0 PC1.0 0x00402A20 XB1.0 ?.
DAYS_OF_THE_WEEK Calendar::GetDayOfTheWeek()
{
    float fDays = pGameDaysPassed ? pGameDaysPassed->GetValue() : 1.0f;
    return (DAYS_OF_THE_WEEK)((UInt32)fDays % 7);
}

// Day name settings, Sundas first.
// GLOBAL PC1.2.1 0x00B06FD4 XB1.2.1 ? PC1.2 0x00B06FD4 PC1.1 0x00AC873C PC1.0 0x00AB313C XB1.0 ?. Name src: OR PDB
extern Setting* pGSDay[7];

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004029E0 XB1.2.1 0x82112D30 PC1.2 0x004029F0 PC1.1 0x00402900 PC1.0 0x00402840 XB1.0 ?.
void Calendar::Update(float afSeconds)
{
#ifdef VIBLIVION
    // Accumulate in IEEE-754 double to prevent float32 ULP drift at high frame rates, while resyncing whenever
    // external game logic (load game, wait/sleep, fast travel, scripts, console) updates pGameHour directly.
    float fCurHour = pGameHour->GetValue();
    if (!bHasGameHour || fCurHour != fLastGameHour)
        dGameHour = (double)fCurHour;
    double dHour = (double)pTimeScale->GetValue() * (double)afSeconds / 3600.0 + dGameHour;
    if (dHour > 24.0)
    {
        float fDay = pGameDay->GetValue();
        float fMonth = pGameMonth->GetValue();
        float fYear = pGameYear->GetValue();
        UInt16 sDaysInMonth = Date::GetDaysInMonth((CALENDAR_MONTH)((SInt8)fMonth));
        do
        {
            dHour -= 24.0;
            fDay += 1.0f;
            if (pPlayer && pPlayer->IsVampire())
                pPlayer->IncMiscStat(PlayerCharacter::MSL_DAYS_AS_A_VAMPIRE, 1);
            pGameDaysPassed->SetValue(pGameDaysPassed->GetValue() + 1.0f);
        } while (dHour > 24.0);
        if (fDay > sDaysInMonth)
        {
            fDay -= sDaysInMonth;
            fMonth += 1.0f;
            if (fMonth >= 12.0f)
            {
                fMonth -= 12.0f;
                fYear += 1.0f;
                this->pGameYear->SetValue(fYear);
            }
            this->pGameMonth->SetValue(fMonth);
        }
        this->pGameDay->SetValue(fDay);
    }
    dGameHour = dHour;
    float fHour = (float)dHour;
    fLastGameHour = fHour;
    bHasGameHour = true;
    this->pGameHour->SetValue(fHour);
#else
    float fHour = pTimeScale->GetValue() * afSeconds / 3600.0f + pGameHour->GetValue();
    if (fHour > 24.0f)
    {
        float fDay = pGameDay->GetValue();
        float fMonth = pGameMonth->GetValue();
        float fYear = pGameYear->GetValue();
        UInt16 sDaysInMonth = Date::GetDaysInMonth((CALENDAR_MONTH)((SInt8)fMonth));
        do
        {
            fHour -= 24.0f;
            fDay += 1.0f;
            if (pPlayer && pPlayer->IsVampire())
                pPlayer->IncMiscStat(PlayerCharacter::MSL_DAYS_AS_A_VAMPIRE, 1);
            pGameDaysPassed->SetValue(pGameDaysPassed->GetValue() + 1.0f);
        } while (fHour > 24.0f);
        if (fDay > sDaysInMonth)
        {
            fDay -= sDaysInMonth;
            fMonth += 1.0f;
            if (fMonth >= 12.0f)
            {
                fMonth -= 12.0f;
                fYear += 1.0f;
                this->pGameYear->SetValue(fYear);
            }
            this->pGameMonth->SetValue(fMonth);
        }
        this->pGameDay->SetValue(fDay);
    }
    this->pGameHour->SetValue(fHour);
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00402C90 XB1.2.1 0x82112F50 PC1.2 0x00402CA0 PC1.1 0x00402B20 PC1.0 0x00402A60 XB1.0 ?.
const char* Calendar::GetDayOfWeekString()
{
    float fDays = pGameDaysPassed ? pGameDaysPassed->GetValue() : 1.0f;
    SInt32 iDay = (UInt32)fDays % 7;
    if (iDay == -1 || iDay >= 7)
        return "Bad Day";
    Setting* pName = pGSDay[iDay];
    if (pName)
        return pName->String();
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00402DC0 XB1.2.1 ? PC1.2 0x00402DD0 PC1.1 0x00402B60 PC1.0 0x00402AA0 XB1.0 ?.
SEASON Calendar::GetSeason()
{
    SEASON eSeason = SEASON_SPRING;
    switch (GetMonth())
    {
    case MONTH_MORNINGSTAR:
    case MONTH_SUNSDAWN:
    case MONTH_EVENINGSTAR:
        eSeason = SEASON_WINTER;
        break;
    case MONTH_FIRSTSEED:
    case MONTH_RAINSHAND:
    case MONTH_SECONDSEED:
        eSeason = SEASON_SPRING;
        break;
    case MONTH_MIDYEAR:
    case MONTH_SUNSHEIGHT:
    case MONTH_LASTSEED:
        eSeason = SEASON_SUMMER;
        break;
    case MONTH_HEARTFIRE:
    case MONTH_FROSTFALL:
    case MONTH_SUNSDUSK:
        eSeason = SEASON_FALL;
        break;
    }
    return eSeason;
}

// Month name settings.
// GLOBAL PC1.2.1 0x00B06FA4 XB1.2.1 ? PC1.2 0x00B06FA4 PC1.1 0x00AC870C PC1.0 0x00AB310C XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection>* pGSMonth[12];

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00402E50 XB1.2.1 0x82112C40 PC1.2 0x00402E60 PC1.1 0x00402D90 PC1.0 0x00402CF0 XB1.0 ?.
BSStringT<char> Calendar::GetDateString()
{
    BSStringT<char> xstr;
    float fYear;
    if (pGameYear)
        fYear = pGameYear->GetValue();
    else
        fYear = 427.0f;
    float fDay;
    if (pGameDay)
        fDay = pGameDay->GetValue();
    else
        fDay = 17.0f;
    SInt32 iMonth;
    if (pGameMonth)
    {
        float fMonth = this->pGameMonth->GetValue();
        iMonth = (SInt8)fMonth;
    }
    else
        iMonth = 7;

    Setting* pName = pGSMonth[iMonth];
    const char* pMonthName = pName ? pName->String() : 0;
    xstr.SPrintF("%s %d, 3E%d", pMonthName, (SInt8)fDay, (UInt32)fYear);
    return xstr;
}

// Game settings defined in this file.

// FUNCTION PC1.2.1 0x00402D70 XB1.2.1 ? PC1.2 0x00402D80 PC1.1 0x00402D40 PC1.0 0x00402C80 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004028B0 XB1.2.1 ? PC1.2 0x004028C0 PC1.1 0x00402880 PC1.0 0x004027C0 XB1.0 ?.
char* BSstrcpy(char* dst, const char* src)
{
    return strcpy(dst, src);
}
