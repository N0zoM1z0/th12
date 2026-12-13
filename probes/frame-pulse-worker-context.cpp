#include "FramePulseWorker.hpp"

extern "C" unsigned int __cdecl FramePulseWorkerProbe()
{
    return FramePulseThread();
}
