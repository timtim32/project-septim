// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSTexturePalette.cpp).
#include "BSShared/BSArchive.h"
#include <ctype.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include <intrin.h>
#include "TESShared/Renderer.h"
#include <stdlib.h>
#include <string.h>
#include "TESShared/BSTexturePalette.h"
#include "TESShared/MessageHandler.h"

#ifdef VIBLIVION
#include <stddef.h>
// Explicit specialization defined below (declared before first use).
template <>
NiTStringTemplateMap<NiTPointerMap<char const *,NiPointer<NiTexture> >, NiPointer<NiTexture> >::~NiTStringTemplateMap();
// NiTMapReplaceExistingKey<const char*>::IsCopy reads m_bCopy at sizeof(base map).
static_assert(offsetof(NiTStringPointerMap<NiPointer<NiTexture> >, m_bCopy) ==
    sizeof(NiTMapBase<NiTPointerAllocator<unsigned int>, const char*, NiPointer<NiTexture> >), "m_bCopy offset");
static_assert(offsetof(NiTStringPointerMap<NiAVObject*>, m_bCopy) ==
    sizeof(NiTMapBase<NiTPointerAllocator<unsigned int>, const char*, NiAVObject*>), "m_bCopy offset");
#endif

// INIT PC1.2.1 0x009E0190 XB1.2.1 ? PC1.2 0x009DFEB0 PC1.1 0x009A6790 PC1.0 0x0099EF70 XB1.0 ?.
// DEST PC1.2.1 0x00A1A700 XB1.2.1 ? PC1.2 0x00A1A420 PC1.1 0x009F0F70 PC1.0 0x009DF8F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35300 XB1.2.1 0x82AF1E54 PC1.2 0x00B35300 PC1.1 0x00AF0E38 PC1.0 0x00AD9A80 XB1.0 ?. Name src: OR PDB
NiPointer<BSTexturePalette> spTexturePalette;

// INIT PC1.2.1 0x009E01A0 XB1.2.1 ? PC1.2 0x009DFEC0 PC1.1 0x009A67A0 PC1.0 0x0099EF80 XB1.0 ?.
// DEST PC1.2.1 0x00A1A6F0 XB1.2.1 ? PC1.2 0x00A1A410 PC1.1 0x009F0F60 PC1.0 0x009DF8E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35380 XB1.2.1 ? PC1.2 0x00B35380 PC1.1 0x00AF0E80 PC1.0 0x00AD9B00 XB1.0 ?. Name src: OR PDB
NiCriticalSection BSTexturePalette::AddCrit;

// FUNCTION PC1.2.1 0x004A2150 XB1.2.1 0x821D0B38 PC1.2 0x004A2030 PC1.1 0x0049A0E0 PC1.0 0x0049A150 XB1.0 ?.
template <>
NiTPointerMap<char const *,NiPointer<NiTexture> >::~NiTPointerMap()
{
    this->RemoveAll();
}

