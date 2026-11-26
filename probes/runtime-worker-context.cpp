#include "RuntimeWorker.hpp"

// Independent borrowed input, never executed as an address-anchor PE.
extern "C" void __stdcall RuntimeWorkerProbe(RuntimeWorkerView *worker)
{
    worker->Stop();
}
