#include "RuntimeSessionWorkerLaunch.hpp"
#include "RuntimeWorkerStart.hpp"
#include <process.h>

int __cdecl LaunchRuntimeSessionWorker()
{
    if(g_MainRuntime.flags&0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[6]);
        ++g_MainRuntime.criticalDepth[6];
    }
    RuntimeWorkerView *worker=&reinterpret_cast<RuntimeSessionWorkerFieldsView *>(&g_MainRuntime)->worker;
    worker->Stop();
    worker->entry=reinterpret_cast<void *>(RuntimeSessionWorkerEntry);
    worker->active=1;worker->stopRequested=0;
    // The native CRT call publishes this no-input tail entry. The cast keeps
    // the real CRT interface without inventing a consumed worker argument.
    RuntimeWorkerRoutine routine=reinterpret_cast<RuntimeWorkerRoutine>(RuntimeSessionWorkerEntry);
    worker->thread=reinterpret_cast<HANDLE>(_beginthreadex(0,0,routine,0,0,&worker->threadId));
    if(g_MainRuntime.flags&0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[6]);
        --g_MainRuntime.criticalDepth[6];
    }
    return 0;
}
