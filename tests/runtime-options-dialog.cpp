#include "RuntimeMainLoop.hpp"
#include "MainWindow.hpp"
#include <assert.h>
#include <string.h>

extern "C" { __declspec(align(4)) unsigned char FixtureRuntimeStorage[0xb44]; }
#pragma comment(linker,"/alternatename:?g_MainRuntime@@3UMainRuntimeView@@A=_FixtureRuntimeStorage")

namespace
{
unsigned char &Mode() { return FixtureRuntimeStorage[0x1e5]; }
unsigned int &Settings() { return *reinterpret_cast<unsigned int *>(FixtureRuntimeStorage + 0x200); }
unsigned int &Flags() { return *reinterpret_cast<unsigned int *>(FixtureRuntimeStorage + 0xb40); }
HWND Window() { return reinterpret_cast<HWND>(0x1234); }

UINT checks[6];
unsigned int queryCount, queries[8], sendCount, sends[8], getCount, gets[8], endCount;
unsigned int endFlags[4];

UINT WINAPI Checked(HWND window, int id)
{
    assert(window == Window() && id >= 202 && id <= 207 && id != 203);
    assert(queryCount < 8); queries[queryCount++] = id;
    return checks[id - 202];
}
BOOL WINAPI End(HWND window, INT_PTR result)
{
    assert(window == Window() && result == IDYES && endCount < 4);
    endFlags[endCount++] = Flags();
    return TRUE;
}
HWND WINAPI Get(HWND window, int id)
{
    assert(window == Window() && getCount < 8);
    gets[getCount++] = id;
    return reinterpret_cast<HWND>(id + 0x1000);
}
LRESULT WINAPI Send(HWND item, UINT msg, WPARAM w, LPARAM l)
{
    assert(msg == BM_SETCHECK && w == BST_CHECKED && l == 0);
    assert(sendCount < 8); sends[sendCount++] = reinterpret_cast<UINT>(item) - 0x1000;
    return 0;
}
void Reset(unsigned int settings, unsigned char mode, unsigned int flags)
{
    memset(FixtureRuntimeStorage, 0x5a, sizeof(FixtureRuntimeStorage));
    memset(checks, 0, sizeof(checks));
    Settings() = settings; Mode() = mode; Flags() = flags;
    queryCount = sendCount = getCount = endCount = 0;
}
void Guard()
{
    for (unsigned int i = 0; i < sizeof(FixtureRuntimeStorage); ++i)
        if (i != 0x1e5 && !(i >= 0x200 && i < 0x204) && i < 0xb40)
            assert(FixtureRuntimeStorage[i] == 0x5a);
}
}
extern "C" {
    UINT (WINAPI *FixtureChecked)(HWND, int) = Checked;
    BOOL (WINAPI *FixtureEnd)(HWND, INT_PTR) = End;
    HWND (WINAPI *FixtureGet)(HWND, int) = Get;
    LRESULT (WINAPI *FixtureSend)(HWND, UINT, WPARAM, LPARAM) = Send;
}
#pragma comment(linker,"/alternatename:__imp__IsDlgButtonChecked@8=_FixtureChecked")
#pragma comment(linker,"/alternatename:__imp__EndDialog@8=_FixtureEnd")
#pragma comment(linker,"/alternatename:__imp__GetDlgItem@8=_FixtureGet")
#pragma comment(linker,"/alternatename:__imp__SendMessageA@16=_FixtureSend")

int main()
{
    for (int show = 0; show < 2; ++show)
        for (int mode = 0; mode < 5; ++mode)
        {
            Reset(0xa55a0003u | (show ? 0x100 : 0), static_cast<unsigned char>(mode), 0x123400a5);
            assert(RuntimeOptionsDialog(Window(), WM_INITDIALOG, 0, 0) == FALSE);
            assert(Flags() == 0x123400c5);
            assert(queryCount == 0 && endCount == 0 && sendCount == getCount);
            assert(sendCount == static_cast<unsigned int>(show + (mode < 4)));
            if (show) assert(sends[0] == 202 && gets[0] == 202);
            if (mode < 4) assert(sends[show] == 204u + mode && gets[show] == 204u + mode);
            assert(Mode() == mode && Settings() == (0xa55a0003u | (show ? 0x100 : 0)));
            Guard();
        }
    for (int choice = 0; choice < 6; ++choice)
        for (int state = 0; state < 3; ++state)
        {
            Reset(0x123456ffu, 7, 0xdeadbeefu);
            checks[0] = state;
            if (choice < 4) checks[2 + choice] = BST_CHECKED;
            if (choice == 5) for (int i = 2; i < 6; ++i) checks[i] = BST_CHECKED;
            assert(RuntimeOptionsDialog(Window(), WM_COMMAND, MAKEWPARAM(208, 0x1234), 0) == TRUE);
            assert(Settings() == ((0x123456ffu & ~0x100u) | (state == BST_CHECKED ? 0x100 : 0)));
            assert(Mode() == (choice < 4 ? choice : 0));
            assert(queryCount == static_cast<unsigned int>(choice < 4 ? choice + 2 : choice == 5 ? 2 : 5));
            assert(queries[0] == 202);
            for (unsigned int i = 1; i < queryCount; ++i) assert(queries[i] == 203 + i);
            assert(Flags() == (0xdeadbeefu & ~0x60u) && endCount == 2);
            assert(endFlags[0] == Flags() && endFlags[1] == Flags());
            assert(!sendCount && !getCount);
            Guard();
        }
    for (unsigned int bits = 0; bits < 0x80; bits += 0x20)
    {
        Reset(0x100, 3, 0xcafe0081 | bits);
        assert(RuntimeOptionsDialog(Window(), WM_CLOSE, 0, 0) == TRUE);
        assert(Flags() == (0xcafe0081 | (bits == 0x40 ? 0x20 : bits)));
        assert(endCount == 1 && endFlags[0] == Flags() && !queryCount && !sendCount);
        assert(Mode() == 3 && Settings() == 0x100);
        Guard();
    }
    Reset(0x100, 2, 0x40);
    assert(!RuntimeOptionsDialog(Window(), WM_COMMAND, MAKEWPARAM(207, 208), 0));
    assert(!RuntimeOptionsDialog(Window(), WM_PAINT, 208, 0));
    assert(Mode() == 2 && Settings() == 0x100 && Flags() == 0x40);
    assert(!queryCount && !endCount && !sendCount && !getCount);
    Guard();
    return 0;
}
