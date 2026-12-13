#pragma once
#include "Chain.hpp"
#include "RuntimeWorker.hpp"
#include "ScriptViewerSelectionStorage.hpp"

struct SoundTestMenuView
{
    SoundTestMenuView();
    ~SoundTestMenuView();
    int RegisterTasks();
    unsigned int stateFlags, unknown004;
    ChainElement *updateChain, *drawChain;
    RuntimeWorkerView worker;
    unsigned int unknown02c;
    int state;
    ScriptViewerSelectionStorage choices, sounds, unusedSelection;
};
typedef char SoundTestMenuLayout[(
    offsetof(SoundTestMenuView, worker) == 0x10 &&
    offsetof(SoundTestMenuView, state) == 0x30 &&
    offsetof(SoundTestMenuView, choices) == 0x34 &&
    offsetof(SoundTestMenuView, sounds) == 0x10c &&
    offsetof(SoundTestMenuView, unusedSelection) == 0x1e4 &&
    sizeof(SoundTestMenuView) == 0x2bc) ? 1 : -1];

int __stdcall UpdateSoundTestMenu(SoundTestMenuView *self);
int __stdcall DrawSoundTestMenu(SoundTestMenuView *self);
int __fastcall SoundTestUpdateCallback(void *context);
int __fastcall SoundTestDrawCallback(void *context);
