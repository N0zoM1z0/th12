#pragma once
#include "RuntimeWorker.hpp"
#include "Chain.hpp"
#include "SceneAnimationVm.hpp"
#include <stddef.h>
#include <string.h>

struct GameplaySceneView;
extern GameplaySceneView *g_GameplayScene;

// Only the two cleanup fields are projected, not the full recording allocation.
struct ReplayRecordingWorkspacePrefixView
{
    void *header, *payload;
};
extern ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;
// Reviewed native boundaries: startup RET4; recording finalization returns 0/-1.
int __stdcall InitializeGameplayScene(GameplaySceneView *);
int __cdecl SaveReplayRecording();

struct GameplaySceneView
{
    unsigned int flags, unknown004;
    ChainElement *updateChain, *drawChain;
    RuntimeWorkerView worker;
    unsigned int unknown02c;
    SceneAnimationVmView vm;
    unsigned char unknown4e4[0x14];
    GameplaySceneView()
    {
        memset(this, 0, sizeof(*this));
        flags |= 2;
        g_GameplayScene = this;
    }
    ~GameplaySceneView();
};
typedef char GameplaySceneLayout[(sizeof(GameplaySceneView) == 0x4f8 &&
    offsetof(GameplaySceneView, worker) == 0x10 &&
    offsetof(GameplaySceneView, vm) == 0x30) ? 1 : -1];
int __cdecl ReleaseGameplayDocuments();
GameplaySceneView *__cdecl CreateGameplayScene();
