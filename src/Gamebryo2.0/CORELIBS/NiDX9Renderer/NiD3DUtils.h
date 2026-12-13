// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DUtils.h).
#ifndef GAMEBRYO_NID3DUTILS_H
#define GAMEBRYO_NID3DUTILS_H

#include <windows.h>
#ifdef VIBLIVION
#include <xmmintrin.h>
#endif

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline int FastFloatToInt(float fValue)
{
#ifdef XENON
    return (int)fValue;
#elif defined(VIBLIVION)
    return _mm_cvtss_si32(_mm_set_ss(fValue));  // fistp equivalent: rounds in the current mode
#else
    int iValue;
    // Donor asm: Gamebryo 1.2 NiD3DUtils.h.
    _asm fld fValue
    _asm fistp iValue
    return iValue;
#endif
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline DWORD F2DW(float fValue)
{
    return *((DWORD*)&fValue);
}

#endif
