#include "ReplayTimestamp.hpp"
extern "C" __time64_t __stdcall ReplayTimestampWriteProbe(__time64_t *timestamp)
{
    return WriteReplayTimestamp(timestamp);
}
