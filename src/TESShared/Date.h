// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Date.h).
#ifndef TESSHARED_DATE_H
#define TESSHARED_DATE_H

#include "TESShared/TESCondition.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/TESCalendarDef.h"

// Type location src: OR PDB.
// CLASS Date. Name src: OR PDB
class Date
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
    // GLOBAL PC1.2.1 0x00B06728 XB1.2.1 ? PC1.2 0x00B06728 PC1.1 0x00AC8260 PC1.0 0x00AB2C60 XB1.0 ?. Name src: OR PDB
    static UInt16 DaysBeforeMonth[12];
    // GLOBAL PC1.2.1 0x00B06710 XB1.2.1 ? PC1.2 0x00B06710 PC1.1 0x00AC8248 PC1.0 0x00AB2C48 XB1.0 ?. Name src: OR PDB
    static UInt16 DaysInMonth[12];
public:
    // FUNCTION PC1.2.1 0x0047D260 XB1.2.1 ? PC1.2 0x0047D090 PC1.1 0x00475F70 PC1.0 0x00476000 XB1.0 ?.
    Date();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0047D390 XB1.2.1 ? PC1.2 0x0047D1C0 PC1.1 0x00476090 PC1.0 0x00476120 XB1.0 ?.
    Date(UInt16 asDay, UInt16 asMonth, UInt16 asYear);
    // Shared with operator=.
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0047D270 XB1.2.1 ? PC1.2 0x0047D0C0 PC1.1 0x00475FA0 PC1.0 0x00476010 XB1.0 ?.
    Date(const Date& other);
    Date& operator=(const Date& other);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0047D290 XB1.2.1 ? PC1.2 0x0047D0A0 PC1.1 0x00475F80 PC1.0 0x00476030 XB1.0 ?.
    UInt16 GetDate() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0047D2A0 XB1.2.1 ? PC1.2 0x0047D0B0 PC1.1 0x00475F90 PC1.0 0x00476040 XB1.0 ?.
    UInt16 GetYear() const;
    // Day of the month of the date.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0047D3C0 XB1.2.1 ? PC1.2 0x0047D1F0 PC1.1 0x004760C0 PC1.0 0x00476150 XB1.0 ?.
    UInt16 GetDay() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0047D3E0 XB1.2.1 ? PC1.2 0x0047D210 PC1.1 0x004760E0 PC1.0 0x00476170 XB1.0 ?.
    CALENDAR_MONTH GetMonth() const;
    // Formats the date as "1st of Morning Star, 3E427".
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0047D400 XB1.2.1 0x821A8EB8 PC1.2 0x0047D230 PC1.1 0x00476100 PC1.0 0x00476190 XB1.0 ?.
    BSStringT<char> GetDateString();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0047D2B0 XB1.2.1 ? PC1.2 0x0047D0E0 PC1.1 0x00475FC0 PC1.0 0x00476050 XB1.0 ?.
    static UInt16 GetDaysInMonth(CALENDAR_MONTH aIndex);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0047D2D0 XB1.2.1 ? PC1.2 0x0047D100 PC1.1 0x00475FE0 PC1.0 0x00476070 XB1.0 ?.
    static UInt16 CalculateDate(UInt16 asDay, UInt16 asMonth);
    // Name src: OR PDB
    static UInt16 CalculateDate(FullDate);
    // Splits a day of the year into month and day of the month.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0047D330 XB1.2.1 0x821A9080 PC1.2 0x0047D160 PC1.1 0x00476030 PC1.0 0x004760C0 XB1.0 ?.
    static FullDate CalculateFullDate(UInt16 ausDayOfYear);
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    ~Date();

private:
    UInt16 sDate;                   // 00. Name src: OR PDB
    UInt16 sYear;                   // 02. Name src: OR PDB
    // GLOBAL PC1.2.1 0x00B067B8 XB1.2.1 ? PC1.2 0x00B067B8 PC1.1 0x00AC82F0 PC1.0 0x00AB2CF0 XB1.0 ?. Name src: OR PDB
    static UInt16 sDaysInYear;
};

#endif // TESSHARED_DATE_H
