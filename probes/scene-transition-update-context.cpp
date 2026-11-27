#include "SceneTransitionUpdate.hpp"
#include "ChainRegistration.hpp"
#include "StageTween.hpp"
#include "Random.hpp"

// Actual callback address installation and independent real provider inputs.
// This diagnostic address-anchor executable is never run.
extern "C" int __stdcall SceneTransitionUpdateProbe(int operation,SceneTransitionView *transition,
    ChainElement *element,int priority,StageTimerView *timer,int frame,RandomStateView *random)
{
    ChainCallback callback=0;
    switch(operation)
    {
    case 0:callback=UpdateSceneTransitionDecreasingAlphaCallback;break;
    case 1:callback=UpdateSceneTransitionIncreasingAlphaCallback;break;
    case 2:callback=UpdateSceneTransitionPulseCallback;break;
    case 3:callback=UpdateSceneTransitionRepeatingAlphaCallback;break;
    case 4:callback=UpdateSceneTransitionLinearShakeCallback;break;
    case 5:callback=UpdateSceneTransitionEnvelopeShakeCallback;break;
    case 6:return AdvanceStageTimer(timer);
    case 7:SetStageTimer(timer,frame);return frame;
    default:return static_cast<int>(RandomNext32(random));
    }
    element->SetCallback(callback);element->auxiliaryCallback=ReleaseSceneTransitionCallback;
    element->context=transition;transition->updateChain=element;
    AddToUpdateChain(element,priority);return g_ChainManager->ExecuteUpdateChain();
}
