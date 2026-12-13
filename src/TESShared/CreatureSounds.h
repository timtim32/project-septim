// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/CreatureSounds.h).
#ifndef TESSHARED_CREATURESOUNDS_H
#define TESSHARED_CREATURESOUNDS_H

#include "TESShared/ActorValue.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESAttackDamageForm.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESModelList.h"
#include "TESShared/TESTexture.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/TESCreatureDef.h"

// Type location src: OR PDB.
// CLASS CreatureSounds. Name src: OR PDB
class CreatureSounds
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    // FUNCTION PC1.2.1 0x005196D0 XB1.2.1 ? PC1.2 0x00519930 PC1.1 0x0050E920 PC1.0 0x0050EDE0 XB1.0 ?.
    CreatureSounds();
    // FUNCTION PC1.2.1 0x00519B40 XB1.2.1 0x82268040 PC1.2 0x00519DA0 PC1.1 0x0050EDE0 PC1.0 0x0050F320 XB1.0 ?.
    ~CreatureSounds();
    // Clears the sounds of one type.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00519810 XB1.2.1 0x82267E60 PC1.2 0x00519A70 PC1.1 0x0050EA70 PC1.0 0x0050EF90 XB1.0 ?.
    void FreeCreatureSoundList(CREATURE_SOUND_TYPE aeType);
    // Deletes every sound entry of one sound type list.
    // Name src: OR PDB
    // Adds a sound of one type.
    struct Sound;
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00519880 XB1.2.1 0x82268040 PC1.2 0x00519AE0 PC1.1 0x0050EAF0 PC1.0 0x0050F010 XB1.0 ?.
    void AddCreatureSound(CREATURE_SOUND* sound, CREATURE_SOUND_TYPE soundType);
    // Picks a sound of one type by chance.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00519900 XB1.2.1 ? PC1.2 0x00519B60 PC1.1 0x0050EC00 PC1.0 0x0050F140 XB1.0 ?.
    const TESSound* PickCreatureSound(CREATURE_SOUND_TYPE aeType);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00519AD0 XB1.2.1 0x822682A8 PC1.2 0x00519D30 PC1.1 0x0050EB80 PC1.0 0x0050F0C0 XB1.0 ?.
    const char* PickCreatureSoundFile(CREATURE_SOUND_TYPE aeType);
    // Copies the sounds of another array, or clears them.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00519B70 XB1.2.1 0x822682A8 PC1.2 0x00519DD0 PC1.1 0x0050EE00 PC1.0 0x0050F340 XB1.0 ?.
    void Copy(CreatureSounds* apCopy);
    // Whether the sounds differ.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00519780 XB1.2.1 ? PC1.2 0x005199E0 PC1.1 0x0050E9D0 PC1.0 0x0050EEF0 XB1.0 ?.
    bool Compare(CreatureSounds* other);
    // Writes the sound subrecords.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00519700 XB1.2.1 0x82267B28 PC1.2 0x00519960 PC1.1 0x0050E950 PC1.0 0x0050EE70 XB1.0 ?.
    void Save();
    // Reads a sound subrecord (CSDI or CSDC).
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00519960 XB1.2.1 0x82267C48 PC1.2 0x00519BC0 PC1.1 0x0050EC70 PC1.0 0x0050F1B0 XB1.0 ?.
    bool LoadCreatureSound(TESFile* apFile, CREATURE_SOUND_TYPE aeType, TESCreature* apOwner);

protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<CREATURE_SOUND*>* GetCreatureSoundList(CREATURE_SOUND_TYPE aeType);

public:
    // Heap copy of a sound entry.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void CopyCreatureSound(CREATURE_SOUND* apCopyTo, CREATURE_SOUND* apCopyFrom);

protected:
    BSSimpleList<CREATURE_SOUND*>* pSoundListArray[10];          // 00 per sound type. Name src: OR PDB
};

#endif // TESSHARED_CREATURESOUNDS_H
