#include "RuntimeWorkerStart.hpp"

extern "C" void __stdcall RuntimeWorkerProbe(RuntimeWorkerView *worker);
extern "C" void __stdcall RuntimeWorkerStartProbe(RuntimeWorkerView *worker,
    RuntimeWorkerRoutine routine,void *context,RuntimeWorkerView *other)
{
    StartRuntimeWorker(worker,routine,context);
    RuntimeWorkerProbe(other);
}
