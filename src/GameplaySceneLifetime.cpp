#include "GameplaySceneLifetime.hpp"
#include "AsciiSceneLifetime.hpp"
#include "MainRuntime.hpp"
#include <new>
#include <stdlib.h>

namespace
{
__forceinline void EnterGameplayChain()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
        ++g_MainRuntime.criticalDepth[0];
    }
}
__forceinline void LeaveGameplayChain()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
        --g_MainRuntime.criticalDepth[0];
    }
}
__forceinline void ReleaseGameplayFile(unsigned int index)
{
    AnimationDocumentView *&file =
        reinterpret_cast<AnimationDocumentSlotsView *>(g_RenderBatch)->files[index];
    if (file)
    {
        DestroyAnimationDocument(file);
        operator delete(file);
        file = 0;
    }
}
}

int __cdecl ReleaseGameplayDocuments()
{
    ReleaseGameplayFile(5);
    ReleaseGameplayFile(6);
    return 0;
}

GameplaySceneView::~GameplaySceneView()
{
    worker.Stop();
    ChainElement *element = updateChain;
    ChainManagerView *manager = g_ChainManager;
    if (element)
    {
        EnterGameplayChain();
        UnregisterChainElement(manager, element);
        LeaveGameplayChain();
    }
    element = drawChain;
    manager = g_ChainManager;
    if (element)
    {
        EnterGameplayChain();
        UnregisterChainElement(manager, element);
        LeaveGameplayChain();
    }
    ReleaseGameplayDocuments();
    ReleaseGameplayFile(1);
    AsciiSceneView *ascii = g_AsciiScene;
    g_GameplayScene = 0;
    if (ascii) delete ascii;
    ReleaseGameplayFile(0);
    SaveReplayRecording();
    ReplayRecordingWorkspacePrefixView *recording = g_ReplayRecordingWorkspace;
    if (recording)
    {
        if (recording->header)
        {
            free(recording->header);
            recording->header = 0;
        }
        if (recording->payload)
        {
            free(recording->payload);
            recording->payload = 0;
        }
        operator delete(recording);
    }
    g_ReplayRecordingWorkspace = 0;
}

GameplaySceneView *__cdecl CreateGameplayScene()
{
    GameplaySceneView *scene = new GameplaySceneView;
    if (InitializeGameplayScene(scene) != 0)
    {
        delete scene;
        return 0;
    }
    return scene;
}
