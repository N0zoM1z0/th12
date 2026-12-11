#include "RuntimeWindowStartup.hpp"
#include "MainWindow.hpp"
#include "DirectInputSetup.hpp"
#include "RuntimeSceneOwners.hpp"
#include "RuntimeFramePresent.hpp"

namespace
{
struct WindowStartupRuntime
{
    unsigned char unknown000[0x10];
    RECT windowRect;
    unsigned char unknown020[0x58-0x20];
    HWND deviceWindow;
    unsigned char unknown05c[0x1e5-0x5c];
    unsigned char windowMode, frameSkip;
    unsigned char unknown1e7[4];
    unsigned char syncMode;
    unsigned char unknown1ec[4];
    LONG windowX, windowY;
};
struct WindowPacingProfiles
{
    unsigned char unknown000[0x7c];
    RuntimeFramePacingView::SleepProfile profiles[4];
};
typedef char WindowStartupLayout[(offsetof(WindowStartupRuntime,windowRect)==0x10 &&
    offsetof(WindowStartupRuntime,deviceWindow)==0x58 && offsetof(WindowStartupRuntime,windowMode)==0x1e5 &&
    offsetof(WindowStartupRuntime,syncMode)==0x1eb && offsetof(WindowStartupRuntime,windowX)==0x1f0)?1:-1];
}

int __stdcall CreateMainRuntimeWindow(HINSTANCE instance)
{
    WNDCLASSA wc = {0};
    wc.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    wc.hCursor = LoadCursorA(0, IDC_ARROW);
    wc.hInstance = instance;
    wc.lpfnWndProc = MainWindowProc;
    WindowRuntimeView &window = *reinterpret_cast<WindowRuntimeView *>(&g_MainRuntime);
    window.active = 1;
    window.inactive = 0;
    wc.lpszClassName = "BASE";
    RegisterClassA(&wc);
    WindowStartupRuntime &runtime = *reinterpret_cast<WindowStartupRuntime *>(&g_MainRuntime);
    unsigned int options = window.resizeFlags;
    options ^= ((static_cast<unsigned int>(runtime.windowMode) << 2) ^ options) & 0xc;
    window.windowed = (options & 0xc) != 0;
    if (runtime.frameSkip == 0 && runtime.syncMode == 2) options |= 0x10;
    else options &= ~0x10u;
    window.resizeFlags = options;
    RuntimeFramePacingView::SleepProfile *profiles = reinterpret_cast<WindowPacingProfiles *>(&g_InputWindow)->profiles;
    profiles[0].maximum = 15; profiles[0].current = 15; profiles[0].streak = 0;
    profiles[1].maximum = 12; profiles[1].current = 12; profiles[1].streak = 0;
    profiles[2].maximum = 12; profiles[2].current = 12; profiles[2].streak = 0;
    profiles[3].maximum = 8; profiles[3].current = 8; profiles[3].streak = 0;
    g_RuntimeSceneLoading = 0;
    if (!window.windowed)
        g_InputWindow = CreateWindowExA(0, "BASE", "\223\214\225\373\220\257\230@\221D\201@\201` Undefined Fantastic Object. ver 1.00b", 0x90000000u,
            0, 0, 640, 480, 0, 0, instance, 0);
    else
    {
        int width, height;
        unsigned int scale = (options >> 2) & 3;
        if (scale == 3)
        {
            width = 2 * GetSystemMetrics(SM_CXFIXEDFRAME) + 1280;
            height = 2 * GetSystemMetrics(SM_CYFIXEDFRAME) + 960;
        }
        else if (scale == 2)
        {
            width = 2 * GetSystemMetrics(SM_CXFIXEDFRAME) + 960;
            height = 2 * GetSystemMetrics(SM_CYFIXEDFRAME) + 720;
        }
        else
        {
            width = 2 * GetSystemMetrics(SM_CXFIXEDFRAME) + 640;
            height = 2 * GetSystemMetrics(SM_CYFIXEDFRAME) + 480;
        }
        height += GetSystemMetrics(SM_CYCAPTION);
        g_InputWindow = CreateWindowExA(0, "BASE", "\223\214\225\373\220\257\230@\221D\201@\201` Undefined Fantastic Object. ver 1.00b", 0x100b0000u,
            runtime.windowX, runtime.windowY, width, height, 0, 0, instance, 0);
    }
    GetWindowRect(g_InputWindow, &runtime.windowRect);
    runtime.deviceWindow = g_InputWindow;
    if (!g_InputWindow) return 1;
    SendMessageA(g_InputWindow, WM_SYSCOMMAND, SC_MINIMIZE, 0);
    Sleep(16);
    SendMessageA(g_InputWindow, WM_SYSCOMMAND, SC_RESTORE, 0);
    return 0;
}
