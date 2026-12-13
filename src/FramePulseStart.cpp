#include "FramePulseStart.hpp"
#include "RuntimeWorkerStart.hpp"
#include <process.h>

void __stdcall StartFramePulseWorker(FramePulseStateView *state)
{
    state->flags &= ~7u;
    state->ticks = 0;
    RuntimeWorkerView *worker = reinterpret_cast<RuntimeWorkerView *>(state);
    worker->Stop();
    worker->entry = reinterpret_cast<void *>(FramePulseThread);
    worker->active = 1;
    worker->stopRequested = 0;
    // The native entry consumes no formal argument. Preserve the real
    // _beginthreadex interface and the observed callback address.
    RuntimeWorkerRoutine routine = reinterpret_cast<RuntimeWorkerRoutine>(FramePulseThread);
    worker->thread = reinterpret_cast<HANDLE>(
        _beginthreadex(0, 0, routine, 0, 0, &worker->threadId));
}
