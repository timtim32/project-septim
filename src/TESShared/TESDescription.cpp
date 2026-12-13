// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESDescription.cpp).
#include <malloc.h>
#ifdef VIBLIVION_OBSE
class TESDescription;
const char* OBSE_GetDescriptionOverride(TESDescription* desc);   // Commands_MiscForms.cpp
#endif
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"

// GLOBAL PC1.2.1 0x00B33C04 XB1.2.1 0x82AEF834 PC1.2 0x00B33C04 PC1.1 0x00AEDD44 PC1.0 0x00AD7A8C XB1.0 ?. Name src: OR PDB
TESDescription* TESDescription::pCurrentDescription;

// FUNCTION PC1.2.1 0x0046A400 XB1.2.1 0x821918D8 PC1.2 0x0046A2C0 PC1.1 0x00464210 PC1.0 0x00464260 XB1.0 ?.
TESDescription::TESDescription()
{
    TESDescription::cDescription.Free();
    TESDescription::pCurrentDescription = 0;
    lFileOffset = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046A360 XB1.2.1 0x82191938 PC1.2 0x0046A220 PC1.1 0x00464080 PC1.0 0x004640D0 XB1.0 ?.
void TESDescription::InitializeDataComponent()
{
    TESDescription::cDescription.Free();
    TESDescription::pCurrentDescription = 0;
    lFileOffset = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0046A700 XB1.2.1 ? PC1.2 0x0046A5C0 PC1.1 0x004640B0 PC1.0 0x00464100 XB1.0 ?.
void TESDescription::Save()
{
    SaveDescriptionData(this, DESC_ID);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046A440 XB1.2.1 0x82191988 PC1.2 0x0046A300 PC1.1 0x00463F00 PC1.0 0x00463F50 XB1.0 ?.
void TESDescription::SaveDescriptionData(TESDescription* apDesc, CHUNK_ID aiChunk)
{
    if (!apDesc)
        return;
    if (apDesc->GetDescriptionLength())
    {
        TESForm::AddChunk(aiChunk, apDesc->GetDescription(0, DESC_ID), (apDesc->GetDescriptionLength() + 1));
    }
    else
    {
        char empty = 0;
        TESForm::AddChunk(aiChunk, &empty, 1);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046A390 XB1.2.1 ? PC1.2 0x0046A250 PC1.1 0x00463EE0 PC1.0 0x00463F30 XB1.0 ?.
void TESDescription::LoadDescriptionData(TESDescription* apDesc, TESFile* apFile)
{
    if (apDesc && apFile)
        apDesc->lFileOffset = apFile->GetOffset();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0046A3B0 XB1.2.1 0x82191A78 PC1.2 0x0046A270 PC1.1 0x004640C0 PC1.0 0x00464110 XB1.0 ?.
void TESDescription::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESDescription* pCopy = dynamic_cast<TESDescription*>(apCopyFC);
    if (pCopy)
    {
        TESDescription::cDescription.Set(pCopy->GetDescription(0, DESC_ID), 0);
        lFileOffset = pCopy->lFileOffset;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046A4E0 XB1.2.1 0x82191B10 PC1.2 0x0046A3A0 PC1.1 0x00463F90 PC1.0 0x00463FE0 XB1.0 ?.
bool TESDescription::CompareComponent(BaseFormComponent* apCompareFC)
{
    TESDescription* pCompare = dynamic_cast<TESDescription*>(apCompareFC);
    if (!pCompare)
        return true;
    // Both descriptions load into the same cache, so the lengths compared here
    // are always the same string.
    BSStringT<char>& text = TESDescription::cDescription;
    if (GetDescriptionLength() || pCompare->GetDescriptionLength())
    {
        if (GetDescriptionLength() != pCompare->GetDescriptionLength())
            return true;
        if (text.Compare(pCompare->GetDescription(0, DESC_ID), false) != 0)
            return true;
    }
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046A710 XB1.2.1 0x82191CA0 PC1.2 0x0046A5D0 PC1.1 0x00464250 PC1.0 0x004642A0 XB1.0 ?.
const char* TESDescription::GetDescription(TESForm* apForm, CHUNK_ID aeChunk)
{
#ifdef VIBLIVION_OBSE
    // OBSE's SetDescription
    if (const char* poverride = OBSE_GetDescriptionOverride(this))
    {
        cDescription.Set(poverride, 0);
        pCurrentDescription = this;
        return cDescription.m_data ? cDescription.m_data : "";
    }
#endif
    if (!pDataHandler->GetSaveLoad())
    {
        if (!apForm)
            apForm = dynamic_cast<TESForm*>(this);
        LoadDescription(apForm, aeChunk);
    }
    // The original returns the shared buffer directly and substitutes the
    // engine's EmptyString only when the cache pointer is null.  Keep this
    // branch explicit so the decompiler does not hide it inside BSStringT<char>::c_str().
    return TESDescription::cDescription.m_data ? TESDescription::cDescription.m_data : "";
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0046A5F0 XB1.2.1 0x82191D30 PC1.2 0x0046A4B0 PC1.1 0x00464110 PC1.0 0x00464160 XB1.0 ?.
void TESDescription::LoadDescription(TESForm* apForm, CHUNK_ID aeChunk)
{
    if (!apForm)
        return;
    if (TESDescription::pCurrentDescription == this && TESDescription::cDescription.Length())
        return;
    TESDescription::pCurrentDescription = this;
    TESDescription::cDescription.Set(0, 0);
    TESFile* pfile = apForm->GetFile(-1);
    if (!pfile || !lFileOffset)
        return;
    TESFile* source = pfile->GetThreadSafeFile();
    if (!source->SetOffset(this->lFileOffset))
        return;
    ENUM_FORM_ID eForm = source->GetTESForm();
    if ((UInt8)eForm != formEnumString[apForm->GetFormType()].cFormID)
        return;
    do
    {
        CHUNK_ID chunkid = source->GetTESChunk();
        if (chunkid == aeChunk)
        {
            char* pMessage = (char*)_alloca(source->GetChunkSize());
            source->GetChunkData(pMessage, 0);
            TESDescription::cDescription.Set(pMessage, 0);
            return;
        }
    } while (source->NextChunk());
}

// GLOBAL PC1.2.1 0x00B33C08 XB1.2.1 ? PC1.2 0x00B33C08 PC1.1 0x00AEDD80 PC1.0 0x00AD7A90 XB1.0 ?. Name src: OR PDB
BSStringT<char> TESDescription::cDescription;
