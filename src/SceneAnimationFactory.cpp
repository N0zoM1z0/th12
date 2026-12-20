#include "SceneAnimationFactory.hpp"
#include "SceneAnimationVm.hpp"
#include "MainRuntime.hpp"

AnimationVmId SceneAnimationFileView::CreateVmId(int script,
    const CameraVector *position, int layer, unsigned int flags)
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    SceneAnimationFileView *file = this;
    ++file->unknown130;
    SceneAnimationVmView *vm = AllocateSceneAnimationVm();
    if (layer >= 0) vm->layer = layer;
    vm->flags2 |= 1;
    if (!position && !(flags & 8))
    {
        CameraVector zero = {0.0f, 0.0f, 0.0f};
        vm->offset = zero;
    }
    else if (flags & 1)
    {
        vm->offset.x = position->x + 32.0 + 192.0;
        vm->offset.y = position->y + 16.0;
        vm->offset.z = position->z;
    }
    else vm->offset = *position;
    if (!(flags & 8)) file->BindScript(vm, script);
    else file->BindScriptAtPosition(vm, script, position);
    AnimationVmId id;
    if (flags & 4)
        id = (flags & 2) ? PublishSceneVmSecondaryFront(vm) : PublishSceneVmSecondaryBack(vm);
    else
        id = (flags & 2) ? PublishSceneVmPrimaryFront(vm) : PublishSceneVmPrimaryBack(vm);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return id;
}

AnimationVmId __stdcall CreateSceneAnimationVmId(void *owner, int script,
    int layer, const CameraVector *position, unsigned int flags)
{
    return static_cast<SceneAnimationFileView *>(owner)->CreateVmId(script, position, layer, flags);
}
