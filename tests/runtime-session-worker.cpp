#include "RuntimeSessionWorkerLaunch.hpp"
#include "RuntimeWorkerStart.hpp"
#include <process.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
int __cdecl StartRuntimeSession(){assert(false);throw 90;}
namespace
{
int cases,beginCalls;bool failBegin,throwBegin,clearFlag;HANDLE oldHandle;
RuntimeWorkerView &Worker(){return reinterpret_cast<RuntimeSessionWorkerFieldsView *>(&g_MainRuntime)->worker;}
void Run(bool locks,bool old,bool failure,bool clears=false,bool throws=false)
{
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));g_MainRuntime.flags=locks?0x8000:0;
    InitializeCriticalSection(&g_MainRuntime.criticalSections[6]);
    RuntimeWorkerView &worker=Worker();memset(&worker,0xa5,sizeof(worker));
    oldHandle=old?CreateEvent(0,TRUE,TRUE,0):0;assert(!old || oldHandle);
    worker.thread=oldHandle;worker.threadId=98;
    unsigned char expected[sizeof(worker)];memcpy(expected,&worker,sizeof(worker));
    RuntimeWorkerView *wanted=reinterpret_cast<RuntimeWorkerView *>(expected);
    wanted->entry=reinterpret_cast<void *>(RuntimeSessionWorkerEntry);wanted->active=1;wanted->stopRequested=0;
    wanted->thread=throws || failure?0:reinterpret_cast<HANDLE>(0x45670000);
    if(!throws && !failure)wanted->threadId=901;
    beginCalls=0;failBegin=failure;throwBegin=throws;clearFlag=clears;
    bool caught=false;int result=-1;
    try{result=LaunchRuntimeSessionWorker();}catch(int code){assert(code==51);caught=true;}
    assert(caught==throws && beginCalls==1 && (throws || result==0));
    assert(!memcmp(&worker,expected,sizeof(worker)));
    assert(g_MainRuntime.flags==(clears?0:locks?0x8000u:0));
    bool retainedLock=locks && (clears || throws);
    assert(g_MainRuntime.criticalDepth[6]==(retainedLock?1:0));
    if(retainedLock)
    {
        // The source deliberately leaves this lock held after a flag change
        // or exception. Restore only the fixture's Win32 resource afterward.
        LeaveCriticalSection(&g_MainRuntime.criticalSections[6]);--g_MainRuntime.criticalDepth[6];
    }
    DeleteCriticalSection(&g_MainRuntime.criticalSections[6]);++cases;
}
}
extern "C" uintptr_t __cdecl _beginthreadex(void *security,unsigned stackSize,
    unsigned (__stdcall *routine)(void *),void *context,unsigned flags,unsigned *threadId)
{
    ++beginCalls;assert(!security && !stackSize && !context && !flags && threadId==&Worker().threadId);
    assert(reinterpret_cast<void *>(routine)==reinterpret_cast<void *>(RuntimeSessionWorkerEntry));
    assert(!Worker().thread && Worker().active==1 && !Worker().stopRequested);
    assert(Worker().entry==reinterpret_cast<void *>(RuntimeSessionWorkerEntry) && *threadId==98);
    if(oldHandle){DWORD value=0;assert(!GetHandleInformation(oldHandle,&value) && GetLastError()==ERROR_INVALID_HANDLE);}
    if(clearFlag)g_MainRuntime.flags&=~0x8000u;
    if(throwBegin)throw 51;
    if(failBegin)return 0;
    *threadId=901;return 0x45670000;
}
int main()
{
    _set_error_mode(_OUT_TO_STDERR);_set_abort_behavior(0,_CALL_REPORTFAULT);
    for(int locks=0;locks<2;++locks)for(int old=0;old<2;++old)for(int failure=0;failure<2;++failure)
        Run(locks!=0,old!=0,failure!=0);
    for(int old=0;old<2;++old)for(int failure=0;failure<2;++failure)Run(true,old!=0,failure!=0,true);
    Run(false,true,false,false,true);Run(true,true,false,false,true);
    printf("Runtime session worker protocols passed (%d cases)\n",cases);return 0;
}
