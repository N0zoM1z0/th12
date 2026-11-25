#pragma once
#include "SecondaryProgramExtension.hpp"
#include "SecondaryScriptValues.hpp"

// Declaration-only actor interface: the reviewed global-access slots precede
// the actual virtual deleting-destructor slot at +14h. No game body is supplied.
struct SecondaryActorDeleteView : SecondaryGlobalInterface
{
    virtual ~SecondaryActorDeleteView();
};
struct SecondaryMasterActorNodeView
{
    SecondaryActorDeleteView *actor;
    SecondaryMasterActorNodeView *next;
};
typedef char SecondaryMasterActorNextOffset[
    (offsetof(SecondaryMasterActorNodeView, next) == 4) ? 1 : -1];

void __stdcall PrepareSecondaryMasterDestruction(SecondaryMasterView *self);
void __stdcall DestroySecondaryMaster(SecondaryMasterView *self);
SecondaryMasterView *__stdcall CreateSecondaryMaster(const char *filename);
void __cdecl DeleteSecondaryMaster();
