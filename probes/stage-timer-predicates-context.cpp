#include "StageTimerPredicates.hpp"
extern "C" int __stdcall StageTimerPredicatesProbe(int operation, const StageTimerPredicateView *timer, int frame)
{
    switch (operation)
    {
    case 0: return timer->IsAfter(frame);
    case 1: return timer->IsBefore(frame);
    case 2: return timer->IsAt(frame);
    default: return HasStageTimerFrameChanged(timer);
    }
}
