#include "TitleReplayPage.hpp"
#include "RuntimeWorkerStart.hpp"
#include "AnimationVmBindings.hpp"
#include "TitleSceneLifetime.hpp"

// Preserve independent worker and renderer inputs used by other native
// scene owners rather than letting LTCG specialize them to this page.
extern "C" int __stdcall TitleReplayPageProbe(int operation, TitleSceneView *scene,
    RuntimeWorkerView *worker, RuntimeWorkerRoutine routine, void *context,
    RenderBatchView *renderer, unsigned int id)
{
    switch (operation)
    {
    case 0: return UpdateTitleState11(scene);
    case 1: StartRuntimeWorker(worker, routine, context); return 0;
    default: return reinterpret_cast<int>(FindAnimationVmById(renderer, AnimationVmId(id)));
    }
}
