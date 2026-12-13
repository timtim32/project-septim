// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h).
#ifndef GAMEBRYO_NIOBJECTNET_H
#define GAMEBRYO_NIOBJECTNET_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"

class NiExtraData;

// NiObject with a name, time controllers and extra data.
// Type location src: OR PDB.
// CLASS NiObjectNET. Name src: EXE
class NiObjectNET : public NiObject
{
    friend class TESWaterCullingProcess;
    friend UInt32 GetGeometryShaderType(NiGeometry* apGeometry, bool abFlag, bool abSkipPreCache);
    friend class NiCloningProcess;
    friend class bhkWorldObject;
protected:
    // FUNCTION PC1.2.1 0x006FFD30 XB1.2.1 0x825F5998 PC1.2 0x008CB5D0 PC1.1 0x006F1BF0 PC1.0 0x006F1DD0 XB1.0 ?.
    NiObjectNET();
public:
    // Name src: Gamebryo 2.0
    // Type location src: inferred.
    enum CopyType
    {
        COPY_NONE = 0,
        COPY_EXACT = 1,
        COPY_UNIQUE = 2
    };

    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006FFD70 XB1.2.1 0x825F5A00 PC1.2 0x008CB610 PC1.1 0x006F1C40 PC1.0 0x006F1E20 XB1.0 ?.
    virtual ~NiObjectNET();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FFD60 XB1.2.1 ? PC1.2 0x008CB600 PC1.1 0x006F1C30 PC1.0 0x006F1E10 XB1.0 ?.
    NiDeclareRTTI;

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006FFCE0 XB1.2.1 0x825F57C0 PC1.2 0x008CB580 PC1.1 0x006F1BA0 PC1.0 0x006F1D30 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00700050 XB1.2.1 0x825F5830 PC1.2 0x008CB940 PC1.1 0x006F1F80 PC1.0 0x006F2160 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (int -> short; m_uiExtraDataSize -> m_usExtraDataSize).
    // FUNCTION PC1.2.1 0x007000F0 XB1.2.1 0x825F58C8 PC1.2 0x008CB9E0 PC1.1 0x006F2020 PC1.0 0x006F2200 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (SaveFixedString -> SaveCString; m_kName -> m_pcName).
    // FUNCTION PC1.2.1 0x00700460 XB1.2.1 0x825F5E20 PC1.2 0x008CBD50 PC1.1 0x006F23A0 PC1.0 0x006F2580 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (m_uiExtraDataSize -> m_usExtraDataSize; unsigned int -> UInt16; m_uiExtraDataSize -> m_usExtraDataSize).
    // FUNCTION PC1.2.1 0x00700200 XB1.2.1 0x825F6088 PC1.2 0x008CBAF0 PC1.1 0x006F2150 PC1.0 0x006F2330 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00700540 XB1.2.1 0x825F6210 PC1.2 0x008CBE30 PC1.1 0x006F2470 PC1.0 0x006F2650 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FFE10 XB1.2.1 0x825F4C78 PC1.2 0x008CB6B0 PC1.1 0x006F1CE0 PC1.0 0x006F1EC0 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00700160 XB1.2.1 0x825F5F90 PC1.2 0x008CBA50 PC1.1 0x006F2080 PC1.0 0x006F2260 XB1.0 ?.
    virtual void PostLinkObject(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006FFFD0 XB1.2.1 ? PC1.2 0x008CB8C0 PC1.1 0x006F1F10 PC1.0 0x006F20F0 XB1.0 ?.
    void RemoveAllControllers();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x006FFE60 XB1.2.1 0x825F5C50 PC1.2 0x008CB700 PC1.1 0x006F1D30 PC1.0 0x006F1F10 XB1.0 ?.
    void PrependController(NiTimeController* pkControl);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FFE90 XB1.2.1 0x825F5CA8 PC1.2 0x008CB780 PC1.1 0x006F1DB0 PC1.0 0x006F1F90 XB1.0 ?.
    void RemoveController(NiTimeController* pkControl);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FF420 XB1.2.1 0x825F4D08 PC1.2 0x008CACC0 PC1.1 0x006F1340 PC1.0 0x006F14D0 XB1.0 ?.
    void SetName(const char* pcName);
    // Donor-compatible name/controller accessors.  Oblivion stores the name
    // as an owned C string rather than NiFixedString, so the return type is
    // the target representation.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetName() const { return m_pcName; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTimeController* GetControllers() const { return m_spControllers; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x00478300 XB1.2.1 0x825F57A8 PC1.2 0x008CB730 PC1.1 F0x0055EE90 PC1.0 0x00470FB0 XB1.0 ?.
    void SetControllers(NiTimeController* pkControl);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00700010 XB1.2.1 0x825F5DB0 PC1.2 0x008CB900 PC1.1 0x006F1F40 PC1.0 0x006F2120 XB1.0 ?.
    NiTimeController* GetController(const NiRTTI* pkRTTI) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetExtraDataSize() const { return m_usExtraDataSize; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiExtraData* GetExtraDataAt(UInt16 index) const
    {
        return m_ppkExtra[index];
    }
    // Name & locals src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FF480 XB1.2.1 0x825F4D88 PC1.2 0x008CAD20 PC1.1 0x006F13C0 PC1.0 0x006F1550 XB1.0 ?.
    void DeleteExtraData(UInt16 usExtraDataIndex);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FFBE0 XB1.2.1 0x825F5658 PC1.2 0x008CB480 PC1.1 0x006F1AC0 PC1.0 0x006F1C50 XB1.0 ?.
    bool RemoveExtraDataAt(UInt16 usExtraDataIndex);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FFAC0 XB1.2.1 0x825F5508 PC1.2 0x008CB360 PC1.1 0x006F1990 PC1.0 0x006F1B20 XB1.0 ?.
    bool RemoveExtraData(const char* pcKey);
    // Name & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FFC60 XB1.2.1 0x825F5700 PC1.2 0x008CB500 PC1.1 0x006F1B30 PC1.0 0x006F1CC0 XB1.0 ?.
    void RemoveAllExtraData();
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FF570 XB1.2.1 0x825F4EC0 PC1.2 0x008CAE10 PC1.1 0x006F1470 PC1.0 0x006F1600 XB1.0 ?.
    bool InsertExtraData(NiExtraData* pkExtra);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FF820 XB1.2.1 0x825F51D0 PC1.2 0x008CB0C0 PC1.1 0x006F1700 PC1.0 0x006F1890 XB1.0 ?.
    bool AddExtraData(const char* pcKey, NiExtraData* pkExtra);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FF8A0 XB1.2.1 0x825F5280 PC1.2 0x008CB140 PC1.1 0x006F1790 PC1.0 0x006F1920 XB1.0 ?.
    bool AddExtraData(NiExtraData* extra);
    // Name & locals src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006FF760 XB1.2.1 0x825F5108 PC1.2 0x008CB000 PC1.1 0x006F1630 PC1.0 0x006F17C0 XB1.0 ?.
    bool SetExtraDataSize(UInt16 usSize);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006FF9C0 XB1.2.1 0x825F53C8 PC1.2 0x008CB260 PC1.1 0x006F1880 PC1.0 0x006F1A10 XB1.0 ?.
    NiExtraData* GetExtraData(const char* pcKey) const;

    // GLOBAL PC1.2.1 0x00B3F600 XB1.2.1 ? PC1.2 0x00BA4500 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
    static NiCriticalSection ExtraDataCrit;
#ifdef VIBLIVION
public:   // TES sets the copy type directly
#else
protected:
#endif
    // Default copy type and name suffix of the cloning process.
    // GLOBAL PC1.2.1 0x00B3F580 XB1.2.1 ? PC1.2 0x00BA4480 PC1.1 0x00B019C0 PC1.0 0x00AE7D40 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static CopyType ms_eCopyType;
    // GLOBAL PC1.2.1 0x00B25648 XB1.2.1 ? PC1.2 0x00B2C2B8 PC1.1 0x00AE4D6C PC1.0 0x00ACF75C XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static char ms_cAppendCharacter;

    char* m_pcName;                  // 08 owned C string. Name src: Gamebryo 1.2.2.6
    NiPointer<NiTimeController> m_spControllers; // 0C. Name src: Gamebryo 1.2.2.6
    union
    {
        NiExtraData** m_ppkExtra;    // 10. Name src: Gamebryo 1.2.2.6
        NiExtraData* m_pkLegacyExtra; // 10 temporary link in pre-5.0.0.11 streams. Name src: inferred
    };
    UInt16 m_usExtraDataSize;   // 14. Name src: Gamebryo 2.3.0.1
    UInt16 m_usMaxSize;         // 16. Name src: Gamebryo 2.3.0.1
public:
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // Guards the extra data in 1.0 and 1.1 (the 1.0 NiObjectNET ctor initializes it at 0x80;
    // every NiAVObject member sits 0xE8 bytes later). Removed by 1.2.
    mutable NiCriticalSection m_kCriticalSection; // 80. Name src: inferred
#endif

protected:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00700300 XB1.2.1 0x825F5AA0 PC1.2 0x008CBBF0 PC1.1 0x006F2280 PC1.0 0x006F2460 XB1.0 ?.
    void CopyMembers(NiObjectNET* pkDest, NiCloningProcess& kCloning);

public:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static char GetDefaultAppendCharacter();

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static CopyType GetDefaultCopyType();

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetDefaultAppendCharacter(char cAppendCharacter);

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetDefaultCopyType(CopyType eCopyType);
};

// Name src: Gamebryo 1.2
#define NiGetController(classname, pkObjectNET) \
    ((classname*) pkObjectNET->GetController(&classname::ms_RTTI))

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline char NiObjectNET::GetDefaultAppendCharacter()
{
    return ms_cAppendCharacter;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiObjectNET::CopyType NiObjectNET::GetDefaultCopyType()
{
    return ms_eCopyType;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiObjectNET::SetDefaultAppendCharacter(char cAppendCharacter)
{
    ms_cAppendCharacter = cAppendCharacter;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiObjectNET::SetDefaultCopyType(CopyType eCopyType)
{
    ms_eCopyType = eCopyType;
}

#endif
