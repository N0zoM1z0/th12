#pragma once
#include <time.h>

__time64_t __stdcall WriteReplayTimestamp(__time64_t *timestamp);
int __stdcall CaptureReplaySaveTimestamp(int extraSelection);
