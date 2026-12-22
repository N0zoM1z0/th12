#include "TitleReplayPage.hpp"
#include "RuntimeWorkerStart.hpp"
#include "AnimationVmBindings.hpp"
#include "TitleSceneLifetime.hpp"
#include "SceneAnimationFactory.hpp"
#include "SceneTransitionCreation.hpp"
#include "InputBackend.hpp"
#include "RuntimeSessionStart.hpp"

// Preserve independent worker and renderer inputs used by other native
// scene owners rather than letting LTCG specialize them to this page.
extern "C" int __stdcall TitleReplayPageProbe(int operation, TitleSceneView *scene,
    RuntimeWorkerView *worker, RuntimeWorkerRoutine routine, void *context,
    RenderBatchView *renderer, unsigned int id, void *file, int script, int layer,
    const CameraVector *position, unsigned int flags)
{
    switch (operation)
    {
    case 0: return UpdateTitleState11(scene);
    case 1: StartRuntimeWorker(worker, routine, context); return 0;
    // The full program takes this global's address, so pointer stores may alias it.
    case 2: return reinterpret_cast<int>(&g_SecondaryActorDifficulty);
    // Other scene owners pass independent arguments to these factories.
    case 5: return CreateSceneAnimationVmId(file, script, layer, position, flags).value;
    case 6: return reinterpret_cast<int>(CreateStageTransition(script, layer, id, flags, script, layer));
    default: return reinterpret_cast<int>(FindAnimationVmById(renderer, AnimationVmId(id)));
    }
}
