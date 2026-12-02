#pragma once

// Observed no-input/RET outer owner at421CD0 and its five-byte tail entry at
// 422280. The nominal CRT thread-callback declaration remains unknown.
int __cdecl StartRuntimeSession();
int __cdecl RuntimeSessionWorkerEntry();
