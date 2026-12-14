#include "RuntimeMainLoop.hpp"
#include "MainWindow.hpp"

namespace
{
struct RuntimeOptionsSettingsView
{
    unsigned char unknown000[0x1e5];
    unsigned char windowMode;
    unsigned char unknown1e6[0x200 - 0x1e6];
    unsigned int settings;
};
typedef char ModeOffset[(offsetof(RuntimeOptionsSettingsView, windowMode) == 0x1e5) ? 1 : -1];
typedef char SettingsOffset[(offsetof(RuntimeOptionsSettingsView, settings) == 0x200) ? 1 : -1];

static __forceinline RuntimeOptionsSettingsView &Options()
{
    return *reinterpret_cast<RuntimeOptionsSettingsView *>(&g_MainRuntime);
}
static __forceinline unsigned int &ResizeFlags()
{
    return reinterpret_cast<WindowRuntimeView *>(&g_MainRuntime)->resizeFlags;
}
}

INT_PTR CALLBACK RuntimeOptionsDialog(HWND window, UINT message, WPARAM wParam, LPARAM)
{
    switch (message)
    {
    case WM_COMMAND:
        if (LOWORD(wParam) != 208)
            break;
        if (IsDlgButtonChecked(window, 202) == BST_CHECKED)
            Options().settings |= 0x100;
        else
            Options().settings &= ~0x100u;

        if (IsDlgButtonChecked(window, 204) == BST_CHECKED)
            Options().windowMode = 0;
        else if (IsDlgButtonChecked(window, 205) == BST_CHECKED)
            Options().windowMode = 1;
        else if (IsDlgButtonChecked(window, 206) == BST_CHECKED)
            Options().windowMode = 2;
        else
            Options().windowMode = IsDlgButtonChecked(window, 207) == BST_CHECKED ? 3 : 0;

        ResizeFlags() &= ~0x60u;
        EndDialog(window, IDYES);
        // The original command path continues through the close handler.
    case WM_CLOSE:
        if ((ResizeFlags() & 0x60) == 0x40)
            ResizeFlags() = (ResizeFlags() & ~0x40u) | 0x20;
        EndDialog(window, IDYES);
        return TRUE;

    case WM_INITDIALOG:
        if (Options().settings & 0x100)
            SendMessageA(GetDlgItem(window, 202), BM_SETCHECK, BST_CHECKED, 0);
        switch (Options().windowMode)
        {
        case 0:
            SendMessageA(GetDlgItem(window, 204), BM_SETCHECK, BST_CHECKED, 0);
            break;
        case 1:
            SendMessageA(GetDlgItem(window, 205), BM_SETCHECK, BST_CHECKED, 0);
            break;
        case 2:
            SendMessageA(GetDlgItem(window, 206), BM_SETCHECK, BST_CHECKED, 0);
            break;
        case 3:
            SendMessageA(GetDlgItem(window, 207), BM_SETCHECK, BST_CHECKED, 0);
            break;
        }
        ResizeFlags() = (ResizeFlags() & ~0x20u) | 0x40;
        break;
    }
    return FALSE;
}
