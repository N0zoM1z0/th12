#pragma once
#include "MainRuntime.hpp"

// Native shortcut reader used by the startup context inspector.
int __stdcall ResolveRuntimeShortcut(char *destination, const char *path);
int __cdecl InspectRuntimeLaunchContext();
