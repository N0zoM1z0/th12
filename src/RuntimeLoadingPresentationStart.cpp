#include "RuntimeLoadingPresentationStart.hpp"
#include "RuntimeSessionWorkerLaunch.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmBindings.hpp"

namespace
{
struct LoadingFileView
{
    unsigned char unknown000[0x58c];
    void *file;
};
typedef char LoadingFileOffset[offsetof(LoadingFileView,file)==0x58c ? 1 : -1];

__forceinline void StartPresentation(MainRuntimeView *runtime,
    const CameraVector *offset)
{
    RuntimeLoadingPresentationView *loading =
        reinterpret_cast<RuntimeLoadingPresentationView *>(runtime);
    if (loading->state)
        return;
    LoadingFileView *files = reinterpret_cast<LoadingFileView *>(runtime);
    {
        AnimationVmId created = CreateSceneAnimationVmId(files->file, 0, 23, 0, 0);
        g_RuntimeLoadingAnimations[0].value = created.value;
    }
    {
        AnimationVmId created = CreateSceneAnimationVmId(files->file, 1, 23, 0, 0);
        g_RuntimeLoadingAnimations[1].value = created.value;
    }
    {
        AnimationVmId created = CreateSceneAnimationVmId(files->file, 2, 23, 0, 0);
        g_RuntimeLoadingAnimations[2].value = created.value;
    }
    loading->state = 1;

    RenderBatchView *renderer = g_RenderBatch;
    AnimationBindingVmView *vm = reinterpret_cast<AnimationBindingVmView *>(
        FindAnimationVmById(renderer, g_RuntimeLoadingAnimations[0]));
    if (vm) vm->offset = *offset;
    vm = reinterpret_cast<AnimationBindingVmView *>(
        FindAnimationVmById(renderer, g_RuntimeLoadingAnimations[1]));
    if (vm) vm->offset = *offset;
    vm = reinterpret_cast<AnimationBindingVmView *>(
        FindAnimationVmById(renderer, g_RuntimeLoadingAnimations[2]));
    if (vm) vm->offset = *offset;
}

}

// Two independently emitted complete native start owners have the same
// control flow and field bindings, with different relative displacements.
void __stdcall StartRuntimeLoadingPresentation(MainRuntimeView *runtime,
    const CameraVector *offset)
{
    StartPresentation(runtime, offset);
}

void __stdcall StartRuntimeLoadingPresentationB(MainRuntimeView *runtime,
    const CameraVector *offset)
{
    StartPresentation(runtime, offset);
}

void __stdcall StopRuntimeSessionWorker(MainRuntimeView *runtime)
{
    reinterpret_cast<RuntimeSessionWorkerFieldsView *>(runtime)->worker.Stop();
}
