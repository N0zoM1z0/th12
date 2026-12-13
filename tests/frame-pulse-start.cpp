#include "FramePulseStart.hpp"
#include "RuntimeWorkerStart.hpp"
#include "FrameClock.hpp"
#include <process.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>

FramePulseStateView g_FramePulseState;

namespace
{
FramePulseStateView state;
HANDLE oldHandle;
bool failStart;
int beginCalls;
RuntimeWorkerView &Worker()
{
    return *reinterpret_cast<RuntimeWorkerView *>(&state);
}
void Run(bool old, bool failure)
{
    memset(&state, 0xa5, sizeof(state));
    memset(&g_FramePulseState, 0x35, sizeof(g_FramePulseState));
    FramePulseStateView globalBefore;
    memcpy(&globalBefore, &g_FramePulseState, sizeof(globalBefore));
    oldHandle = old ? CreateEventA(0, TRUE, TRUE, 0) : 0;
    assert(!old || oldHandle);
    Worker().thread = oldHandle;
    Worker().threadId = 98;
    state.flags = 0x8f;
    state.ticks = 123;
    FramePulseStateView expected;
    memcpy(&expected, &state, sizeof(expected));
    expected.flags &= ~7u;
    expected.ticks = 0;
    RuntimeWorkerView &wanted = *reinterpret_cast<RuntimeWorkerView *>(&expected);
    wanted.thread = failure ? 0 : reinterpret_cast<HANDLE>(0x45670000);
    wanted.threadId = failure ? 98 : 901;
    wanted.entry = reinterpret_cast<void *>(FramePulseThread);
    wanted.active = 1;
    wanted.stopRequested = 0;
    beginCalls = 0;
    failStart = failure;
    StartFramePulseWorker(&state);
    assert(beginCalls == 1);
    assert(!memcmp(&state, &expected, sizeof(state)));
    assert(!memcmp(&g_FramePulseState, &globalBefore, sizeof(globalBefore)));
}
}

// Observe the real CRT start interface without creating a worker thread.
extern "C" uintptr_t __cdecl _beginthreadex(void *security, unsigned stackSize,
    unsigned (__stdcall *routine)(void *), void *context, unsigned flags, unsigned *threadId)
{
    ++beginCalls;
    assert(!security && !stackSize && !context && !flags);
    assert(threadId == &Worker().threadId && *threadId == 98);
    assert(reinterpret_cast<void *>(routine) == reinterpret_cast<void *>(FramePulseThread));
    assert(Worker().entry == reinterpret_cast<void *>(FramePulseThread));
    assert(!Worker().thread && Worker().active == 1 && !Worker().stopRequested);
    assert(state.flags == 0x88 && !state.ticks);
    if (oldHandle)
    {
        DWORD value;
        assert(!GetHandleInformation(oldHandle, &value) && GetLastError() == ERROR_INVALID_HANDLE);
    }
    if (failStart) return 0;
    *threadId = 901;
    return 0x45670000;
}

double __cdecl GetFrameClockSeconds()
{
    assert(false); // Starting the callback must not execute it synchronously.
    return 0;
}

int main()
{
    for (int old = 0; old < 2; ++old)
        for (int failure = 0; failure < 2; ++failure)
            Run(old != 0, failure != 0);
    printf("frame pulse start source examples passed (four cases)\n");
    return 0;
}
