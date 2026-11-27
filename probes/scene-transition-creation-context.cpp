#include "SceneTransitionCreation.hpp"
#include "StageTween.hpp"
#include "ChainRegistration.hpp"

// Actual creation, callback dispatch and independent timer/lifetime inputs.
// This diagnostic address-anchor executable is never run.
extern "C" void *__stdcall SceneTransitionCreationProbe(int operation,SceneTransitionView *self,
    int kind,int duration,int value0,int value1,int value2,int priority,StageTimerView *timer,int frame,ChainElement *element)
{
    switch(operation)
    {
    case 0:return CreateStageTransition(kind,duration,value0,value1,value2,priority);
    case 1:InitializeSceneTransition(self,kind,duration,value0,value1,value2,priority);return self;
    case 2:ReleaseSceneTransitionCallback(self);return 0;
    case 3:g_ChainManager->ExecuteUpdateChain();return 0;
    case 4:ExecuteDrawChain();return 0;
    case 5:AddToUpdateChain(element,priority);return element;
    default:SetStageTimer(timer,frame);return timer;
    }
}
