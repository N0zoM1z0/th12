#include "SessionRetainedAnimationTick.hpp"
#include "SessionRetainedAnimationConstruction.hpp"
#include "SessionRetainedAnimationExecution.hpp"
#include "StageTween.hpp"

__declspec(noinline) int __stdcall TickStandaloneRetainedAnimation(SessionRetainedAnimationStorageView *child)
{
    if (ExecuteSessionRetainedAnimation(child)) return 1;
    AdvanceStageTimer(&child->firstTime);
    return 0;
}
