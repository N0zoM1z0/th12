#include "StageFogTweenControls.hpp"
extern "C" int __stdcall StageFogTweenControlsProbe(int operation, StageFogTween *tween, int value)
{
    switch (operation)
    {
    case 0: SetStageFogTweenMode(tween, value); break;
    case 1: SetStageFogTweenDuration(tween, value); break;
    case 2: return GetStageFogTweenDuration(tween);
    default: ClearStageFogTweenDuration(tween); break;
    }
    return 0;
}
