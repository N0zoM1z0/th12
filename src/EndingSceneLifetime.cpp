#include "EndingSceneLifetime.hpp"
#include "SceneAnimationVm.hpp"
#include "AnimationDocument.hpp"
#include "MainRuntime.hpp"
#include <new>
#include <stdlib.h>

namespace
{
__forceinline SceneAnimationVmView *FindEndingVm(SceneVmRegistryView *renderer, unsigned int id)
{
    for (SceneVmNodeView *node = renderer->first; node; node = node->next)
        if (node->vm->id == id) return node->vm;
    for (SceneVmNodeView *node = renderer->second; node; node = node->next)
        if (node->vm->id == id) return node->vm;
    return 0;
}
__forceinline void EnterEndingChain()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
        ++g_MainRuntime.criticalDepth[0];
    }
}
__forceinline void LeaveEndingChain()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
        --g_MainRuntime.criticalDepth[0];
    }
}
__forceinline void ReleaseEndingFile(unsigned int index)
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

EndingSceneAnimationsView::~EndingSceneAnimationsView()
{
    worker.Stop();
    SceneVmRegistryView *renderer = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
    for (int i = 0; i < 5; ++i)
    {
        if (ids[i])
        {
            SceneAnimationVmView *vm = FindEndingVm(renderer, ids[i]);
            if (vm)
            {
                vm->flags.value |= 0x10000000u;
                if (!vm->drawNode.previous)
                {
                    for (SceneVmNodeView *child = vm->drawNode.next; child; child = child->next)
                        child->vm->flags.value |= 0x10000000u;
                }
            }
        }
        ids[i] = 0;
    }
}

EndingSceneView::~EndingSceneView()
{
    ChainElement *element = updateChain;
    ChainManagerView *manager = g_ChainManager;
    if (element)
    {
        EnterEndingChain();
        UnregisterChainElement(manager, element);
        LeaveEndingChain();
    }
    element = drawChain;
    manager = g_ChainManager;
    if (element)
    {
        EnterEndingChain();
        UnregisterChainElement(manager, element);
        LeaveEndingChain();
    }
    delete animations;
    animations = 0;
    ReleaseEndingFile(28);
    ReleaseEndingFile(29);
    ReleaseEndingFile(30);
    ReleaseEndingFile(31);
    if (scriptData)
    {
        free(scriptData);
        scriptData = 0;
    }
    scriptData = 0;
    g_EndingScene = 0;
    g_EndingAuxiliary = 0;
}
