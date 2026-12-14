#pragma once
#include "StageScript.hpp"

// Independent member view of the reviewed StageTimer physical layout.
struct StageTimerPredicateView : StageTimerView
{
    int IsAfter(int frame) const;
    int IsBefore(int frame) const;
    int IsAt(int frame) const;
    int IsAtOrBefore(int frame) const;
    int IsAtOrAfter(int frame) const;
};
typedef char StageTimerPredicateLayout[(sizeof(StageTimerPredicateView) == sizeof(StageTimerView) && offsetof(StageTimerView, current) == 4) ? 1 : -1];

int __stdcall HasStageTimerFrameChanged(const StageTimerView *self);
