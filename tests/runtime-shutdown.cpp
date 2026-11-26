#include "RuntimeWorker.hpp"
#include "PauseRecordRelease.hpp"
#include "MainRuntime.hpp"
#include "Chain.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

// Synthetic owner storage covers only the independently observed release field.
struct PauseRecordTimingView { unsigned char unknown000[0x0c]; ChainElement *element; };
MainRuntimeView g_MainRuntime;
ChainManagerView *g_ChainManager;
PauseRecordTimingView *g_PauseRecordTiming;

namespace
{
char events[128]; int count;
void Event(char value) { events[count++]=value; events[count]=0; }
RuntimeWorkerView *worker;
HANDLE firstHandle=reinterpret_cast<HANDLE>(0x101), secondHandle=reinterpret_cast<HANDLE>(0x202);
HANDLE thirdHandle=reinterpret_cast<HANDLE>(0x303);
DWORD outcomes[4]; int waits, sleeps; bool replaceWait, replaceSleep, replaceClose;
void *entryValue=reinterpret_cast<void *>(0x404);
PauseRecordTimingView owner, replacementOwner;
ChainManagerView firstManager, secondManager;
ChainElement original, replacementElement;
void *trackedDelete;
bool mutateEnter, mutateDelete;
int flagsAfterDelete;
unsigned char expectedEnterDepth, expectedLeaveDepth;
int __fastcall Callback(void *) { return 1; }
void ResetEvents() { count=0; events[0]=0; }
void ResetWorker()
{
    static RuntimeWorkerView value;
    memset(&value,0x5a,sizeof(value)); worker=&value;
    worker->thread=firstHandle; worker->entry=entryValue;
    waits=sleeps=0; replaceWait=replaceSleep=replaceClose=false;
    memset(outcomes,0,sizeof(outcomes)); ResetEvents();
}
void ResetPause(bool heap)
{
    memset(&g_MainRuntime,0,sizeof(g_MainRuntime));
    memset(&firstManager,0,sizeof(firstManager)); memset(&secondManager,0,sizeof(secondManager));
    memset(&original,0,sizeof(original)); memset(&replacementElement,0,sizeof(replacementElement));
    original.callback=Callback; replacementElement.callback=Callback;
    ChainElement *element=heap ? static_cast<ChainElement *>(malloc(sizeof(ChainElement))) : &original;
    assert(element); *element=original; element->flags=heap ? 1 : 0;
    firstManager.updateHead.link.next=&element->link;
    element->link.previous=&firstManager.updateHead.link; element->link.element=element;
    owner.element=element; replacementOwner.element=&replacementElement;
    g_ChainManager=&firstManager; g_PauseRecordTiming=&owner;
    trackedDelete=heap ? element : 0;
    mutateEnter=mutateDelete=false; flagsAfterDelete=-1;
    expectedEnterDepth=expectedLeaveDepth=0;
    ResetEvents();
}
}

// Test-only Win32 names are remapped by the driver; the SDK signatures are retained.
extern "C" DWORD WINAPI WaitForSingleObject(HANDLE handle, DWORD milliseconds)
{
    Event('W'); assert(milliseconds==200);
    assert(worker->stopRequested==(waits ? 8 : 1) && worker->active==(waits ? 10 : 0));
    assert(handle==(waits && replaceSleep ? secondHandle : firstHandle));
    if (replaceWait) worker->thread=thirdHandle;
    worker->stopRequested=7; worker->active=9;
    return outcomes[waits++];
}
extern "C" void WINAPI Sleep(DWORD milliseconds)
{
    Event('S'); assert(milliseconds==1 && worker->stopRequested==1 && worker->active==0);
    ++sleeps;
    if (replaceSleep) worker->thread=secondHandle;
    worker->stopRequested=8; worker->active=10;
}
extern "C" BOOL WINAPI CloseHandle(HANDLE handle)
{
    Event('C'); assert(handle==(replaceWait ? thirdHandle : replaceSleep ? secondHandle : firstHandle));
    assert(worker->entry==entryValue);
    if (replaceClose) worker->thread=secondHandle,worker->entry=reinterpret_cast<void *>(0x505);
    return FALSE; // The original protocol ignores failure.
}
extern "C" void WINAPI EnterCriticalSection(LPCRITICAL_SECTION section)
{
    Event('E'); assert(section==&g_MainRuntime.criticalSections[0]);
    assert(g_MainRuntime.criticalDepth[0]==expectedEnterDepth);
    assert(g_PauseRecordTiming==&owner);
    if (mutateEnter)
    {
        g_ChainManager=&secondManager;
        owner.element=&replacementElement;
    }
}
extern "C" void WINAPI LeaveCriticalSection(LPCRITICAL_SECTION section)
{
    Event('L'); assert(section==&g_MainRuntime.criticalSections[0]);
    assert(g_MainRuntime.criticalDepth[0]==expectedLeaveDepth);
}
void __cdecl operator delete(void *memory)
{
    if (memory==trackedDelete)
    {
        Event('D'); trackedDelete=0;
        assert(!firstManager.updateHead.link.next);
        assert(g_PauseRecordTiming==&owner);
        if (flagsAfterDelete>=0) g_MainRuntime.flags=flagsAfterDelete;
        if (mutateDelete) g_PauseRecordTiming=&replacementOwner;
    }
    free(memory);
}

