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

// Replay preparation43C590 and score/extend420E70 have separate source/contexts
// in ReplaySessionPreparation.cpp and RuntimeSessionScore.cpp. Host suspension
//41D560 remains an unsourced dependency.
void __cdecl PrepareRuntimeSessionReplay();
void __cdecl UpdateRuntimeSessionScore();
