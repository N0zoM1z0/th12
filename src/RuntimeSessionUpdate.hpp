#pragma once
#include "RuntimeSessionLifetime.hpp"

// Independent physical projection of the existing 78h runtime session. Keep
// its lifetime declaration and historical exact contexts unchanged.
struct RuntimeSessionUpdateView
{
    unsigned int stateFlags,unknown004;
    ChainElement *updateChain,*drawChain;
    StageTimerView time;
    unsigned char unknown024[0x60-0x24];
    unsigned int flags;
    unsigned char unknown064[0x78-0x64];
    int Update();
};
typedef char RuntimeSessionUpdateLayout[(
    offsetof(RuntimeSessionUpdateView,time)==0x10 &&
    offsetof(RuntimeSessionUpdateView,flags)==0x60 &&
    sizeof(RuntimeSessionUpdateView)==sizeof(SecondaryDialogueSessionView))?1:-1];

int __fastcall RuntimeSessionUpdateCallback(void *context);
void __cdecl ClearSessionOwnedNodes();

// Complete independent owners still to reconstruct: replay preparation43C590,
// host suspension41D560 and score/extend update420E70. No substitute bodies.
void __cdecl PrepareRuntimeSessionReplay();
void __cdecl UpdateRuntimeSessionScore();
