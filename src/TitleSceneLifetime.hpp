#pragma once
#include "RuntimeWorker.hpp"
#include "Chain.hpp"
#include "MenuSelection.hpp"
#include "SceneAnimationVm.hpp"

struct ReplaySessionView;

// Native RTTI names these base/derived roles TaskInf and TitleInf.
// The maintained names and unreviewed field types remain reconstruction views.
struct RuntimeTaskView
{
    virtual unsigned int AllocationSize() = 0;
    unsigned int flags, unknown008;
};
struct TitleMenuSelectionView : MenuSelectionView
{
    TitleMenuSelectionView()
    {
        depth = 0;
        position.current = 0;
        excludedCount = 0;
        wrapEnabled = 1;
        position.count = 999;
    }
};
struct TitleSceneView : RuntimeTaskView
{
    ChainElement *updateChain, *drawChain;
    void *menuFile;
    unsigned char unknown018[0x10];
    TitleMenuSelectionView selection, selection100, selection1d8;
    unsigned int unknown2b0;
    SceneVmTimer time;
    unsigned char unknown2c8[0x66c - 0x2c8];
    unsigned int exitVmId;
    unsigned char unknown670[0x5990 - 0x670];
    TitleMenuSelectionView selection5990;
    unsigned char unknown5a68[0x18];
    ReplaySessionView *replays[100];
    void *pendingStorage;
    unsigned char unknown5c14[8];
    RuntimeWorkerView worker;

    TitleSceneView();
    ~TitleSceneView();
    virtual unsigned int AllocationSize();
};
typedef char TitleSceneLayout[(sizeof(RuntimeTaskView) == 0x0c &&
    sizeof(TitleSceneView) == 0x5c38 &&
    offsetof(TitleSceneView, updateChain) == 0x0c &&
    offsetof(TitleSceneView, selection) == 0x28 &&
    offsetof(TitleSceneView, time) == 0x2b4 &&
    offsetof(TitleSceneView, exitVmId) == 0x66c &&
    offsetof(TitleSceneView, selection5990) == 0x5990 &&
    offsetof(TitleSceneView, replays) == 0x5a80 &&
    offsetof(TitleSceneView, pendingStorage) == 0x5c10 &&
    offsetof(TitleSceneView, worker) == 0x5c1c) ? 1 : -1];

extern TitleSceneView *g_TitleScene;
void __cdecl ReleaseTitleScene();
