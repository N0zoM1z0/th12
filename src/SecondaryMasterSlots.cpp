#include "SecondaryMasterScheduling.hpp"

SecondaryMasterActorNodeView *__cdecl ReadSecondaryHost068()
{
    return g_SecondaryMaster->first;
}

void __fastcall StoreSecondaryHostSlot01C(SecondaryActorDeleteView *actor, int index)
{
    SecondaryActorDeleteView **slots = &g_SecondaryMaster->slot01c;
    slots[index] = actor;
}

void __fastcall StoreSecondaryHostSlot040(AnimationFileView *file, int index)
{
    AnimationFileView **slots = &g_SecondaryMaster->actorFile;
    slots[index] = file;
}
