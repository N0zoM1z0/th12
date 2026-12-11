#pragma once
#include "RuntimeWorker.hpp"
#include "Chain.hpp"
#include "StageScript.hpp"
#include <stddef.h>

// Ending role follows the initializer's e00.msg/e01.msg/... file selection.
// Field names are reconstruction labels, not recovered original identifiers.
struct EndingSceneTimer : StageTimerView
{
    EndingSceneTimer() { flags &= ~1u; }
};
struct AnimationDocumentView;
struct EndingSceneAnimationsView
{
    unsigned int unknown000;
    EndingSceneTimer time, scriptTime, waitTime;
    unsigned int ids[5];
    unsigned char *instruction;
    unsigned char unknown058[0x70 - 0x58];
    const char *pendingFilename;
    unsigned int stateFlags;
    int textLine;
    unsigned int textColor;
    AnimationDocumentView *files[4];
    unsigned int effectIds[16];
    RuntimeWorkerView worker;
    int pendingFileSlot;
    EndingSceneAnimationsView(unsigned char *script);
    ~EndingSceneAnimationsView();
};
struct EndingSceneView
{
    unsigned int flags, unknown004;
    ChainElement *updateChain, *drawChain;
    unsigned int unknown010;
    void *scriptData;
    EndingSceneAnimationsView *animations;
    int scriptIndex;
    unsigned int endingFlags;
    int frame;
    EndingSceneView();
    ~EndingSceneView();
};
typedef char EndingSceneLayout[(sizeof(EndingSceneView) == 0x28 &&
    offsetof(EndingSceneView, scriptData) == 0x14 &&
    offsetof(EndingSceneView, animations) == 0x18 &&
    sizeof(EndingSceneAnimationsView) == 0xf0 &&
    offsetof(EndingSceneAnimationsView, ids) == 0x40 &&
    offsetof(EndingSceneAnimationsView, instruction) == 0x54 &&
    offsetof(EndingSceneAnimationsView, stateFlags) == 0x74 &&
    offsetof(EndingSceneAnimationsView, pendingFilename) == 0x70 &&
    offsetof(EndingSceneAnimationsView, files) == 0x80 &&
    offsetof(EndingSceneAnimationsView, effectIds) == 0x90 &&
    offsetof(EndingSceneAnimationsView, pendingFileSlot) == 0xec &&
    offsetof(EndingSceneAnimationsView, worker) == 0xd0) ? 1 : -1];

extern EndingSceneView *g_EndingScene;
// Shared scene-transition word: session teardown writes 1; ending clears it.
extern unsigned int g_EndingAuxiliary;
