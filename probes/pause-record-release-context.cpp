#include "PauseRecordRelease.hpp"

// Independent borrowed owner, never executed as an address-anchor PE.
extern "C" void __stdcall PauseRecordReleaseProbe(PauseRecordTimingView *owner)
{
    ReleasePauseRecordTiming(owner);
}
