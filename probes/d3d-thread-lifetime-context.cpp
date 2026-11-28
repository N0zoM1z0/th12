// Dynamic creation and virtual deletion; never executed as an anchor image.
#include "RuntimeWorker.hpp"
struct D3DThreadInf;
D3DThreadInf *__cdecl CreateD3DThread();
extern "C" void __stdcall D3DThreadLifetimeProbe(RuntimeWorkerView *worker, int create)
{
    if (create) worker = reinterpret_cast<RuntimeWorkerView *>(CreateD3DThread());
    delete worker;
}
