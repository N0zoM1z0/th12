#include "SecondaryActorAnimation.hpp"
#include "SceneAnimationFactory.hpp"
#include "SceneAnimationVm.hpp"
#include "MainRuntime.hpp"

AnimationVmId __stdcall CreateActorAnimationVmId(SceneAnimationFileView *file,
    int script, int layer)
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    ++file->unknown130;
    SceneAnimationVmView *vm = AllocateSceneAnimationVm();
    if (layer >= 0) vm->layer = layer;
    vm->flags2 |= 1;
    CameraVector zero = {0.0f, 0.0f, 0.0f};
    vm->offset = zero;
    file->BindScript(vm, script);
    AnimationVmId id(PublishSceneVmPrimaryFront(vm).value);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return id;
}
