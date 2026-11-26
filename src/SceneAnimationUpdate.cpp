#include "SceneAnimationRelations.hpp"
#include "MainRuntime.hpp"

int __stdcall UpdateSceneAnimationPrimary(SceneVmRegistryView *renderer)
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    SceneAnimationVmView *tails[30];
    for (int i = 0; i < 30; ++i)
    {
        tails[i] = &renderer->layers[i];
        renderer->layers[i].nextInDrawLayer = 0;
    }
    for (SceneVmNodeView *node = renderer->first; node; )
    {
        SceneAnimationVmView *vm = node->vm;
        SceneVmNodeView *next = node->next;
        if (vm->flags.value & 0x10000000u) RemoveSceneAnimationVm(renderer, vm);
        else if (vm->updateCallback && vm->updateCallback(vm)) RemoveSceneAnimationVm(renderer, vm);
        else if (ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(vm))) RemoveSceneAnimationVm(renderer, vm);
        else
        {
            tails[vm->layer]->nextInDrawLayer = vm;
            tails[vm->layer] = vm;
            vm->nextInDrawLayer = 0;
        }
        ++renderer->processedVms;
        node = next;
    }
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return 1;
}

int __stdcall UpdateSceneAnimationSecondary(SceneVmRegistryView *renderer)
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    SceneAnimationVmView *tails[2] = {&renderer->layers[30], &renderer->layers[31]};
    renderer->layers[30].nextInDrawLayer = 0;
    renderer->layers[31].nextInDrawLayer = 0;
    renderer->processedVms = 0;
    for (SceneVmNodeView *node = renderer->second; node; )
    {
        SceneAnimationVmView *vm = node->vm;
        SceneVmNodeView *next = node->next;
        if (vm->flags.value & 0x10000000u) RemoveSceneAnimationVm(renderer, vm);
        else
        {
            if (vm->updateCallback) vm->updateCallback(vm);
            if (ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(vm))) RemoveSceneAnimationVm(renderer, vm);
            else
            {
                if (vm->layer != 30 && vm->layer != 31) vm->layer = 30;
                tails[vm->layer - 30]->nextInDrawLayer = vm;
                tails[vm->layer - 30] = vm;
                vm->nextInDrawLayer = 0;
            }
        }
        ++renderer->processedVms;
        node = next;
    }
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return 1;
}

int __fastcall SceneAnimationPrimaryUpdateCallback(void *context)
{
    return UpdateSceneAnimationPrimary(static_cast<SceneVmRegistryView *>(context));
}
int __fastcall SceneAnimationSecondaryUpdateCallback(void *context)
{
    return UpdateSceneAnimationSecondary(static_cast<SceneVmRegistryView *>(context));
}
