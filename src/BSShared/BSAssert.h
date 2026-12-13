// File src: inferred.
#ifndef BSSHARED_BSASSERT_H
#define BSSHARED_BSASSERT_H

#include "OblivionVersion.h"

// 1.0.228 keeps release asserts as calls to an empty handler, passed (0, source file, line); 188 call
// sites. 1.1 and later compile them out.
// The line is the original source line from the 1.0 call site, not this tree's.
// Gamebryo's own release libraries compile asserts out (VIBLIVION_GAMEBRYO_LIB, set per path by tools/cl71.sh).
#if OBLIVION_VERSION < OBLIVION_1_1_425 && !defined(VIBLIVION_GAMEBRYO_LIB)
// Name src: inferred
int BSAssertHandler(int aiUnused, const char* apFile, int aiLine);
#define BS_ASSERT_LINE(cond, file, line) if (!(cond)) BSAssertHandler(0, file, line)
// The failure branch of a check whose other branch carries on (`if (!ok) BS_ASSERT_FAIL(...); else ...`).
#define BS_ASSERT_FAIL(file, line) BSAssertHandler(0, file, line)
// A few sites pass a message instead of 0 (TESTerrainLODManager::CreateGrass).
#define BS_ASSERT_MSG(cond, msg, file, line) if (!(cond)) BSAssertHandler((int)(msg), file, line)
#else
#define BS_ASSERT_LINE(cond, file, line) ((void)0)
#define BS_ASSERT_FAIL(file, line) ((void)0)
#define BS_ASSERT_MSG(cond, msg, file, line) ((void)0)
#endif

#endif
