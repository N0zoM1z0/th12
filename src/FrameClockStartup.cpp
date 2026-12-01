#include "FrameClock.hpp"
#include <Windows.h>

extern BOOL g_SavedScreenSaverActive;
extern BOOL g_SavedLowPowerActive;
extern BOOL g_SavedPowerOffActive;

void __cdecl InitializeFrameClockAndPowerSettings()
{
    SystemParametersInfoA(SPI_GETSCREENSAVEACTIVE, 0, &g_SavedScreenSaverActive, 0);
    SystemParametersInfoA(SPI_GETLOWPOWERACTIVE, 0, &g_SavedLowPowerActive, 0);
    SystemParametersInfoA(SPI_GETPOWEROFFACTIVE, 0, &g_SavedPowerOffActive, 0);
    SystemParametersInfoA(SPI_SETSCREENSAVEACTIVE, 0, NULL, SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETLOWPOWERACTIVE, 0, NULL, SPIF_SENDCHANGE);
    SystemParametersInfoA(SPI_SETPOWEROFFACTIVE, 0, NULL, SPIF_SENDCHANGE);
    QueryPerformanceFrequency(reinterpret_cast<LARGE_INTEGER *>(&g_FrameClockFrequency));
    QueryPerformanceCounter(reinterpret_cast<LARGE_INTEGER *>(&g_FrameClockCounterBase));
}
