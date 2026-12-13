// File src: TDU PDB (/build/code/hkxbox360_physicsonly/obj/xenon-net_7-1/havok_2_client/release/hkconstraintsolver/hkSolverCheck.obj).
// Validation.

#include <string.h>
#include <hkbase/hkBase.h>
#ifndef VIBLIVION  /* x64 port: use the CRT's own declaration */
extern "C" char* HK_CALL strncat(char*, const char*, unsigned int);
#endif

extern "C" void HK_CALL hkErrorMessage(const char* text);

extern const char* HK_KEYCODE;      /* "CLIENT_Ph_Bethesda_Oblivion..." */
// GLOBAL PC1.2.1 0x00A95BF8 XB1.2.1 ? PC1.2 0x00A799D0 PC1.1 0x00A4A9D4 PC1.0 0x00A39E2C XB1.0 ?. Name src: OR PDB
extern const unsigned int HK_KEYVALUE;
// GLOBAL PC1.2.1 0x00A9DE44 XB1.2.1 ? PC1.2 0x00A81D2C PC1.1 0x00A64A34 PC1.0 0x00A53E1C XB1.0 ?. Name src: inferred
extern const unsigned int hkKeycode_productKeys[3] = { 0x72E6EF51, 0x6E453245, 0x4CAEA74A };
// GLOBAL PC1.2.1 0x00B30124 XB1.2.1 ? PC1.2 0x00B25F34 PC1.1 0x00AE7468 PC1.0 0x00AD1E58 XB1.0 ?. Name src: inferred
const char* hkComponentStrings[5] = { "Constraint Solver", "Ragdoll Technology", "Vehicles", "Continuous Physics", "MOPP(tm) Mesh Compressor" };
int hkKeycode_getTime();

// Scans to the next '.' field separator; 0 when the keycode ends first.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline const char* hkKeycode_skip(const char* s)
{
	while (*s != '.')
	{
		if (*s == 0)
		{
			return 0;
		}
		s++;
	}
	return s;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009246E0 XB1.2.1 0x8284BAA0 PC1.2 0x0077C9D0 PC1.1 0x0081CFD0 PC1.0 0x0081CF70 XB1.0 ?.
/* Validates HK_KEYCODE against the three product keys; reports an unlicensed
   Prime component, a Prime key used with a non-Prime keycode, or an expired/invalid key. */
extern "C" bool processFlyingColors(int sourceComponent)
{
	const bool expiring = (HK_KEYVALUE >> 31) & 1;
	for (int product = 0; product < 3; product++)
	{
		const unsigned int productKey = hkKeycode_productKeys[product];
		const char* p = hkKeycode_skip(HK_KEYCODE);
		if (!p)
		{
			hkErrorMessage("Havok Physics evaluation key has expired or is invalid.\nPlease contact Havok.com for an extension.\nNo simulation possible.");
			return 0;
		}
		if (strstr(p, "Prime") && sourceComponent)
		{
			char buf[255];
			buf[0] = 0;
			const char* header = "The following component is not enabled in Havok Prime:\n\n\t\t";
			strncat(buf, header, strlen(header) < 0xfe - strlen(buf) ? strlen(header) : 0xfe - strlen(buf));
			// the length clamp is computed from the header, not from the name being appended
			strncat(buf, hkComponentStrings[sourceComponent], strlen(header) < 0xfe - strlen(buf) ? strlen(header) : 0xfe - strlen(buf));
			hkErrorMessage(buf);
		}
		const char* q = hkKeycode_skip(p + 1);
		if (!q)
		{
			hkErrorMessage("Havok Physics evaluation key has expired or is invalid.\nPlease contact Havok.com for an extension.\nNo simulation possible.");
			return 0;
		}
		const char* r = q + 1;
		if (expiring)
		{
			const unsigned int expiry = (HK_KEYVALUE & 0x7fffffff) ^ productKey;
			const int now = hkKeycode_getTime();
			if ((int)expiry > now&& (int)(expiry - now) < 0xed4e00)
			{
				goto valid;
			}
		}
		else
		{
			unsigned int hash = 0;
			while (*r)
			{
				r++;
				hash = hash * 23 + *r;
			}
			if (HK_KEYVALUE == ((hash ^ productKey) & 0x7fffffff))
			{
				goto valid;
			}
		}
		continue;
valid:
		if (sourceComponent && product == 2)
		{
			hkErrorMessage("Product mismatch: Prime keyvalue detected in non prime keycode.\nPlease check your keycode or contact your Havok Account Manager.");
			return 0;
		}
		return 1;
	}
	hkErrorMessage("Havok Physics evaluation key has expired or is invalid.\nPlease contact Havok.com for an extension.\nNo simulation possible.");
	return 0;
}
