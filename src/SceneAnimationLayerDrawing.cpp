#include "StageSceneDrawing.hpp"

int __stdcall DrawSceneAnimationLayer(RenderBatchView *renderer,int layer)
{
    if(g_MainRuntime.flags&0x8000)
    { EnterCriticalSection(&g_MainRuntime.criticalSections[9]);++g_MainRuntime.criticalDepth[9]; }
    SceneVmRegistryView *lists=reinterpret_cast<SceneVmRegistryView *>(renderer);
    for(SceneAnimationVmView *vm=lists->layers[layer].nextInDrawLayer;vm;vm=vm->nextInDrawLayer)
    {
        if(!(vm->flags.value&0x10000000))
        {
            typedef void (__thiscall *DrawCallback)(SceneAnimationVmView *);
            DrawCallback callback=reinterpret_cast<DrawCallback>(vm->unknown48c);
            if(callback) callback(vm);
            DrawSceneAnimationVm(renderer,vm);
        }
    }
    if(g_MainRuntime.flags&0x8000)
    { LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);--g_MainRuntime.criticalDepth[9]; }
    return 1;
}
