// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/PackageList.h).
#ifndef TESSHARED_PACKAGELIST_H
#define TESSHARED_PACKAGELIST_H

#include "TESShared/ActorValue.h"
#include "TESShared/BaseFormComponent.h"
#include "TESShared/BSSimpleList.h"

// Packages of an actor base.
// Type location src: OR PDB.
// CLASS PackageList. Name src: OR PDB
class PackageList
{
#ifdef VIBLIVION_OBSE
    friend struct OBSEAccess;
#endif
public:
    // FUNCTION PC1.2.1 F0x00434920 XB1.2.1 ? PC1.2 F0x00568E90 PC1.1 F0x0055C6E0 PC1.0 F0x0055CD30 XB1.0 ?.
    PackageList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsEmpty() { return listPackages.IsEmpty(); }
    // Returns true when the lists differ.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00568FD0 XB1.2.1 ? PC1.2 0x00568F50 PC1.1 0x0055C740 PC1.0 0x0055CD90 XB1.0 ?.
    bool Compare(PackageList* other);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x004526E0 XB1.2.1 ? PC1.2 F0x004F5EE0 PC1.1 F0x00534DA0 PC1.0 F0x004E5720 XB1.0 ?.
    void FreePackageList();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00568F30 XB1.2.1 ? PC1.2 0x00568EB0 PC1.1 0x0055C700 PC1.0 0x0055CD50 XB1.0 ?.
    void Copy(PackageList* apPackList);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00568F20 XB1.2.1 ? PC1.2 0x00568EA0 PC1.1 0x0055C6F0 PC1.0 0x0055CD40 XB1.0 ?.
    void AddPackage(TESPackage* apPack);
    // Resolves the package form IDs.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00569540 XB1.2.1 0x822C2618 PC1.2 0x005694C0 PC1.1 0x0055CC80 PC1.0 0x0055D2D0 XB1.0 ?.
    void InitItem(TESForm* apOwner);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00569020 XB1.2.1 0x822C2810 PC1.2 0x00568FA0 PC1.1 0x0055C7A0 PC1.0 0x0055CDF0 XB1.0 ?.
    TESPackage* FindCurrentPackage(Actor* apActor);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005692E0 XB1.2.1 0x822C2D90 PC1.2 0x00569260 PC1.1 0x0055CA50 PC1.0 0x0055D0A0 XB1.0 ?.
    void FindMissedPackages(Actor* apActor, BSSimpleList<TESPackage*>* apPacks, float afStartdate, float afhour);

private:
    BSSimpleList<TESPackage*> listPackages; // 00. Name src: OR PDB
};

#endif // TESSHARED_PACKAGELIST_H