// FUNCTION PC1.2.1 0x004A2300 XB1.2.1 ? PC1.2 0x004A2130 PC1.1 0x0049A740 PC1.0 0x0049A850 XB1.0 ?.
template <>
NiTPointerMap<BSFileEntry const *,NiPointer<NiTexture> >::~NiTPointerMap()
{
    this->RemoveAll();
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x004A24F0 XB1.2.1 0x821CFAD0 PC1.2 0x004A2320 PC1.1 0x0049AB30 PC1.0 0x0049AC40 XB1.0 ?.
BSTexturePalette::BSTexturePalette(unsigned int aiHashSize)
{
    pEntryHash = new NiTPointerMap<const BSFileEntry*, NiPointer<NiTexture> >(aiHashSize);
    pHash = new NiTStringPointerMap<NiPointer<NiTexture> >(0x20B, true);
}

// FUNCTION PC1.2.1 0x004A2970 XB1.2.1 ? PC1.2 0x004A27A0 PC1.1 0x0049AC20 PC1.0 0x0049AD30 XB1.0 ?.
BSTexturePalette::~BSTexturePalette()
{
    OutputTextureListToWarningFile();
    pHash->RemoveAll();
    pEntryHash->RemoveAll();
    delete pHash;
    delete pEntryHash;
    pHash = 0;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A1D80 XB1.2.1 0x821D01A8 PC1.2 0x004A1C60 PC1.1 0x0049A470 PC1.0 0x0049A490 XB1.0 ?.
NiTexture* BSTexturePalette::GetTexture(const char* apPath, NiTexture* apSelf)
{
    NiPointer<NiTexture> spTex;
    char pstandardPath[256];
    StandardizeTexturePath(apPath, pstandardPath);

    BSHash dirHash;
    BSHash fileHash;
    BSHash::MakeDirAndFile(pstandardPath, dirHash, fileHash);
    BSFileEntry* pfileEntry = ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX_TEXTURES,
        dirHash, fileHash, pstandardPath);

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x006CD570 PC1.0 0x0049A1C0 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0049A410 PC1.0 0x0049A430 XB1.0 ?.
#endif

#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    BSTexturePalette::AddCrit.Lock();
#endif
    if (pfileEntry)
        pEntryHash->GetAt(pfileEntry, spTex);
    else
        pHash->GetAt(pstandardPath, spTex);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    BSTexturePalette::AddCrit.Unlock();
#endif

    return spTex.GetPointer();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A1ED0 XB1.2.1 0x821D0280 PC1.2 0x004A1DB0 PC1.1 0x0049A570 PC1.0 0x0049A590 XB1.0 ?.
NiTexture* BSTexturePalette::GetTexture(const BSFileEntry* apEntry, NiTexture* apSelf) const
{
    NiPointer<NiTexture> spTex;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    BSTexturePalette::AddCrit.Lock();
#endif
    pEntryHash->GetAt(apEntry, spTex);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    BSTexturePalette::AddCrit.Unlock();
#endif
    return spTex.GetPointer();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A23B0 XB1.2.1 0x821D0310 PC1.2 0x004A21E0 PC1.1 0x0049A5F0 PC1.0 0x0049A610 XB1.0 ?.
void BSTexturePalette::PurgeUnusedEntryTextures()
{
#ifdef XENON
    // Xbox also drops the base texture an unused suffixed texture was built from.
    BSTexturePalette::AddCrit.Lock();
    if (!IsEntryEmpty())
    {
        void* iterator = GetFirstEntryPos();
        while (iterator)
        {
            const BSFileEntry* pkey = 0;
            NiPointer<NiTexture> sptexture = 0;
            GetNextEntry(iterator, pkey, sptexture);
            if (sptexture->GetRefCount() == 2)
            {
                NiPointer<NiTexture> ptex = 0;
                BSFileEntry* pfileEntry = 0;
                char baseTextureName[512];
                const char* pname = ((NiSourceTexture*)(NiTexture*)sptexture)->GetPlatformSpecificFilename();
#ifdef VIBLIVION
                const char* punderscore = strrchr(pname, '_');   // port fix, see PurgeUnusedTextures
                SInt32 prefixLength = punderscore ? (SInt32)(punderscore - pname) : -1;
#else
                SInt32 prefixLength = strrchr(pname, '_') - pname;
#endif
                if (prefixLength > 0)
                {
                    strncpy(baseTextureName, pname, prefixLength);
                    baseTextureName[prefixLength] = 0;
                    strcat(baseTextureName, ".ddx");
                    BSHash dirHash;
                    BSHash fileHash;
                    BSHash::MakeDirAndFile(baseTextureName, dirHash, fileHash);
                    pfileEntry = ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX_TEXTURES, dirHash, fileHash, baseTextureName);
                    if (pfileEntry)
                        pEntryHash->GetAt(pfileEntry, ptex);
                    else
                        pHash->GetAt(baseTextureName, ptex);
                    if (ptex && ptex->GetRefCount() > 2 && ptex != sptexture)
                        continue;
                }
                pEntryHash->RemoveAt(pkey);
                if (ptex)
                {
                    // step past the base texture when it is the next entry
                    void* pnext = iterator;
                    if (pnext)
                    {
                        GetNextEntry(iterator, pkey, sptexture);
                        if (sptexture != ptex)
                            iterator = pnext;
                    }
                    if (pfileEntry)
                        pEntryHash->RemoveAt(pfileEntry);
                    else
                        RemoveTexture(baseTextureName);
                }
            }
        }
    }
    BSTexturePalette::AddCrit.Unlock();
#else
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    BSTexturePalette::AddCrit.Lock();
#endif
    if (!IsEntryEmpty())
    {
        void* iterator = GetFirstEntryPos();
        while (iterator)
        {
            const BSFileEntry* pkey = 0;
            NiPointer<NiTexture> sptexture = 0;
            GetNextEntry(iterator, pkey, sptexture);
            if (sptexture->GetRefCount() == 2)
                pEntryHash->RemoveAt(pkey);
        }
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    BSTexturePalette::AddCrit.Unlock();
#endif
#endif
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A2000 XB1.2.1 0x821D06A0 PC1.2 0x004A1EE0 PC1.1 0x00499F30 PC1.0 0x0049A6F0 XB1.0 ?.
void BSTexturePalette::SetTexture(const char* apPath, NiTexture* apTex)
{
    BSTexturePalette::AddCrit.Lock();

    char pstandardPath[256];
    StandardizeTexturePath(apPath, pstandardPath);
    BSFileEntry* pfileEntry;
    {
        BSHash dirHash;
        BSHash fileHash;
        BSHash::MakeDirAndFile(pstandardPath, dirHash, fileHash);
        pfileEntry = ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX_TEXTURES,
            dirHash, fileHash, pstandardPath);
    }

    if (pfileEntry)
        pEntryHash->SetAt(pfileEntry, apTex);
    else
        pHash->SetAt(pstandardPath, apTex);

    BSTexturePalette::AddCrit.Unlock();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A1A10 XB1.2.1 0x821D07B8 PC1.2 0x004A1890 PC1.1 0x0049A020 PC1.0 0x00499F90 XB1.0 ?.
bool BSTexturePalette::RemoveTexture(const char* apPath)
{
    char pstandardPath[256];
    StandardizeTexturePath(apPath, pstandardPath);
    BSHash dirHash;
    BSHash fileHash;
    BSHash::MakeDirAndFile(pstandardPath, dirHash, fileHash);
    BSFileEntry* pfileEntry = ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX_TEXTURES,
        dirHash, fileHash, pstandardPath);
    if (pfileEntry)
    {
        return pEntryHash->RemoveAt(pfileEntry);
    }
    return pHash->RemoveAt(pstandardPath);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A25F0 XB1.2.1 0x821CFD10 PC1.2 0x004A2420 PC1.1 0x0049A7B0 PC1.0 0x0049A8C0 XB1.0 ?.
void BSTexturePalette::PurgeUnusedTextures()
{
    SetDeviceThreadMode(3);
    BSTexturePalette::AddCrit.Lock();
    PurgeUnusedEntryTextures();
    if (!IsEmpty())
    {
        void* iterator = pHash->GetFirstPos();
        while (iterator)
        {
            const char* pkey = 0;
            NiPointer<NiTexture> sptexture = 0;
            pHash->GetNext(iterator, pkey, sptexture);
            if (sptexture->GetRefCount() == 2)
            {
                NiPointer<NiTexture> ptex = 0;
#ifdef VIBLIVION
                // Port fix: with no '_', NULL - pkey is negative on x86 but a large positive SInt32 on x64.
                const char* punderscore = strrchr(pkey, '_');
                SInt32 prefixLength = punderscore ? (SInt32)(punderscore - pkey) : -1;
#else
                SInt32 prefixLength = strrchr(pkey, '_') - pkey;
#endif
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                if (prefixLength < 0)
                    prefixLength = strlen(pkey) - 4;
#endif
                if (prefixLength > 0)
                {
                    char baseTextureName[512];
                    strncpy(baseTextureName, pkey, prefixLength);
                    baseTextureName[prefixLength] = 0;
                    strcat(baseTextureName, ".ddx");
                    BSHash dirHash;
                    BSHash fileHash;
                    BSHash::MakeDirAndFile(baseTextureName, dirHash, fileHash);
                    BSFileEntry* pfileEntry = ArchiveManager::GetFileEntryForFile(ARCHIVE_TYPE_INDEX_TEXTURES, dirHash, fileHash, baseTextureName);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    pEntryHash->GetAt(pfileEntry, ptex);
#else
                    if (pfileEntry)
                        pEntryHash->GetAt(pfileEntry, ptex);
                    else
                        pHash->GetAt(baseTextureName, ptex);
#endif
                }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                if (prefixLength <= 0 || !ptex)
#else
                if (prefixLength <= 0 || !ptex || ptex->GetRefCount() == 2)
#endif
                    RemoveTexture(pkey);
            }
        }
    }
    BSTexturePalette::AddCrit.Unlock();
    SetDeviceThreadMode(2);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A2850 XB1.2.1 0x821D00C0 PC1.2 0x004A2680 PC1.1 0x0049AA00 PC1.0 0x0049AB10 XB1.0 ?.
UInt32 BSTexturePalette::OutputTextureListToWarningFile()
{
    PurgeUnusedTextures();
    NiPointer<NiTexture> image;
    void* pos = pHash->GetFirstPos();
    bool savedWarnings = MessageHandler::QDisableWarningMessageBox();
    MessageHandler::SetDisableWarningMessageBox(true);
    UInt32 inumWarnings = 0;
    while (pos)
    {
        const char* key;
        pHash->GetNext(pos, key, image);
        if (image && image->GetRefCount() && image->GetRefCount() != 2)
        {
            const char* textureFilename = (const char*)key;
            Warning("Texture \"%s\" count %d.\r\n", textureFilename, image->GetRefCount() - 2);
            ++inumWarnings;
        }
    }
    MessageHandler::SetDisableWarningMessageBox(savedWarnings);
    return inumWarnings;
}

// FUNCTION PC1.2.1 0x004A2A10 XB1.2.1 0x821CFC20 PC1.2 0x004A2840 PC1.1 0x0049ACB0 PC1.0 0x0049ADC0 XB1.0 ?.

// FUNCTION PC1.2.1 0x004A1C30 XB1.2.1 ? PC1.2 0x004A1A50 PC1.1 0x0049A2F0 PC1.0 0x0049A030 XB1.0 ?.
template NiTMapBase<NiTPointerAllocator<unsigned int >, char const *, NiPointer<NiTexture > >::~NiTMapBase();

// FUNCTION PC1.2.1 0x004A1C50 XB1.2.1 ? PC1.2 0x004A1B30 PC1.1 0x0049A0C0 PC1.0 0x0049A3B0 XB1.0 ?.
template NiTMapBase<NiTPointerAllocator<unsigned int >, BSFileEntry const *, NiPointer<NiTexture > >::~NiTMapBase();

// FUNCTION PC1.2.1 0x004A1D20 XB1.2.1 0x821D0848 PC1.2 0x004A1C00 PC1.1 0x0049A3B0 PC1.0 0x0049A3D0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, char const *, NiPointer<NiTexture > >;

// FUNCTION PC1.2.1 0x004A1D50 XB1.2.1 0x821D0910 PC1.2 0x004A1C30 PC1.1 0x0049A430 PC1.0 0x0049A450 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, BSFileEntry const *, NiPointer<NiTexture > >;

// FUNCTION PC1.2.1 0x004A2370 XB1.2.1 0x821D08B0 PC1.2 0x004A21A0 PC1.1 0x0049A3F0 PC1.0 0x0049A410 XB1.0 ?.
template class NiTPointerMap<char const *, NiPointer<NiTexture > >;

// FUNCTION PC1.2.1 0x004A2390 XB1.2.1 0x821D0BA0 PC1.2 0x004A21C0 PC1.1 0x0049A720 PC1.0 0x0049A830 XB1.0 ?.
template class NiTPointerMap<BSFileEntry const *, NiPointer<NiTexture > >;

// FUNCTION PC1.2.1 0x004A21C0 XB1.2.1 0x821D09C8 PC1.2 0x004A20A0 PC1.1 0x0049A150 PC1.0 0x0049A210 XB1.0 ?.
template <>
NiTStringTemplateMap<NiTPointerMap<char const *,NiPointer<NiTexture> >, NiPointer<NiTexture> >::~NiTStringTemplateMap()
{
    if (m_bCopy)
    {
        for (UInt32 i = 0; i < this->m_uiHashSize; i++)
        {
            NiTMapItem<const char*, NiPointer<NiTexture> >* pkItem = this->m_ppkHashTable[i];
            while (pkItem)
            {
                NiTMapItem<const char*, NiPointer<NiTexture> >* save = pkItem;
                pkItem = pkItem->m_pkNext;
                delete[] (char*)save->m_key;
            }
        }
    }
}

// FUNCTION PC1.2.1 0x004A24D0 XB1.2.1 0x821D0E98 PC1.2 0x004A2300 PC1.1 0x0049A410 PC1.0 0x0049A430 XB1.0 ?.
template class NiTStringTemplateMap<NiTPointerMap<char const *, NiPointer<NiTexture > >, NiPointer<NiTexture > >;

template class NiTStringPointerMap<NiPointer<NiTexture > >;

// Registers a texture under a file entry.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A1F90 XB1.2.1 ? PC1.2 0x004A1E70 PC1.1 - PC1.0 - XB1.0 ?.
void BSTexturePalette::SetTexture(const BSFileEntry* apPath, NiTexture* apTex)
{
    BSTexturePalette::AddCrit.Lock();
    pEntryHash->SetAt(apPath, apTex);
    BSTexturePalette::AddCrit.Unlock();
}

// FUNCTION PC1.2.1 0x004A2100 XB1.2.1 ? PC1.2 0x004A1FE0 PC1.1 0x0049A6D0 PC1.0 0x0049A7E0 XB1.0 ?.
template <>
NiTPointerMap<const BSFileEntry*, NiPointer<NiTexture> >::NiTPointerMap(UInt32 uiHashSize)
    : NiTMapBase<NiTPointerAllocator<unsigned int>, const BSFileEntry*, NiPointer<NiTexture> >(uiHashSize)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A1C70 XB1.2.1 0x821D0978 PC1.2 0x004A1B50 PC1.1 0x0049A310 PC1.0 0x0049A0B0 XB1.0 ?.
template <>
void NiTMapBase<NiTPointerAllocator<unsigned int>, const BSFileEntry*, NiPointer<NiTexture> >::SetValue(NiTMapItem<const BSFileEntry*, NiPointer<NiTexture> >* item, const BSFileEntry* key, NiPointer<NiTexture> value)
{
    item->m_key = key;
    item->m_val = value;
}

// Name src: Gamebryo 2.0. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004A1AB0 XB1.2.1 0x826D5260 PC1.2 0x0054F9A0 PC1.1 0x008617F0 PC1.0 0x0049A050 XB1.0 ?.
template bool NiTMapBase<NiTPointerAllocator<unsigned int>, const BSFileEntry*, NiPointer<NiTexture> >::GetAt(const BSFileEntry* key, NiPointer<NiTexture>& value) const;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A2210 XB1.2.1 0x821D0A98 PC1.2 0x00550900 PC1.1 0x0049A200 PC1.0 0x0049A2C0 XB1.0 ?.
template <>
void NiTStringTemplateMap<NiTPointerMap<const char*, NiPointer<NiTexture> >, NiPointer<NiTexture> >::SetValue(NiTMapItem<const char*, NiPointer<NiTexture> >* pkItem, const char* pcKey, NiPointer<NiTexture> value)
{
    if (m_bCopy)
    {
        unsigned int uiLen = static_cast<unsigned int>(strlen(pcKey)) + 1;
        char* copy = static_cast<char*>(FormHeap_Allocate(uiLen));
        pkItem->m_key = copy;
        NiStrcpy(copy, uiLen, pcKey);
    }
    else
    {
        pkItem->m_key = pcKey;
    }
    pkItem->m_val = value;
}

// Name src: Gamebryo 2.0. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A1B10 XB1.2.1 0x821D0C18 PC1.2 0x0054F880 PC1.1 0x00499DA0 PC1.0 - XB1.0 ?.
template <>
void NiTMapBase<NiTPointerAllocator<unsigned int>, const char*, NiPointer<NiTexture> >::SetAt(const char* key, NiPointer<NiTexture> value)
{
    UInt32 uiIndex = KeyToHashIndex(key);
    NiTMapItem<const char*, NiPointer<NiTexture> >* pkItem = m_ppkHashTable[uiIndex];
    while (pkItem)
    {
        if (IsKeysEqual(key, pkItem->m_key))
        {
            if (!NiTMapReplaceExistingKey<const char*>::IsCopy(this, sizeof(*this)))
                pkItem->m_key = key;
            pkItem->m_val = value;
            return;
        }
        pkItem = pkItem->m_pkNext;
    }
    pkItem = NewItem();
    SetValue(pkItem, key, value);
    pkItem->m_pkNext = m_ppkHashTable[uiIndex];
    m_ppkHashTable[uiIndex] = pkItem;
    ++m_uiCount;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006AA3B0 XB1.2.1 0x8246D478 PC1.2 0x004A1930 PC1.1 0x006908B0 PC1.0 0x00499E20 XB1.0 ?.
template <>
void NiTMapBase<NiTPointerAllocator<unsigned int>, const BSFileEntry*, NiPointer<NiTexture> >::SetAt(const BSFileEntry* key, NiPointer<NiTexture> value)
{
    UInt32 uiIndex = KeyToHashIndex(key);
    NiTMapItem<const BSFileEntry*, NiPointer<NiTexture> >* pkItem = m_ppkHashTable[uiIndex];
    while (pkItem)
    {
        if (IsKeysEqual(key, pkItem->m_key))
        {
            ClearValue(pkItem);
            SetValue(pkItem, key, value);
            return;
        }
        pkItem = pkItem->m_pkNext;
    }
    pkItem = NewItem();
    SetValue(pkItem, key, value);
    pkItem->m_pkNext = m_ppkHashTable[uiIndex];
    m_ppkHashTable[uiIndex] = pkItem;
    ++m_uiCount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void* BSTexturePalette::GetFirstEntryPos()
{
    return pEntryHash->GetFirstPos();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool BSTexturePalette::IsEntryEmpty()
{
    return pEntryHash->m_uiCount == 0;
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x0049AB20 PC1.0 0x0049AC30 XB1.0 ?.
