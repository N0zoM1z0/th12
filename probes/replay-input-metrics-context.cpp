#include "ReplayInputMetrics.hpp"

extern "C" int __stdcall ReplayInputMetricsProbe(int operation,
    const ReplayInputChunkView *chunk, ReplayFrameCursorView *cursor)
{
    switch (operation)
    {
    case 0: return GetReplayInputSampleBytes(chunk);
    case 1: return GetReplayInputRecordBytes(chunk);
    case 2: return GetReplayInputRecordCount(chunk);
    case 3: return GetReplayInputTotalBytes(chunk);
    case 4: SaveReplayFrameCursor(cursor); break;
    default: SaveReplayFrameCursorBeforeStart(cursor); break;
    }
    return 0;
}
