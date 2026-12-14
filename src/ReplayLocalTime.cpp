#include "ReplayLocalTime.hpp"

struct tm *__stdcall GetReplayLocalTime(const __time64_t *timestamp)
{
    return _localtime64(timestamp);
}
