#pragma once
#include "ReplaySessionLifetime.hpp"

// Independent native record-block metrics and cursor snapshot operations.
// Original nominal declarations and standalone callers remain open.
int __stdcall GetReplayInputSampleBytes(const ReplayInputChunkView *chunk);
int __stdcall GetReplayInputRecordBytes(const ReplayInputChunkView *chunk);
int __stdcall GetReplayInputRecordCount(const ReplayInputChunkView *chunk);
int __stdcall GetReplayInputTotalBytes(const ReplayInputChunkView *chunk);
void __stdcall SaveReplayFrameCursor(ReplayFrameCursorView *cursor);
void __stdcall SaveReplayFrameCursorBeforeStart(ReplayFrameCursorView *cursor);
