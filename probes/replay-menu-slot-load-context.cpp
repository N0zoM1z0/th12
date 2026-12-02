#include "ReplayPauseStates.hpp"

// Independent filename input; this diagnostic image is never executed.
extern "C" ReplaySessionView *__stdcall ReplayMenuSlotLoadProbe(const char *filename)
{
    return LoadReplayMenuSlot(filename);
}
