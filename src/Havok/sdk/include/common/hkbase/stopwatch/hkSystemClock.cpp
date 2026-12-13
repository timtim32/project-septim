// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkbase/hkSystemClock.obj).

#include <hkbase/singleton/hkSingleton.h>
#include <hkbase/stopwatch/impl/hkWindowsSystemClock.h>
#include <new>
#if !defined(XENON) && defined(_WIN32)
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(union _LARGE_INTEGER*);
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(union _LARGE_INTEGER*);
#endif

/* emitting the vtable through a placement construction also emits the scalar deleting destructor */
// FUNCTION PC1.2.1 0x008BB3F0 XB1.2.1 ? PC1.2 0x0079DF50 PC1.1 0x00838B60 PC1.0 0x00838A60 XB1.0 ?.

// Name src: Havok 5.1.
// FUNCTION PC1.2.1 0x00945BD0 XB1.2.1 0x828711A8 PC1.2 0x0079DF80 PC1.1 0x00838B90 PC1.0 0x00838A90 XB1.0 ?.
hkReferencedObject* HK_CALL hkSystemClockcreate()
{
	return new hkWindowsSystemClock();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00945A30 XB1.2.1 ? PC1.2 0x0079DDB0 PC1.1 0x008389C0 PC1.0 0x008388C0 XB1.0 ?.
hkUint64 hkWindowsSystemClock::getTickCounter()
{
#ifdef VIBLIVION
	return __rdtsc();
#else
	unsigned __int64 value;
	__asm
	{
		push ebx
		pop ebx
		rdtsc
		mov dword ptr [value], eax
		mov dword ptr [value+4], edx
	}
	return value;
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00945A50 XB1.2.1 0x82871038 PC1.2 0x0079DDD0 PC1.1 0x008389E0 PC1.0 0x008388E0 XB1.0 ?.
hkUint64 hkWindowsSystemClock::getTicksPerSecond()
{
	static hkUint64 frequency = 0;
	if (frequency == 0)
	{
		hkUint64 ticks;
		hkUint64 performanceTicks;
		hkUint64 ticks2;
		hkUint64 performanceTicks2;
		double minimumFactor = 1e6f;

		for (int iteration = 0; iteration < 10; ++iteration)
		{
			ticks = getTickCounter();
			QueryPerformanceCounter(reinterpret_cast<union _LARGE_INTEGER*>(&performanceTicks));

			volatile int work = 1;
			for (int index = 0; index < 5000; ++index)
			{
				work += work * work;
			}

			ticks2 = getTickCounter();
			QueryPerformanceCounter(reinterpret_cast<union _LARGE_INTEGER*>(&performanceTicks2));
			QueryPerformanceFrequency(reinterpret_cast<union _LARGE_INTEGER*>(&frequency));

			hkUint64 difference = ticks2 - ticks;
			hkUint64 performanceDifference = performanceTicks2 - performanceTicks;
			double factor = double(difference) / double(performanceDifference);
			if (factor < minimumFactor)
			{
				minimumFactor = factor;
			}
		}
		frequency = hkUint64(minimumFactor * frequency);
	}
	return frequency;
}

// GLOBAL PC1.2.1 0x00BA94E8 XB1.2.1 0x82AED994 PC1.2 0x00B9DEE8 PC1.1 0x00B68754 PC1.0 0x00B4EAD4 XB1.0 ? hkSingleton<hkSystemClock>::s_instance. Name src: OR PDB
template<> hkSystemClock* hkSingleton<hkSystemClock>::s_instance = HK_NULL;

// Name src: Havok 5.1.
// FUNCTION PC1.2.1 0x00A159D0 XB1.2.1 ? PC1.2 0x00A03B20 PC1.1 F0x009ED8E0 PC1.0 F0x009DC290 XB1.0 ?.
static hkSingletonInitNode hkSingletonRegisterhkSystemClock(&hkSystemClockcreate, (void**)&hkSingleton<hkSystemClock>::s_instance);
