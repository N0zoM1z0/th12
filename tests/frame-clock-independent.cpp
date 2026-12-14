#include "FrameClockIndependent.hpp"
#include <windows.h>
#include <mmsystem.h>
#include <assert.h>
#include <math.h>
#include <stdio.h>

BOOL g_SavedScreenSaverActive, g_SavedLowPowerActive, g_SavedPowerOffActive;
__int64 g_FrameClockFrequency, g_FrameClockCounterBase;
double g_FrameClockOrigin;

namespace
{
unsigned int powerCalls, imeCalls, counterCalls, tickCalls;
__int64 counterValue;
DWORD tickValue;
bool replaceSavedValues;
UINT expectedPower[3];

void CheckClock(__int64 frequency, __int64 base, __int64 counter, DWORD tick,
    double origin, double expectedResult, double expectedOrigin)
{
    g_FrameClockFrequency = frequency;
    g_FrameClockCounterBase = base;
    g_FrameClockOrigin = origin;
    counterValue = counter;
    tickValue = tick;
    counterCalls = tickCalls = 0;
    const double actual = GetUnlockedFrameClockSeconds();
    assert(fabs(actual - expectedResult) < 1e-8);
    assert(fabs(g_FrameClockOrigin - expectedOrigin) < 1e-8);
    assert(g_FrameClockFrequency == frequency && g_FrameClockCounterBase == base);
    assert(counterCalls == (frequency != 0) && tickCalls == (frequency == 0));
}
}

extern "C" BOOL WINAPI FixtureSystemParametersInfoA(UINT action, UINT value,
    PVOID data, UINT flags)
{
    static const UINT actions[] = {SPI_SETSCREENSAVEACTIVE,
        SPI_SETLOWPOWERACTIVE, SPI_SETPOWEROFFACTIVE};
    assert(powerCalls < 3 && !imeCalls && action == actions[powerCalls]);
    assert(value == expectedPower[powerCalls] && !data && flags == SPIF_SENDCHANGE);
    ++powerCalls;
    if (replaceSavedValues && powerCalls == 1)
    {
        g_SavedLowPowerActive = 7;
        g_SavedPowerOffActive = 9;
    }
    return FALSE; // The native owner ignores the API status.
}

extern "C" BOOL WINAPI FixtureEnableIME(HWND window, BOOL enabled)
{
    assert(powerCalls == 3 && !imeCalls && !window && enabled == TRUE);
    ++imeCalls;
    return FALSE;
}

extern "C" BOOL WINAPI FixtureQueryPerformanceCounter(LARGE_INTEGER *counter)
{
    assert(!counterCalls && !tickCalls);
    ++counterCalls;
    counter->QuadPart = counterValue;
    return TRUE;
}

extern "C" DWORD WINAPI FixtureTimeGetTime()
{
    assert(!counterCalls && !tickCalls);
    ++tickCalls;
    return tickValue;
}

int main()
{
    for (int update = 0; update < 2; ++update)
    {
        g_SavedScreenSaverActive = 1;
        g_SavedLowPowerActive = 0;
        g_SavedPowerOffActive = -1;
        replaceSavedValues = update != 0;
        expectedPower[0] = 1;
        expectedPower[1] = update ? 7 : 0;
        expectedPower[2] = update ? 9 : 0xffffffffu;
        powerCalls = imeCalls = 0;
        RestoreFrameClockPowerSettings();
        assert(powerCalls == 3 && imeCalls == 1);
        assert(g_SavedScreenSaverActive == 1 &&
            g_SavedLowPowerActive == (update ? 7 : 0) &&
            g_SavedPowerOffActive == (update ? 9 : -1));
    }

    CheckClock(1000, 100, 2600, 0, 1.0, 1.5, 1.0);
    CheckClock(1000, 100, 600, 0, 1.0, 0.0, 0.5);
    CheckClock(1000, 100, -400, 0, 0.0, 0.0, -0.5);
    CheckClock(0x100000000i64, 100, 0x100000064i64, 0, 0.25, 0.75, 0.25);
    CheckClock(0, 17, 0, 2500, 1.0, 1.5, 1.0);
    CheckClock(0, 17, 0, 500, 1.0, 0.0, 0.5);
    CheckClock(0, 17, 0, 0x80000000u, 0.0, 2147483.648, 0.0);
    CheckClock(0, 17, 0, 0xffffffffu, 0.0, 4294967.295, 0.0);
    CheckClock(0, 17, 0, 0, 4294967.295, 0.0, 0.0);
    puts("Independent frame clock and power settings passed (11 cases)");
    return 0;
}
