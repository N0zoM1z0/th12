#include "ReplayTimestamp.hpp"
extern "C" int __stdcall ReplayTimestampCaptureProbe(int extraSelection)
{
    return CaptureReplaySaveTimestamp(extraSelection);
}
