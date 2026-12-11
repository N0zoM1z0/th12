#include "RuntimeSceneDraw.hpp"
#include "StageSceneDrawing.hpp"
#include "SceneAnimationVm.hpp"

extern "C" int __stdcall RuntimeSceneDrawProbe(int operation, void *context,
    RenderBatchView *renderer, SceneAnimationVmView *vm, int layer, StagePerspectiveCameraView *camera)
{
    switch (operation)
    {
    case 0: return PrepareRuntimeSceneDraw(context);
    case 1: return SelectSecondaryRuntimeTarget(context);
    case 2: return SelectPrimaryRuntimeTarget(context);
    case 3: return RestoreRuntimeBackBuffer(context);
    case 4: return DrawRuntimePrimaryComposite(context);
    case 5: return DrawRuntimeSecondaryComposite(context);
    case 6: return DrawRuntimeOverlayComposite(context);
    case 7: return FinishRuntimeSceneDraw(context);
    case 8: return DrawSceneAnimationVm(renderer, vm);
    case 9: return DrawSceneAnimationLayer(renderer, layer);
    case 10: FlushRenderBatch(renderer); return 0;
    case 11: ApplyStagePerspectiveCamera(camera); return 0;
    default: return reinterpret_cast<int>(&FinishRuntimeSceneDraw);
    }
}
