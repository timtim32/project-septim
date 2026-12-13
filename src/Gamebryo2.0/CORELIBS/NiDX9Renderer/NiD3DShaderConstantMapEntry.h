// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DShaderConstantMapEntry.h).
#ifndef GAMEBRYO_NID3DSHADERCONSTANTMAPENTRY_H
#define GAMEBRYO_NID3DSHADERCONSTANTMAPENTRY_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderAttributeDesc.h"
#include "Types.h"

// Type location src: Gamebryo 1.2.2.6.
// CLASS NiD3DShaderConstantMapEntry. Name src: EXE
class NiD3DShaderConstantMapEntry : public NiRefObject
{
public:
    // Type location src: Gamebryo 1.2.2.6.
    enum Mapping
    {
        SCME_MAP_CONSTANT = 0x10000000, SCME_MAP_DEFINED = 0x20000000,
        SCME_MAP_ATTRIBUTE = 0x30000000, SCME_MAP_GLOBAL = 0x40000000,
        SCME_MAP_OPERATOR = 0x50000000, SCME_MAP_OBJECT = 0x60000000,
        SCME_MAP_MASK = 0xF0000000
    };

    // FUNCTION PC1.2.1 0x009A84B0 XB1.2.1 0x829D7EE0 PC1.2 0x008BD950 PC1.1 0x00933630 PC1.0 0x00933130 XB1.0 ?.
    NiD3DShaderConstantMapEntry();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiD3DShaderConstantMapEntry(const char* key, UInt32 flags, UInt32 extra, UInt32 shaderRegister, UInt32 registerCount, UInt32 dataSize = 0, UInt32 dataStride = 0, void* data = 0, bool copyData = false);
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x829D7FA8 PC1.2 - PC1.1 0x00933C80 PC1.0 0x00933780 XB1.0 ?.
    virtual ~NiD3DShaderConstantMapEntry();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetKey() const { return m_pszKey; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetInternal() const { return m_uiInternal; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFlags() const { return m_uiFlags; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetExtra() const { return m_uiExtra; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetObjectType() const
    {
        UInt32 uiIndex = (m_uiFlags >> 8) & 0xFF;
        if (!ms_bObjectTablesInitialized)
            InitializeObjectTables();
        return ms_auiObjectTypeMap[uiIndex];
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetShaderRegister() const { return m_uiShaderRegister; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetRegisterCount() const { return m_uiRegisterCount; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetVariableName() const { return m_pszVariableName; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetDataSize() const { return m_uiDataSize; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetDataStride() const { return m_uiDataStride; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void* GetDataSource() const { return m_pvDataSource; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsGlobal() const { return (m_uiFlags & SCME_MAP_MASK) == SCME_MAP_GLOBAL; }
    // The attribute type is the low byte of the flags, translated through
    // the lazily initialised lookup table.
    // Type location src: Gamebryo 1.2.2.6.
    enum AttributeType
    {
        ATTRIB_TYPE_UNDEFINED = 0, ATTRIB_TYPE_BOOL = 1,
        ATTRIB_TYPE_STRING = 2, ATTRIB_TYPE_UNSIGNEDINT = 3,
        ATTRIB_TYPE_FLOAT = 4, ATTRIB_TYPE_POINT2 = 5, ATTRIB_TYPE_POINT3 = 6,
        ATTRIB_TYPE_POINT4 = 7, ATTRIB_TYPE_MATRIX3 = 8, ATTRIB_TYPE_MATRIX4 = 9,
        ATTRIB_TYPE_COLOR = 10, ATTRIB_TYPE_TEXTURE = 11
    };
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiShaderAttributeDesc::AttributeType GetAttributeType() const
    {
        UInt32 uiFlags = m_uiFlags;
        if (!ms_bAttributeTablesInitialized)
            InitializeAttributeTables();
        return (NiShaderAttributeDesc::AttributeType)ms_auiAttributeTypeMap[uiFlags & 0xFF];
    }

    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007832B0 XB1.2.1 0x825ECF98 PC1.2 0x008AE2F0 PC1.1 0x006E8060 PC1.0 0x006E81C0 XB1.0 ?.
    bool IsBool() const { return (GetAttributeType() == NiShaderAttributeDesc::ATTRIB_TYPE_BOOL); }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007832E0 XB1.2.1 0x825ECFF8 PC1.2 0x008AE320 PC1.1 0x006E8090 PC1.0 0x006E81F0 XB1.0 ?.
    bool IsUnsignedInt() const { return (GetAttributeType() == NiShaderAttributeDesc::ATTRIB_TYPE_UNSIGNEDINT); }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00783310 XB1.2.1 0x825ED058 PC1.2 0x008AE350 PC1.1 0x006E80C0 PC1.0 0x006E8220 XB1.0 ?.
    bool IsFloat() const { return (GetAttributeType() == NiShaderAttributeDesc::ATTRIB_TYPE_FLOAT); }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00783340 XB1.2.1 0x825ED0B8 PC1.2 0x008AE380 PC1.1 0x006E80F0 PC1.0 0x006E8250 XB1.0 ?.
    bool IsPoint2() const { return (GetAttributeType() == NiShaderAttributeDesc::ATTRIB_TYPE_POINT2); }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00783370 XB1.2.1 0x825ED118 PC1.2 0x008AE3B0 PC1.1 0x006E8120 PC1.0 0x006E8280 XB1.0 ?.
    bool IsPoint3() const { return (GetAttributeType() == NiShaderAttributeDesc::ATTRIB_TYPE_POINT3); }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007833A0 XB1.2.1 0x825ED178 PC1.2 0x008AE3E0 PC1.1 0x006E8150 PC1.0 0x006E82B0 XB1.0 ?.
    bool IsPoint4() const { return (GetAttributeType() == NiShaderAttributeDesc::ATTRIB_TYPE_POINT4); }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00782DE0 XB1.2.1 0x825EC958 PC1.2 0x008AE410 PC1.1 0x006E7A30 PC1.0 0x006E7B90 XB1.0 ?.
    bool IsMatrix3() const { return (GetAttributeType() == NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX3); }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00782E10 XB1.2.1 0x825EC9B8 PC1.2 0x008AE440 PC1.1 0x006E7A60 PC1.0 0x006E7BC0 XB1.0 ?.
    bool IsMatrix4() const { return (GetAttributeType() == NiShaderAttributeDesc::ATTRIB_TYPE_MATRIX4); }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007833D0 XB1.2.1 0x825ED1D8 PC1.2 0x008AE470 PC1.1 0x006E8180 PC1.0 0x006E82E0 XB1.0 ?.
    bool IsColor() const { return (GetAttributeType() == NiShaderAttributeDesc::ATTRIB_TYPE_COLOR); }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00783C70 XB1.2.1 0x825EE8F8 PC1.2 0x008BD7A0 PC1.1 0x006E8A20 PC1.0 0x006E8B80 XB1.0 ?.
    static void InitializeAttributeTables();
    // GLOBAL PC1.2.1 0x00B428D8 XB1.2.1 ? PC1.2 0x00BA3CD0 PC1.1 0x00B00EF8 PC1.0 0x00AE7278 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static UInt32 ms_auiAttributeTypeMap[14];
    // GLOBAL PC1.2.1 0x00B4294C XB1.2.1 ? PC1.2 0x00BA3D44 PC1.1 0x00B00F6C PC1.0 0x00AE72EC XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static UInt8 ms_aucAttributeIndexMap[14];
    // GLOBAL PC1.2.1 0x00B4295B XB1.2.1 ? PC1.2 0x00BA3D53 PC1.1 0x00B00F7B PC1.0 0x00AE72FB XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static bool ms_bAttributeTablesInitialized;
    // Object attribute tables (2.0): object type and its flag bits.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00783D70 XB1.2.1 0x825EE9F8 PC1.2 0x008BD8A0 PC1.1 0x006E8B20 PC1.0 0x006E8C80 XB1.0 ?.
    static void InitializeObjectTables();
    // GLOBAL PC1.2.1 0x00B42914 XB1.2.1 ? PC1.2 0x00BA3D0C PC1.1 0x00B00F34 PC1.0 0x00AE72B4 XB1.0 ?. Name src: inferred
    static UInt32 ms_auiObjectTypeMap[9];
    // GLOBAL PC1.2.1 0x00B42938 XB1.2.1 0x82A84D1C PC1.2 0x00BA3D30 PC1.1 0x00B00F58 PC1.0 0x00AE72D8 XB1.0 ?. Name src: inferred
    static UInt16 ms_ausObjectFlagMap[9];
    // GLOBAL PC1.2.1 0x00B4295C XB1.2.1 ? PC1.2 0x00BA3D54 PC1.1 0x00B00F7C PC1.0 0x00AE72FC XB1.0 ?. Name src: inferred
    static bool ms_bObjectTablesInitialized;
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x009A2450 XB1.2.1 0x829CF5D8 PC1.2 0x008AD580 PC1.1 0x008B26A0 PC1.0 0x008B1B50 XB1.0 ?.
    static UInt32 GetObjectType(UInt32 flags);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x009A8520 XB1.2.1 0x829D8030 PC1.2 0x008BD9C0 PC1.1 0x009336A0 PC1.0 0x009331A0 XB1.0 ?.
    void SetKey(const char* key);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x009A85C0 XB1.2.1 0x829D8110 PC1.2 0x008BDA60 PC1.1 0x00933730 PC1.0 0x00933230 XB1.0 ?.
    void SetVariableName(const char* name);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+(unsigned char*); -;assert(m_pvDataSource)).
    // FUNCTION PC1.2.1 0x009A23F0 XB1.2.1 0x829CF568 PC1.2 0x008AD520 PC1.1 0x008B2640 PC1.0 0x008B1AF0 XB1.0 ?.
    void SetData(UInt32 size, UInt32 stride, void* data, bool copyData);

    bool m_bActive;             // 08. Name src: inferred
    char* m_pszKey;             // 0C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiInternal;        // 10. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiFlags;           // 14. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiExtra;           // 18. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiShaderRegister;  // 1C. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiRegisterCount;   // 20. Name src: Gamebryo 1.2.2.6
    char* m_pszVariableName;    // 24. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiDataSize;        // 28. Name src: Gamebryo 1.2.2.6
    UInt32 m_uiDataStride;      // 2C. Name src: Gamebryo 1.2.2.6
    void* m_pvDataSource;       // 30. Name src: Gamebryo 1.2.2.6
    bool m_bOwnData;            // 34. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetExtra(unsigned int uiExtra);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetShaderRegister(unsigned int uiShaderRegister);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRegisterCount(unsigned int uiRegisterCount);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetRegisterInfo(unsigned int& uiShaderRegister,
            unsigned int& uiRegisterCount, const char*& pszVariableName) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRegisterInfo(unsigned int uiShaderRegister, 
            unsigned int uiRegisterCount, const char* pszVariableName);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetData(unsigned int& uiDataSize, unsigned int& uiDataStride, 
            void*& pvDataSource) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetInternal(unsigned int uiInternal);

public:
    // Donor API declarations (NiD3DShaderConstantMapEntry; Gamebryo 2.3.0.1 / 1.2.2.6).
    // Type location src: Gamebryo 1.2.2.6.
    enum Position { SCME_POS_X = 0x01000000, SCME_POS_Y = 0x02000000, SCME_POS_Z = 0x04000000, SCME_POS_W = 0x08000000, SCME_POS_XY = 0x03000000, SCME_POS_ZW = 0x0C000000, SCME_POS_XYZ = 0x07000000, SCME_POS_XYZW = 0x0F000000, SCME_POS_MASK = 0x0F000000, };
    // Type location src: Gamebryo 1.2.2.6.
    enum OperatorType { SCME_OPERATOR_MULTIPLY = 0x10000000, SCME_OPERATOR_DIVIDE = 0x20000000, SCME_OPERATOR_ADD = 0x30000000, SCME_OPERATOR_SUBTRACT = 0x40000000, SCME_OPERATOR_MASK = 0xF0000000, SCME_OPERATOR_RESULT_INVERSE = 0x01000000, SCME_OPERATOR_RESULT_TRANSPOSE = 0x02000000, SCME_OPERATOR_RESULT_MASK = 0x0F000000, SCME_OPERATOR_ENTRY1_MASK = 0x00000FFF, SCME_OPERATOR_ENTRY2_MASK = 0x00FFF000, SCME_OPERATOR_ENTRY2_SHIFT = 12 };
    enum { SCME_ATTRIB_TYPE_MASK = 0x000000FF };
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFlags(unsigned int uiFlags);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsConstant() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsDefined() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsAttribute() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsOperator() const;
    bool IsString() const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x009A32B0 XB1.2.1 0x829D0590 PC1.2 0x008AE4A0 PC1.1 0x008B35A0 PC1.0 0x008B2B60 XB1.0 ?.
    bool IsTexture() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static unsigned int GetAttributeMask();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static unsigned char GetAttributeFlags(UInt32 eType);
    static void InitializeTable();
    static bool ms_bTableInitialized;
};

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+(unsigned char*); -;assert(m_pvDataSource)).
// FUNCTION PC1.2.1 0x009A23F0 XB1.2.1 0x829CF568 PC1.2 0x008AD520 PC1.1 0x008B2640 PC1.0 0x008B1AF0 XB1.0 ?.
inline void NiD3DShaderConstantMapEntry::SetData(UInt32 uiDataSize,
    UInt32 uiDataStride, void* pvDataSource, bool bCopyData)
{
    m_uiDataSize = uiDataSize;
    m_uiDataStride = uiDataStride;

    if (bCopyData)
    {
        m_bOwnData = true;
        delete [] (unsigned char*)m_pvDataSource;
#ifdef VIBLIVION
        // Port fix: D3D reads whole 16-byte registers (up to a 4-register matrix); zero-pad instead of over-reading.
        UInt32 uiAlloc = (uiDataSize + 15) & ~15u;
        if (uiAlloc < 64)
            uiAlloc = 64;
        m_pvDataSource = new unsigned char[uiAlloc];
        memset(m_pvDataSource, 0, uiAlloc);
#else
        m_pvDataSource = new unsigned char[uiDataSize];
#endif
        memcpy(m_pvDataSource, pvDataSource, uiDataSize);
    }
    else
    {
        m_bOwnData = false;
        m_pvDataSource = pvDataSource;
    }
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiD3DShaderConstantMapEntry::SetFlags(unsigned int uiFlags)
{
    m_uiFlags = uiFlags;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiD3DShaderConstantMapEntry::GetAttributeMask()
{
    return SCME_ATTRIB_TYPE_MASK;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned char NiD3DShaderConstantMapEntry::GetAttributeFlags(
    UInt32 eType)
{
    return ms_aucAttributeIndexMap[eType];
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiD3DShaderConstantMapEntry::IsConstant() const
{
    return (m_uiFlags & SCME_MAP_MASK) == SCME_MAP_CONSTANT;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiD3DShaderConstantMapEntry::IsDefined() const
{
    return (m_uiFlags & SCME_MAP_MASK) == SCME_MAP_DEFINED;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiD3DShaderConstantMapEntry::IsAttribute() const
{
    return (m_uiFlags & SCME_MAP_MASK) == SCME_MAP_ATTRIBUTE;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiD3DShaderConstantMapEntry::IsOperator() const
{
    return (m_uiFlags & SCME_MAP_MASK) == SCME_MAP_OPERATOR;
}
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiD3DShaderConstantMapEntry::SetExtra(unsigned int uiExtra)
{
    m_uiExtra = uiExtra;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiD3DShaderConstantMapEntry::SetShaderRegister(
    unsigned int uiShaderRegister)
{
    m_uiShaderRegister = uiShaderRegister;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiD3DShaderConstantMapEntry::SetRegisterCount(
    unsigned int uiRegisterCount)
{
    m_uiRegisterCount = uiRegisterCount;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiD3DShaderConstantMapEntry::GetRegisterInfo(
    unsigned int& uiShaderRegister, unsigned int& uiRegisterCount, 
    const char*& pszVariableName) const
{
    uiShaderRegister = m_uiShaderRegister;
    uiRegisterCount = m_uiRegisterCount;
    pszVariableName = m_pszVariableName;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiD3DShaderConstantMapEntry::SetRegisterInfo(
    unsigned int uiShaderRegister, unsigned int uiRegisterCount, 
    const char* pszVariableName)
{
    m_uiShaderRegister = uiShaderRegister;
    m_uiRegisterCount = uiRegisterCount;
    SetVariableName(pszVariableName);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiD3DShaderConstantMapEntry::GetData(unsigned int& uiDataSize, 
    unsigned int& uiDataStride, void*& pvDataSource) const
{
    uiDataSize = m_uiDataSize;
    uiDataStride = m_uiDataStride;
    pvDataSource = m_pvDataSource;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiD3DShaderConstantMapEntry::SetInternal(unsigned int uiInternal)
{
    m_uiInternal = uiInternal;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x009A8520 XB1.2.1 0x829D8030 PC1.2 0x008BD9C0 PC1.1 0x009336A0 PC1.0 0x009331A0 XB1.0 ?.
inline void NiD3DShaderConstantMapEntry::SetKey(const char* key)
{
    if (key && key[0])
    {
        size_t length = strlen(key) + 1;
        if (m_pszKey && strlen(m_pszKey) < length)
        {
            delete[] m_pszKey;
            m_pszKey = 0;
        }
        if (!m_pszKey)
            m_pszKey = new char[length];
        NiStrcpy(m_pszKey, length, key);
    }
    else
    {
        // This is likely a very bad thing...
        delete [] m_pszKey;
        m_pszKey = 0;
    }
}

#endif
