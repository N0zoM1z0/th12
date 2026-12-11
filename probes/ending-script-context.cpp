#include "EndingSceneCreation.hpp"
#include "SceneAnimationFactory.hpp"
#include "SceneAnimationVm.hpp"
#include "StageSceneDrawing.hpp"
#include "RuntimeWorkerStart.hpp"
#include "AnimationVmBindings.hpp"
#include "SoundEffectEnqueue.hpp"
extern "C" int __stdcall EndingScriptProbe(int operation, EndingSceneAnimationsView *self,
    void *file, const CameraVector *position, int script, int layer, unsigned int flags,
    SceneAnimationVmView *vm, const char *text, RuntimeWorkerView *worker, RuntimeWorkerRoutine routine,
    RenderBatchView *renderer, unsigned int *id, StageTimerView *timer, float amount)
{
    switch (operation)
    {
    case 0: return UpdateEndingScript(self);
    case 1: return CreateSceneAnimationVmId(file,script,layer,position,flags).value;
    case 2: vm->FormatPositionedText(script, flags, layer, layer, script, text, script); return 0;
    case 3: StartRuntimeWorker(worker,routine,self); return 0;
    case 4: return reinterpret_cast<int>(FindAnimationVmById(renderer,AnimationVmId(*id)));
    case 5: return reinterpret_cast<int>(ClearMissingAnimationId(id));
    case 6: SignalSecondaryAnimationEvent(AnimationVmId(*id),script); return 0;
    case 7: AddStageTimerOffset(timer,amount); return 0;
    default: QueueMenuSound(script,layer); return 0;
    }
}
