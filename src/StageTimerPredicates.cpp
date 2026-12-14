#include "StageTimerPredicates.hpp"

int StageTimerPredicateView::IsAfter(int frame) const
{
    return current > frame;
}
int StageTimerPredicateView::IsBefore(int frame) const
{
    return current < frame;
}
int StageTimerPredicateView::IsAt(int frame) const
{
    return current == frame;
}

int __stdcall HasStageTimerFrameChanged(const StageTimerView *self)
{
    return self->current != self->previous;
}

int StageTimerPredicateView::IsAtOrBefore(int frame) const
{
    return current <= frame;
}
int StageTimerPredicateView::IsAtOrAfter(int frame) const
{
    return current >= frame;
}
