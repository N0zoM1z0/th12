#pragma once
#include "MainRuntime.hpp"

int WINAPI RunMainRuntime(HINSTANCE instance, HINSTANCE previous, LPSTR command, int show);

// Reviewed native boundaries, still open as source owners. These declarations
// describe the actual calls; the diagnostic link is not an executable product.
int __cdecl InspectRuntimeLaunchContext(); // 451530
int __stdcall LoadRuntimeConfiguration(MainRuntimeView *runtime); // 42FEB0
int __cdecl ComputeRuntimeImageChecksum(); // 4516A0
INT_PTR CALLBACK RuntimeOptionsDialog(HWND window, UINT message, WPARAM wParam, LPARAM lParam); // 4518C0
int __cdecl InitializeRuntimeScene(); // 42F8C0
