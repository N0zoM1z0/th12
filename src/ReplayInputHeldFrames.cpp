#include "ReplayInputHeldFrames.hpp"

unsigned int __stdcall GetReplayInputHeldFrames(const ReplayInputRepeatView *self, unsigned int index)
{
    if (self->current & (1u << index))
        return self->heldFrames[index];
    return 999;
}
