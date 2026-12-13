#include "FramePulseWorker.hpp"
#include "FrameClock.hpp"
#include <Windows.h>

__declspec(noinline) void __cdecl RunFramePulseWorker()
{
    g_FramePulseState.flags |= 2;
    if (!(g_FramePulseState.flags & 1))
    {
        do
        {
            double current, deadline;
            do
            {
                current = GetFrameClockSeconds();
                g_FramePulseState.current = current;
                if (current < g_FramePulseState.previous)
                {
                    deadline = current;
                    g_FramePulseState.deadline = current;
                }
                else deadline = g_FramePulseState.deadline;
                g_FramePulseState.previous = current;
            } while (!(current > deadline));

            if (current > deadline)
            {
                do
                {
                    deadline += 1.0 / 60.0;
                } while (deadline < current);
                g_FramePulseState.deadline = deadline;
            }
            ++g_FramePulseState.ticks;
            Sleep(13);
        } while (!(g_FramePulseState.flags & 1));
    }
}

unsigned int __stdcall FramePulseThread()
{
    RunFramePulseWorker();
    g_FramePulseState.stopRequested = 1;
    return 0;
}
