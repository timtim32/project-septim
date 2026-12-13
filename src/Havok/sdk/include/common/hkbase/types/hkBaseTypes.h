// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/types/hkBaseTypes.h).
#ifndef HK_BASE_TYPES_H
#define HK_BASE_TYPES_H

#include <stddef.h>
#include <xmmintrin.h>
#ifdef VIBLIVION
#include <intrin.h>
#endif

typedef float hkReal;
typedef double hkDouble64;
typedef signed char hkChar;
typedef signed char hkInt8;
typedef short hkInt16;
typedef int hkInt32;
typedef unsigned char hkUchar;
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
#ifdef VIBLIVION
// x64 port: hkUlong/hkLong hold pointers and hk_size_t sizes new, so they must be 64-bit (LLP64 long is 32).
typedef unsigned __int64 hkUlong;
typedef __int64 hkLong;
#else
typedef unsigned long hkUlong;
typedef long hkLong;
#endif
// User data fields the game stores pointers in (hkShape, hkAction, hkConstraintData, hkConstraintInstance).
#ifdef VIBLIVION
typedef hkLong hkUserDataInt;
typedef hkUlong hkUserDataUint;
#else
typedef int hkUserDataInt;
typedef unsigned int hkUserDataUint;
#endif
typedef __int64 hkInt64;
typedef unsigned __int64 hkUint64;
#ifdef VIBLIVION
typedef size_t hk_size_t;
#else
typedef unsigned int hk_size_t;
#endif
typedef __m128 hkQuadReal;
typedef hkUint16 hkObjectIndex;
typedef hkUint16 hkContactPointId;
#define HK_INVALID_CONTACT_POINT 0xffff
typedef hkReal hkTime;

#define HK_ALIGN(DECL, ALIGNMENT) __declspec(align(ALIGNMENT)) DECL
#define HK_ALIGN16(DECL) __declspec(align(16)) DECL
#define HK_CLASSALIGN(DECL, ALIGNMENT) HK_ALIGN(DECL, ALIGNMENT)
#define HK_CLASSALIGN16(DECL) HK_ALIGN16(DECL)
#define HK_FORCE_INLINE __forceinline
#ifdef VIBLIVION
#define HK_BREAKPOINT(ID) __debugbreak()
#else
#define HK_BREAKPOINT(ID) __asm { int 3 }
#endif
#define HK_DECLARE_REFLECTION() static const struct hkInternalClassMember Members[]; struct DefaultStruct
#define HK_CALL __cdecl
/* Win32 HK_FAST_CALL (hkBaseTypes.h of the Havok source); hk3AxisSweep::begin/endOverlap(CheckMarker) are SIX (static __fastcall) in the x86 PDBs */
#define HK_FAST_CALL __fastcall
#define HK_REAL_MAX 3.402823466e+38f
#define HK_REAL_EPSILON 1.192092896e-07f
static const hkReal HK_REAL_PI = 3.14159265358979f;
#define HK_NULL 0
#if defined(_XBOX)
#define HK_ENDIAN_BIG 1
#else
#define HK_ENDIAN_BIG 0
#endif
#define HK_OFFSET_OF(CLASS, MEMBER) ((int)(hkUlong)&(((CLASS*)0)->MEMBER))
#define HK_PREPROCESSOR_JOIN_TOKEN(A,B) HK_PREPROCESSOR_JOIN_TOKEN2(A,B)
#define HK_PREPROCESSOR_JOIN_TOKEN2(A,B) HK_PREPROCESSOR_JOIN_TOKEN3(A,B)
#define HK_PREPROCESSOR_JOIN_TOKEN3(A,B) A##B
#ifdef VIBLIVION
// x64 port: these pin the x86 retail layouts.
#define HK_COMPILE_TIME_ASSERT(E) typedef char HK_PREPROCESSOR_JOIN_TOKEN(hkCompileTimeAssert, __LINE__)[1]
#else
#define HK_COMPILE_TIME_ASSERT(E) typedef char HK_PREPROCESSOR_JOIN_TOKEN(hkCompileTimeAssert, __LINE__)[(E) ? 1 : -1]
#endif

