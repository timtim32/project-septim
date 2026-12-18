// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Settings/XINISetting.cpp).
#pragma warning(disable : 4073)
#pragma init_seg(lib)
#include "BSShader/BSShaderAccumulator.h"
#ifdef VIBLIVION_OBSE
#include "OBSE/Hooks.h"
#endif
#ifdef VIBLIVION
#include "Oblivion/Misc/PlayerOptions.h"
#endif
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <io.h>
#include "Oblivion/AI/PlayerCharacter.h"
#include <stdio.h>
#include <string.h>
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Settings/XGameSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/TESDataHandler.h"
#ifdef VIBLIVION
#include "Launcher/ModOverlay.h"
#endif
#include "TESShared/TESFile.h"
#include <windows.h>
#include "TESShared/Settings/XSettingsFile.h"
#include <ctype.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include <intrin.h>
#include <malloc.h>

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A8B10 XB1.2.1 0x821D7A48 PC1.2 0x004A8880 PC1.1 0x004A1350 PC1.0 0x004A14A0 XB1.0 ?.
UInt32 INISettingCollection::GetViewerStrings(NiViewerStringsArray* apStringsA)
{
    UInt32 count;
    apStringsA->Add(NiGetViewerString("INISettings"));
    count = SettingCollectionList<Setting>::GetViewerStrings(apStringsA);
    apStringsA->Add(NiGetViewerString("Total INISettings", count));
    return count;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A83F0 XB1.2.1 ? PC1.2 0x004A8160 PC1.1 0x004A0C70 PC1.0 0x004A0DC0 XB1.0 ?.
void GetRGBA(UInt32 color, UInt32* r, UInt32* g, UInt32* b, UInt32* a)
{
    *r = color >> 24;
    *g = (color >> 16) & 0xFF;
    *b = (color >> 8) & 0xFF;
    *a = color & 0xFF;
}

#ifdef VIBLIVION
// The ini layer (openspec: mod-ini-layer): enabled mods' settings for Oblivion.ini apply over it and are never written
// into it. Only the main Oblivion.ini collection takes part.
static bool IsOblivionIni(const char* apFile)
{
    size_t n = apFile ? strlen(apFile) : 0;
    return n >= 12 && !_stricmp(apFile + n - 12, "oblivion.ini");
}

static void ApplyIniText(Setting& arSetting, const char* apValue)
{
    UInt32 r = 0, g = 0, b = 0, a = 0xFF;
    switch (arSetting.DataType())
    {
    case 6:
        arSetting.operator=(apValue);
        break;
    case 1:
        arSetting.uValue.c = (char)atoi(apValue);
        break;
    case 3:
        arSetting.uValue.i = atoi(apValue);
        break;
    case 5:
        arSetting.uValue.f = (float)atof(apValue);
        break;
    case 7:
    case 8:
        sscanf(apValue, "%u,%u,%u,%u", &r, &g, &b, &a);
        arSetting.uValue.u = MakeRGBA(r, g, b, arSetting.DataType() == 7 ? 0xFF : a);
        break;
    case 0:
        arSetting.uValue.b = atoi(apValue) != 0;
        break;
    default:
        arSetting.uValue.u = (UInt32)strtoul(apValue, 0, 10);
        break;
    }
}

// Whether the setting still holds the mod's value (then the player did not change it in game).
static bool HoldsIniText(Setting& arSetting, const char* apValue)
{
    switch (arSetting.DataType())
    {
    case 6:
        return arSetting.uValue.str && !strcmp(arSetting.uValue.str, apValue);
    case 1:
        return arSetting.uValue.c == (char)atoi(apValue);
    case 3:
        return arSetting.uValue.i == atoi(apValue);
    case 5:
        return fabs(arSetting.uValue.f - (float)atof(apValue)) < 1e-4f;
    case 0:
        return (arSetting.uValue.b != 0) == (atoi(apValue) != 0);
    default:
    {
        Setting::SETTING_TYPE e = arSetting.DataType();
        UInt32 u = arSetting.uValue.u;
        ApplyIniText(arSetting, apValue);
        bool b = arSetting.uValue.u == u;
        arSetting.uValue.u = u;
        (void)e;
        return b;
    }
    }
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A85F0 XB1.2.1 0x821D7B18 PC1.2 0x004A8360 PC1.1 0x004A0D50 PC1.0 0x004A0EA0 XB1.0 ?.
bool INISettingCollection::WriteSetting(Setting& arSetting)
{
    bool bres = false;
    char psubKey[64];
    char pmainKey[64];
    char pbuffer[256];
    if (arSetting.Key())
    {
#ifdef VIBLIVION
        if (IsOblivionIni(pSettingFile))
            if (const char* pMod = modoverlay::IniOverride(arSetting.Key()))
                if (HoldsIniText(arSetting, pMod))
                    return true;   // a mod's value: Oblivion.ini keeps its own
#endif
        bool bOpened = pHandle == 0;
        if (bOpened)
            Open(true);
        if (pHandle)
        {
            Setting::SETTING_TYPE etype = arSetting.DataType();
            MainKey(arSetting, pmainKey);
            SubKey(arSetting, psubKey);
            switch (etype)
            {
            case 6:
                bres = WritePrivateProfileString(pmainKey, psubKey, arSetting.uValue.str, pSettingFile) != 0;
                break;
            case 1:
            case 3:
                sprintf(pbuffer, "%d", arSetting.uValue.i);
                bres = WritePrivateProfileString(pmainKey, psubKey, pbuffer, pSettingFile) != 0;
                break;
            case 5:
                sprintf(pbuffer, "%.4f", arSetting.uValue.f);
                bres = WritePrivateProfileString(pmainKey, psubKey, pbuffer, pSettingFile) != 0;
                break;
            case 7:
            {
                UInt32 r;
                UInt32 g;
                UInt32 b;
                UInt32 a;
                GetRGBA(arSetting.uValue.u, &r, &g, &b, &a);
                sprintf(pbuffer, "%u,%u,%u", r, g, b);
                bres = WritePrivateProfileString(pmainKey, psubKey, pbuffer, pSettingFile) != 0;
                break;
            }
            case 8:
            {
                UInt32 r;
                UInt32 g;
                UInt32 b;
                UInt32 a;
                GetRGBA(arSetting.uValue.u, &r, &g, &b, &a);
                sprintf(pbuffer, "%u,%u,%u,%u", r, g, b, a);
                bres = WritePrivateProfileString(pmainKey, psubKey, pbuffer, pSettingFile) != 0;
                break;
            }
            default:
                sprintf(pbuffer, "%u", arSetting.uValue.u);
                bres = WritePrivateProfileString(pmainKey, psubKey, pbuffer, pSettingFile) != 0;
                break;
            }
        }
        if (bOpened)
            Close();
    }
    return bres;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A8800 XB1.2.1 0x821D7CB8 PC1.2 0x004A8570 PC1.1 0x004A0F50 PC1.0 0x004A10A0 XB1.0 ?.
bool INISettingCollection::ReadSetting(Setting& arSetting)
{
    bool bResult = false;
    char psubKey[64];
    char pmainKey[64];
    char pbuffer[256];
    char sDefault[256];
    char acValue[1024];
    if (arSetting.Key())
    {
#ifdef VIBLIVION
        if (IsOblivionIni(pSettingFile))
            if (const char* pMod = modoverlay::IniOverride(arSetting.Key()))
            {
                ApplyIniText(arSetting, pMod);
                return true;
            }
#endif
        bool bres = pHandle == 0;
        if (bres)
            Open(true);
        if (pHandle)
        {
            Setting::SETTING_TYPE etype = arSetting.DataType();
            MainKey(arSetting, pmainKey);
            SubKey(arSetting, psubKey);
            switch (etype)
            {
            case 6:
            {
#ifdef VIBLIVION
                // only sArchiveList reads past 255 characters: other string settings go into fixed path buffers
                if (!_stricmp(arSetting.Key(), "sArchiveList:Archive"))
                {
                    char acLongValue[0x2000];
                    GetPrivateProfileString(pmainKey, psubKey, arSetting.uValue.str, acLongValue, sizeof(acLongValue), pSettingFile);
                    arSetting.operator=(acLongValue);
                    break;
                }
#endif
                GetPrivateProfileString(pmainKey, psubKey, arSetting.uValue.str, acValue, 0x100, pSettingFile);
                arSetting.operator=(acValue);
                break;
            }
            case 1:
                arSetting.uValue.c = (char)GetPrivateProfileInt(pmainKey, psubKey, *arSetting.GetIntPtr(), pSettingFile);
                break;
            case 3:
                arSetting.uValue.i = GetPrivateProfileInt(pmainKey, psubKey, *arSetting.GetIntPtr(), pSettingFile);
                break;
            case 5:
            {
                sprintf(sDefault, "%f", *arSetting.GetFloatPtr());
                if (GetPrivateProfileString(pmainKey, psubKey, sDefault, pbuffer, 0x100, pSettingFile))
                    bResult = sscanf(pbuffer, "%f", &arSetting.uValue.f) == 1;
                break;
            }
            case 7:
            {
                if (GetPrivateProfileString(pmainKey, psubKey, "", pbuffer, 0x100, pSettingFile))
                {
                    UInt32 r;
                    UInt32 g;
                    UInt32 b;
                    bResult = sscanf(pbuffer, "%u,%u,%u", &r, &g, &b) == 3;
                    arSetting.uValue.u = MakeRGBA(r, g, b, 0xFF);
                }
                break;
            }
            case 8:
            {
                if (GetPrivateProfileString(pmainKey, psubKey, "", pbuffer, 0x100, pSettingFile))
                {
                    UInt32 r;
                    UInt32 g;
                    UInt32 b;
                    UInt32 a;
                    bResult = sscanf(pbuffer, "%u,%u,%u,%u", &r, &g, &b, &a) == 4;
                    arSetting.uValue.u = MakeRGBA(r, g, b, a);
                }
                break;
            }
            case 0:
            {
                UInt32 defaultValue = arSetting.UChar() != 0;
                arSetting.uValue.b = GetPrivateProfileInt(pmainKey, psubKey, defaultValue, pSettingFile) != 0;
                break;
            }
            default:
                arSetting.uValue.u = GetPrivateProfileInt(pmainKey, psubKey, arSetting.uValue.u, pSettingFile);
                break;
            }
        }
        if (bres)
            Close();
    }
    return bResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A83B0 XB1.2.1 0x821D7F90 PC1.2 0x004A8120 PC1.1 0x004A0CB0 PC1.0 0x004A0E00 XB1.0 ?.
bool INISettingCollection::Open(bool abWrite)
{
    pHandle = this;
    return true;
}

// The INI settings. Declared as raw storage: INISettingCollection is abstract in our headers.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A83C0 XB1.2.1 ? PC1.2 0x004A8130 PC1.1 0x004A0C30 PC1.0 0x004A0D80 XB1.0 ?.
UInt32 MakeRGBA(UInt32 r, UInt32 g, UInt32 b, UInt32 a)
{
    return (((((r << 8) | (g & 0xFF)) << 8) | (b & 0xFF)) << 8) | (a & 0xFF);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004A8430 XB1.2.1 0x821D7FA0 PC1.2 0x004A81A0 PC1.1 0x004A0CC0 PC1.0 0x004A0E10 XB1.0 ?.
void INISettingCollection::MainKey(Setting& arSetting, char* apMainKey)
{
    const char* pSection = "MAIN";
    if (!apMainKey)
        return;
    if (arSetting.pKey)
    {
        const char* pColon = strchr(arSetting.pKey, ':');
        if (pColon)
            pSection = pColon + 1;
    }
    strcpy(apMainKey, pSection);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004A8480 XB1.2.1 0x821D8020 PC1.2 0x004A81F0 PC1.1 0x004A0D00 PC1.0 0x004A0E50 XB1.0 ?.
void INISettingCollection::SubKey(Setting& arSetting, char* apSubKey)
{
    if (!apSubKey)
        return;
    *apSubKey = 0;
    const char* pName = arSetting.pKey;
    if (pName)
    {
        const char* pColon = strchr(pName, ':');
        UInt32 uiLength = pColon ? pColon - pName : strlen(pName);
        strncpy(apSubKey, pName, uiLength);
        apSubKey[uiLength] = 0;
    }
}

// FUNCTION PC1.2.1 0x004A84E0 XB1.2.1 ? PC1.2 0x004A8250 PC1.1 0x004A1270 PC1.0 0x004A13C0 XB1.0 ?.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A8530 XB1.2.1 0x821D8218 PC1.2 0x004A82A0 PC1.1 0x004A1290 PC1.0 0x004A13E0 XB1.0 ?.
// FUNCTION PC1.2.1 0x004A8560 XB1.2.1 0x821D81A0 PC1.2 0x004A82D0 PC1.1 0x004A12C0 PC1.0 0x004A1410 XB1.0 ?.
// FUNCTION PC1.2.1 0x004A85A0 XB1.2.1 0x821D8120 PC1.2 0x004A8310 PC1.1 0x004A1300 PC1.0 0x004A1450 XB1.0 ?.
// FUNCTION PC1.2.1 0x004040E0 XB1.2.1 0x8211B2C0 PC1.2 0x004040F0 PC1.1 0x004042C0 PC1.0 0x00404220 XB1.0 ?.
// FUNCTION PC1.2.1 0x00403C20 XB1.2.1 0x8211B2B8 PC1.2 0x00403C30 PC1.1 0x00403DA0 PC1.0 0x00403CF0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0050EC30 XB1.2.1 ? PC1.2 0x0050ED80 PC1.1 0x00506BF0 PC1.0 0x00507070 XB1.0 ?.
template class SettingCollectionList<Setting>;

template <class T>
T SettingT<T>::stCollection;

#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
// Name src: EXE.
// FUNCTION PC1.2.1 0x009E06E0 XB1.2.1 ? PC1.2 0x009E0400 PC1.1 - PC1.0 - XB1.0 ?.
// FUNCTION PC1.2.1 0x00A1AA20 XB1.2.1 ? PC1.2 0x00A1A740 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B07AD8 XB1.2.1 ? PC1.2 0x00B07AD8 PC1.1 - PC1.0 - XB1.0 ? SettingT<LipSynchroSettingCollection>::stCollection. Name src: OR PDB
template LipSynchroSettingCollection SettingT<LipSynchroSettingCollection>::stCollection;
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 0x009E06F0 XB1.2.1 ? PC1.2 0x009E0410 PC1.1 0x009A8810 PC1.0 0x0099F310 XB1.0 ?.
// FUNCTION PC1.2.1 0x00A1AA10 XB1.2.1 ? PC1.2 0x00A1A730 PC1.1 0x009F1100 PC1.0 0x009DFA80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B07BF0 XB1.2.1 ? PC1.2 0x00B07BF0 PC1.1 0x00AF1898 PC1.0 0x00AD9DC0 XB1.0 ? SettingT<INISettingCollection>::stCollection. Name src: OR PDB
template INISettingCollection SettingT<INISettingCollection>::stCollection;

// Declarations of code that stayed in its original file.
void SetThreadName(DWORD dwThreadID, const char* szThreadName);

// Debugger thread-name record (the MSDN SetThreadName idiom).
// Type location src: inferred.
struct THREADNAME_INFO
{
    DWORD dwType;  // Name src: OR PDB
    LPCSTR szName;  // Name src: OR PDB
    DWORD dwThreadID;  // Name src: OR PDB
    DWORD dwFlags;  // Name src: OR PDB
};

// Defined in BSShader/BSShaderAccumulator.cpp.
// Defined in BSShader/BSShaderAccumulator.cpp.
// Defined in BSShader/BSShaderAccumulator.cpp.
// Defined in BSShader/BSShaderAccumulator.cpp.

// Defined in Oblivion/Misc/Main.cpp.
// GLOBAL PC1.2.1 0x00B33394 XB1.2.1 ? PC1.2 0x00B33394 PC1.1 0x00AEAA80 PC1.0 0x00AD5170 XB1.0 ?. Name src: inferred
extern char g_cCDDrive;
// Empty hook called after the loading bar refreshed on the main thread.
// Name src: inferred.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void Main::DoNothing()
{
}

// Free-function callers of the same empty hook.
// Name src: inferred.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void DoNothing()
{
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void DoNothing(UInt32 auiPass)
{
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x004048B0 XB1.2.1 ? PC1.2 0x004048C0 PC1.1 0x00404840 PC1.0 0x004047C0 XB1.0 ?.
void GetAccumulatorStats(UInt32* apuiObjectCount, UInt32* apuiOccludedGeometry, UInt32* apuiTotalTriangles, UInt32* apuiBatchCount, UInt32* apuiAccumTriangles, UInt32* apuiPassBytes, UInt32* apuiOcclusionGeometry, UInt32* apuiOcclusionTriangles, UInt32* apuiWaitForQueryLoops, UInt32* apuiWaitForBoundVolumeQueryLoops, UInt32* apuiWaitForSunQueryFrames)
{
    *apuiObjectCount = g_uiAccumObjectCount;
    *apuiOccludedGeometry = BSShaderAccumulator::lOccludedGeometry;
    *apuiTotalTriangles = BSShaderAccumulator::lTotalTriangles;
    *apuiBatchCount = g_uiAccumBatchCount;
    *apuiAccumTriangles = g_uiAccumTriangleCount;
    *apuiPassBytes = g_uiAccumPassBytes;
    *apuiOcclusionGeometry = BSShaderAccumulator::lOcclusionGeometry;
    *apuiOcclusionTriangles = BSShaderAccumulator::lOcclusionTriangles;
    *apuiWaitForQueryLoops = BSShaderAccumulator::lWaitForQueryLoops;
    *apuiWaitForBoundVolumeQueryLoops = BSShaderAccumulator::lWaitForBoundVolumeQueryLoops;
    *apuiWaitForSunQueryFrames = BSShaderAccumulator::lWaitForSunQueryFrames;
}

// Looks for the game disc in the CD drives; returns whether any CD drive exists.
#ifndef XENON  // no CD drives on Xbox
// Name src: inferred.
// FUNCTION PC1.2.1 0x00404940 XB1.2.1 - PC1.2 0x0040495E PC1.1 0x00404AE0 PC1.0 0x00404AC0 XB1.0 -.
bool FindGameDisc()
{
    char acDrives[0x104];
    char acPath[0x104];
    GetLogicalDriveStringsA(0x200, acDrives);
    bool bHasCDDrive;
    SInt32 iPos = 0;
    g_cCDDrive = bHasCDDrive = false;
    if (acDrives[0])
    {
        do
        {
            if (g_cCDDrive)
                break;
            if (GetDriveTypeA(&acDrives[iPos]) == DRIVE_CDROM)
            {
                sprintf(acPath, "%sOblivionLauncher.exe", &acDrives[iPos]);
                if (!_access(acPath, 0))
                    g_cCDDrive = acDrives[iPos];
                bHasCDDrive = true;
            }
            iPos += strlen(&acDrives[iPos]) + 1;
        } while (acDrives[iPos]);
    }
    return bHasCDDrive;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004A7CB0 XB1.2.1 ? PC1.2 F0x004A7AD0 PC1.1 F0x004A0600 PC1.0 F0x004A0760 XB1.0 ?.
bool INISettingCollection::Close()
{
    pHandle = 0;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A7CB0 XB1.2.1 0x821D73A0 PC1.2 0x004A7AD0 PC1.1 0x004A0600 PC1.0 0x004A0760 XB1.0 ?.
bool GameSettingCollection::Close()
{
    pHandle = 0;
    return true;
}

#ifdef VIBLIVION
// OBSE's SaveIni event around the write, and Original Oblivion's stored values in place of the vanilla ones it holds
// live, so the file keeps the player's own choices (PlayerOptions).
bool INISettingCollection::WriteSettings()
{
#ifdef VIBLIVION_OBSE
    if (pHandle)
        OBSEHooks::SaveIni(false);
#endif
    bool bOwn = this == &SettingT<INISettingCollection>::stCollection;
    if (bOwn)
        PlayerOptions::BeforeIniWrite();
    bool bwritten = SettingCollectionList<Setting>::WriteSettings();
    if (bOwn)
        PlayerOptions::AfterIniWrite();
#ifdef VIBLIVION_OBSE
    if (bwritten)
        OBSEHooks::SaveIni(true);
#endif
    return bwritten;
}
#endif
