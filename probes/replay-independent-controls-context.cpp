#include "ReplayIndependentControls.hpp"
extern "C" unsigned int __stdcall ReplayIndependentControlsProbe(
    int operation, const ReplaySessionView *replay, ReplayInputChunkView *chunk)
{
    switch (operation)
    {
    case 0: return reinterpret_cast<unsigned int>(GetReplayUserName(replay));
    case 1: return GetReplayRuntimeFlags();
    case 2: ResetReplayRandomCalls(); break;
    case 3: return GetReplayRandomSeed();
    default: UnlinkReplayInputChunk(chunk); break;
    }
    return 0;
}
