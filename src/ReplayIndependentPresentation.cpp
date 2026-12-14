#include "ReplayIndependentPresentation.hpp"
#include "PauseRecordTimingLifetime.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "InputBackend.hpp"

float __cdecl GetPauseRecordTimingRate()
{
    return g_PauseRecordTiming->rate;
}

int __stdcall GetReplayUpdateInterval(const ReplayPresentationView *replay)
{
    if (g_SecondaryDialogueSession && replay->mode == 1 &&
        (g_InputState.current & 0x200u) && replay->frameCounter % 6)
        return 6;
    return 1;
}
