#pragma once
#include "HintData.hpp"
#include "CameraVector.hpp"
#include "Chain.hpp"

// Independent physical display projection. The loader's list-only projection
// remains unchanged; the complete nominal owner declaration is unproved.
struct HintDisplayOwnerView
{
    unsigned int flags, unknown004;
    ChainElement *updateChain, *drawChain;
    int elapsed, baseElapsed;
    HintListLink primary[8], secondary[8];
    int previousBase;
    unsigned int ids[10];
    CameraVector positions[10];
    float widths[10];
    int cursor;
    HintDisplayOwnerView();
};
typedef char HintDisplayLayout[(offsetof(HintDisplayOwnerView, primary) == 0x18 &&
    offsetof(HintDisplayOwnerView, secondary) == 0x78 &&
    offsetof(HintDisplayOwnerView, previousBase) == 0xd8 &&
    offsetof(HintDisplayOwnerView, ids) == 0xdc &&
    offsetof(HintDisplayOwnerView, positions) == 0x104 &&
    offsetof(HintDisplayOwnerView, widths) == 0x17c &&
    offsetof(HintDisplayOwnerView, cursor) == 0x1a4 &&
    sizeof(HintDisplayOwnerView) == 0x1a8) ? 1 : -1];

int __stdcall PublishReadyHints(HintListLink *first, HintDisplayOwnerView *owner);
int __stdcall UpdateHintDisplay(HintDisplayOwnerView *owner);
extern HintDisplayOwnerView *g_HintDisplayOwner;
void __stdcall PauseHintDisplay(HintDisplayOwnerView *owner);
int __fastcall HintDisplayUpdateCallback(void *context);
int __fastcall HintDisplayDrawCallback(void *context);
