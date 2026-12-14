#pragma once
#include "ReplaySessionLifetime.hpp"
#include "Random.hpp"

char *__stdcall GetReplayUserName(const ReplaySessionView *replay);
int __cdecl GetReplayRuntimeFlags();
void __cdecl ResetReplayRandomCalls();
unsigned short __cdecl GetReplayRandomSeed();
void __stdcall UnlinkReplayInputChunk(ReplayInputChunkView *chunk);
