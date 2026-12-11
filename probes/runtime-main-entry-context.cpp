#include "RuntimeMainLoop.hpp"

// A genuine four-argument WinMain caller outside LTCG, like the CRT startup.
// Retain the public stack contract rather than specializing unused inputs.
int WINAPI CallRuntimeMainEntry(HINSTANCE instance, HINSTANCE previous, LPSTR command, int show)
{
    return RunMainRuntime(instance, previous, command, show);
}