int main()
{
    ResetWorker(); worker->thread=0;
    unsigned char untouched[sizeof(RuntimeWorkerView)];
    memcpy(untouched,worker,sizeof(untouched)); worker->Stop();
    assert(!strcmp(events,"") && !memcmp(worker,untouched,sizeof(untouched)));

    ResetWorker(); replaceClose=true; worker->Stop();
    assert(!strcmp(events,"WC") && !worker->thread && !worker->entry);
    assert(worker->threadId==0x5a5a5a5a && worker->unknown014==0x5a5a5a5a);
    assert(worker->stopRequested==7 && worker->active==9);

    ResetWorker(); outcomes[0]=outcomes[1]=WAIT_TIMEOUT; replaceSleep=true;
    worker->Stop(); assert(!strcmp(events,"WSWSWC") && waits==3 && sleeps==2);
    assert(!worker->thread && !worker->entry);

    ResetWorker(); outcomes[0]=WAIT_FAILED; replaceWait=true;
    worker->Stop(); assert(!strcmp(events,"WC") && waits==1 && !sleeps);
    assert(!worker->thread && !worker->entry);

    ResetPause(false); owner.element=0; g_MainRuntime.flags=0x8000;
    g_PauseRecordTiming=&replacementOwner;
    ReleasePauseRecordTiming(&owner); assert(!g_PauseRecordTiming && !strcmp(events,""));
    assert(firstManager.updateHead.link.next==&original.link);

    ResetPause(false); ReleasePauseRecordTiming(&owner);
    assert(!g_PauseRecordTiming && !firstManager.updateHead.link.next && !original.callback);
    assert(owner.element==&original && !strcmp(events,""));

    ResetPause(false); firstManager.updateHead.link.next=0;
    ReleasePauseRecordTiming(&owner);
    assert(!g_PauseRecordTiming && original.callback==Callback && owner.element==&original);

    ResetPause(false); g_MainRuntime.flags=0x8000; mutateEnter=true;
    expectedEnterDepth=0xff; expectedLeaveDepth=0; g_MainRuntime.criticalDepth[0]=0xff;
    ReleasePauseRecordTiming(&owner);
    assert(!strcmp(events,"EL") && !g_PauseRecordTiming && !original.callback);
    assert(!firstManager.updateHead.link.next && g_ChainManager==&secondManager);
    assert(owner.element==&replacementElement && replacementElement.callback==Callback);
    assert(g_MainRuntime.criticalDepth[0]==0xff);

    ResetPause(true); g_MainRuntime.flags=0x8000; flagsAfterDelete=0; mutateDelete=true;
    ChainElement *old=owner.element;
    ReleasePauseRecordTiming(&owner);
    assert(!strcmp(events,"ED") && !g_PauseRecordTiming && !trackedDelete);
    assert(owner.element==old && g_MainRuntime.criticalDepth[0]==1);

    ResetPause(true); flagsAfterDelete=0x8000; expectedLeaveDepth=0;
    ReleasePauseRecordTiming(&owner);
    assert(!strcmp(events,"DL") && !g_PauseRecordTiming && !trackedDelete);
    assert(g_MainRuntime.criticalDepth[0]==0xff);
    return 0;
}
