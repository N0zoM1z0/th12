#include "TitleSceneLifetime.hpp"
#include "RuntimeSceneOwners.hpp"
#include "AnimationDocument.hpp"
#include "AnimationVmEvents.hpp"
#include "MainRuntime.hpp"
#include <new>
#include <stdlib.h>
#include <string.h>

namespace
{
__forceinline void EnterTitleChain()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
        ++g_MainRuntime.criticalDepth[0];
    }
}
__forceinline void LeaveTitleChain()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
        --g_MainRuntime.criticalDepth[0];
    }
}
__forceinline void ReleaseTitleFile(unsigned int index)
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

unsigned int TitleSceneView::AllocationSize()
{
    return sizeof(*this);
}

TitleSceneView::TitleSceneView()
{
    memset(this, 0, sizeof(*this));
    flags |= 2;
    g_TitleScene = this;
}

TitleSceneView::~TitleSceneView()
{
    worker.Stop();
    ChainElement *element = updateChain;
    ChainManagerView *manager = g_ChainManager;
    if (element)
    {
        EnterTitleChain();
        UnregisterChainElement(manager, element);
        LeaveTitleChain();
    }
    element = drawChain;
    manager = g_ChainManager;
    if (element)
    {
        EnterTitleChain();
        UnregisterChainElement(manager, element);
        LeaveTitleChain();
    }
    ReleaseTitleFile(24);
    ReleaseTitleFile(25);
    for (int i = 0; i < 100; ++i)
    {
        ReplaySessionView *replay = replays[i];
        if (replay)
        {
            DestroyReplaySession(replay);
            operator delete(replay);
        }
    }
    SignalSecondaryAnimationEvent(AnimationVmId(exitVmId), 1);
    if (pendingStorage)
    {
        free(pendingStorage);
        pendingStorage = 0;
    }
    g_TitleScene = 0;
}

void __cdecl ReleaseTitleScene()
{
    TitleSceneView *scene = g_TitleScene;
    if (scene) delete scene;
}
