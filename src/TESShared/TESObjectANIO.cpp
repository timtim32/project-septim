// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObjectANIO.cpp).
#include <malloc.h>
#include "TESShared/TESFile.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESObjectANIO.h"

// FUNCTION PC1.2.1 0x004B4170 XB1.2.1 ? PC1.2 0x004B3EB0 PC1.1 0x004AB890 PC1.0 0x004ABA80 XB1.0 ?.
TESObjectANIO::~TESObjectANIO()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x004B4280 XB1.2.1 0x821E5DC0 PC1.2 0x004B3FC0 PC1.1 0x004ABAD0 PC1.0 0x004ABCC0 XB1.0 ?.
// FUNCTION PC1.2.1 0x004B4300 XB1.2.1 0x821E5988 PC1.2 0x004B4040 PC1.1 0x004ABAE0 PC1.0 0x004ABCD0 XB1.0 ?.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B41F0 XB1.2.1 0x821E5CC8 PC1.2 0x004B3F30 PC1.1 0x004ABA40 PC1.0 0x004ABC30 XB1.0 ?.
void TESObjectANIO::Copy(TESForm* apCopy)
{
    TESObjectANIO* panimObj = dynamic_cast<TESObjectANIO*>(apCopy);
    if (panimObj)
    {
        CopyAllComponents(apCopy);
        pIdleAnim = panimObj->pIdleAnim;
    }
}

// FUNCTION PC1.2.1 0x004B4290 XB1.2.1 ? PC1.2 0x004B3FD0 PC1.1 0x004AB830 PC1.0 0x004ABA20 XB1.0 ?.
TESObjectANIO::TESObjectANIO()
{
    SetFormType(ANIO_ID);
    pIdleAnim = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B4320 XB1.2.1 0x821E59F8 PC1.2 0x004B4060 PC1.1 0x004ABB00 PC1.0 0x004ABCF0 XB1.0 ?.
void TESObjectANIO::InitItem()
{
    if (!GetInitialized())
    {
        TESForm* form;
        if (pIdleAnim)
        {
            AddCompileIndex(*(UInt32*)&this->pIdleAnim, GetFile(-1));
#ifdef VIBLIVION
            bool bFound = false;
            {
                TESForm::ScopedAllFormsLock kAllFormsLock;
                bFound = TESForm::allForms.GetAt((UInt32)(uintptr_t)pIdleAnim, form);
            }
            if (bFound)
#else
            if (TESForm::allForms.GetAt((UInt32)(uintptr_t)pIdleAnim, form))
#endif
                pIdleAnim = dynamic_cast<TESIdleForm*>(form);
            else
                pIdleAnim = 0;
        }
        SetInitialized(1);
    }
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B43A0 XB1.2.1 0x821E5AD8 PC1.2 0x004B40E0 PC1.1 0x004AB900 PC1.0 0x004ABAF0 XB1.0 ?.
bool TESObjectANIO::Load(TESFile* apFile)
{
    if ((UInt8)apFile->GetTESForm() != ANIO_ID)
        return false;
    LoadForm(apFile);
    for (SInt32 echunkid = apFile->GetTESChunk(); echunkid; echunkid = apFile->GetTESChunk())
    {
        switch (echunkid)
        {
        case 'ATAD':
            {
                UInt32 itempint = 0;
                LoadData(apFile, &itempint, 4);
                pIdleAnim = (TESIdleForm*)(uintptr_t)itempint;
            }
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'LDOM':
        case 'BDOM':
        case 'TDOM':
            TESModel::LoadModelChunk(this, apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B44A0 XB1.2.1 0x821E5C50 PC1.2 0x004B41E0 PC1.1 0x004AB9F0 PC1.0 0x004ABBE0 XB1.0 ?.
void TESObjectANIO::Save()
{
    StartForm();
    TESModel::Save(MODL_ID, MODB_ID, MODT_ID);
    if (pIdleAnim)
    {
        UInt32 iid = this->pIdleAnim->GetFormID();
        SaveData(&iid, 4);
    }
    CloseForm();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B4230 XB1.2.1 0x821E5D28 PC1.2 0x004B3F70 PC1.1 0x004ABA80 PC1.0 0x004ABC70 XB1.0 ?.
bool TESObjectANIO::Compare(TESForm* apCompare)
{
    TESObjectANIO* pcomp = dynamic_cast<TESObjectANIO*>(apCompare);
    if (!pcomp)
        return true;
    else if (CompareAllComponents(pcomp))
        return true;
    else
        return pIdleAnim != pcomp->pIdleAnim ? true : false;
}
