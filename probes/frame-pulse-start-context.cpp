#include "FramePulseStart.hpp"
#include "RuntimeWorker.hpp"

// Preserve the independent real receiver and actual base Stop entry.
extern "C" void __stdcall FramePulseStartProbe(FramePulseStateView *state,
    RuntimeWorkerView *worker, int operation)
{
    if (operation) worker->Stop();
    else StartFramePulseWorker(state);
}
