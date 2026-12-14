#include "ReplayInputHeldFrames.hpp"
extern "C" unsigned int __stdcall ReplayInputHeldFramesProbe(const ReplayInputRepeatView *self, unsigned int index)
{
    return GetReplayInputHeldFrames(self, index);
}
