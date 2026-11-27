#include "StageSceneControl.hpp"
#include "SceneTransitionCreation.hpp"
#include "StageTween.hpp"

// Retained transition with actual providers, escaping owner address and dynamic
// factory/timer inputs. This diagnostic address-anchor executable is never run.
extern "C" void *__stdcall StageRetainedTransitionProbe(int operation,int kind,int duration,
    int value0,int value1,int value2,int priority,StageTimerView *timer,int frame)
{
    switch(operation)
    {
    case 0:BeginRetainedStageSceneTransition();return 0;
    case 1:return reinterpret_cast<void *>(BeginRetainedStageSceneTransition);
    case 2:return CreateStageTransition(kind,duration,value0,value1,value2,priority);
    default:SetStageTimer(timer,frame);return timer;
    }
}
