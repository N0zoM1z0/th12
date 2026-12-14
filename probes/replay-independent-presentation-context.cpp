#include "ReplayIndependentPresentation.hpp"

extern "C" int __stdcall ReplayIndependentPresentationProbe(
    const ReplayPresentationView *replay, float *rate)
{
    if (rate)
        *rate = GetPauseRecordTimingRate();
    return GetReplayUpdateInterval(replay);
}
