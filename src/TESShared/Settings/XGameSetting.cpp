// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Settings/XGameSetting.cpp).
#pragma warning(disable : 4073)
#pragma init_seg(lib)
#include <ctype.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <intrin.h>
#include <malloc.h>
#include "Oblivion/AI/PlayerCharacter.h"
#include "TESShared/BSTCaseInsensitiveStringMap.h"
#include "BSShared/BSTPersistentList.h"
#include "TESShared/MessageHandler.h"
#include <string.h>
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XGameSetting.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"

// FUNCTION PC1.2.1 0x004A8150 XB1.2.1 0x821D79E0 PC1.2 0x004A7EC0 PC1.1 0x004A08C0 PC1.0 0x004A0A10 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A7CA0 XB1.2.1 ? PC1.2 0x004A7AC0 PC1.1 0x004A05F0 PC1.0 0x004A0750 XB1.0 ?.
bool GameSettingCollection::Open(bool abWrite)
{
    return pHandle != 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A7D60 XB1.2.1 0x821D72B8 PC1.2 0x004A7B80 PC1.1 0x004A0530 PC1.0 0x004A0690 XB1.0 ?.
bool GameSettingCollection::ReadSetting(Setting& arSetting)
{
    TESFile* pfile = (TESFile*)pHandle;
    bool bres = false;
    if (pfile)
    {
        pfile->NextChunk();
        if (pfile->GetTESChunk() == 'ATAD')
        {
            switch (arSetting.DataType())
            {
            case Setting::ST_INT:
                bres = pfile->GetChunkData(arSetting.uValue.i);
                break;
            case Setting::ST_FLOAT:
                bres = pfile->GetChunkData(arSetting.uValue.f);
                break;
            case Setting::ST_STRING:
            {
                char* pmessage = (char*)_alloca(pfile->GetChunkSize());
                bres = pfile->GetChunkData(pmessage, 0);
                *&arSetting = pmessage;
                break;
            }
            }
        }
    }
    return bres;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A7FB0 XB1.2.1 0x821D7200 PC1.2 0x004A7DD0 PC1.1 0x004A08E0 PC1.0 0x004A0A30 XB1.0 ?.
UInt32 GameSettingCollection::GetViewerStrings(NiViewerStringsArray* apStringsA)
{
    apStringsA->Add(NiGetViewerString("GameSettings"));
    UInt32 count = SettingCollectionMap<Setting>::GetViewerStrings(apStringsA);
    apStringsA->Add(NiGetViewerString("Total GameSettings", count));
    return count;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A8040 XB1.2.1 0x821D73B8 PC1.2 0x004A7E60 PC1.1 0x004A0970 PC1.0 0x004A0AC0 XB1.0 ?.
bool GameSettingCollection::ReadSetting(TESFile* apFile, const char* apKey)
{
    bool bres = false;
    pSettingFile[0] = 0;
    pHandle = apFile;
    Setting* setting = 0;
    SettingsA.GetAt(apKey, setting);
    if (setting)
        bres = ReadSetting(*setting);
    Close();
    return bres;
}

template <class T0, class T1> class NiTMap;
template <class T0> class DFALL;

// FUNCTION PC1.2.1 0x004A7E10 XB1.2.1 ? PC1.2 0x004A7C30 PC1.1 0x004A0640 PC1.0 0x004A0790 XB1.0 ?.
template class NiTMapBase<DFALL<Setting *>,char const *,Setting *>;

// FUNCTION PC1.2.1 0x004A7E30 XB1.2.1 0x821D7468 PC1.2 0x004A7C50 PC1.1 0x004A0830 PC1.0 0x004A0980 XB1.0 ?.
template class NiTMapBase<DFALL<Setting * >, char const *, Setting * >;

// FUNCTION PC1.2.1 0x004A7EB0 XB1.2.1 0x821D7590 PC1.2 0x004A7CD0 PC1.1 0x004A0660 PC1.0 0x004A07B0 XB1.0 ?.
template class NiTMap<char const *,Setting *>;

// FUNCTION PC1.2.1 0x004A7F70 XB1.2.1 0x821D74D0 PC1.2 0x004A7D90 PC1.1 0x004A0870 PC1.0 0x004A09C0 XB1.0 ?.

// FUNCTION PC1.2.1 0x004A7F20 XB1.2.1 0x821D75F8 PC1.2 0x004A7D40 PC1.1 0x004A06D0 PC1.0 0x004A0820 XB1.0 ?.
// FUNCTION PC1.2.1 0x004A7F90 XB1.2.1 0x821D7530 PC1.2 0x004A7DB0 PC1.1 0x004A0890 PC1.0 0x004A09E0 XB1.0 ?.

// FUNCTION PC1.2.1 0x004A7E60 XB1.2.1 ? PC1.2 0x004A7C80 PC1.1 0x004B41D0 PC1.0 0x004B4310 XB1.0 ?.
template <>
NiTMap<char const *, Setting * >::NiTMap(UInt32 hashSize)
    : NiTMapBase<DFALL<Setting * >, char const *, Setting * >(hashSize)
{
}

// Setting map of the game settings collection.
#define g_kGameSettingMap (SettingT<GameSettingCollection>::stCollection.SettingsA)

// FUNCTION PC1.2.1 0x00419A70 XB1.2.1 ? PC1.2 0x00419830 PC1.1 0x00412AA0 PC1.0 0x00412CC0 XB1.0 ?.
template <>
SettingT<GameSettingCollection>::SettingT(const char* apName, const char* apValue)
#ifdef VIBLIVION
    : Setting(apName, apValue)
#else
    : Setting(apName, (UInt32)(uintptr_t)apValue)
#endif
{
    (&stCollection)->SettingCollectionMap<Setting>::Add(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00419A70 XB1.2.1 ? PC1.2 F0x00419830 PC1.1 0x00419610 PC1.0 0x00419760 XB1.0 ?.
template <>
SettingT<GameSettingCollection>::SettingT(const char* apName, SInt32 aiValue)
    : Setting(apName, (UInt32)aiValue)
{
    (&stCollection)->SettingCollectionMap<Setting>::Add(this);
}

// FUNCTION PC1.2.1 0x0041BAE0 XB1.2.1 ? PC1.2 0x0041B8A0 PC1.1 0x0041BBD0 PC1.0 0x0041BD20 XB1.0 ?.
template <>
SettingT<GameSettingCollection>::SettingT(const char* apName, float afValue)
    : Setting(apName, afValue)
{
    (&stCollection)->SettingCollectionMap<Setting>::Add(this);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004A80A0 XB1.2.1 0x82194988 PC1.2 0x005516A0 PC1.1 0x00544BC0 PC1.0 0x00436C30 XB1.0 ?.
UInt32 BSTCaseInsensitiveStringMap<TESForm * >::KeyToHashIndex(const char* apKey) const
{
    SInt32 iKeyLen = strlen(apKey);
    char* pLowKey = (char*)_alloca(iKeyLen + 1);
    for (SInt32 i = 0; i < iKeyLen; i++)
        pLowKey[i] = (char)tolower(apKey[i]);
    pLowKey[iKeyLen] = 0;
    UInt32 iRetVal = 0;
    for (const char* p = pLowKey; *p; p++)
        iRetVal = iRetVal * 33 + *p;
    return iRetVal % m_uiHashSize;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004A80A0 XB1.2.1 ? PC1.2 F0x005516A0 PC1.1 F0x00544BC0 PC1.0 F0x00436C30 XB1.0 ?.
UInt32 BSTCaseInsensitiveStringMap<Setting * >::KeyToHashIndex(const char* apKey) const
{
    return reinterpret_cast<const BSTCaseInsensitiveStringMap<TESForm * >*>(this)->BSTCaseInsensitiveStringMap<TESForm * >::KeyToHashIndex(apKey);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004A80A0 XB1.2.1 ? PC1.2 F0x005516A0 PC1.1 F0x00544BC0 PC1.0 F0x00436C30 XB1.0 ?.
UInt32 BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT * >::KeyToHashIndex(const char* apKey) const
{
    return reinterpret_cast<const BSTCaseInsensitiveStringMap<TESForm * >*>(this)->BSTCaseInsensitiveStringMap<TESForm * >::KeyToHashIndex(apKey);
}

// FUNCTION PC1.2.1 0x004A7CC0 XB1.2.1 ? PC1.2 0x004A7AE0 PC1.1 0x004A0620 PC1.0 0x004A0770 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A7D50 XB1.2.1 ? PC1.2 0x004A7B70 PC1.1 0x004A0630 PC1.0 0x004A0780 XB1.0 ?.
template class SettingCollection<Setting>;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00412E20 XB1.2.1 0x82126850 PC1.2 0x00412E20 PC1.1 0x00412860 PC1.0 0x00412B50 XB1.0 ?.
template <class T>
void SettingCollectionMap<T>::Add(T* apSetting)
{
    if (apSetting && apSetting->Key())
    {
        T* existing;
        if (SettingsA.GetAt(apSetting->pKey, existing))
            // (Warning) skips the XENON strip macro: the Xbox exe keeps this call.
            (Warning)("Setting key '%s' already used in map.\nSetting keys must be unique.\n", apSetting->pKey);
        else
            SettingsA.SetAt(apSetting->pKey, apSetting);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00404FF0 XB1.2.1 0x8211B360 PC1.2 0x00405020 PC1.1 0x00406AC0 PC1.0 0x00406BF0 XB1.0 ?.
template <class T>
void SettingCollectionMap<T>::Remove(T* apSetting)
{
    if (apSetting && apSetting->Key())
        SettingsA.RemoveAt(apSetting->Key());
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A7CD0 XB1.2.1 0x821D76C8 PC1.2 0x004A7AF0 PC1.1 0x004A0780 PC1.0 0x004A08D0 XB1.0 ?.
template <class T>
UInt32 SettingCollectionMap<T>::GetViewerStrings(NiViewerStringsArray* apStringsA)
{
    UInt32 I = 0;
    NiTMapIterator IT = SettingsA.GetFirstPos();
    while (IT)
    {
        const char* cpkey;
        T* pval;
        SettingsA.GetNext(IT, cpkey, pval);
        if (pval)
        {
            pval->GetViewerStrings(apStringsA);
            I++;
        }
    }
    return I;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A81F0 XB1.2.1 0x821D77F0 PC1.2 0x004A7F60 PC1.1 0x004A0A30 PC1.0 0x004A0B80 XB1.0 ?.
template <class T>
bool SettingCollectionMap<T>::WriteSettings()
{
    bool bres = pHandle != 0;
    if (bres)
    {
        NiTMapIterator IT = SettingsA.GetFirstPos();
        while (IT)
        {
            const char* pkey;
            T* pcur;
            SettingsA.GetNext(IT, pkey, pcur);
            if (pcur)
                bres &= WriteSetting(*pcur);
        }
    }
    return bres;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A8290 XB1.2.1 0x821D78E8 PC1.2 0x004A8000 PC1.1 0x004A0AC0 PC1.0 0x004A0C10 XB1.0 ?.
template <class T>
bool SettingCollectionMap<T>::ReadSettings()
{
    bool bres = pHandle != 0;
    if (bres)
    {
        NiTMapIterator IT = SettingsA.GetFirstPos();
        while (IT)
        {
            const char* pkey;
            T* pcur;
            SettingsA.GetNext(IT, pkey, pcur);
            if (pcur)
                bres &= ReadSetting(*pcur);
        }
    }
    return bres;
}
// FUNCTION PC1.2.1 0x004A8330 XB1.2.1 ? PC1.2 0x004A80A0 PC1.1 0x004A0B60 PC1.0 0x004A0CB0 XB1.0 ?.
template <>
SettingCollectionMap<Setting>::SettingCollectionMap(UInt32 size) : SettingsA(size)
{
}


// FUNCTION PC1.2.1 0x004A8180 XB1.2.1 0x821D7790 PC1.2 0x004A7EF0 PC1.1 0x004A09C0 PC1.0 0x004A0B10 XB1.0 ?.
template <>
SettingCollectionMap<Setting>::~SettingCollectionMap()
{
    SettingsA.RemoveAll();
}

template <class T>
T SettingT<T>::stCollection;

// Name src: EXE.
// FUNCTION PC1.2.1 0x009E06B0 XB1.2.1 ? PC1.2 0x009E03D0 PC1.1 0x009A8690 PC1.0 0x0099F2F0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A1AA00 XB1.2.1 ? PC1.2 0x00A1A720 PC1.1 0x009F10F0 PC1.0 0x009DFA70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35468 XB1.2.1 ? PC1.2 0x00B35468 PC1.1 0x00AF1720 PC1.0 0x00AD9CA0 XB1.0 ? SettingT<GameSettingCollection>::stCollection. Name src: OR PDB
template GameSettingCollection SettingT<GameSettingCollection>::stCollection;


// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 ? PC1.0 0x00436D10 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 ? PC1.0 0x00436CE0 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x004A0B50 PC1.0 0x004A0CA0 XB1.0 ?.

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00405020 XB1.2.1 ? PC1.2 0x008BF330 PC1.1 0x006A1F80 PC1.0 0x006E2110 XB1.0 ?.
template unsigned int NiTArray<unsigned int>::RemoveAt(unsigned int index);
