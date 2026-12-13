#include "ReplayPauseDrawing.hpp"

// Preserve the real registered callback and the by-value keyboard helper.
extern "C" int __stdcall ReplayPauseDrawingProbe(void *context)
{
    return SessionReplayOwnerDrawCallback(context);
}
