// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkMath/hkMath.h).
#ifndef HK_MATH_H
#define HK_MATH_H
#include <hkbase/types/hkBaseTypes.h>
#include <hkmath/basetypes/hkAabb.h>
#include <hkmath/basetypes/hkMotionState.h>
#include <hkmath/linear/hkMatrix3.h>
#include <hkmath/linear/hkQuaternion.h>
#include <hkmath/linear/hkRotation.h>
#include <hkmath/linear/hkSweptTransform.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4.h>
#ifdef XENON
#include <hkmath/linear/impl/hkAltivecVector4.inl>
#else
#include <hkmath/linear/impl/hkSseVector4.inl>
#endif
#include <hkmath/linear/hkVector4.inl>
#include <math.h>

namespace hkMath
{
	int HK_CALL hkFloatToInt(hkReal r);
	hkReal HK_CALL hkFloor(hkReal r);
	hkBool HK_CALL equal(hkReal a, hkReal b, hkReal epsilon);
	hkReal HK_CALL asin(hkReal r);
#ifndef XENON  /* Xbox 360: impl/hkAltivecMathTypes.inl */
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 - PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 -.
	HK_FORCE_INLINE hkReal sqrtInverse(hkReal r) { return 1.0f / static_cast<hkReal>(::sqrt(r)); }
	/* Havok SDK win32 hkToIntFast: x87 fistp in the current rounding mode */
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 - PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 -.
	HK_FORCE_INLINE int HK_CALL hkToIntFast(const hkReal r)
	{
#ifdef VIBLIVION
		// x64 port: cvtss2si rounds in the current SSE mode, as fistp did in the x87 one.
		return _mm_cvtss_si32(_mm_set_ss(r));
#else
		int i;
		_asm {
			fld r
			fistp i
		}
		return i;
#endif
	}
#endif
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	template <typename T> HK_FORCE_INLINE T min2(T a, T b) { return a < b ? a : b; }
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	template <typename T> inline T max2(T a, T b) { return a > b ? a : b; }
	// Name & args src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	inline hkReal clamp(hkReal r, hkReal mn, hkReal mx) { return r < mn ? mn : (r > mx ? mx : r); }
	float HK_CALL atan2fApproximation(float x, float y);
}

#include <hkmath/linear/impl/hkFpuQuaternion.inl>
#endif
