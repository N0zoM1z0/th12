#include "FramePulseWorker.hpp"
#include "FrameClock.hpp"
#include <Windows.h>
#include <assert.h>
#include <math.h>
#include <string.h>

FramePulseStateView g_FramePulseState;

namespace
{
const double *samples;
int sampleCount, sampleIndex, sleeps, sleepLimit;
double deadlines[4];
unsigned int initialTicks;
bool stopDuringPoll;

void Begin(const double *values, int count, int limit)
{
    memset(&g_FramePulseState, 0, sizeof(g_FramePulseState));
    g_FramePulseState.flags = 0x80;
    g_FramePulseState.ticks = 7;
    initialTicks = 7;
    samples = values; sampleCount = count; sampleIndex = sleeps = 0;
    sleepLimit = limit;
    stopDuringPoll = false;
}
void Near(double value, double expected)
{
    assert(fabs(value - expected) < 1e-12);
}
}

double __cdecl GetFrameClockSeconds()
{
    assert(sampleIndex < sampleCount);
    assert(g_FramePulseState.flags & 2);
    if (stopDuringPoll && sampleIndex == 0)
        g_FramePulseState.flags |= 1;
    return samples[sampleIndex++];
}

extern "C" void WINAPI Sleep(DWORD milliseconds)
{
    assert(milliseconds == 13 && sleeps < sleepLimit && sleeps < 4);
    assert(g_FramePulseState.current == g_FramePulseState.previous);
    assert(g_FramePulseState.deadline >= g_FramePulseState.current);
    assert(g_FramePulseState.ticks == initialTicks + sleeps + 1);
    assert(!g_FramePulseState.stopRequested);
    deadlines[sleeps++] = g_FramePulseState.deadline;
    if (sleeps == sleepLimit) g_FramePulseState.flags |= 1;
}

int main()
{
    // Already stopped: publish running bit, no clock read or sleep.
    Begin(0, 0, 0);
    g_FramePulseState.flags |= 1;
    assert(FramePulseThread() == 0);
    assert(g_FramePulseState.flags == 0x83 && g_FramePulseState.stopRequested == 1);
    assert(!sampleIndex && !sleeps && g_FramePulseState.ticks == 7);

    // Equality polls again. Several missed deadlines count as one pulse.
    const double first[] = {0.0, 0.001, 0.005, 0.24};
    Begin(first, 4, 2);
    assert(FramePulseThread() == 0);
    assert(sampleIndex == 4 && sleeps == 2 && g_FramePulseState.ticks == 9);
    Near(deadlines[0], 1.0 / 60.0);
    Near(deadlines[1], 0.25);
    assert(g_FramePulseState.stopRequested == 1 && g_FramePulseState.flags == 0x83);

    // A clock rollback resets the deadline before waiting for a new sample.
    const double rollback[] = {1.0, 1.0, 1.01};
    Begin(rollback, 3, 1);
    g_FramePulseState.previous = 10.0;
    g_FramePulseState.deadline = 10.0;
    RunFramePulseWorker();
    assert(sampleIndex == 3 && sleeps == 1 && !g_FramePulseState.stopRequested);
    Near(deadlines[0], 1.0 + 1.0 / 60.0);

    // The inner polling loop does not resample the stop flag until a pulse.
    const double stop[] = {0.0, 0.01};
    Begin(stop, 2, 1);
    stopDuringPoll = true;
    assert(FramePulseThread() == 0);
    assert(sampleIndex == 2 && sleeps == 1 && g_FramePulseState.stopRequested == 1);
    return 0;
}
