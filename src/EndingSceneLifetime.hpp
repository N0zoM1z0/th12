#pragma once
#include "RuntimeWorker.hpp"
#include "Chain.hpp"
#include <stddef.h>

// Ending role follows the initializer's e00.msg/e01.msg/... file selection.
// Field names are reconstruction labels, not recovered original identifiers.
struct EndingSceneAnimationsView
{
    unsigned char unknown000[0x40];
    unsigned int ids[5];
    unsigned char unknown054[0xd0 - 0x54];
    RuntimeWorkerView worker;
    unsigned char unknown0ec[4];
    ~EndingSceneAnimationsView();
};
struct EndingSceneView
{
    unsigned int flags, unknown004;
    ChainElement *updateChain, *drawChain;
    unsigned int unknown010;
    void *scriptData;
    EndingSceneAnimationsView *animations;
    unsigned int unknown01c, unknown020, unknown024;
    ~EndingSceneView();
};
typedef char EndingSceneLayout[(sizeof(EndingSceneView) == 0x28 &&
    offsetof(EndingSceneView, scriptData) == 0x14 &&
    offsetof(EndingSceneView, animations) == 0x18 &&
    sizeof(EndingSceneAnimationsView) == 0xf0 &&
    offsetof(EndingSceneAnimationsView, ids) == 0x40 &&
    offsetof(EndingSceneAnimationsView, worker) == 0xd0) ? 1 : -1];

extern EndingSceneView *g_EndingScene;
// Shared scene-transition word: session teardown writes 1; ending clears it.
extern unsigned int g_EndingAuxiliary;
