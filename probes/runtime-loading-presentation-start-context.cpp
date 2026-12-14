#include "RuntimeLoadingPresentationStart.hpp"
#include "RuntimeSessionWorkerLaunch.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmBindings.hpp"

extern "C" void __stdcall RuntimeLoadingPresentationStartProbe(MainRuntimeView *runtime,
    const CameraVector *offset, RuntimeWorkerView *worker, RenderBatchView *renderer,
    AnimationVmId id, void *file, int script, int layer, unsigned int flags, int operation)
{
    switch (operation)
    {
    case 0: StartRuntimeLoadingPresentation(runtime, offset); break;
    case 1: StopRuntimeSessionWorker(runtime); break;
    case 2: worker->Stop(); break;
    case 3: CreateSceneAnimationVmId(file, script, layer, offset, flags); break;
    case 4: StartRuntimeLoadingPresentationB(runtime, offset); break;
    default: FindAnimationVmById(renderer, id); break;
    }
}
