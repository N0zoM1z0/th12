#include "ReplayLocalTime.hpp"

extern "C" struct tm *__stdcall ReplayLocalTimeProbe(const __time64_t *timestamp)
{
    return GetReplayLocalTime(timestamp);
}
