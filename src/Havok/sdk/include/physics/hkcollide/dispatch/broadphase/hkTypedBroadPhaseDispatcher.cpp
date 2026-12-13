// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkTypedBroadPhaseDispatcher.obj).

#include <hkbase/htl/hkPointerMapBase.h>
#include <hkbase/string/hkString.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/dispatch/broadphase/hkBroadPhaseListener.h>
#include <hkcollide/dispatch/broadphase/hkNullBroadPhaseListener.h>
#include <hkcollide/dispatch/broadphase/hkTypedBroadPhaseDispatcher.h>
#include <hkcollide/dispatch/broadphase/hkTypedBroadPhaseHandle.h>
#include <hkcollide/filter/hkCollidableCollidableFilter.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D8370 XB1.2.1 0x827EF060 PC1.2 0x007305E0 PC1.1 0x007C1870 PC1.0 0x007C17F0 XB1.0 ?.
void hkTypedBroadPhaseDispatcher::addPairs(hkTypedBroadPhaseHandlePair* newPairs, int numNewPairs, const hkCollidableCollidableFilter* filter) const
{
	for (int i = numNewPairs - 1; i >= 0; i--)
	{
		const hkCollidable* collA = static_cast<const hkCollidable*>(newPairs->getElementA()->getOwner());
		const hkCollidable* collB = static_cast<const hkCollidable*>(newPairs->getElementB()->getOwner());
		if (filter->isCollisionEnabled(*collA, *collB))
		{
			int typeA = newPairs->getElementA()->getType();
			int typeB = newPairs->getElementB()->getType();
			m_broadPhaseListeners[typeA][typeB]->addCollisionPair(*newPairs);
		}
		newPairs++;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D83E0 XB1.2.1 0x827EF128 PC1.2 0x00730650 PC1.1 0x007C18E0 PC1.0 0x007C1860 XB1.0 ?.
void hkTypedBroadPhaseDispatcher::removePairs(hkTypedBroadPhaseHandlePair* deletedPairs, int numDeletedPairs) const
{
	for (int i = numDeletedPairs - 1; i >= 0; i--)
	{
		int typeA = deletedPairs->getElementA()->getType();
		int typeB = deletedPairs->getElementB()->getType();
		m_broadPhaseListeners[typeA][typeB]->removeCollisionPair(*deletedPairs);
		deletedPairs++;
	}
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D8350 XB1.2.1 ? PC1.2 0x007305C0 PC1.1 0x007C1850 PC1.0 0x007C17D0 XB1.0 ?.
hkTypedBroadPhaseDispatcher::~hkTypedBroadPhaseDispatcher()
{
	delete m_nullBroadPhaseListener;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008D8450 XB1.2.1 0x827EF198 PC1.2 0x00730690 PC1.1 0x007C1920 PC1.0 0x007C18A0 XB1.0 ?.
hkTypedBroadPhaseDispatcher::hkTypedBroadPhaseDispatcher()
{
	m_nullBroadPhaseListener = new hkNullBroadPhaseListener();
	for (int a = 0; a < 8; a++)
	{
		for (int b = 0; b < 8; b++)
		{
			m_broadPhaseListeners[a][b] = m_nullBroadPhaseListener;
		}
	}
}

#ifdef VIBLIVION
static HK_FORCE_INLINE hkUint32 hkHashBroadPhasePair(hkBroadPhaseHandle* a, hkBroadPhaseHandle* b)
{
	hkUint64 h = (reinterpret_cast<hkUlong>(a) >> 4) * 0x9E3779B97F4A7C15ULL;
	h ^= (reinterpret_cast<hkUlong>(b) >> 4) * 0xBF58476D1CE4E5B9ULL;
	h ^= h >> 30;
	h *= 0x94D049BB133111EBULL;
	h ^= h >> 31;
	return static_cast<hkUint32>(h);
}
#endif

// Name src: TDU PDB. Cancels every pair that is both added and deleted in the same update (either handle order) from both lists.
// FUNCTION PC1.2.1 0x008D84F0 XB1.2.1 0x827EF230 PC1.2 0x00730730 PC1.1 0x007C19C0 PC1.0 0x007C1940 XB1.0 ?.
// Cancels every pair that is both added and deleted in the same update (either handle order) from both lists.
// Short lists are compared quadratically; longer ones go through a hash map keyed by the sorted handle pair whose value packs the first
// index and the number of occurrences in newPairs (duplicates inside newPairs are zeroed on sight and counted).
void hkTypedBroadPhaseDispatcher::removeDuplicates(hkArray<hkTypedBroadPhaseHandlePair>& newPairs, hkArray<hkTypedBroadPhaseHandlePair>& delPairs)
{
	if (hkMath::min2(newPairs.getSize(), delPairs.getSize()) < 32)
	{
		for (int i = 0; i < delPairs.m_size; i++)
		{
			for (int j = 0; j < newPairs.m_size; j++)
			{
				if ((newPairs.m_data[j].m_a == delPairs.m_data[i].m_a && newPairs.m_data[j].m_b == delPairs.m_data[i].m_b) || (newPairs.m_data[j].m_b == delPairs.m_data[i].m_a && newPairs.m_data[j].m_a == delPairs.m_data[i].m_b))
				{
					newPairs.m_size--;
					newPairs.m_data[j] = newPairs.m_data[newPairs.m_size];
					delPairs.m_size--;
					delPairs.m_data[i] = delPairs.m_data[delPairs.m_size];
					i--;
					break;
				}
			}
		}
		return;
	}
#ifdef VIBLIVION
	// Key on the full 128-bit sorted (m_a, m_b) pair; the 32-bit reinterpret_cast<uint64*>(&pair) trick reads only m_a on 64-bit.
	struct PairSlot
	{
		hkBroadPhaseHandle* m_a;
		hkBroadPhaseHandle* m_b;
		int m_firstIdx;
		int m_count;
	};
	int capacity = 64;
	while (capacity < newPairs.m_size * 3)
	{
		capacity <<= 1;
	}
	const int mask = capacity - 1;
	const int tableBytes = capacity * static_cast<int>(sizeof(PairSlot));
	PairSlot* slots = static_cast<PairSlot*>(hkMemory::getInstance().allocateChunk(tableBytes, HK_MEMORY_CLASS_ARRAY));
	hkString::memSet(slots, 0, tableBytes);

	for (int i = 0; i < newPairs.m_size; i++)
	{
		hkBroadPhaseHandle* a = newPairs.m_data[i].m_a;
		hkBroadPhaseHandle* b = newPairs.m_data[i].m_b;
		if (a > b)
		{
			hkBroadPhaseHandle* t = a;
			a = b;
			b = t;
		}
		if (a == HK_NULL)
		{
			continue;
		}
		int idx = static_cast<int>(hkHashBroadPhasePair(a, b) & mask);
		while (true)
		{
			PairSlot& slot = slots[idx];
			if (slot.m_a == HK_NULL)
			{
				slot.m_a = a;
				slot.m_b = b;
				slot.m_firstIdx = i;
				slot.m_count = 1;
				break;
			}
			if (slot.m_a == a && slot.m_b == b)
			{
				slot.m_count++;
				newPairs.m_data[i].m_a = HK_NULL;
				break;
			}
			idx = (idx + 1) & mask;
		}
	}

	for (int i = 0; i < delPairs.m_size; i++)
	{
		hkBroadPhaseHandle* a = delPairs.m_data[i].m_a;
		hkBroadPhaseHandle* b = delPairs.m_data[i].m_b;
		if (a > b)
		{
			hkBroadPhaseHandle* t = a;
			a = b;
			b = t;
		}
		if (a == HK_NULL)
		{
			continue;
		}
		int idx = static_cast<int>(hkHashBroadPhasePair(a, b) & mask);
		while (true)
		{
			PairSlot& slot = slots[idx];
			if (slot.m_a == HK_NULL)
			{
				break;
			}
			if (slot.m_a == a && slot.m_b == b)
			{
				if (slot.m_count > 0)
				{
					slot.m_count--;
					if (slot.m_count == 0)
					{
						newPairs.m_data[slot.m_firstIdx].m_a = HK_NULL;
					}
					delPairs.m_size--;
					delPairs.m_data[i] = delPairs.m_data[delPairs.m_size];
					i--;
				}
				break;
			}
			idx = (idx + 1) & mask;
		}
	}

	hkMemory::getInstance().deallocateChunk(slots, tableBytes, HK_MEMORY_CLASS_ARRAY);
#else
	hkPointerMapBase<unsigned __int64> map;
	map.reserve(newPairs.m_size);
	for (int i = 0; i < newPairs.m_size; i++)
	{
		hkBroadPhaseHandlePair pair = newPairs.m_data[i];
		if (pair.m_a > pair.m_b)
		{
			hkBroadPhaseHandle* t = pair.m_a;
			pair.m_a = pair.m_b;
			pair.m_b = t;
		}
		unsigned __int64 key = *reinterpret_cast<unsigned __int64*>(&pair);
		Dummy* it = map.findKey(key);
		if (map.isValid(it))
		{
			unsigned __int64 value = map.getValue(it);
			map.setValue(it, value + 1);
			newPairs.m_data[i].m_a = HK_NULL;
		}
		else
		{
			map.insert(key, (__int64)((i << 16) | 1));
		}
	}
	for (int i = 0; i < delPairs.m_size; i++)
	{
		hkBroadPhaseHandlePair pair = delPairs.m_data[i];
		if (pair.m_a > pair.m_b)
		{
			hkBroadPhaseHandle* t = pair.m_a;
			pair.m_a = pair.m_b;
			pair.m_b = t;
		}
		unsigned __int64 key = *reinterpret_cast<unsigned __int64*>(&pair);
		Dummy* it = map.findKey(key);
		if (map.isValid(it))
		{
			unsigned __int64 value = map.getValue(it);
			if ((int)(value & 0xffff) > 1)
			{
				map.setValue(it, value - 1);
			}
			else
			{
				map.remove(it);
				newPairs.m_data[(int)value >> 16].m_a = HK_NULL;
			}
			delPairs.m_size--;
			delPairs.m_data[i] = delPairs.m_data[delPairs.m_size];
			i--;
		}
	}
#endif
	int count = 0;
	for (int i = 0; i < newPairs.m_size; i++)
	{
		if (newPairs.m_data[i].m_a != HK_NULL)
		{
			newPairs.m_data[count] = newPairs.m_data[i];
			count++;
		}
	}
	newPairs.setSize(count);
}
