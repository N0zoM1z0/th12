#include "RuntimeFrameSchedule.hpp"
#include "StageSceneDrawing.hpp"
#include "RuntimeWorker.hpp"
#include "Chain.hpp"
#include "RuntimeFog.hpp"

// Independent real inputs preserve the receiver contracts of shared services.
extern "C" int __stdcall RuntimeFrameScheduleProbe(int operation, RuntimeFramePacingView *owner,
    CameraView *camera, RuntimeWorkerView *worker, ChainManagerView *chain,
    MainRuntimeView *runtime, RenderBatchView *renderer)
{
    switch (operation)
    {
    case 0: return ScheduleRuntimeFrameAdaptive(owner);
    case 1: return ScheduleRuntimeFrameFixed(owner);
    case 2: return ScheduleRuntimeFramePaced(owner);
    case 3: ApplyCamera(camera); return 0;
    case 4: worker->Stop(); return 0;
    case 5: return chain->ExecuteUpdateChain();
    case 6: return DisableRuntimeFog(runtime);
    case 7: FlushRenderBatch(renderer); return 0;
    case 8: PresentRuntimeFrameAdaptive(owner); return 0;
    case 9: PresentRuntimeFramePaced(owner); return 0;
    default: PresentRuntimeFrame(); return 0;
    }
}
