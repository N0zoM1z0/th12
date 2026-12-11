#pragma once

int __stdcall CaptureRuntimeSnapshot(const char *filename);
void __cdecl WriteRuntimeSnapshot(void *context);
