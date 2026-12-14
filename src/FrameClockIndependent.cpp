#include "FrameClockIndependent.hpp"
#include <windows.h>
#include <mmsystem.h>

extern BOOL g_SavedScreenSaverActive, g_SavedLowPowerActive, g_SavedPowerOffActive;
extern "C" BOOL WINAPI WINNLSEnableIME(HWND, BOOL);

void __cdecl RestoreFrameClockPowerSettings()
{
    SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, g_SavedScreenSaverActive, 0, SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETLOWPOWERACTIVE, g_SavedLowPowerActive, 0, SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETPOWEROFFACTIVE, g_SavedPowerOffActive, 0, SPIF_SENDCHANGE);
    WINNLSEnableIME(0, TRUE);
}

double __cdecl GetUnlockedFrameClockSeconds()
{
    double seconds;
    LARGE_INTEGER counter;
    if (g_FrameClockFrequency != 0)
    {
        QueryPerformanceCounter(&counter);
        seconds = static_cast<double>(counter.QuadPart - g_FrameClockCounterBase) /
            static_cast<double>(g_FrameClockFrequency);
    }
    else
        seconds = static_cast<double>(timeGetTime()) / 1000.0;
    if (g_FrameClockOrigin > seconds)
        g_FrameClockOrigin = seconds;
    return seconds - g_FrameClockOrigin;
}
