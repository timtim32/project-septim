// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Settings/Setting.h).
#ifndef GAME_SETTING_H
#define GAME_SETTING_H

#include <string.h>
#include "Types.h"

SInt32 Warning(const char* apMessage, ...);   // MessageHandler.h; templates below call it

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// UNION SETTING_VALUE. Name src: OR PDB
// Type location src: inferred.
union SETTING_VALUE
{
    const char* str;  // Name src: OR PDB
    SInt32 i;  // Name src: OR PDB
    UInt32 u;  // Name src: OR PDB
    float f;  // Name src: OR PDB
    bool b;  // Name src: OR PDB
    char c;  // Name src: OR PDB
    UInt8 h;  // Name src: OR PDB
};

// A game or INI setting: its value followed by its name. The type is given by the
// first letter of the name (b, i, u, f, s).
// Type location src: OR PDB.
// CLASS Setting. Name src: OR PDB
class Setting
{
    friend float* EnchantmentSoulFloat(Setting* apSetting);
    friend float* SettingFloat(Setting* setting);
    friend float* FurnitureSettingFloat(Setting* apSetting, float afZero);
    friend class GamePlayFormulas;
    friend class TESFurniture;
protected:
    // GLOBAL PC1.2.1 0x00B35464 XB1.2.1 ? PC1.2 0x00B35464 PC1.1 0x00AF16C4 PC1.0 0x00AD9C9C XB1.0 ?. Name src: OR PDB
    static SETTING_VALUE stdef;
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum SETTING_TYPE
    {
        ST_BINARY = 0,
        ST_CHAR = 1,
        ST_UCHAR = 2,
        ST_INT = 3,
        ST_UINT = 4,
        ST_FLOAT = 5,
        ST_STRING = 6,
        ST_RGB = 7,
        ST_RGBA = 8,
        ST_NONE = 9,
    };
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A78D0 XB1.2.1 0x821D6DA8 PC1.2 0x004A7710 PC1.1 0x004A01C0 PC1.0 0x004A0320 XB1.0 ?.
    static Setting::SETTING_TYPE DataType(const char* apKey);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Setting::SETTING_TYPE DataType() { return DataType(pKey); }
    SETTING_VALUE uValue;   // 00. Name src: OR PDB
    const char* pKey;       // 04. Name src: OR PDB

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float& Float() { return uValue.f; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32& Int() { return this ? uValue.i : (stdef.i = 0, stdef.i); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32& UInt() { return this ? uValue.u : (stdef.u = 0, stdef.u); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* String() { return uValue.str; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool& Bool() { return this ? uValue.b : (stdef.b = 0, stdef.b); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* StringMBCS() { return uValue.str; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    operator int() { return uValue.i; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    operator unsigned int() { return uValue.u; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    operator float() { return uValue.f; }
    operator const char*() { return uValue.str; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* Key() { return pKey; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SInt32 operator==(const char* apName) const { return !_stricmp(pKey, apName); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool operator==(Setting& arSetting) const { return !_stricmp(pKey, arSetting.pKey); }
    // Inlined into the SettingT constructors.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Setting(const char* apName, UInt32 auiValue) { pKey = apName; uValue.u = auiValue; }
#ifdef VIBLIVION  // string values do not fit the UInt32 constructor
    Setting(const char* apName, const char* apValue) { pKey = apName; uValue.str = apValue; }
#endif
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Setting(const char* apName, float afValue) { pKey = apName; uValue.f = afValue; }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // Name & args src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    Setting(const char* apName, bool abValue) { pKey = apName; uValue.b = abValue; }
#endif
    // Names starting with 'S' were allocated and are owned by the setting.
    // FUNCTION PC1.2.1 0x00403BC0 XB1.2.1 ? PC1.2 0x00403BD0 PC1.1 0x00402E70 PC1.0 0x00402DD0 XB1.0 ?.
    ~Setting()
    {
        if (pKey && *pKey == 'S')
            operator delete((void*)pKey);
    }
    // Returns the value, or a zeroed scratch float for a null setting.
    float* GetFloatPtr();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00404E30 XB1.2.1 ? PC1.2 0x00404E40 PC1.1 0x00404660 PC1.0 0x004045D0 XB1.0 ?.
    float GetFloat();
    // Returns the value, or a zeroed scratch for a null setting.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00403BE0 XB1.2.1 ? PC1.2 0x00403BF0 PC1.1 0x00402E90 PC1.0 0x00402DF0 XB1.0 ?.
    SInt32* GetIntPtr();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00404DF0 XB1.2.1 ? PC1.2 0x00404E00 PC1.1 0x00404620 PC1.0 0x00404590 XB1.0 ?.
    UInt8& UChar();
    // Returns the bool value, false for a null setting.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00404E10 XB1.2.1 ? PC1.2 0x00404E20 PC1.1 0x00404640 PC1.0 0x004045B0 XB1.0 ?.
    operator bool();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A7B10 XB1.2.1 0x821D7018 PC1.2 0x004A7930 PC1.1 0x004A0360 PC1.0 0x004A04C0 XB1.0 ?.
    void GetViewerStrings(NiViewerStringsArray* apStringsA);
    // Replaces the string value with a copy.
    Setting& operator=(const char* apString);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A7A80 XB1.2.1 ? PC1.2 0x004A78A0 PC1.1 0x004A0130 PC1.0 0x004A0290 XB1.0 ?.
    UInt32 DataSize();
};

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name & args src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float* Setting::GetFloatPtr()
{
    if (!this)
        Setting::stdef.f = 0.0f;
    return this ? (float*)this : &Setting::stdef.f;
}
#endif

class GameSettingCollection;
class INISettingCollection;

// A setting that registers itself with a collection (T) when constructed.
// Type location src: OR PDB.
// CLASS SettingT. Name src: OR PDB
template <class T>
class SettingT : public Setting
{
public:
    SettingT(const char* apName, const char* apValue);
    SettingT(const char* apName, SInt32 aiValue);
    SettingT(const char* apName, float afValue);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    SettingT(const char* apName, bool abValue);
#endif
    ~SettingT();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool operator!() const { return !uValue.b; }

    // The collection every setting of this type registers with. Name src: OR PDB
    static T stCollection;
};

template <>
SettingT<GameSettingCollection>::SettingT(const char* apName, const char* apValue);
template <>
SettingT<GameSettingCollection>::SettingT(const char* apName, SInt32 aiValue);
template <>
SettingT<GameSettingCollection>::SettingT(const char* apName, float afValue);
template <>
inline SettingT<GameSettingCollection>::~SettingT();

// Type of a setting from the first letter of its name.

#include "TESShared/MessageHandler.h"
#include "OblivionVersion.h"
#include <string.h>
#include "TESShared/BSSimpleList.h"
#include "Types.h"

template <class T> class NiTArray;
typedef NiTArray<char*> NiViewerStringsArray;

// A set of settings read from and written to a file, registry key or similar.
// Type location src: OR PDB.
// CLASS SettingCollection. Name src: EXE
template <class T>
class SettingCollection
{
public:
    virtual void Add(T* setting) = 0;
    virtual void Remove(T* setting) = 0;
    virtual UInt32 GetViewerStrings(NiViewerStringsArray* strings) = 0;
    virtual bool WriteSetting(T& setting) = 0;
    virtual bool ReadSetting(T& setting) = 0;
    // Folded with other stubs returning false.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
    virtual bool Open(bool create) { return false; }
    // Folded with other stubs returning true.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual bool Close() { return true; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual bool WriteSettings() { return pHandle != 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual bool ReadSettings() { return pHandle != 0; }

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SettingCollection()
    {
        pHandle = 0;
        pSettingFile[0] = 0;
    }
    ~SettingCollection();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFileHandle(void* apHandle) { pHandle = apHandle; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFileName(const char* apName)
    {
        if (apName)
            strcpy(pSettingFile, apName);
        else
            pSettingFile[0] = 0;
    }
    // Sets the file name and opens it.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool Open(const char* apName, bool abCreate)
    {
        SetFileName(apName);
        return Open(abCreate);
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool WriteSettingsToFile(const char* apFileName)
    {
        bool bResult = Open(apFileName, true);
        if (bResult)
        {
            bResult = WriteSettings();
            Close();
        }
        return bResult;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x8211B0B8 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool ReadSettingsFromFile(const char* apFileName)
    {
        bool bResult = Open(apFileName, false);
        if (bResult)
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            // 1.0/1.1 return whether the file opened.
            ReadSettings();
#else
            bResult = ReadSettings();
#endif
            Close();
        }
        return bResult;
    }

    char pSettingFile[0x104];           // 004. Name src: inferred
    void* pHandle;                   // 108. Name src: inferred
};

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
SettingCollection<T>::~SettingCollection()
{
}

// Settings kept in a linked list.
// Type location src: OR PDB.
// CLASS SettingCollectionList. Name src: EXE
template <class T>
class SettingCollectionList : public SettingCollection<T>
{
public:
    virtual void Add(T* setting);
    virtual void Remove(T* setting);
    virtual UInt32 GetViewerStrings(NiViewerStringsArray* strings);
    virtual bool WriteSettings();
    virtual bool ReadSettings();

    ~SettingCollectionList();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SettingCollectionList() {}
    // Finds a setting by name. Name src: OR PDB
    bool Get(const char* apName, T*& arpSetting);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82263958 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T* GetPtr(const char* apName)
    {
        T* pSetting = 0;
        Get(apName, pSetting);
        return pSetting;
    }

    BSSimpleList<T*> SettingsA;      // 10C. Name src: inferred
};

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
SettingCollectionList<T>::~SettingCollectionList()
{
    SettingsA.RemoveAll();
}

// Name src: inferred. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
UInt32 SettingCollectionList<T>::GetViewerStrings(NiViewerStringsArray* apStringsA)
{
    union
    {
        SettingCollectionList<T>* owner;
        UInt32 count;
    } state;
    state.owner = this;
    BSSimpleList<T*>* pcur = &state.owner->SettingsA;
    state.count = 0;
    for (; pcur; pcur = pcur->m_pkNext)
    {
        pcur->m_item->GetViewerStrings(apStringsA);
        state.count++;
    }
    return state.count;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
bool SettingCollectionList<T>::WriteSettings()
{
    bool bres = this->pHandle != 0;
    if (bres)
    {
        for (BSSimpleList<T*>* pcur = &SettingsA; pcur; pcur = pcur->m_pkNext)
        {
            T* setting = pcur->m_item;
            bres &= this->WriteSetting(*setting);
        }
    }
    return bres;
}

// Name src: inferred. Locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
bool SettingCollectionList<T>::ReadSettings()
{
    bool bres = this->pHandle != 0;
    if (bres)
    {
        for (BSSimpleList<T*>* pcur = &SettingsA; pcur; pcur = pcur->m_pkNext)
        {
            if (pcur->GetItem())
                bres &= this->ReadSetting(*pcur->GetItem());
        }
    }
    return bres;
}

// Name src: inferred. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
void SettingCollectionList<T>::Add(T* apSetting)
{
    BSSimpleList<T*>* list = &SettingsA;
    BSSimpleList<T*>* pIter;
    if (!list->IsEmpty())
    {
        pIter = (BSSimpleList<T*>*)&SettingsA;
        while (pIter)
        {
            if (!_stricmp(pIter->m_item->Key(), apSetting->Key()))
            {
                // (Warning) skips the XENON strip macro: the Xbox exe keeps this call.
                (Warning)("Setting key '%s' already used in list.\nSetting keys must be unique.\n", apSetting->pKey);
                return;
            }
            pIter = pIter->m_pkNext;
        }
    }
    ((BSSimpleList<void*>*)list)->AddHead(apSetting);
}

// Name src: inferred. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
void SettingCollectionList<T>::Remove(T* apSetting)
{
    ((BSSimpleList<void*>*)&SettingsA)->Remove(apSetting);
}

// Name src: inferred. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
bool SettingCollectionList<T>::Get(const char* apID, T*& arpGS)
{
    if (!apID)
        return false;
    for (BSSimpleList<T*>* node = &SettingsA; node && (node->m_pkNext || node->m_item); node = node->m_pkNext)
    {
        T* setting = node->m_item;
        if (!_stricmp(setting->Key(), apID))
        {
            arpGS = setting;
            return true;
        }
    }
    return false;
}

#endif
