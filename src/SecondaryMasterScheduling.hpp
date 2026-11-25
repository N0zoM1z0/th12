#pragma once
#include "SecondaryMasterLifecycle.hpp"
#include "StageTween.hpp"

// Only the state prefix and flag access used by the master tick are reviewed.
// This is not an actor allocation or a reconstructed actor implementation.
struct SecondaryActorStateView
{
    unsigned char unknown000[0x16b8];
    union
    {
        unsigned int flags;
        struct
        {
            unsigned int unknownLow : 24;
            unsigned int destroyRequested : 1;
            unsigned int unknownHigh : 7;
        } bits;
    };
};
struct SecondaryMasterTickActorView : SecondaryActorDeleteView
{
    unsigned char unknown004[0x1040 - 4];
    SecondaryActorStateView state;
};
typedef char SecondaryMasterTickStateOffset[
    (offsetof(SecondaryMasterTickActorView, state) == 0x1040) ? 1 : -1];
typedef char SecondaryMasterTickFlagsOffset[
    (offsetof(SecondaryActorStateView, flags) == 0x16b8) ? 1 : -1];

int __stdcall UpdateSecondaryActorState(SecondaryActorStateView *state);
int __stdcall UpdateSecondaryMasterActors(SecondaryMasterView *master);
int __fastcall SecondaryMasterUpdateCallback(void *context);
int __fastcall SecondaryMasterDrawCallback(void *context);
SecondaryMasterActorNodeView *__cdecl ReadSecondaryHost068();
void __fastcall StoreSecondaryHostSlot01C(SecondaryActorDeleteView *actor, int index);
void __fastcall StoreSecondaryHostSlot040(AnimationFileView *file, int index);
