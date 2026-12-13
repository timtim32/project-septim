// x64 port: some plugin and save structs are stored as their 32-bit memory image, with 4-byte form IDs in
// pointer slots. Field maps translate them; pointer members get the ID zero-extended and resolved later as before.
#ifndef TESSHARED_DISKLAYOUT_H
#define TESSHARED_DISKLAYOUT_H

#include "Types.h"

#ifdef VIBLIVION
#include <string.h>
#include <type_traits>

struct DiskField
{
    UInt16 usDiskOffset;
    UInt16 usMemOffset;
    UInt8 ucSize;         // bytes in the file (4 for a pointer)
    bool bPointer;
};

#define VIBLIVION_DISK_MEMBER_TYPE(T, m) std::remove_reference<decltype(((T*)0)->m)>::type
#define VIBLIVION_DISK_FIELD(T, m, diskOffset)                                                                    \
    { (UInt16)(diskOffset), (UInt16)offsetof(T, m),                                                               \
      (UInt8)(std::is_pointer<VIBLIVION_DISK_MEMBER_TYPE(T, m)>::value ? 4                                        \
                                                                     : sizeof(VIBLIVION_DISK_MEMBER_TYPE(T, m))), \
      std::is_pointer<VIBLIVION_DISK_MEMBER_TYPE(T, m)>::value }
// Run of plain fields (no pointers) laid out alike on both sides, starting at member m.
#define VIBLIVION_DISK_BLOCK(T, m, diskOffset, size) \
    { (UInt16)(diskOffset), (UInt16)offsetof(T, m), (UInt8)(size), false }

// Fields past the end of a short record keep their values (callers set defaults first, as before).
inline void DiskToMem(void* apMem, const void* apDisk, UInt32 auiDiskSize, const DiskField* apFields, UInt32 auiCount)
{
    for (UInt32 i = 0; i < auiCount; i++)
    {
        const DiskField& f = apFields[i];
        if (f.usDiskOffset + f.ucSize > auiDiskSize)
            continue;
        char* pDst = (char*)apMem + f.usMemOffset;
        if (f.bPointer)
            memset(pDst, 0, sizeof(void*));
        memcpy(pDst, (const char*)apDisk + f.usDiskOffset, f.ucSize);
    }
}

// Pointer members must hold IDs, as when the 32-bit code wrote them.
inline void MemToDisk(void* apDisk, UInt32 auiDiskSize, const void* apMem, const DiskField* apFields, UInt32 auiCount)
{
    memset(apDisk, 0, auiDiskSize);
    for (UInt32 i = 0; i < auiCount; i++)
    {
        const DiskField& f = apFields[i];
        if (f.usDiskOffset + f.ucSize <= auiDiskSize)
            memcpy((char*)apDisk + f.usDiskOffset, (const char*)apMem + f.usMemOffset, f.ucSize);
    }
}

#define VIBLIVION_DISK_COUNT(a) (sizeof(a) / sizeof((a)[0]))
#endif

#endif
