#include "EndingSceneCreation.hpp"
#include "StageTween.hpp"
extern "C" int __stdcall EndingSceneUpdateProbe(int operation, EndingSceneView *scene, StageTimerView *timer, EndingSceneAnimationsView *animations)
{
    switch (operation)
    {
    case 0: return UpdateEndingScene(scene);
    case 1: return EndingSceneUpdateCallback(scene);
    case 2: return reinterpret_cast<int>(&EndingSceneUpdateCallback);
    case 3: return reinterpret_cast<int>(&EndingSceneDrawCallback);
    case 4: return UpdateEndingScript(animations);
    default: return AdvanceStageTimer(timer);
    }
}
