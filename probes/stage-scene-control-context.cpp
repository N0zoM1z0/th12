#include "StageSceneControl.hpp"
#include "SceneTransitionCreation.hpp"
#include "StageTween.hpp"
#include "Chain.hpp"

// Actual control/transition/binding providers and independent real inputs.
// This address-anchor diagnostic executable is never run.
extern "C" void *__stdcall StageSceneControlProbe(int operation,SceneAnimationFileView *file,
    SceneAnimationVmView *vm,StageTimerView *timer,int frame,int kind,int duration,
    int value0,int value1,int value2,int priority)
{
    switch(operation)
    {
    case 0:ActivateStageSceneStorage();break;
    case 1:BeginRetainedStageSceneTransition();break;
    case 2:BeginPrimaryStageSceneTransition();break;
    case 3:return CreateStageTransition(kind,duration,value0,value1,value2,priority);
    case 4:SetStageTimer(timer,frame);return timer;
    case 5:file->BindScript(vm,frame);return vm;
    default:g_ChainManager->ExecuteUpdateChain();break;
    }
    return 0;
}
