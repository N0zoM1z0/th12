#include "RuntimeWorkerStart.hpp"
#include <process.h>

void __stdcall StartRuntimeWorker(RuntimeWorkerView *worker,RuntimeWorkerRoutine routine,void *context)
{
    worker->Stop();
    worker->entry=reinterpret_cast<void *>(routine);
    worker->active=1;
    worker->stopRequested=0;
    worker->thread=reinterpret_cast<HANDLE>(
        _beginthreadex(0,0,routine,context,0,&worker->threadId));
}
