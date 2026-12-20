#include "SceneAnimationRelations.hpp"
#include "MainRuntime.hpp"

AnimationVmId __stdcall CreateRelatedSceneAnimationVmInternal(SceneAnimationFileView *file,
    int script, SceneAnimationVmView *parent, unsigned int flags)
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    ++file->unknown130;
    SceneAnimationVmView *vm = AllocateSceneAnimationVm();
    vm->layer = parent->layer;
    vm->flags2 |= 1;
    CameraVector zero = {0.0f, 0.0f, 0.0f};
    vm->offset = zero;
    file->BindScript(vm, script);
    vm->parent = parent;
    AnimationVmId id(0);
    if (flags & 4)
        id = (flags & 2) ? PublishSceneVmSecondaryFront(vm) : PublishSceneVmSecondaryBack(vm);
    else
        id = (flags & 2) ? PublishSceneVmPrimaryFront(vm) : PublishSceneVmPrimaryBack(vm);
    parent->drawNode.InsertAfter(&vm->drawNode);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return id;
}

AnimationVmId __stdcall CreateRelatedSceneAnimationVmId(SceneAnimationFileView *file,
    int script, SceneAnimationVmView *parent, unsigned int flags)
{
    return CreateRelatedSceneAnimationVmInternal(file, script, parent, flags);
}

AnimationVmId __stdcall CreateInheritedSceneAnimationVmId(SceneAnimationFileView *file,
    int script, const SceneAnimationVmView *source)
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    ++file->unknown130;
    SceneAnimationVmView *vm = AllocateSceneAnimationVm();
    vm->layer = source->layer;
    vm->flags2 |= 1;
    vm->offset = source->offset;
    file->BindScript(vm, script);
    vm->rotation = source->rotation;
    vm->extraOffset = source->position;
    AnimationVmId id(PublishSceneVmPrimaryBack(vm).value);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return id;
}
