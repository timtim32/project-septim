// File src: inferred.
#include <malloc.h>
#include "TESShared/BSSimpleList.h"

template void BSSimpleList<void*>::RemoveAll();
template bool BSSimpleList<void*>::IsEmpty() const;
#ifndef __clang__  // defined in another unit; clang rejects instantiating it here
template UInt32 BSSimpleList<void*>::CountItems() const;
#endif

#ifndef __clang__  // defined in another unit; clang rejects instantiating it here
template void BSSimpleList<void*>::Append(void* item);
#endif

#ifndef __clang__  // defined in another unit; clang rejects instantiating it here
template void BSSimpleList<void*>::Remove(void* item);
#endif



// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00506F00 XB1.2.1 ? PC1.2 0x00507050 PC1.1 0x00503260 PC1.0 0x004E4970 XB1.0 ?.
template <class T>
void BSSimpleList<T>::ShellSort(T* items, int (*compare)(T, T), SInt32 count)
{
    SInt32 last = count - 1;
    SInt32 h;
    for (h = 1; h <= last / 9; h = 3 * h + 1)
        ;
    for (; h > 0; h /= 3)
    {
        for (SInt32 i = h; i <= last; i++)
        {
            SInt32 j = i;
            T item = items[i];
            while (j >= h && compare(item, items[j - h]) < 0)
            {
                items[j] = items[j - h];
                j -= h;
            }
            items[j] = item;
        }
    }
}
template void BSSimpleList<void*>::ShellSort(void** items, int (*compare)(void*, void*), SInt32 count);
// FUNCTION PC1.2.1 - XB1.2.1 0x8231BD98 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
template void BSSimpleList<class InventoryItemAndIndex*>::ShellSort(class InventoryItemAndIndex** items, int (*compare)(class InventoryItemAndIndex*, class InventoryItemAndIndex*), SInt32 count);

#ifndef __clang__  // defined in another unit; clang rejects instantiating it here
template void BSSimpleList<void*>::Sort(int (*compare)(void*, void*));
#endif


// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00416650 XB1.2.1 0x8235E9F8 PC1.2 0x00614B40 PC1.1 0x005C65F0 PC1.0 0x00605590 XB1.0 ?.
template <class T>
void BSSimpleList<T>::Insert(T item, int (*compare)(T, T))
{
    if (!item)
        return;
    BSSimpleList<T>* pkPrev = 0;
    bool bdone = false;
    for (BSSimpleList<T>* pkCur = this; pkCur && !bdone; pkPrev = pkCur, pkCur = pkCur->m_pkNext)
    {
        if (!pkCur->m_item)
        {
            pkCur->m_item = item;
            bdone = true;
        }
        else if (compare(item, pkCur->m_item) <= 0)
        {
            if (!pkPrev)
                AddHead(item);
            else
            {
                BSSimpleList<T>* pkNew = new BSSimpleList<T>(item);
                pkPrev->m_pkNext = pkNew;
                pkNew->m_pkNext = pkCur;
            }
            bdone = true;
        }
        else if (!pkCur->m_pkNext)
        {
            pkCur->m_pkNext = new BSSimpleList<T>(item);
            bdone = true;
        }
    }
}

template void BSSimpleList<void*>::Insert(void* item, int (*compare)(void*, void*));
#if defined(XENON) || defined(VIBLIVION)
// The Xbox link keeps one copy per element type, so callers need each instance.
// x64 port: so does the x64 link (pointer-sized items no longer share code with UInt32 ones).
class ActiveEffect; class EffectSetting; class SaveGameFile; class SpellItem; class TESClass; class TESObjectREFR;
struct CombatMagicItem; struct CombatTarget; struct LoadFormHeader;
// FUNCTION PC1.2.1 - XB1.2.1 0x82314A30 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
template void BSSimpleList<ActiveEffect*>::Insert(ActiveEffect* item, int (*compare)(ActiveEffect*, ActiveEffect*));
// FUNCTION PC1.2.1 - XB1.2.1 0x8212C060 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
template void BSSimpleList<EffectSetting*>::Insert(EffectSetting* item, int (*compare)(EffectSetting*, EffectSetting*));
// FUNCTION PC1.2.1 - XB1.2.1 0x8218C058 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
template void BSSimpleList<SaveGameFile*>::Insert(SaveGameFile* item, int (*compare)(SaveGameFile*, SaveGameFile*));
template void BSSimpleList<SpellItem*>::Insert(SpellItem* item, int (*compare)(SpellItem*, SpellItem*));
// FUNCTION PC1.2.1 - XB1.2.1 0x82327218 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
template void BSSimpleList<SpellItem*>::ShellSort(SpellItem** items, int (*compare)(SpellItem*, SpellItem*), SInt32 count);
template void BSSimpleList<TESClass*>::Insert(TESClass* item, int (*compare)(TESClass*, TESClass*));
template void BSSimpleList<CombatMagicItem*>::Insert(CombatMagicItem* item, int (*compare)(CombatMagicItem*, CombatMagicItem*));
template void BSSimpleList<CombatTarget*>::Insert(CombatTarget* item, int (*compare)(CombatTarget*, CombatTarget*));
// FUNCTION PC1.2.1 - XB1.2.1 0x8218BEE8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
template void BSSimpleList<LoadFormHeader*>::Insert(LoadFormHeader* item, int (*compare)(LoadFormHeader*, LoadFormHeader*));
template void BSSimpleList<UInt32>::Insert(UInt32 item, int (*compare)(UInt32, UInt32));
struct FileData;
// FUNCTION PC1.2.1 - XB1.2.1 0x821241A8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
template void BSSimpleList<FileData*>::Insert(FileData* item, int (*compare)(FileData*, FileData*));
#endif
// Sort<T> calls ShellSort<T>; the PC link folds these identical copies into the void* one.
class SpellItem; class TESObjectREFR; struct CombatTarget;
template void BSSimpleList<SpellItem*>::ShellSort(SpellItem** items, int (*compare)(SpellItem*, SpellItem*), SInt32 count);
template void BSSimpleList<TESObjectREFR*>::ShellSort(TESObjectREFR** items, int (*compare)(TESObjectREFR*, TESObjectREFR*), SInt32 count);
template void BSSimpleList<CombatTarget*>::ShellSort(CombatTarget** items, int (*compare)(CombatTarget*, CombatTarget*), SInt32 count);