// Type location src: inferred.
enum hkResult
{
	HK_SUCCESS = 0,
	HK_FAILURE = 1
};

class hkClass;
// hkVariant: formerly an inferred header; Havok 3.x declares it in hkBaseTypes.h.
// Type location src: inferred.
struct hkVariant
{
public:
    void* m_object;  // +0x0. Name src: TDU PDB
    const hkClass* m_class;  // +0x4. Name src: TDU PDB
};


/* hkBool: one byte; the default constructor is empty (Havok's real hkBool does not initialise). */
// Type location src: FNV PDB.
class hkBool
{
	friend class bhkWorld;
	friend class hkBreakableConstraintCinfo;
	friend class hkListAgent;
	friend class hkMeshShape;
	friend class hkNullAgent;
	friend class hkPlaneEquationUtil;
	friend class hkPointToPlaneConstraintData;
	friend class hkStiffSpringConstraintData;
	friend class hkStorageSampledHeightFieldShape;
	friend class hkWorldConstraintUtil;
	friend class hkWorldOperationUtil;
public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkBool() {}
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkBool(bool b) : m_bool(static_cast<char>(b)) {}
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkBool operator==(bool e) const { return static_cast<int>(m_bool) == static_cast<int>(e); }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkBool operator!=(bool e) const { return static_cast<int>(m_bool) != static_cast<int>(e); }
private:
	char m_bool;  // Name src: OR PDB
};

// Type location src: FNV PDB.
template <typename ENUM, typename STORAGE>
class hkEnum
{
public:
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkEnum() {}
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE operator ENUM() const { return static_cast<ENUM>(m_storage); }
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void operator=(ENUM e) { m_storage = static_cast<STORAGE>(e); }
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkBool operator==(ENUM e) const { return m_storage == static_cast<STORAGE>(e); }
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkBool operator!=(ENUM e) const { return m_storage != static_cast<STORAGE>(e); }
	STORAGE m_storage;  // Name src: OR PDB
};

// Type location src: FNV PDB.
template <typename BITS, typename STORAGE>
class hkFlags
{
public:
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkFlags() {}
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkFlags(STORAGE s) : m_storage(s) {}
	// Name src: inferred.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void clear() { m_storage = 0; }
	// Name src: FNV PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void orWith(STORAGE s) { m_storage |= s; }
	// Name src: FNV PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE STORAGE get() const { return m_storage; }
	// Name src: FNV PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkBool anyIsSet(STORAGE s) const { return (m_storage & s) != 0; }
	STORAGE m_storage;  // Name src: FNV PDB
};

#include <hkbase/class/hkFinishLoadedObjectFlag.h>

class hkStatisticsCollector;
class hkOstream;
class hkClass;

// Byte offset helpers.
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename TYPE>
HK_FORCE_INLINE TYPE* HK_CALL hkAddByteOffset(TYPE* base, hkUlong offset) { return reinterpret_cast<TYPE*>(reinterpret_cast<char*>(base) + offset); }
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename TYPE>
HK_FORCE_INLINE const TYPE* HK_CALL hkAddByteOffsetConst(const TYPE* base, hkUlong offset) { return reinterpret_cast<const TYPE*>(reinterpret_cast<const char*>(base) + offset); }
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <typename A, typename B> HK_FORCE_INLINE int hkGetByteOffsetInt(const A* base, const B* pntr) { return (int)((const char*)pntr - (const char*)base); }
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkUlong HK_CALL hkGetByteOffset(const void* base, const void* pntr) { return hkUlong(pntr) - hkUlong(base); }
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE int HK_CALL hkGetByteOffsetInt(const void* base, const void* pntr) { return int(hkGetByteOffset(base, pntr)); }

#endif
