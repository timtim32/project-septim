// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/debugutil/hkMonitorStream.inl).

#if defined(XENON)
// Xbox 360: the game reads time0 with mftb and time1 as the high dword of a 64-bit counter reached through a .data
// pointer. Name inferred.
extern volatile hkUint64* g_pHkXenonTimeCounter;

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
HK_FORCE_INLINE void hkMonitorStream::TimerCommand::setTime()
{
	m_time0 = hkUint32(__mftb());
	m_time1 = hkUint32(*g_pHkXenonTimeCounter >> 32);
}
#else
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 - PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 -.
HK_FORCE_INLINE void hkMonitorStream::TimerCommand::setTime()
{
#ifdef VIBLIVION
	m_time0 = (hkUint32)__rdtsc();
#else
	hkUint32 stamp;
	__asm
	{
		rdtsc
		mov stamp, eax
	}
	m_time0 = stamp;
#endif
}
#endif
