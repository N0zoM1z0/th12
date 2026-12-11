#include "RuntimeWindowStartup.hpp"
#include "MainWindow.hpp"

extern "C" int __stdcall RuntimeWindowStartupProbe(HINSTANCE instance, HWND window, UINT message, WPARAM wParam, LPARAM lParam, int operation)
{
    if (operation == 0) return CreateMainRuntimeWindow(instance);
    return MainWindowProc(window, message, wParam, lParam);
}
