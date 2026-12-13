// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/Win32/NiMath.inl).
// Inline functions of NiMath.h; included at the end of it, like Gamebryo's NiMath.inl.

#include "OblivionVersion.h"

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiSqrt(float fValue)
{
    return float(sqrt(fValue));
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiRand() { return rand(); }

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0053D480 XB1.2.1 ? PC1.2 0x0053D4F0 PC1.1 0x00531DE0 PC1.0 0x00532390 XB1.0 ?.
inline float NiSymmetricRandom()
{
    int value = rand();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    return value * (2.0f / 32767.0f) - 1.0f;
#else
    return static_cast<float>((static_cast<double>(value) + value) /
        32767.0 - 1.0);
#endif
}

#ifdef XENON  // the Xbox emitters call the game's Mersenne Twister draw
float RandomFloat0To1();
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
inline float NiUnitRandom()
{
    return RandomFloat0To1();
}
#else
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 - PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 -.
inline float NiUnitRandom()
{
    return float(rand()) / float(RAND_MAX);
}
#endif

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiAbs(float fValue)
{
    return (float)fabs(fValue);
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiASin(float fValue)
{
    if (-1.0f < fValue)
    {
        if (fValue < 1.0f)
            return (float)asin(fValue);
        return NI_HALF_PI;
    }
    return -NI_HALF_PI;
}

// Gamebryo 1.2.2.6 Win32 NiMath.inl.
// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiACos(float fValue)
{
    if (-1.0f < fValue)
    {
        if (fValue < 1.0f)
            return float(acos(fValue));
        else
            return 0.0f;
    }
    else
    {
        return NI_PI;
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiATan(float fValue) { return float(atan(fValue)); }

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiATan2(float fY, float fX) { return float(atan2(fY, fX)); }

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiCos(float fRadians) { return float(cos(fRadians)); }

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiExp(float fValue) { return float(exp(fValue)); }

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiFmod(float fX, float fY) { return float(fmod(fX, fY)); }

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiLog(float fValue) { return float(log(fValue)); }

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiPow(float fBase, float fExponent) { return float(pow(fBase, fExponent)); }

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00537770 XB1.2.1 ? PC1.2 0x00537690 PC1.1 0x006C7280 PC1.0 0x006C7160 XB1.0 ?.
inline float NiSign(float fValue)
{
    return (fValue > 0.0f ? +1.0f : (fValue < 0.0f ? -1.0f : 0.0f));
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiSin(float fRadians) { return float(sin(fRadians)); }

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82287A60 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiSinCos(float fRadians, float& fSin, float& fCos)
{
#if defined(XENON) || defined(VIBLIVION)
    // No x87 on the PowerPC or in x64 code: the library sin and cos.
    fSin = (float)sin(fRadians);
    fCos = (float)cos(fRadians);
#else
    float s, c;
    // Donor asm: Gamebryo 2.3 NiMath.inl NiSinCos.
    __asm fld fRadians
    __asm fsincos
    __asm fstp c
    __asm fstp s

    fSin = s;
    fCos = c;
#endif
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiSqr(float fValue) { return fValue * fValue; }

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x004AC760 XB1.2.1 ? PC1.2 0x004AC470 PC1.1 0x004A4B80 PC1.0 0x004A4CD0 XB1.0 ?.
inline float NiMin(float fA, float fB)
{
    return (fA < fB) ? fA : fB;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x004AC790 XB1.2.1 ? PC1.2 0x004AC4A0 PC1.1 0x00753B10 PC1.0 0x004A4CF0 XB1.0 ?.
inline float NiMax(float fA, float fB)
{
    return (fA > fB) ? fA : fB;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiMin(int iA, int iB)
{
    return (iA < iB) ? iA : iB;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiMax(int iA, int iB)
{
    return (iA > iB) ? iA : iB;
}

