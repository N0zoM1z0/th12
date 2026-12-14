#include "ReplayInputMetrics.hpp"

int __stdcall GetReplayInputSampleBytes(const ReplayInputChunkView *chunk)
{
    return static_cast<int>(chunk->cursor18a0 - chunk->storage151c);
}

int __stdcall GetReplayInputRecordBytes(const ReplayInputChunkView *chunk)
{
    return static_cast<int>(chunk->recordEnd - chunk->records) * sizeof(ReplayInputRecordView);
}

int __stdcall GetReplayInputRecordCount(const ReplayInputChunkView *chunk)
{
    return static_cast<int>(chunk->recordEnd - chunk->records);
}

int __stdcall GetReplayInputTotalBytes(const ReplayInputChunkView *chunk)
{
    return static_cast<int>(chunk->recordEnd - chunk->records) * sizeof(ReplayInputRecordView)
        + static_cast<int>(chunk->cursor18a0 - chunk->storage151c);
}

void __stdcall SaveReplayFrameCursor(ReplayFrameCursorView *cursor)
{
    cursor->savedFrame = cursor->frame;
    cursor->savedOffset = cursor->offset;
    cursor->unknown014 = 0;
}

void __stdcall SaveReplayFrameCursorBeforeStart(ReplayFrameCursorView *cursor)
{
    cursor->savedFrame = cursor->frame;
    cursor->savedOffset = cursor->offset;
    cursor->unknown014 = ~0u;
}
