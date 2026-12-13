// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESSaveLoadGame.h).
#ifndef GAME_TESSAVELOADGAME_H
#define GAME_TESSAVELOADGAME_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/FileIO/BSFile.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Types.h"
#ifdef XENON
#include "Gamebryo2.0/CORELIBS/NiSystem/NiEndian.h"

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
inline UInt16 SwapSaveUInt16(UInt16 aValue)
{
    return __loadshortbytereverse(0, &aValue);
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
inline void SwapSaveElement(char* apData, UInt32 aiElementSize)
{
    switch (aiElementSize)
    {
    case 2:
        NiEndian::Swap16(apData, 1);
        break;
    case 4:
        NiEndian::Swap32(apData, 1);
        break;
    case 8:
    {
        UInt32* pLow = (UInt32*)apData;
        UInt32* pHigh = pLow + 1;
        UInt32 uiHigh = __loadwordbytereverse(0, pHigh);
        UInt32 uiLow = __loadwordbytereverse(0, pLow);
        *pLow = uiHigh;
        *pHigh = uiLow;
        break;
    }
    }
}
#endif

class ChangeData;

template <> NiTPointerMap<unsigned int, ChangeData*>::~NiTPointerMap();

#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include <string.h>
#include "TESShared/BSSimpleList.h"
#include "Types.h"

// A reference or cell of a worldspace with its cell coordinates.
// Type location src: inferred.
// CLASS ExteriorCellReferenceData. Name src: OR PDB
struct ExteriorCellReferenceData
{
    UInt32 iFormID;                 // 00. Name src: OR PDB
    SInt32 iCellX;                  // 04. Name src: OR PDB
    SInt32 iCellY;                  // 08. Name src: OR PDB
};

// Type location src: inferred.
// CLASS NiTMapBase. Name src: EXE
template <>
class NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, BSSimpleList<ExteriorCellReferenceData * > * >
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline NiTMapBase(UInt32 hashSize = 37) : m_uiHashSize(hashSize), m_uiCount(0)
    {
        m_ppkHashTable = new void*[m_uiHashSize];
        memset(m_ppkHashTable, 0, m_uiHashSize * sizeof(void*));
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x007C2A40 XB1.2.1 ? PC1.2 F0x008C00F0 PC1.1 F0x006E0F10 PC1.0 F0x00860EE0 XB1.0 ?.
    void* GetFirstPos() const
    {
        for (UInt32 i = 0; i < m_uiHashSize; ++i)
            if (((void**)m_ppkHashTable)[i])
                return ((void**)m_ppkHashTable)[i];
        return 0;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00452600 XB1.2.1 ? PC1.2 F0x004E9F20 PC1.1 F0x0072F690 PC1.0 F0x006E0FB0 XB1.0 ?.
    void GetNext(void*& pos, UInt32& key, BSSimpleList<ExteriorCellReferenceData * >*& value)
    {
        NiTMapItem<UInt32, BSSimpleList<ExteriorCellReferenceData*>*>* item = static_cast<NiTMapItem<UInt32, BSSimpleList<ExteriorCellReferenceData*>*>*>(pos);
        key = item->m_key;
        value = item->m_val;
        if (item->m_pkNext)
        {
            pos = item->m_pkNext;
            return;
        }
        UInt32 bucket = KeyToHashIndex(item->m_key) + 1;
        while (bucket < m_uiHashSize)
        {
            NiTMapItem<UInt32, BSSimpleList<ExteriorCellReferenceData*>*>* next = ((NiTMapItem<UInt32, BSSimpleList<ExteriorCellReferenceData*>*>**)m_ppkHashTable)[bucket];
            if (next)
            {
                pos = next;
                return;
            }
            ++bucket;
        }
        pos = 0;
    }
    // Name src: Gamebryo 1.2.2.6; the exe folds these with every UInt32-keyed pointer map.
    // Defined in TESSaveLoadGame.cpp.
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x0055E000 XB1.2.1 ? PC1.2 F0x004E8670 PC1.1 F0x00469F90 PC1.0 F0x006E0F60 XB1.0 ?.
    bool GetAt(UInt32 key, BSSimpleList<ExteriorCellReferenceData*>*& value);
    bool RemoveAt(UInt32 key);
    void SetAt(UInt32 key, BSSimpleList<ExteriorCellReferenceData*>* value);
    void RemoveAll();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiTMapBase()
    {
        RemoveAll();
        operator delete(m_ppkHashTable);
    }
    virtual UInt32 KeyToHashIndex(UInt32 key) const;
    virtual bool IsKeysEqual(UInt32 key1, UInt32 key2) const;
    virtual void SetValue(void* item, UInt32 key, BSSimpleList<ExteriorCellReferenceData*>* value);
    virtual void ClearValue(void* item);
    virtual void* NewItem() = 0;
    virtual void DeleteItem(void* item) = 0;

    UInt32 m_uiHashSize;                  // 04. Name src: Gamebryo 1.2.2.6
    void* m_ppkHashTable;               // 08. Name src: FNV PDB
    UInt32 m_uiCount;                   // 0C. Name src: Gamebryo 1.2.2.6
};

// Type location src: inferred.
// CLASS NiTPointerMap. Name src: EXE
template <>
class NiTPointerMap<unsigned int, BSSimpleList<ExteriorCellReferenceData * > * > : public NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, BSSimpleList<ExteriorCellReferenceData * > * >
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline NiTPointerMap(UInt32 hashSize = 37) : NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, BSSimpleList<ExteriorCellReferenceData * > * >(hashSize) {}
    virtual ~NiTPointerMap();
    virtual void* NewItem();
    virtual void DeleteItem(void* item);
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include <string.h>
#include "TESShared/BSSimpleList.h"
#include "Types.h"

// Type location src: inferred.
// CLASS NiTMapBase. Name src: EXE
template <>
class NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, BSSimpleList<unsigned int > * >
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline NiTMapBase(UInt32 hashSize = 37) : m_uiHashSize(hashSize), m_uiCount(0)
    {
        m_ppkHashTable = new void*[m_uiHashSize];
        memset(m_ppkHashTable, 0, m_uiHashSize * sizeof(void*));
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x007C2A40 XB1.2.1 ? PC1.2 F0x008C00F0 PC1.1 F0x006E0F10 PC1.0 F0x00860EE0 XB1.0 ?.
    void* GetFirstPos() const
    {
        for (UInt32 i = 0; i < m_uiHashSize; ++i)
            if (((void**)m_ppkHashTable)[i])
                return ((void**)m_ppkHashTable)[i];
        return 0;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00452600 XB1.2.1 ? PC1.2 F0x004E9F20 PC1.1 F0x0072F690 PC1.0 F0x006E0FB0 XB1.0 ?.
    void GetNext(void*& pos, UInt32& key, BSSimpleList<unsigned int >*& value)
    {
        NiTMapItem<UInt32, BSSimpleList<UInt32>*>* item = static_cast<NiTMapItem<UInt32, BSSimpleList<UInt32>*>*>(pos);
        key = item->m_key;
        value = item->m_val;
        if (item->m_pkNext)
        {
            pos = item->m_pkNext;
            return;
        }
        UInt32 bucket = KeyToHashIndex(item->m_key) + 1;
        while (bucket < m_uiHashSize)
        {
            NiTMapItem<UInt32, BSSimpleList<UInt32>*>* next = ((NiTMapItem<UInt32, BSSimpleList<UInt32>*>**)m_ppkHashTable)[bucket];
            if (next)
            {
                pos = next;
                return;
            }
            ++bucket;
        }
        pos = 0;
    }
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 F0x0055E000 XB1.2.1 ? PC1.2 F0x004E8670 PC1.1 F0x00469F90 PC1.0 F0x006E0F60 XB1.0 ?.
    bool GetAt(UInt32 key, BSSimpleList<UInt32>*& value);
    bool RemoveAt(UInt32 key);
    bool SetAt(UInt32 key, BSSimpleList<UInt32>* value);
    void RemoveAll();
    virtual ~NiTMapBase();
    virtual UInt32 KeyToHashIndex(UInt32 key) const;
    virtual bool IsKeysEqual(UInt32 key1, UInt32 key2) const;
    virtual void SetValue(void* item, UInt32 key, BSSimpleList<unsigned int>* value);
    virtual void ClearValue(void* item);
    virtual void* NewItem() = 0;
    virtual void DeleteItem(void* item) = 0;

    UInt32 m_uiHashSize;                  // 04. Name src: Gamebryo 1.2.2.6
    void* m_ppkHashTable;               // 08. Name src: FNV PDB
    UInt32 m_uiCount;                   // 0C. Name src: Gamebryo 1.2.2.6
};

// Type location src: inferred.
// CLASS NiTPointerMap. Name src: EXE
template <>
class NiTPointerMap<unsigned int, BSSimpleList<unsigned int > * > : public NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, BSSimpleList<unsigned int > * >
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline NiTPointerMap(UInt32 hashSize = 37) : NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, BSSimpleList<unsigned int > * >(hashSize) {}
    virtual ~NiTPointerMap();
    virtual void* NewItem();
    virtual void DeleteItem(void* item);
};

#include "TESShared/Settings/Setting.h"
#include "Types.h"


#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include <string.h>
#include "Types.h"

// Type location src: inferred.
// CLASS NiTMapBase. Name src: EXE
template <>
class NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, void * >
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline NiTMapBase(UInt32 hashSize = 37) : m_uiHashSize(hashSize), m_uiCount(0)
    {
        m_ppkHashTable = new void*[m_uiHashSize];
        memset(m_ppkHashTable, 0, m_uiHashSize * sizeof(void*));
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x007C2A40 XB1.2.1 ? PC1.2 F0x008C00F0 PC1.1 F0x006E0F10 PC1.0 F0x00860EE0 XB1.0 ?.
    void* GetFirstPos() const
    {
        for (UInt32 i = 0; i < m_uiHashSize; ++i)
            if (((void**)m_ppkHashTable)[i])
                return ((void**)m_ppkHashTable)[i];
        return 0;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00452600 XB1.2.1 ? PC1.2 F0x004E9F20 PC1.1 F0x0072F690 PC1.0 F0x006E0FB0 XB1.0 ?.
    void GetNext(void*& pos, UInt32& key, void*& value)
    {
        NiTMapItem<UInt32, void*>* item = static_cast<NiTMapItem<UInt32, void*>*>(pos);
        key = item->m_key;
        value = item->m_val;
        if (item->m_pkNext)
        {
            pos = item->m_pkNext;
            return;
        }
        UInt32 bucket = KeyToHashIndex(item->m_key) + 1;
        while (bucket < m_uiHashSize)
        {
            NiTMapItem<UInt32, void*>* next = ((NiTMapItem<UInt32, void*>**)m_ppkHashTable)[bucket];
            if (next)
            {
                pos = next;
                return;
            }
            ++bucket;
        }
        pos = 0;
    }
    void RemoveAll();
    // Out-of-line lookup and insert. Names unknown.
    bool GetAt(UInt32 key, void*& value);
    void SetAt(UInt32 key, void* value);
    bool RemoveAt(UInt32 key);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiTMapBase()
    {
        RemoveAll();
        operator delete(m_ppkHashTable);
    }
    virtual UInt32 KeyToHashIndex(UInt32 key) const;
    virtual bool IsKeysEqual(UInt32 key1, UInt32 key2) const;
    virtual void SetValue(void* item, UInt32 key, void* value);
    virtual void ClearValue(void* item);
    virtual void* NewItem() = 0;
    virtual void DeleteItem(void* item) = 0;

    UInt32 m_uiHashSize;                // 04. Name src: Gamebryo 1.2.2.6
    void* m_ppkHashTable;               // 08. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiCount;                   // 0C. Name src: Gamebryo 1.2.2.6
};

// Type location src: inferred.
// CLASS NiTPointerMap. Name src: EXE
template <>
class NiTPointerMap<unsigned int, void * > : public NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, void * >
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline NiTPointerMap(UInt32 hashSize = 37) : NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, void * >(hashSize) {}
    virtual ~NiTPointerMap();
    virtual void* NewItem();
    virtual void DeleteItem(void* item);
};

// Type location src: FNV PDB.
// CLASS NumericIDBufferMap. Name src: EXE
class NumericIDBufferMap : public NiTPointerMap<unsigned int, void * >
{
public:
    // FUNCTION PC1.2.1 0x0045ABE0 XB1.2.1 0x82173988 PC1.2 0x0045ABF0 PC1.1 0x00459AB0 PC1.0 0x00459A80 XB1.0 ?.
    NumericIDBufferMap();
    // .
    // FUNCTION PC1.2.1 0x0045AC30 XB1.2.1 0x82173A68 PC1.2 0x0045AC40 PC1.1 0x004572E0 PC1.0 0x004573A0 XB1.0 ?.
    virtual ~NumericIDBufferMap();
};

// Type location src: FNV PDB.
// CLASS SaveGameFile. Name src: EXE
class SaveGameFile : public BSFile
{
    friend class TESSaveLoadGame;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFileTime(_FILETIME a) { FileTime = a; }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SaveGameFile(const char* apPath, NiFile::OpenMode aeMode, UInt32 auiBufferSize) : BSFile(apPath, aeMode, auiBufferSize, false)
    {
        bHasFileTime = false;
    }
    // FUNCTION PC1.2.1 F0x00430670 XB1.2.1 ? PC1.2 F0x004303D0 PC1.1 F0x0042EC60 PC1.0 F0x0042ED30 XB1.0 ?.
    virtual ~SaveGameFile();

private:
    bool bHasFileTime;          // 154 Name src: inferred. Name src: OR PDB
public:
    UInt8 pad155[3];                // 155. Name src: inferred
private:
    _FILETIME FileTime;               // 158. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetHasFileTime() { return bHasFileTime; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    _FILETIME GetFileTime() { return FileTime; }
};

class TESForm;
class TESGlobal;

class Actor;
class TESPackage;
class TESObjectCELL;
class TESWorldSpace;
class NiTexture;
class NiPoint3;

// Writes the save size of a form to the log when g_unk00B05BAC is set. Uses
// SendProgramFlowMessage and LookupFormByID, so the caller includes Warning.h and TESForm.h.
#define LOG_SAVE_SIZE(size, line, file) \
    if (bDebugSaveBuffer.uValue.b) \
    { \
        SaveFormHeader* pheader = pSaveLoadGame->GetCurrentlySavingFormHeader(); \
        if (pheader) \
        { \
            TESForm* pform = TESForm::GetFormByNumericID(pheader->iFormID); \
            SendProgramFlowMessage("GetSaveSize(): %-5i for form %08X %s with flags %08X ending at line %i in file %s", \
                         size, pheader->iFormID, pform->GetFormEditorID(), pheader->iFlags, line, file); \
        } \
        else \
            SendProgramFlowMessage("GetSaveSize(): %-5i ending at line %i in file %s", size, line, file); \
    }

// Writes the size written by SaveGame to the log when g_unk00B05BAC is set.
#define LOG_SAVE_GAME(start, line, file) \
    if (bDebugSaveBuffer.uValue.b) \
    { \
        SaveFormHeader* pheader = pSaveLoadGame->GetCurrentlySavingFormHeader(); \
        UInt8* end = ((UInt8*)pSaveLoadGame->GetBufferPointer()); \
        if (pheader) \
        { \
            TESForm* pform = TESForm::GetFormByNumericID(pheader->iFormID); \
            SendProgramFlowMessage("SaveGame(): %-5i for form %08X %s with flags %08X ending at line %i in file %s", \
                         end - start, pheader->iFormID, pform->GetFormEditorID(), pheader->iFlags, line, file); \
        } \
        else \
            SendProgramFlowMessage("SaveGame(): %-5i ending at line %i in file %s", end - start, line, file); \
    }

// Starts a save game block: in block saves, a 'BLOK' marker and a length word
// that SAVE_BLOCK_END fills in.
#define SAVE_BLOCK_BEGIN() \
    UInt16 iblockSize = 0; \
    UInt8* saveStart = ((UInt8*)pSaveLoadGame->GetBufferPointer()); \
    UInt8* blockStart = 0; \
    if (pSaveLoadGame->UseSaveGameBlocks()) \
    { \
        UInt32 iblockHeader = 'KOLB'; \
        pSaveLoadGame->SaveGameData(&iblockHeader, 4); \
        blockStart = ((UInt8*)pSaveLoadGame->GetBufferPointer()); \
        pSaveLoadGame->SaveGameData(&iblockSize, 2); \
    }

#define SAVE_BLOCK_BEGIN_LOG() \
    UInt16 iblockSize = 0; \
    UInt8* blockStart = 0; \
    UInt8* saveStart = ((UInt8*)pSaveLoadGame->GetBufferPointer()); \
    if (bDebugSaveBuffer.uValue.b) \
        saveStart = ((UInt8*)pSaveLoadGame->GetBufferPointer()); \
    if (pSaveLoadGame->UseSaveGameBlocks()) \
    { \
        UInt32 iblockHeader = 'KOLB'; \
        pSaveLoadGame->SaveGameData(&iblockHeader, 4); \
        blockStart = ((UInt8*)pSaveLoadGame->GetBufferPointer()); \
        pSaveLoadGame->SaveGameData(&iblockSize, 2); \
    }

#ifdef XENON
// Xbox: the length word is written byte-reversed and the oversize warning is gone.
#define SAVE_BLOCK_END(line, file) \
    LOG_SAVE_GAME(saveStart, line, file) \
    if (pSaveLoadGame->UseSaveGameBlocks()) \
    { \
        UInt8* blockEnd = ((UInt8*)pSaveLoadGame->GetBufferPointer()); \
        *(UInt16*)blockStart = SwapSaveUInt16((UInt16)(blockEnd - blockStart)); \
    }
#else
#define SAVE_BLOCK_END(line, file) \
    LOG_SAVE_GAME(saveStart, line, file) \
    if (pSaveLoadGame->UseSaveGameBlocks()) \
    { \
        UInt8* blockEnd = ((UInt8*)pSaveLoadGame->GetBufferPointer()); \
        if (blockEnd > blockStart + 0xFFFF) \
            Warning("Save Game Block in file %s on line %i is greater than maximum short size", \
                         file, line); \
        *(UInt16*)blockStart = blockEnd - blockStart; \
    }
#endif

// Changed pform being saved or loaded.
// Starts a load game block: in block saves, checks the 'BLOK' marker and reads
// the length word that LOAD_BLOCK_END checks the bytes read against.
#define LOAD_BLOCK_BEGIN(line, file) \
    UInt16 iblockSize = 0; \
    uintptr_t istartBufferPosition = 0; \
    if (pSaveLoadGame->UseSaveGameBlocks()) \
    { \
        UInt32 iblockHeader; \
        pSaveLoadGame->LoadGameData(&iblockHeader, 4); \
        if (iblockHeader != 'KOLB') \
        { \
            LoadFormHeader* pheader = pSaveLoadGame->GetCurrentlyLoadingFormHeader(); \
            if (pheader) \
            { \
                TESForm* pform = TESForm::GetFormByNumericID(pheader->iFormID); \
                Warning("LoadGame Buffer error: Block Header is incorrect in file %s on line %i.  Currently loading form is %08X %s with version %i and flags %08X", \
                             file, line, pheader->iFormID, pform->GetFormEditorID(), \
                             pheader->cVersion, pheader->iFlags); \
            } \
            else \
                Warning("LoadGame Buffer error: Block Header is incorrect in file %s on line %i.  Current version is %i", \
                             file, line, pSaveLoadGame->GetCurrentVersion()); \
        } \
        istartBufferPosition = (uintptr_t)((UInt8*)pSaveLoadGame->GetBufferPointer()); \
        pSaveLoadGame->LoadGameData(&iblockSize, 2); \
    }

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// 1.0/1.1 builds of these call sites share the marker's stack slot with later locals
// under both compilers, so the marker was still block-scoped there.
#define LOAD_BLOCK_BEGIN_OUTER(line, file) LOAD_BLOCK_BEGIN(line, file)
#else
// Same as LOAD_BLOCK_BEGIN with the marker at function scope, which gives it
// its own stack slot.
#define LOAD_BLOCK_BEGIN_OUTER(line, file) \
    UInt16 iblockSize = 0; \
    uintptr_t istartBufferPosition = 0; \
    UInt32 iblockHeader; \
    if (pSaveLoadGame->UseSaveGameBlocks()) \
    { \
        pSaveLoadGame->LoadGameData(&iblockHeader, 4); \
        if (iblockHeader != 'KOLB') \
        { \
            LoadFormHeader* pheader = pSaveLoadGame->GetCurrentlyLoadingFormHeader(); \
            if (pheader) \
            { \
                TESForm* pform = TESForm::GetFormByNumericID(pheader->iFormID); \
                Warning("LoadGame Buffer error: Block Header is incorrect in file %s on line %i.  Currently loading form is %08X %s with version %i and flags %08X", \
                             file, line, pheader->iFormID, pform->GetFormEditorID(), \
                             pheader->cVersion, pheader->iFlags); \
            } \
            else \
                Warning("LoadGame Buffer error: Block Header is incorrect in file %s on line %i.  Current version is %i", \
                             file, line, pSaveLoadGame->GetCurrentVersion()); \
        } \
        istartBufferPosition = (uintptr_t)((UInt8*)pSaveLoadGame->GetBufferPointer()); \
        pSaveLoadGame->LoadGameData(&iblockSize, 2); \
    }
#endif

// Ends a load game block, reporting a buffer overrun or underrun.
#define LOAD_BLOCK_END(line, file) \
    if (pSaveLoadGame->UseSaveGameBlocks()) \
    { \
        LoadFormHeader* pheader = pSaveLoadGame->GetCurrentlyLoadingFormHeader(); \
        uintptr_t icurrentBufferPosition = (uintptr_t)((UInt8*)pSaveLoadGame->GetBufferPointer()); \
        if (pheader) \
        { \
            TESForm* pform = TESForm::GetFormByNumericID(pheader->iFormID); \
            if (icurrentBufferPosition > iblockSize + istartBufferPosition) \
            { \
                Warning("LoadGame Buffer overrun of %i bytes in file %s on line %i.  Currently loading form is %08X %s with version %i and flags %08X", \
                             (int)(icurrentBufferPosition - iblockSize - istartBufferPosition), file, line, pheader->iFormID, \
                             pform->GetFormEditorID(), pheader->cVersion, pheader->iFlags); \
                return; \
            } \
            if (icurrentBufferPosition < iblockSize + istartBufferPosition) \
            { \
                Warning("LoadGame Buffer underrun of %i bytes in file %s on line %i.  Currently loading form is %08X %s with version %i and flags %08X", \
                             (int)(iblockSize - icurrentBufferPosition + istartBufferPosition), file, line, pheader->iFormID, \
                             pform->GetFormEditorID(), pheader->cVersion, pheader->iFlags); \
                return; \
            } \
        } \
        else \
        { \
            if (icurrentBufferPosition > iblockSize + istartBufferPosition) \
            { \
                Warning("LoadGame Buffer overrun of %i bytes in file %s on line %i.  Current version is %i", \
                             (int)(icurrentBufferPosition - iblockSize - istartBufferPosition), file, line, pSaveLoadGame->GetCurrentVersion()); \
                return; \
            } \
            if (icurrentBufferPosition < iblockSize + istartBufferPosition) \
            { \
                Warning("LoadGame Buffer underrun of %i bytes in file %s on line %i.  Current version is %i", \
                             (int)(iblockSize - icurrentBufferPosition + istartBufferPosition), file, line, pSaveLoadGame->GetCurrentVersion()); \
                return; \
            } \
        } \
    }

// Same as LOAD_BLOCK_END but falls through after reporting.
#define LOAD_BLOCK_END_NORETURN(line, file) \
    if (pSaveLoadGame->UseSaveGameBlocks()) \
    { \
        LoadFormHeader* pheader = pSaveLoadGame->GetCurrentlyLoadingFormHeader(); \
        uintptr_t icurrentBufferPosition = (uintptr_t)((UInt8*)pSaveLoadGame->GetBufferPointer()); \
        if (pheader) \
        { \
            TESForm* pform = TESForm::GetFormByNumericID(pheader->iFormID); \
            if (icurrentBufferPosition > iblockSize + istartBufferPosition) \
            { \
                Warning("LoadGame Buffer overrun of %i bytes in file %s on line %i.  Currently loading form is %08X %s with version %i and flags %08X", \
                             (int)(icurrentBufferPosition - iblockSize - istartBufferPosition), file, line, pheader->iFormID, \
                             pform->GetFormEditorID(), pheader->cVersion, pheader->iFlags); \
            } \
            else if (icurrentBufferPosition < iblockSize + istartBufferPosition) \
            { \
                Warning("LoadGame Buffer underrun of %i bytes in file %s on line %i.  Currently loading form is %08X %s with version %i and flags %08X", \
                             (int)(iblockSize - icurrentBufferPosition + istartBufferPosition), file, line, pheader->iFormID, \
                             pform->GetFormEditorID(), pheader->cVersion, pheader->iFlags); \
            } \
        } \
        else \
        { \
            if (icurrentBufferPosition > iblockSize + istartBufferPosition) \
            { \
                Warning("LoadGame Buffer overrun of %i bytes in file %s on line %i.  Current version is %i", \
                             (int)(icurrentBufferPosition - iblockSize - istartBufferPosition), file, line, pSaveLoadGame->GetCurrentVersion()); \
            } \
            else if (icurrentBufferPosition < iblockSize + istartBufferPosition) \
            { \
                Warning("LoadGame Buffer underrun of %i bytes in file %s on line %i.  Current version is %i", \
                             (int)(iblockSize - icurrentBufferPosition + istartBufferPosition), file, line, pSaveLoadGame->GetCurrentVersion()); \
            } \
        } \
    }

// Type location src: FNV PDB.
// CLASS BufferHeader. Name src: OR PDB
struct BufferHeader
{
    UInt16 iSize;           // 00. Name src: OR PDB
    UInt8 cFormType;        // 02. Name src: OR PDB
    UInt8 cVersion;         // 03. Name src: OR PDB
};

#pragma pack(push, 1)
// Header of a changed form written to the save.
// Type location src: FNV PDB.
// CLASS SaveFormHeader. Name src: OR PDB
struct SaveFormHeader
{
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SaveFormHeader() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SaveFormHeader(BufferHeader& arHeader, UInt32 aiFormID, UInt32 aiFlags) : iFormID(aiFormID), cFormType(arHeader.cFormType), iFlags(aiFlags), cVersion(arHeader.cVersion) {}
    UInt32 iFormID;                 // 00. Name src: OR PDB
    UInt8 cFormType;                // 04. Name src: OR PDB
    UInt32 iFlags;                  // 05. Name src: OR PDB
    UInt8 cVersion;                 // 09. Name src: OR PDB

#ifdef XENON
    // Xbox: byte-swaps the form ID and flags between the save format and the Xenon's layout.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Endian()
    {
        NiEndian::Swap32((char*)&iFormID, 1);
        NiEndian::Swap32((char*)&iFlags, 1);
    }
#endif
};

// Header of a changed form read from the save, with its data size.
// Type location src: FNV PDB.
// CLASS LoadFormHeader. Name src: OR PDB
struct LoadFormHeader
{
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    LoadFormHeader() {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    LoadFormHeader(BufferHeader& arHeader, UInt32 aiFormID, UInt32 aiFlags) : iFormID(aiFormID), cFormType(arHeader.cFormType), iFlags(aiFlags), cVersion(arHeader.cVersion), iSize(arHeader.iSize) {}
    UInt32 iFormID;                 // 00. Name src: OR PDB
    UInt8 cFormType;                // 04. Name src: OR PDB
    UInt32 iFlags;                  // 05. Name src: OR PDB
    UInt8 cVersion;                 // 09. Name src: OR PDB
    UInt16 iSize;                   // 0A. Name src: OR PDB

#ifdef XENON
    // Xbox: byte-swaps the form ID, flags and size between the save format and the Xenon's layout.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void Endian()
    {
        NiEndian::Swap32((char*)&iFormID, 1);
        NiEndian::Swap32((char*)&iFlags, 1);
        NiEndian::Swap16((char*)&iSize, 1);
    }
#endif
};
#pragma pack(pop)

// Form loaded from the save, queued for the post-load pass.
// Type location src: FNV PDB.
// CLASS FormAndFlags. Name src: OR PDB
struct FormAndFlags
{
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    FormAndFlags(TESForm* apForm, UInt32 auiFlags, UInt32 auiCurrentFlags, UInt8 acVersion) : pForm(apForm), iFlags(auiFlags), iOldFlags(auiCurrentFlags), cVersion(acVersion) {}

    TESForm* pForm;                  // 00. Name src: OR PDB
    UInt32 iFlags;                   // 04 change flags read from the save. Name src: OR PDB
    UInt32 iOldFlags;                   // 08. Name src: OR PDB
    UInt8 cVersion;                  // 0C. Name src: OR PDB
};

// Saved data of one changed form.
// Type location src: FNV PDB.
// CLASS ChangeData. Name src: OR PDB
class ChangeData
{
    friend class ChangesMap;
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ChangeData() : iFlags(0), pBuffer(0) {}
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~ChangeData() { if (this->pBuffer) g_formHeap.FreeIfNotNull(this->pBuffer); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFlags() { return this->iFlags; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFlags(UInt32 auiFlags) { iFlags = auiFlags; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AddChange(UInt32 auiFlags);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveChange(UInt32 auiFlags);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void* GetBuffer() { return pBuffer; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBuffer(void* apBuffer) { pBuffer = apBuffer; }

private:
    UInt32 iFlags;                   // 00. Name src: OR PDB
    void* pBuffer;                    // 04. Name src: OR PDB
};

template <class T> class NiTLargeArray;

// Enables save size logging.
// GLOBAL PC1.2.1 0x00B05BAC XB1.2.1 ? PC1.2 0x00B05BAC PC1.1 0x00AED938 PC1.0 0x00AD7838 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bDebugSaveBuffer;

// Tracks changed forms and serializes save games. Method names are unknown.
// Changed form tracker of the save game.
// Type location src: OR PDB.
// CLASS ChangesMap. Name src: EXE
class ChangesMap : public NiTPointerMap<unsigned int, ChangeData*>
{
public:
    // Clears changed flags of a form.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00452D60 XB1.2.1 0x82173170 PC1.2 0x00452D50 PC1.1 0x00452F70 PC1.0 0x00453060 XB1.0 ?.
    bool RemoveChange(TESForm* apForm, UInt32 mask);
    // Sets changed flags of a form.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00452C20 XB1.2.1 0x82173010 PC1.2 0x00452C10 PC1.1 0x00452E20 PC1.0 0x00452F10 XB1.0 ?.
    ChangeData* AddChange(TESForm* apForm, UInt32 mask);
    // Drops the saved changes of a form.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00452DF0 XB1.2.1 0x82173210 PC1.2 0x00452DE0 PC1.1 0x00453010 PC1.0 0x00453100 XB1.0 ?.
    bool RemoveChanges(UInt32 aiFormID, bool abForceRemove);
    // FUNCTION PC1.2.1 0x0045A860 XB1.2.1 0x82172E40 PC1.2 0x0045A870 PC1.1 0x00459960 PC1.0 0x00459930 XB1.0 ?.
    ChangesMap();
    // Changes of a form ID, or null.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00452D10 XB1.2.1 ? PC1.2 0x00452D00 PC1.1 0x00452F20 PC1.0 0x00453010 XB1.0 ?.
    ChangeData* GetChanges(UInt32 formID);
    // Changes of a form, or null.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00452D30 XB1.2.1 ? PC1.2 0x00452D20 PC1.1 0x00452F40 PC1.0 0x00453030 XB1.0 ?.
    ChangeData* GetChanges(TESForm* form);
    // Records the change flags of a loaded form.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00452C90 XB1.2.1 0x821730C0 PC1.2 0x00452C80 PC1.1 0x00452EA0 PC1.0 0x00452F90 XB1.0 ?.
    ChangeData* SetChanges(UInt32 aiFormID, UInt32 aiFlags);
    // Keeps the saved changes of a form that is not loaded.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00452CF0 XB1.2.1 ? PC1.2 0x00452CE0 PC1.1 0x00452F00 PC1.0 0x00452FF0 XB1.0 ?.
    ChangeData* SetChangeBuffer(UInt32 aiFormID, UInt32 aiFlags, void* apBuffer);

    // FUNCTION PC1.2.1 0x0045F030 XB1.2.1 ? PC1.2 0x0045F070 PC1.1 0x00457050 PC1.0 0x00457110 XB1.0 ?.
    virtual ~ChangesMap();
    // Frees every change record, then empties the map.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0045A8B0 XB1.2.1 0x82172F30 PC1.2 0x0045A8C0 PC1.1 0x00452D90 PC1.0 0x00452E80 XB1.0 ?.
    virtual void RemoveAllChanges();
};

class TESObjectREFR;

class DialoguePackage;

class SaveStats;
class BSFile;

// Vampirism magnitude kept across a revert.
// Type location src: FNV PDB.
// CLASS RevertStateInfo. Name src: OR PDB
class RevertStateInfo
{
public:
    // Name src: OR PDB
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    RevertStateInfo() : fVampirismEffect(0.0f) {}

    float fVampirismEffect;               // 00. Name src: OR PDB
};

// CLASS TESSaveLoadGame. Name src: EXE
class SaveGameFile;
// Player summary written to a save header.
// Type location src: inferred.
// CLASS SavedPlayerData. Name src: OR PDB
struct SavedPlayerData
{
    char pPlayerName[260];          // 00. Name src: OR PDB
    UInt16 iLevel;                  // 104. Name src: OR PDB
    float fGameDate;                // 108. Name src: OR PDB
    UInt32 iTotalPlayingTime;       // 10C. Name src: OR PDB
};

class AnimIdle;
class Animation;
// Type location src: OR PDB.
class TESSaveLoadGame
{
    friend class XNotifyListener;
    friend int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd);
    friend class ActiveEffect;
    friend class Actor;
    friend class ExtraDataList;
    friend class HighProcess;
    friend class PlayerCharacter;
    friend class TES;
    friend class TESObjectCELL;
    friend class TESObjectREFR;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0045CC60 XB1.2.1 ? PC1.2 0x0045CC70 PC1.1 0x004587E0 PC1.0 0x004587B0 XB1.0 ?.
    static void DisplayDebugText(TESObjectREFR* apRef, SInt32 aiLineHeight, SInt32* apY, SInt32* apX);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetUseNumericIDArray(bool a);
    // GLOBAL PC1.2.1 0x00B33B80 XB1.2.1 ? PC1.2 0x00B33B80 PC1.1 0x00AED980 PC1.0 0x00AD7880 XB1.0 ?. Name src: OR PDB
    static BSCriticalSection SaveGameCriticalSection;
private:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00459450 XB1.2.1 0x82186268 PC1.2 0x00459440 PC1.1 0x00451E70 PC1.0 0x00451FC0 XB1.0 ?.
    static int SaveGameCompare(SaveGameFile* apA, SaveGameFile* apB);
public:
    // FUNCTION PC1.2.1 0x0045B300 XB1.2.1 0x82174790 PC1.2 0x0045B310 PC1.1 0x00459BC0 PC1.0 0x00459B90 XB1.0 ?.
    TESSaveLoadGame();
    // Locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x00453250 XB1.2.1 0x82174B00 PC1.2 0x00453240 PC1.1 0x00453980 PC1.0 0x00453A70 XB1.0 ?.
    ~TESSaveLoadGame();
private:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004599B0 XB1.2.1 0x82188B30 PC1.2 0x004599A0 PC1.1 0x00452240 PC1.0 0x00452390 XB1.0 ?.
    void CleanupCurrentGameState();
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00466BE0 XB1.2.1 0x821895C8 PC1.2 0x00466A80 PC1.1 0x00460950 PC1.0 0x004608F0 XB1.0 ?.
    void TestAllCells(UInt32 aiControl);
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum SAVELOAD_STATES
    {
        SAVELOAD_STATE_LOADING = 1,
        SAVELOAD_STATE_INITING = 2,
        SAVELOAD_STATE_CONSTRUCTINGOBJECT = 4,
        SAVELOAD_STATE_INITOBJECT = 8,
        SAVELOAD_STATE_POSITIONING = 16,
        SAVELOAD_STATE_TEMPORARILYMOVINGREF = 32,
        SAVELOAD_REVERTING_CURRENT_CHANGES = 64,
        SAVELOAD_STATE_LOADING_TEMP_REFS = 128,
        SAVELOAD_STATE_DEFER_INIT_FORMS = 256,
        SAVELOAD_STATE_SIMULATION_MODE = 512,
        SAVELOAD_STATE_SKY_LOADING = 1024,
        SAVELOAD_STATE_SAVEGAME_LOADING = 2048,
        SAVELOAD_STATE_RECONSTRUCTING_OBJECTS = 4096,
        SAVELOAD_STATE_FADING_IN_FROM_SAVEGAME = 8192,
        SAVELOAD_STATE_LOADING_GLOBAL_DATA = 16384,
        SAVELOAD_STATE_AUTOSAVE_WHEN_FADED_IN = 32768,
        SAVELOAD_STATE_BUSY = 65536,
        SAVELOAD_STATE_LOADING_CREATED_BASE_OBJECT = 131072,
        SAVELOAD_STATE_LOADING_IN_BACKGROUND = 262144,
        SAVELOAD_STATE_POSITIONING_PLAYERCHARACTER = 524288,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum ACTION_TYPE
    {
        ACTION_SAVE = 0,
        ACTION_LOAD = 1,
        ACTION_READ = 2,
        ACTION_DELETE = 3,
        ACTION_TOTAL = 4,
    };
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00459400 XB1.2.1 0x82186180 PC1.2 0x004593F0 PC1.1 0x00455320 PC1.0 0x00455400 XB1.0 ?.
    void DeleteSaveGameList();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x0045E6A0 XB1.2.1 ? PC1.2 0x0045E6B0 PC1.1 0x004562F0 PC1.0 0x004563D0 XB1.0 ?.
    bool ConvertPCSaveGames();
#ifdef XENON
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82189DE8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    UInt32 GetXenonSaveFileSize();
    // Scans the selected storage device for saves.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82189AF8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    bool MigrateLocalSaves();
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0045D450 XB1.2.1 0x82189DE8 PC1.2 0x0045D460 PC1.1 0x00458EF0 PC1.0 0x00458EC0 XB1.0 ?.
    void BuildSaveGameList();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00459570 XB1.2.1 ? PC1.2 0x00459560 PC1.1 0x00451FB0 PC1.0 0x00452100 XB1.0 ?.
    bool RetrieveSaveGameData(BSFile* apFile, UInt32* apSaveGameNumber, char* apLevel, char* apTotalPlayingTime);
    // Whether a saved position is invalid.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00452430 XB1.2.1 0x8218A078 PC1.2 0x004525F0 PC1.1 0x00452650 PC1.0 0x004527A0 XB1.0 ?.
    bool IsInvalidPoint(NiPoint3* apPoint);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0045E990 XB1.2.1 0x8218A0F8 PC1.2 0x0045E9A0 PC1.1 0x004566A0 PC1.0 0x00456780 XB1.0 ?.
    void SafetyCheckReferencePositionAndAngle(TESObjectREFR* apRef);
#ifdef XENON
    // Xbox: reads the header through the content package; also returns the save time, and the display name
    // last (the callers clear it first).
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82186E18 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void GetSaveGameDisplayData(BSFile* apFile, UInt32* apSaveGameNumber, char* apLevel, char* apTotalPlayingTime,
        _FILETIME* apSaveTime, char* apFileName);
    // Mounts a content package as the "Saves" drive (the caller closes it).
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8218D0E8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static bool CreateSaveContent(UInt32 auiFlags, _XCONTENT_DATA* apContent);
    // Enumerates the content packages of the active player into g_kContentCreateError.pContentList: 0 saves, 1 the
    // "Settings" package, 4 downloaded content. Name unknown.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8218D298 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void Unk_8218D298(UInt32 auiMode, UInt32 auiUnused);
    // Number of packages in the last content enumeration.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8218D618 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static SInt32 GetContentCount();
    // Fills a saved-game content descriptor (display name, file name, device) and mounts it.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8218D1B0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static bool CreateSaveContentNamed(UInt32 auiFlags, const char* apDisplayName, const char* apFileName,
        _XCONTENT_DATA* apContent, UInt32 auiDeviceID);
    // Builds the display and file names of a new save.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82186C08 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void BuildSaveContentNames(char* apDisplayName, char* apFileName, const char* apName);
    // Number the next save gets, computed on first use.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    UInt32 GetSaveNumber()
    {
        if (!m_iNextSaveNumber)
            GetNextSaveNumber();
        return m_iNextSaveNumber;
    }
    // Closes a save file and its content package; deleting a save also deletes the package.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82177C80 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void CleanupLoadSave(BSFile* apFile, ACTION_TYPE aeAction);
#else
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00464060 XB1.2.1 - PC1.2 0x00464090 PC1.1 0x0045E6A0 PC1.0 0x0045E640 XB1.0 -.
    void GetSaveGameDisplayData(BSFile* apFile, UInt32* apSaveGameNumber, char* apFileName, char* apLevel,
        char* apTotalPlayingTime);
#endif
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00464320 XB1.2.1 0x821899F8 PC1.2 0x00464350 PC1.1 0x0045E940 PC1.0 0x0045E8E0 XB1.0 ?.
    UInt32 GetNextSaveNumber();
public:
    // Loads the saved animation state of a reference.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004590E0 XB1.2.1 ? PC1.2 0x004590D0 PC1.1 0x00454E90 PC1.0 0x00454F70 XB1.0 ?.
    void QueueCharControllerLoad(class TESObjectREFR* apRef, UInt16 aiSize);
    // Registers a form created in game.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00459800 XB1.2.1 0x82187D90 PC1.2 0x004597F0 PC1.1 0x004559B0 PC1.0 0x00455A90 XB1.0 ?.
    void AddCreatedBaseObject(TESForm* apForm);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004533F0 XB1.2.1 0x82174DA8 PC1.2 0x004533E0 PC1.1 0x00453BF0 PC1.0 0x00453CE0 XB1.0 ?.
    UInt32 GetChangeFlags(TESForm* apForm, bool abUseEitherMap);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0045A500 XB1.2.1 0x8218BA78 PC1.2 0x0045A4F0 PC1.1 0x00452850 PC1.0 0x004529A0 XB1.0 ?.
    bool GetLoading();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00452310 XB1.2.1 ? PC1.2 0x004524D0 PC1.1 0x00451E50 PC1.0 0x00451FA0 XB1.0 ?.
    void* CreateQueuedBuffer(UInt16 aiSize);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00466B70 XB1.2.1 0x82185DE0 PC1.2 0x00466A10 PC1.1 0x004608E0 PC1.0 0x00460880 XB1.0 ?.
    void Autosave();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00453450 XB1.2.1 ? PC1.2 0x00453440 PC1.1 0x00453C60 PC1.0 0x00453D50 XB1.0 ?.
    bool IsFormIDInChangesMap(UInt32 aiFormID);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045A140 XB1.2.1 ? PC1.2 0x0045A130 PC1.1 0x004524D0 PC1.0 0x00452620 XB1.0 ?.
    void SetCurrentVersion(UInt8 acVersion);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00458ED0 XB1.2.1 0x82184F50 PC1.2 0x00458EC0 PC1.1 0x00454CD0 PC1.0 0x00454DB0 XB1.0 ?.
    void LoadAnimationForReference(TESObjectREFR* apRef, UInt32 aiFormID, void* apBuffer);
private:
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x0045CE00 XB1.2.1 0x82184DB0 PC1.2 0x0045CE10 PC1.1 0x00458990 PC1.0 0x00458960 XB1.0 ?.
    void LoadAnimations();
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x0045CEE0 XB1.2.1 0x82185138 PC1.2 0x0045CEF0 PC1.1 0x00458AB0 PC1.0 0x00458A80 XB1.0 ?.
    void LoadAttachedAnimations();
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x0045D030 XB1.2.1 0x82185638 PC1.2 0x0045D040 PC1.1 0x00458C20 PC1.0 0x00458BF0 XB1.0 ?.
    void LoadHavokData();
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00459080 XB1.2.1 0x821852F0 PC1.2 0x00459070 PC1.1 0x00454E30 PC1.0 0x00454F10 XB1.0 ?.
    void LoadHavokDataForReference(TESObjectREFR* apRef, void* apBuffer);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00459370 XB1.2.1 0x821857F0 PC1.2 0x00459360 PC1.1 0x004550D0 PC1.0 0x004551B0 XB1.0 ?.
    void LoadAttachedAnimationForReference(TESObjectREFR* apRef, void* apBuffer);
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0045A300 XB1.2.1 0x82189FA0 PC1.2 0x0045A2F0 PC1.1 0x00456630 PC1.0 0x00456710 XB1.0 ?.
    void RemoveFormFromInitFormArray(TESForm* apForm);
    // Loads the first person animation data of an actor.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00458E50 XB1.2.1 ? PC1.2 0x00458E40 PC1.1 0x00454C90 PC1.0 0x00454D70 XB1.0 ?.
    void QueueAnimationLoad(TESObjectREFR* apRef, UInt16 aiSize);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045A530 XB1.2.1 0x8218BAD0 PC1.2 0x0045A520 PC1.1 0x00452880 PC1.0 0x004529D0 XB1.0 ?.
    void SetLoading(bool abValue);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045D220 XB1.2.1 0x82185A30 PC1.2 0x0045D230 PC1.1 0x004551D0 PC1.0 0x004552B0 XB1.0 ?.
    void SaveQueuedHavokData(TESObjectREFR* apRef);
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0045D390 XB1.2.1 0x82185C08 PC1.2 0x0045D3A0 PC1.1 0x00458E50 PC1.0 0x00458E20 XB1.0 ?.
    void SaveQueuedAttachedAnimation(TESObjectREFR* apRef);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00452A70 XB1.2.1 ? PC1.2 0x00452A40 PC1.1 0x0044CC10 PC1.0 0x0044CCE0 XB1.0 ?.
    void AllowChanges(bool abAllow);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetAllowChanges() { return (m_iSaveLoadStates >> 1) & 1; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045C7A0 XB1.2.1 0x8217D4F8 PC1.2 0x0045C7B0 PC1.1 0x004582A0 PC1.0 0x00458270 XB1.0 ?.
    void DeleteForm(TESForm* apForm);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004606D0 XB1.2.1 0x8217D478 PC1.2 0x00460710 PC1.1 0x0045A990 PC1.0 0x0045A960 XB1.0 ?.
    void ClearFormID(UInt32 aiFormID);
    // Whether the save being loaded is from a version between 0x1F and 0x59.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0045A170 XB1.2.1 ? PC1.2 0x0045A160 PC1.1 0x00452510 PC1.0 0x00452660 XB1.0 ?.
    bool UseSaveGameBlocks();
protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004522F0 XB1.2.1 ? PC1.2 0x004524B0 PC1.1 0x00451E30 PC1.0 0x00451F80 XB1.0 ?.
    UInt16 GetQueuedBufferSaveSize(void* apBuffer);
public:
    // Save size of a string with its terminator.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00452400 XB1.2.1 ? PC1.2 0x004525C0 PC1.1 0x00452620 PC1.0 0x00452770 XB1.0 ?.
    UInt16 GetFileNameSaveSize(const char* apString);
    // Whether saving is allowed right now.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00452330 XB1.2.1 0x82187CC8 PC1.2 0x004524F0 PC1.1 0x004521D0 PC1.0 0x00452320 XB1.0 ?.
    bool GetSavingAllowed();
    // Remaps a form ID from the save to the current load order.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00452180 XB1.2.1 0x82178400 PC1.2 0x00452340 PC1.1 0x0044CC50 PC1.0 0x0044CDA0 XB1.0 ?.
    UInt32 ConvertNumericID(UInt32 aiFormID);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00459020 XB1.2.1 ? PC1.2 0x00459010 PC1.1 0x00454E10 PC1.0 0x00454EF0 XB1.0 ?.
    void QueueAttachedAnimationLoad(TESObjectREFR* apRef, UInt16 aiSize);
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON) // the Xbox kept the helper
    // Copies a length-prefixed buffer out of the save and queues it in a map.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82184D30 PC1.2 - PC1.1 0x00454C30 PC1.0 0x00454D10 XB1.0 ?.
    void QueueBufferLoad(NumericIDBufferMap* apMap, UInt32 aiFormID, UInt16 aiSize);
#endif
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00459310 XB1.2.1 ? PC1.2 0x00459300 PC1.1 0x004550B0 PC1.0 0x00455190 XB1.0 ?.
    void QueueHavokDataLoad(TESObjectREFR* apRef, UInt16 aiSize);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00452170 XB1.2.1 ? PC1.2 0x00452330 PC1.1 F0x007C60A0 PC1.0 0x0044CD90 XB1.0 ?.
    void AdvanceBuffer(UInt32 aiSize);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004593D0 XB1.2.1 ? PC1.2 0x004593C0 PC1.1 0x00455130 PC1.0 0x00455210 XB1.0 ?.
    void QueueFormForFinalization(TESForm* apForm);
    // Loads the saved changes of a form. Returns whether the form had any.
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004637C0 XB1.2.1 0x8217AF48 PC1.2 0x004637F0 PC1.1 0x0045A3C0 PC1.0 0x0045A390 XB1.0 ?.
    bool LoadForm(TESForm* apForm);
private:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00453530 XB1.2.1 0x8217C0C0 PC1.2 0x00453520 PC1.1 0x0044CD50 PC1.0 0x0044CEA0 XB1.0 ?.
    UInt32 CheckFlags(TESForm* apForm, UInt32 aiFlags);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00460BC0 XB1.2.1 0x8217DF50 PC1.2 0x00460C00 PC1.1 0x00458370 PC1.0 0x00458340 XB1.0 ?.
    void LoadInitialData(TESForm* apForm, UInt32 aiFlags);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00452230 XB1.2.1 ? PC1.2 0x004523F0 PC1.1 0x0044CD30 PC1.0 0x0044CE80 XB1.0 ?.
    void DestroyBuffer(void* apBuffer);
public:
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00463A90 XB1.2.1 0x8217BD10 PC1.2 0x00463AC0 PC1.1 0x0045D8B0 PC1.0 0x0045D850 XB1.0 ?.
    bool UnloadForm(TESForm* apForm);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00464910 XB1.2.1 0x8217C688 PC1.2 0x00464940 PC1.1 0x0045E500 PC1.0 0x0045E4A0 XB1.0 ?.
    bool LoadCell(TESObjectCELL* apCell);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00446CB0 XB1.2.1 ? PC1.2 F0x00683580 PC1.1 F0x00423510 PC1.0 F0x00452C20 XB1.0 ?.
    void InitForms(NiTLargeArray<FormAndFlags*>* apInitArray, FormAndFlags* apPlayerFlags, bool abForceLoadModels);
private:
    // Rebuilds the plugin forms after a load and runs the deferred InitItem calls.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0045EC50 XB1.2.1 0x8218B370 PC1.2 0x0045EC60 PC1.1 0x00456940 PC1.0 0x00456A20 XB1.0 ?.
    void ReconstructAllObjects();
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00461030 XB1.2.1 0x82185950 PC1.2 0x00461070 PC1.1 0x00458DA0 PC1.0 0x00458D70 XB1.0 ?.
    void LoadQueuedData(bool abUpdateWorld);

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045B670 XB1.2.1 ? PC1.2 0x0045B680 PC1.1 0x00453AD0 PC1.0 0x00453BC0 XB1.0 ?.
    void AddChange(TESForm* apForm, UInt32 aiChange);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004533D0 XB1.2.1 ? PC1.2 0x004533C0 PC1.1 0x00453BD0 PC1.0 0x00453CC0 XB1.0 ?.
    void RemoveChange(TESForm* apForm, UInt32 aiChange);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045B700 XB1.2.1 ? PC1.2 0x0045B710 PC1.1 0x00453B50 PC1.0 0x00453C40 XB1.0 ?.
    void ForceChange(TESForm* apForm, UInt32 aiChange);
private:
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045B780 XB1.2.1 ? PC1.2 0x0045B790 PC1.1 0x00457480 PC1.0 0x00457540 XB1.0 ?.
    void RemoveChanges(TESForm* apForm, bool abForceRemove);
private:
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00453940 XB1.2.1 ? PC1.2 0x00453930 PC1.1 0x004547A0 PC1.0 0x00454890 XB1.0 ?.
    void RemoveFormFromDeferredDeletionList(TESForm* apForm);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045B9A0 XB1.2.1 0x82177E30 PC1.2 0x0045B9B0 PC1.1 0x00453F00 PC1.0 0x00453FF0 XB1.0 ?.
    void SaveGameData(void* apData, UInt32 aiSize);
#ifdef XENON
    // Xbox: writes the data, then byte-swaps it in the save buffer element by element (2, 4 or 8 byte elements).
    // Name src: EXE.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82178080 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void SaveGameData(void* apData, UInt32 aiSize, UInt32 aiElementSize);
    // Xbox: a change header is stored with its size swapped, which is swapped back after.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void SaveGameData(BufferHeader* apHeader, UInt32 aiSize)
    {
        NiEndian::Swap16((char*)&apHeader->iSize, 1);
        SaveGameData((void*)apHeader, aiSize);
        NiEndian::Swap16((char*)&apHeader->iSize, 1);
    }
    // Xbox: typed calls pass the element size, so scalars are stored little-endian.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    template <class T> void SaveGameData(T* apData, UInt32 aiSize)
    {
        if (sizeof(T) == 2 || sizeof(T) == 4 || sizeof(T) == 8)
            SaveGameData((void*)apData, aiSize, sizeof(T));
        else
            SaveGameData((void*)apData, aiSize);
    }
#endif
    // Writes a string with a byte length prefix.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0045E940 XB1.2.1 0x82189E58 PC1.2 0x0045E950 PC1.1 0x00456560 PC1.0 0x00456640 XB1.0 ?.
    void SaveFileName(const char* apString);
    // Returns the iref of a form ID, adding it if needed.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0045E0D0 XB1.2.1 0x82188608 PC1.2 0x0045E0E0 PC1.1 0x00459310 PC1.0 0x004592E0 XB1.0 ?.
    UInt32 AddNumericIDToArray(UInt32 aiFormID);
    // Returns the 16-bit index of a value in the table at 78, adding it if needed.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0045E180 XB1.2.1 0x82188708 PC1.2 0x0045E190 PC1.1 0x004593C0 PC1.0 0x00459390 XB1.0 ?.
    UInt16 AddWorldSpaceIDToArray(UInt32 aiWorldSpaceID);
    // Finishes the queued arrows and clears the finalization queue.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0045D190 XB1.2.1 0x82185890 PC1.2 0x0045D1A0 PC1.1 0x00455160 PC1.0 0x00455240 XB1.0 ?.
    void FinalizeQueuedForms();
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00459140 XB1.2.1 0x82185390 PC1.2 0x00459130 PC1.1 0x00454EB0 PC1.0 0x00454F90 XB1.0 ?.
    void LoadCharControllers();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0045A380 XB1.2.1 0x8218B1B8 PC1.2 0x0045A370 PC1.1 0x004526E0 PC1.0 0x00452830 XB1.0 ?.
    bool CheckShouldReconstructAllObjects(NiPoint3 aPlayerLocation, TESObjectCELL* apCell, TESWorldSpace* apWorld);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00463D70 XB1.2.1 0x8217C930 PC1.2 0x00463DA0 PC1.1 0x0045DB50 PC1.0 0x0045DAF0 XB1.0 ?.
    void CreateChangedReference(UInt32 aiReferenceID);
public:
    // Reads a string with a byte length prefix, allocating it without a buffer.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045A290 XB1.2.1 0x82189EF0 PC1.2 0x0045A280 PC1.1 0x004565B0 PC1.0 0x00456690 XB1.0 ?.
    char* LoadFileName(char* apFileName);
    // Takes the saved cell at the coordinates of a worldspace.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00459790 XB1.2.1 0x82187C10 PC1.2 0x00459780 PC1.1 0x00455940 PC1.0 0x00455A20 XB1.0 ?.
    UInt32 GetCreatedExteriorCellFormID(UInt32 auiWorldID, SInt32 aiX, SInt32 aiY);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004534D0 XB1.2.1 0x8212C3A8 PC1.2 0x004534C0 PC1.1 0x00453F70 PC1.0 0x00454060 XB1.0 ?.
    void LoadGameData(void* apData, UInt32 aiSize);
#ifdef XENON
    // Xbox: reads the data, then byte-swaps it in place element by element (2, 4 or 8 byte elements).
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x821781B0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void LoadGameData(void* apData, UInt32 aiSize, UInt32 aiElementSize);
    // Xbox: a change header only has its size swapped.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void LoadGameData(BufferHeader* apHeader, UInt32 aiSize)
    {
        LoadGameData((void*)apHeader, aiSize);
        NiEndian::Swap16((char*)&apHeader->iSize, 1);
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    // Xbox: typed reads swap each sizeof(T) element in place.
    template <class T> void LoadGameData(T* apData, UInt32 aiSize)
    {
        if (sizeof(T) == 2 || sizeof(T) == 4 || sizeof(T) == 8)
        {
            memcpy(apData, m_pBuffer, aiSize);
            char* pData = (char*)apData;
            for (UInt32 i = aiSize / sizeof(T); i; i--)
            {
                SwapSaveElement(pData, sizeof(T));
                pData += sizeof(T);
            }
            m_pBuffer = (UInt8*)m_pBuffer + aiSize;
        }
        else
            LoadGameData((void*)apData, aiSize);
    }
#endif
    // Reads a form ID, mapped from the save.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00463EC0 XB1.2.1 0x8217D228 PC1.2 0x00463EF0 PC1.1 0x0045DCA0 PC1.0 0x0045DC40 XB1.0 ?.
    TESPackage* CreatePackage(UInt32 aiFormID, Actor* powner, UInt8 cPackType);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045BA00 XB1.2.1 0x82177F78 PC1.2 0x0045BA10 PC1.1 0x004574A0 PC1.0 0x00457560 XB1.0 ?.
    bool LoadNumericID(UInt32* apFormID, UInt32 aiSize);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045F7A0 XB1.2.1 0x82177EC0 PC1.2 0x0045F7E0 PC1.1 0x0045A050 PC1.0 0x0045A020 XB1.0 ?.
    void SaveNumericID(UInt32* apFormID, UInt32 aiSize);
    // Returns a value saved with an actor.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00453A00 XB1.2.1 0x8217E768 PC1.2 0x004539F0 PC1.1 0x0044D1C0 PC1.0 0x0044D310 XB1.0 ?.
    UInt32 ComputeArmorHash(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00453A90 XB1.2.1 0x8217ED60 PC1.2 0x00453A80 PC1.1 0x0044D250 PC1.0 0x0044D3A0 XB1.0 ?.
    void BuildChangesString(char* apString, TESForm* apForm, UInt32 aiFlags, UInt8 acFormType, bool abVerbose);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetIniting(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetConstructingObject(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetInitObject() { return ((m_iSaveLoadStates >> 3) & 1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetInitObject(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetPositioning() { return ((m_iSaveLoadStates >> 4) & 1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPositioning(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetTemporarilyMovingRef() { return ((m_iSaveLoadStates >> 5) & 1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetTemporarilyMovingRef(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRevertingCurrentChanges(bool abSet) { if (abSet) m_iSaveLoadStates |= 0x40; else m_iSaveLoadStates &= ~0x40; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLoadingTempRefs(bool abSet) { if (abSet) m_iSaveLoadStates |= 0x80; else m_iSaveLoadStates &= ~0x80; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetDeferInitForms();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetDeferInitForms(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSimulatedMode(bool abSet) { if (abSet) m_iSaveLoadStates |= 0x200; else m_iSaveLoadStates &= ~0x200; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetSkyLoading();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSkyLoading(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSaveGameLoading(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetReconstructingObjects(bool abSet) { if (abSet) m_iSaveLoadStates |= 0x1000; else m_iSaveLoadStates &= ~0x1000; }
    void SetFadingInFromSaveGame(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetLoadingGlobalData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLoadingGlobalData(bool abSet);
    bool GetAutosaveWhenFadedIn();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAutosaveWhenFadedIn(bool abSet) { if (abSet) m_iSaveLoadStates |= 0x8000; else m_iSaveLoadStates &= ~0x8000; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetBusy();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBusy(bool abSet);
    bool GetLoadingCreatedBaseObjects();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetLoadingCreatedBaseObjects(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPositioningPlayerCharacter(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetConstructingObject() { return ((m_iSaveLoadStates >> 2) & 1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetRevertingCurrentChanges() { return ((m_iSaveLoadStates >> 6) & 1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetIniting() { return ((m_iSaveLoadStates >> 1) & 1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetLoadingTempRefs() { return ((m_iSaveLoadStates >> 7) & 1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetSimulatedMode();
    // Writes to the save file, or only counts the bytes when sizing. Defined in TESSaveLoadGame.cpp. Name src: OR PDB
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0045BAB0 XB1.2.1 ? PC1.2 0x0045BAC0 PC1.1 0x00453FA0 PC1.0 0x00454090 XB1.0 ?.
    UInt32 WriteFile(BSFile* apFile, void* apData, UInt32 aiSize);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetSaveGameLoading() { return ((m_iSaveLoadStates >> 11) & 1) ? true : false; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetReconstructingObjects() { return ((m_iSaveLoadStates >> 12) & 1) ? true : false; }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004523A0 XB1.2.1 ? PC1.2 0x00452560 PC1.1 0x004522E0 PC1.0 0x00452430 XB1.0 ?.
    void UpdateLoadingSequence(SInt32 aiSection, float afValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00461FA0 XB1.2.1 0x8218B738 PC1.2 0x00461FE0 PC1.1 0x0045BD20 PC1.0 0x0045BCC0 XB1.0 ?.
    void AddInitItem(TESForm* apForm);
private:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045BB30 XB1.2.1 0x82178458 PC1.2 0x0045BB10 PC1.1 0x00454020 PC1.0 0x004540E0 XB1.0 ?.
    bool ResetReferencePosition(TESObjectREFR* apRef, bool abTemporaryMove);
public:
    // Applies the saved changes of a form, deferring its deletion when it was created by a plugin.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045F180 XB1.2.1 0x82177560 PC1.2 0x0045F1C0 PC1.1 0x00459EF0 PC1.0 0x00459EC0 XB1.0 ?.
    void RevertForm(TESForm* apForm, ChangeData* apChange);
private:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045B7A0 XB1.2.1 0x82177730 PC1.2 0x0045B7B0 PC1.1 0x00453C90 PC1.0 0x00453D80 XB1.0 ?.
    void ReInitForcedChanges(TESForm* apForm, UInt32 aiFlags);
public:
private:
    // Reloads a form from its plugin, dropping its save changes. Returns the mod count.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045BDE0 XB1.2.1 0x821787D0 PC1.2 0x0045BDC0 PC1.1 0x00457540 PC1.0 0x00457600 XB1.0 ?.
    SInt32 ResetObject(TESForm* apForm, UInt32 aiResetObject, UInt32 aiLoadingFlags);
    // Resets every form of a list.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045C470 XB1.2.1 0x8217AC80 PC1.2 0x0045C450 PC1.1 0x00457780 PC1.0 0x00457840 XB1.0 ?.
    void RevertGlobals(BSSimpleList<TESGlobal*>* apGlobalList);
    // Deletes the forms created in the game.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00461580 XB1.2.1 0x821883E8 PC1.2 0x004615C0 PC1.1 0x0045B340 PC1.0 0x0045B310 XB1.0 ?.
    void DeleteCreatedBaseObjects();
public:
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00463700 XB1.2.1 0x8217A798 PC1.2 0x00463730 PC1.1 0x0045D7F0 PC1.0 0x0045D790 XB1.0 ?.
    void RevertGlobalData();
    // Shows the quick save message and writes the quick save.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00466AD0 XB1.2.1 ? PC1.2 0x00466970 PC1.1 0x004608B0 PC1.0 0x00460850 XB1.0 ?.
    void Quicksave();
#ifdef XENON
    // Runs the save writer in simulated mode and returns the bytes it would write.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82174E30 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    UInt32 GetSimulatedSaveSize();
#endif

    // Writes the changed forms to a save file.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00465130 XB1.2.1 0x82174E98 PC1.2 0x00465160 PC1.1 0x00460280 PC1.0 0x00460220 XB1.0 ?.
    bool SaveGame(BSFile* pFile, const char* apFileName, bool abLogStats);
    // Helpers of the save writer.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00461680 XB1.2.1 0x8218A478 PC1.2 0x004616C0 PC1.1 0x0045B420 PC1.0 0x0045B3F0 XB1.0 ?.
    void CleanUpExpiredData();
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045F2E0 XB1.2.1 0x82177A28 PC1.2 0x0045F320 PC1.1 0x0045BF60 PC1.0 0x0045BF00 XB1.0 ?.
    BSFile* PrepForLoadSave(BSFile* apFile, const char* asFileName, ACTION_TYPE aeAction);
public:
    // Deletes a save file when it exists.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void DeleteSaveGame(const char* apPath);
private:
    // Builds the file path of a new save game from the player state.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0045D920 XB1.2.1 ? PC1.2 0x0045D930 PC1.1 0x0045AE70 PC1.0 0x0045AE40 XB1.0 ?.
    void GenerateSaveGameFileName(char* apFileName);
public:
    // Maps a saved form ID to the current plugin load order.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004521D0 XB1.2.1 ? PC1.2 0x00452390 PC1.1 0x0044CCA0 PC1.0 0x0044CDF0 XB1.0 ?.
    UInt32 ReverseConvertNumericID(UInt32 aiFormID);
    // Deletes a save file and forgets it. Name src: inferred
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00453480 XB1.2.1 0x82177D60 PC1.2 0x00453470 PC1.1 0x00453EB0 PC1.0 0x00453FA0 XB1.0 ?.
    void DeleteSavegame(BSFile* apFile, const char* apName);
    // Purges the saved changes of a location.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00459AF0 XB1.2.1 0x82188D38 PC1.2 0x00459AE0 PC1.1 0x00455E10 PC1.0 0x00455EF0 XB1.0 ?.
    UInt32 PurgeSavedDataForLocation(UInt32 aiLocationID, bool abInterior);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00459F30 XB1.2.1 ? PC1.2 0x00459F20 PC1.1 0x00456280 PC1.0 0x00456360 XB1.0 ?.
    UInt32 PurgeSavedDataForCell(TESObjectCELL* apCell);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00459F80 XB1.2.1 ? PC1.2 0x00459F70 PC1.1 0x004562D0 PC1.0 0x004563B0 XB1.0 ?.
    UInt32 PurgeSavedDataForWorld(TESWorldSpace* apForm);
private:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00464AB0 XB1.2.1 0x82187620 PC1.2 0x00464AE0 PC1.1 0x0045FC10 PC1.0 0x0045FBB0 XB1.0 ?.
    void SaveHeader(BSFile* apFile, const char* apFileName);
public:
    // Writes a buffer to the save file, or only counts it when sizing.
private:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0045DE30 XB1.2.1 0x82187E00 PC1.2 0x0045DE40 PC1.1 0x00459070 PC1.0 0x00459040 XB1.0 ?.
    void SaveCreatedBaseObjects(BSFile* apFile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00461310 XB1.2.1 0x82188150 PC1.2 0x00461350 PC1.1 0x0045B0F0 PC1.0 0x0045B0C0 XB1.0 ?.
    void LoadCreatedBaseObjects(BSFile* apFile);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0045C870 XB1.2.1 0x8217E8A0 PC1.2 0x0045C880 PC1.1 0x00454860 PC1.0 0x00454940 XB1.0 ?.
    void SavePluginList(BSFile* apFile);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00462280 XB1.2.1 0x821790D8 PC1.2 0x004622C0 PC1.1 0x0045C3B0 PC1.0 0x0045C350 XB1.0 ?.
    void SaveGlobalData(BSFile* apFile);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0045FB50 XB1.2.1 0x8217ACE8 PC1.2 0x0045FB90 PC1.1 0x004577B0 PC1.0 0x00457870 XB1.0 ?.
    void SaveFinalData(BSFile* file);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0045E220 XB1.2.1 0x82188780 PC1.2 0x0045E230 PC1.1 0x00455B60 PC1.0 0x00455C40 XB1.0 ?.
    void SaveNumericIDArrays(BSFile* apFile);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045A190 XB1.2.1 0x82189798 PC1.2 0x0045A180 PC1.1 0x00452530 PC1.0 0x00452680 XB1.0 ?.
    void CleanupLoadSave(BSFile* file);
private:
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0045C4A0 XB1.2.1 0x82178288 PC1.2 0x0045C480 PC1.1 0x00454720 PC1.0 0x004547E0 XB1.0 ?.
    void SaveBuffer(BSFile* file, void* data, UInt32 size);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void LoadBuffer(BSFile* apFile, void* apBuffer, UInt32 aiSize);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00460710 XB1.2.1 0x8217D768 PC1.2 0x00460750 PC1.1 0x0045A9D0 PC1.0 0x0045A9A0 XB1.0 ?.
    void SaveInitialData(TESForm* apForm, UInt32 aiFlags);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004535A0 XB1.2.1 0x8217C160 PC1.2 0x00453590 PC1.1 0x0044CDC0 PC1.0 0x0044CF10 XB1.0 ?.
    UInt32 CheckNewReference(TESForm* apForm, UInt32 aiFlags);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00452250 XB1.2.1 0x8217D678 PC1.2 0x00452410 PC1.1 0x0044D120 PC1.0 0x0044D270 XB1.0 ?.
    UInt16 GetInitialDataSaveSize(TESForm* apForm, UInt32 aiFlags);

public:
    // Loads a save file. Returns whether it loaded.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00465860 XB1.2.1 0x82175770 PC1.2 0x00465760 PC1.1 0x0045EA60 PC1.0 0x0045EA00 XB1.0 ?.
    bool LoadGame(BSFile* pFile, const char* apFileName, bool abLogStats);
private:
    // Loads the save named in m_pMostRecentSaveGame, or opens the load menu when that fails.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00466D50 XB1.2.1 0x82189820 PC1.2 0x00466BF0 PC1.1 0x00460250 PC1.0 0x004601F0 XB1.0 ?.
    void LoadMostRecentSaveGame();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00466B00 XB1.2.1 0x82185D28 PC1.2 0x004669A0 PC1.1 0x0045FBA0 PC1.0 0x0045FB40 XB1.0 ?.
    bool Quickload();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00453970 XB1.2.1 ? PC1.2 0x00453960 PC1.1 0x004547D0 PC1.0 0x004548C0 XB1.0 ?.
    bool HasReferenceMoved(TESObjectCELL* apCell, TESObjectREFR* apRef, UInt32 aiReferenceID);
private:
    // Helpers of the save loader. Names unknown.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045DBC0 XB1.2.1 0x82187330 PC1.2 0x0045DBD0 PC1.1 0x004556B0 PC1.0 0x00455790 XB1.0 ?.
    UInt32 LoadHeader(BSFile* apFile, bool abFullLoad);
public:
    // Reads the header text fields and screenshot of a save.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004610F0 XB1.2.1 0x82186370 PC1.2 0x00461130 PC1.1 0x0045DE40 PC1.0 0x0045DDE0 XB1.0 ?.
    class NiTexture* GetSaveGameData(BSFile* apFile, UInt32* apSaveGameNumber, char* apPlayerName, char* apLevel, char* apLocationName, char* apDay, char* apFileDate, char* apTotalPlayingTime, SInt32* apScreenShotHeight, bool abSkipPrep);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045D5F0 XB1.2.1 0x821866A0 PC1.2 0x0045D600 PC1.1 0x00455370 PC1.0 0x00455450 XB1.0 ?.
    NiTexture* ReadSaveGameData(BSFile* apFile, UInt32 aiSize, UInt32* apSaveGameNumber, char* apPlayerName,
                          UInt16* apLevel, char* apLocationName, float* apGameDate, _SYSTEMTIME* apFileDate,
                          UInt32* apTotalPlayingTime, SInt32* apScreenShotHeight);
private:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045C9C0 XB1.2.1 0x8217EA30 PC1.2 0x0045C9D0 PC1.1 0x004549B0 PC1.0 0x00454A90 XB1.0 ?.
    bool LoadPluginList(BSFile* apFile);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00462080 XB1.2.1 0x8218B8C8 PC1.2 0x004620C0 PC1.1 0x0045BDF0 PC1.0 0x0045BD90 XB1.0 ?.
    void CleanupMaps();
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0045A4E0 XB1.2.1 0x8218B820 PC1.2 0x0045A4D0 PC1.1 0x00452830 PC1.0 0x00452980 XB1.0 ?.
    void DisplayCorruptSaveGameMessage(BSFile* apFile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00459A10 XB1.2.1 0x82188CC8 PC1.2 0x00459A00 PC1.1 0x00455D90 PC1.0 0x00455E70 XB1.0 ?.
    void StartLoadingSequence();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0045E3D0 XB1.2.1 0x821888D0 PC1.2 0x0045E3E0 PC1.1 0x00459460 PC1.0 0x00459430 XB1.0 ?.
    void LoadNumericIDArrays(BSFile* apFile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00462B20 XB1.2.1 0x82179878 PC1.2 0x00462B60 PC1.1 0x0045CC10 PC1.0 0x0045CBB0 XB1.0 ?.
    void LoadGlobalData(BSFile* apFile);
public:
    // Remaps a form ID read from the save.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00459950 XB1.2.1 ? PC1.2 0x00459940 PC1.1 0x00455B00 PC1.0 0x00455BE0 XB1.0 ?.
    UInt32 GetNumericIDFromArray(UInt32 aiFormIDIndex);
    // Form ID of a saved worldspace index.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00459990 XB1.2.1 ? PC1.2 0x00459980 PC1.1 0x00455B40 PC1.0 0x00455C20 XB1.0 ?.
    UInt32 GetWorldSpaceIDFromArray(UInt16 aiWorldSpaceIDIndex);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0045BB00 XB1.2.1 ? PC1.2 0x0045C4D0 PC1.1 0x00453FF0 PC1.0 0x00454830 XB1.0 ?.
    UInt32 ReadFile(BSFile* file, void* data, UInt32 size);
#ifdef XENON
    // Xbox: byte-swaps aiSize bytes in place as aiElementSize (2 or 4 byte) elements.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    static void EndianConvert(void* apData, UInt32 aiSize, UInt32 aiElementSize)
    {
        char* pData = (char*)apData;
        for (UInt32 i = aiSize / aiElementSize; i; i--)
        {
            if (aiElementSize == 2)
                NiEndian::Swap16(pData, 1);
            else if (aiElementSize == 4)
                NiEndian::Swap32(pData, 1);
            pData += aiElementSize;
        }
    }
    // Xbox: reads from the save file, then byte-swaps the data as aiElementSize elements.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x8218CDD0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void ReadFileEndian(BSFile* apFile, void* apData, UInt32 aiSize, UInt32 aiElementSize);
    // Xbox: writes byte-swapped data as aiElementSize elements, then swaps it back; only counts the bytes when
    // sizing.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82178300 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void WriteFileEndian(BSFile* apFile, void* apData, UInt32 aiSize, UInt32 aiElementSize);
#endif
private:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045C4F0 XB1.2.1 0x8217CE48 PC1.2 0x0045C500 PC1.1 0x00457FE0 PC1.0 0x00457FB0 XB1.0 ?.
    TESForm* CreateReferenceFromFile(UInt32 aiFormID, struct MovedReferenceData* apMovedData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004603E0 XB1.2.1 0x8217CAC8 PC1.2 0x00460420 PC1.1 0x0045A6A0 PC1.0 0x0045A670 XB1.0 ?.
    TESForm* CreateReference(UInt32 aiFormID, struct CreatedReferenceData* apCreatedData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045C020 XB1.2.1 0x82178AE8 PC1.2 0x0045C000 PC1.1 0x004542A0 PC1.0 0x00454360 XB1.0 ?.
    bool InitObject(TESForm* apForm, UInt32 aiResetObject, bool abLoading);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00453500 XB1.2.1 ? PC1.2 0x004534F0 PC1.1 0x0044CD00 PC1.0 0x0044CE50 XB1.0 ?.
    void* CreateBuffer(UInt32 aiSize);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00464440 XB1.2.1 0x82176F18 PC1.2 0x00464470 PC1.1 0x0045E040 PC1.0 0x0045DFE0 XB1.0 ?.
    void RevertCurrentChanges(bool abLoadingSaveGame);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00459870 XB1.2.1 0x821884A8 PC1.2 0x00459860 PC1.1 0x00455A20 PC1.0 0x00455B00 XB1.0 ?.
    void PerformDeferredDeletions();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0045C320 XB1.2.1 0x82178F08 PC1.2 0x0045C300 PC1.1 0x004545F0 PC1.0 0x004546B0 XB1.0 ?.
    void PerformDeferredInitActorPackages();
private:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045FC60 XB1.2.1 0x8217ADE0 PC1.2 0x0045FCA0 PC1.1 0x004578B0 PC1.0 0x00457970 XB1.0 ?.
    void LoadFinalData(BSFile* apFile);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00459A90 XB1.2.1 0x82188C00 PC1.2 0x00459A80 PC1.1 0x00452290 PC1.0 0x004523E0 XB1.0 ?.
    void EndLoadingSequence();
    // Saves the global variables: form id and value of each.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045F820 XB1.2.1 0x8217A918 PC1.2 0x0045F860 PC1.1 0x0045A0D0 PC1.0 0x0045A0A0 XB1.0 ?.
    void SaveGlobals(BSFile* apFile);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0045F970 XB1.2.1 0x8217AA58 PC1.2 0x0045F9B0 PC1.1 0x0045A220 PC1.0 0x0045A1F0 XB1.0 ?.
    void LoadGlobals(BSFile* apFile);

    ChangesMap* m_pChanges;        // 00. Name src: OR PDB
    ChangesMap* m_pNewChanges;        // 04 used while loading. Name src: OR PDB
    class InteriorCellNewReferencesMap* m_pInteriorCellMap; // 08. Name src: OR PDB
    class ExteriorCellNewReferencesMap* m_pExteriorCellMap;      // 0C. Name src: OR PDB
    class ExteriorCellNewReferencesMap* m_pCreatedExteriorCells; // 10. Name src: OR PDB
    void* m_pBuffer;                 // 14 write position in the save buffer. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void* GetBufferPointer() { return m_pBuffer; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetBufferPointer(void* apBuffer) { m_pBuffer = apBuffer; }
private:
    union
    {
        UInt32 m_iSaveLoadStates;   // 18. Name src: OR PDB
        struct
        {
            UInt32 loadingMain : 1;     // loading, as seen by the main thread. Name src: inferred
            UInt32 initing : 1;         // SAVELOAD_STATE_INITING. Name src: OR PDB
            UInt32 constructingObject : 1;  // Name src: inferred
            UInt32 initObject : 1;  // Name src: inferred
            UInt32 positioning : 1;     // SAVELOAD_STATE_POSITIONING. Name src: OR PDB
            UInt32 temporarilyMovingRef : 1; // SAVELOAD_STATE_TEMPORARILYMOVINGREF. Name src: OR PDB
            UInt32 revertingCurrentChanges : 1; // SAVELOAD_REVERTING_CURRENT_CHANGES. Name src: OR PDB
            UInt32 loadingTempRefs : 1; // SAVELOAD_STATE_LOADING_TEMP_REFS. Name src: OR PDB
            UInt32 flagBits8 : 1;  // Name src: inferred
            UInt32 simulatedMode : 1;        // counts the save size instead of writing. Name src: inferred
            UInt32 flagBits10 : 8;  // Name src: inferred
            UInt32 loadingOther : 1;    // loading, as seen by other threads. Name src: inferred
            UInt32 flagBits19 : 13;  // Name src: inferred
        };
    };
public:
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0 and 1.1 have one more dword here (their ctor stores it; every member after it is 4 higher).
    UInt8 m_bAllowChanges;          // 1C in 1.0/1.1: the allow-changes flag 1.2 moved to TLS +185 (byte accesses). Name src: FNV PDB
    UInt8 pad1D[3];  // Name src: inferred
#endif
private:
    NiTLargeArray<FormAndFlags*>* m_pInitArray; // 1C forms loaded this pass. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetInitArrayExists() { return m_pInitArray != 0; }
private:
    BSSimpleList<UInt32> m_MovedReferencesList;     // 20 references moved while loading. Name src: OR PDB
    BSSimpleList<UInt32> m_CreatedBaseObjectsList;  // 28. form IDs of created base objects. Name src: OR PDB
    BSSimpleList<TESForm*> m_DeferredDeleteList;   // 30 forms dropped from the save. Name src: OR PDB
public:
    // Resets the save versions to the current one.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004523F0 XB1.2.1 ? PC1.2 0x004525B0 PC1.1 0x00452500 PC1.0 0x00452650 XB1.0 ?.
    void ResetCurrentVersion();
private:
    // Saves the vampirism state of a form before it is reverted.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00459FA0 XB1.2.1 0x82189388 PC1.2 0x00459F90 PC1.1 0x00452330 PC1.0 0x00452480 XB1.0 ?.
    RevertStateInfo* GetRevertStateInfo(TESForm* apForm);
    // Restores what GetRevertStateInfo saved.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045A020 XB1.2.1 0x82189468 PC1.2 0x0045A010 PC1.1 0x004523C0 PC1.0 0x00452510 XB1.0 ?.
    void ProcessRevertStateInfo(TESForm* apForm, RevertStateInfo* apRevertStateInfo);
public:
    // Adds a form to the dropped forms once.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00453910 XB1.2.1 0x8217D610 PC1.2 0x00453900 PC1.1 0x00454770 PC1.0 0x00454860 XB1.0 ?.
    void AddFormToDeferredDeletionsList(TESForm* apForm);
private:
    BSSimpleList<TESForm*> m_DeferredInitActorPackageList;   // 38 revived actors queued while not loading. Name src: OR PDB
    SaveStats* m_pSaveLoadStats;           // 40 size statistics of the save. Name src: OR PDB
    UInt32 m_iRevertState;            // 44. Name src: OR PDB
public:
    // Revert states. 1.0/1.1 keep change bit 0x80 in the before/full states; 1.2 drops it.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    enum { REVERT_BEFORE = 0x1FFFF000, REVERT_FULL = 0x7FFFF000 };
#else
    enum { REVERT_BEFORE = 0x1FFFF080, REVERT_FULL = 0x7FFFF080 };
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetRevertBefore() { return m_iRevertState == REVERT_BEFORE || m_iRevertState == REVERT_FULL; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetRevertAfter() { return m_iRevertState == 0x60000000 || m_iRevertState == REVERT_FULL; }
private:
    UInt8 m_iSavedPluginCount;        // 48. Name src: OR PDB
public:
    UInt8 pad49[3];                 // 49. Name src: inferred
private:
    UInt8* m_pFileIndexArray;         // 4C save file index -> loaded file index. Name src: OR PDB
#ifdef VIBLIVION_OBSE
public:
    // OBSE's ResolveRefID: plugin count of the loaded save and its save index -> loaded index table.
    UInt8 GetSavedPluginCount() const { return m_iSavedPluginCount; }
    const UInt8* GetFileIndexArray() const { return m_pFileIndexArray; }
private:
#endif
    UInt32 m_iQueuedRemoveChanges;  // 50 change flags to clear from the next form loaded. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void QueueRemoveChange(UInt32 aiChange);
private:
    class NumericIDBufferMap* m_pAnimationMap;        // 54 first person animation buffers of actors, by form ID. Name src: OR PDB
    class NumericIDBufferMap* m_pAttachedAnimationMap;        // 58 animation buffers of references, by form ID. Name src: OR PDB
    class NumericIDBufferMap* m_pCharControllerMap;        // 5C animation state buffers of mobile objects, by form ID. Name src: OR PDB
    class NumericIDBufferMap* m_pHavokDataMap;        // 60 attached animation buffers of references, by form ID. Name src: OR PDB
    BSSimpleList<TESForm*> m_QueuedFormList; // 64 forms queued for finalization. Name src: OR PDB
    BSSimpleList<SaveGameFile*>* m_pSaveGameList;   // 6C save files found on disk. Name src: OR PDB
    UInt8 m_cMajorVersion;            // 70. Name src: OR PDB
    UInt8 m_cMinorVersion;            // 71. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ResetVersions();
    UInt8 pad72[0x74 - 0x72];       // 72. Name src: inferred
private:
    NiTLargeArray<UInt32>* m_pNumericIDArray;          // 74 Name src: inferred. Name src: OR PDB
    NiTLargeArray<UInt32>* m_pWorldSpaceIDArray;           // 78 second id table, indexed by 16-bit ids. Name src: OR PDB
    UInt8 m_cCurrentVersion;              // 7C version of the save being loaded. Name src: OR PDB
    bool m_bUseNumericIDArray;      // 7D. Name src: OR PDB
public:
    UInt8 pad7E[2];                 // 7E. Name src: inferred
private:
    LoadFormHeader* m_pCurrentlyLoadingFormHeader; // 80 form being loaded. Name src: OR PDB
    SaveFormHeader* m_pCurrentlySavingFormHeader; // 84. Name src: OR PDB
    UInt32 m_iNextSaveNumber;                 // 88. Name src: OR PDB
    UInt32 m_iFileStartPosition;                   // 8C. Name src: OR PDB
    UInt32 m_iSimulationFileSize;                   // 90 bytes counted instead of written. Name src: OR PDB
    _SYSTEMTIME m_OriginalSaveTime; // 94. Name src: OR PDB
    UInt32 m_iOriginalSaveVersion;  // A4. Name src: OR PDB
    bool m_bReconstructedAllObjects;                     // A8. Name src: OR PDB
    bool m_bLoadingFromMainMenu;                     // A9 loading from the main menu. Name src: OR PDB
    bool m_bAutosaveDisabledDueToLackOfSpace;                    // AA. Name src: OR PDB
    bool m_bQuickloading;             // AB set while a quickload runs. Name src: OR PDB
    NiTLargeArray<TESForm*>* m_pInitItemArray;  // AC. forms whose InitItem runs once the load ends. Name src: OR PDB
    SavedPlayerData m_SavedPlayerData; // B0. Name src: OR PDB
    char* m_pMostRecentSaveGame;                   // 1C0. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char* GetMostRecentSaveGame() { return m_pMostRecentSaveGame; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt8 GetCurrentVersion() { return m_cCurrentVersion; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    LoadFormHeader* GetCurrentlyLoadingFormHeader() { return m_pCurrentlyLoadingFormHeader; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SaveFormHeader* GetCurrentlySavingFormHeader() { return m_pCurrentlySavingFormHeader; }
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCurrentlySavingFormHeader(SaveFormHeader* apHeader);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<SaveGameFile *>* GetSaveGameList() { return m_pSaveGameList; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetReconstructedAllObjects();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetUseNumericIDArray() { return m_bUseNumericIDArray; }
};

// GLOBAL PC1.2.1 0x00B33B00 XB1.2.1 0x82AF1278 PC1.2 0x00B33B00 PC1.1 0x00AED900 PC1.0 0x00AD7800 XB1.0 ?. Name src: OR PDB
extern TESSaveLoadGame* pSaveLoadGame;

// Size statistics of the change forms written to a save, dumped to a text file.
// Type location src: OR PDB.
// CLASS SaveStats. Name src: OR PDB
class SaveStats
{
public:
    // Sorts the entries of a form type by decreasing size.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00452150 XB1.2.1 ? PC1.2 0x00452310 PC1.1 0x0044CC30 PC1.0 0x0044CD70 XB1.0 ?.
    static int LoadFormHeaderCompare(LoadFormHeader* apA, LoadFormHeader* apB);
    // Count of an extra statistic.
    // Type location src: inferred.
    // CLASS ExtraStat. Name src: FNV PDB
    struct ExtraStat
    {
        UInt32 iSize;               // 00. Name src: OR PDB
        char* pDescription;           // 04. Name src: OR PDB
    };
    // Size statistics of one group of saved forms.
    // Type location src: FNV PDB.
    // CLASS SaveStats::Stats. Name src: OR PDB
    struct Stats
    {
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        Stats() : iNum(0), iTotalSize(0), iMinSize(0xFFFF), iMaxSize(0) {}

        SInt32 iNum;        // 00. Name src: OR PDB
        SInt32 iTotalSize;  // 04. Name src: OR PDB
        UInt16 iMinSize;    // 08. Name src: OR PDB
        UInt16 iMaxSize;    // 0A. Name src: OR PDB
    };

    // FUNCTION PC1.2.1 0x0045F0F0 XB1.2.1 0x82173B48 PC1.2 0x0045F130 PC1.1 0x00459B20 PC1.0 0x00459AF0 XB1.0 ?.
    SaveStats();
    // FUNCTION PC1.2.1 0x004530A0 XB1.2.1 0x82173C20 PC1.2 0x00453090 PC1.1 0x004532D0 PC1.0 0x004533C0 XB1.0 ?.
    ~SaveStats();
    // Writes the statistics to <path>.txt.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0045ADC0 XB1.2.1 0x82174030 PC1.2 0x0045ADD0 PC1.1 0x00453440 PC1.0 0x00453530 XB1.0 ?.
    void PrintStats(char* apFileName);    // Counts a written change form.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0045AD00 XB1.2.1 0x82173EE8 PC1.2 0x0045AD10 PC1.1 0x004573C0 PC1.0 0x00457480 XB1.0 ?.
    void AddStats(LoadFormHeader* apHeader);
    // Name src: OR PDB
    void AddStats(SaveFormHeader*, UInt16);
    // Name src: OR PDB. Args & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x004531B0 XB1.2.1 0x82173DF8 PC1.2 0x004531A0 PC1.1 0x004533E0 PC1.0 0x004534D0 XB1.0 ?.
    void AddExtraStat(UInt32 count, char* apDescription);

private:
    NiTPointerMap<unsigned char, BSSimpleList<LoadFormHeader*>*>* pStatsMap; // 00. Name src: OR PDB
    BSSimpleList<ExtraStat*>* pExtraStats; // 04. Name src: OR PDB
public:
    typedef BSSimpleList<SaveStats::ExtraStat*> ExtraStatList;
};

// Type location src: OR PDB.
// CLASS ExteriorCellNewReferencesMap. Name src: EXE
class ExteriorCellNewReferencesMap : public NiTPointerMap<unsigned int, BSSimpleList<ExteriorCellReferenceData * > * >
{
public:
    // FUNCTION PC1.2.1 0x0045AA80 XB1.2.1 0x82173560 PC1.2 0x0045AA90 PC1.1 0x00459A40 PC1.0 0x00459A10 XB1.0 ?.
    ExteriorCellNewReferencesMap();
    // FUNCTION PC1.2.1 0x0045AAD0 XB1.2.1 0x82173640 PC1.2 0x0045AAE0 PC1.1 0x004571B0 PC1.0 0x00457270 XB1.0 ?.
    virtual ~ExteriorCellNewReferencesMap();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00452F10 XB1.2.1 0x821737C8 PC1.2 0x00452F00 PC1.1 0x00453140 PC1.0 0x00453230 XB1.0 ?.
    void AddReference(UInt32 aiWorldSpaceID, UInt32 aiReferenceID, NiPoint3 aReferenceLocation);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00452FE0 XB1.2.1 0x821738C0 PC1.2 0x00452FD0 PC1.1 0x00453210 PC1.0 0x00453300 XB1.0 ?.
    void AddCell(UInt32 aiWorldSpaceID, UInt32 aiCellID, SInt32 aiCellX, SInt32 aiCellY);
};

// Type location src: OR PDB.
// CLASS InteriorCellNewReferencesMap. Name src: EXE
class InteriorCellNewReferencesMap : public NiTPointerMap<unsigned int, BSSimpleList<unsigned int > * >
{
public:
    // FUNCTION PC1.2.1 0x0045A940 XB1.2.1 0x821732A0 PC1.2 0x0045A950 PC1.1 0x004599D0 PC1.0 0x004599A0 XB1.0 ?.
    InteriorCellNewReferencesMap();
    // FUNCTION PC1.2.1 0x0045A990 XB1.2.1 0x82173380 PC1.2 0x0045A9A0 PC1.1 0x004570A0 PC1.0 0x00457160 XB1.0 ?.
    virtual ~InteriorCellNewReferencesMap();
    // Adds a reference to the list of a cell. Name src: OR PDB
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00452E70 XB1.2.1 0x821734A0 PC1.2 0x00452E60 PC1.1 0x004530A0 PC1.0 0x00453190 XB1.0 ?.
    void AddReference(UInt32 aiCellID, UInt32 aiReferenceID);
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void ChangeData::AddChange(UInt32 auiFlags)
{
    if (!pBuffer)
        iFlags |= auiFlags;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void ChangeData::RemoveChange(UInt32 auiFlags)
{
    if (!pBuffer)
        iFlags &= ~auiFlags;
}

// 1.2.0416 went back to 0x7D after 1.2.0214 shipped 0x7E.
#if OBLIVION_VERSION == OBLIVION_1_2_0214
#define SAVE_GAME_VERSION 0x7E
#else
#define SAVE_GAME_VERSION 0x7D
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00452A70 XB1.2.1 ? PC1.2 0x00452A40 PC1.1 0x0044CC10 PC1.0 0x0044CCE0 XB1.0 ?.
inline void TESSaveLoadGame::AllowChanges(bool abAllow)
{
    if (abAllow)
        m_iSaveLoadStates |= 2;
    else
        m_iSaveLoadStates &= 0xFFFFFFFD;
}

#ifdef XENON
// An enumerated set of content packages.
// Type location src: inferred.
struct ContentList
{
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    ContentList() : uiCount(0), pContent(0) {}
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 INLINEE PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    ~ContentList()
    {
        if (pContent)
            delete[] pContent;
    }

    UInt32 uiCount;               // 00. Name src: inferred
    XCONTENT_DATA* pContent;      // 04. Name src: inferred
};

// First failed content-create result and the last enumeration. Name src: inferred
// Type location src: inferred.
struct ContentCreateError
{
    DWORD dwResult;             // 00. Name src: inferred
    BOOL bFailed;               // 04. Name src: inferred
    ContentList* pContentList;  // 08 the last enumeration. Name src: inferred
};
extern ContentCreateError g_kContentCreateError;

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 0x821781B0 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
inline void TESSaveLoadGame::LoadGameData(void* apData, UInt32 aiSize, UInt32 aiElementSize)
{
    memcpy(apData, m_pBuffer, aiSize);
    char* pData = (char*)apData;
    for (UInt32 i = aiSize / aiElementSize; i; i--)
    {
        SwapSaveElement(pData, aiElementSize);
        pData += aiElementSize;
    }
    AdvanceBuffer(aiSize);
}
#endif

#endif
