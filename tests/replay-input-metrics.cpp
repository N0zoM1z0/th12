#include "ReplayInputMetrics.hpp"
#include <assert.h>
#include <string.h>

namespace
{
struct GuardedChunk
{
    unsigned int before;
    ReplayInputChunkView chunk;
    unsigned int after;
};
struct GuardedCursor
{
    unsigned int before;
    ReplayFrameCursorView cursor;
    unsigned int after;
};
}

int main()
{
    GuardedChunk actual;
    actual.before = 0x12345678u;
    actual.after = 0x87654321u;
    memset(actual.chunk.records, 0xa5, sizeof(actual.chunk.records));
    memset(actual.chunk.storage151c, 0x5a, sizeof(actual.chunk.storage151c));
    const int recordCounts[] = {0, 1, 2, 299, 899, 900};
    const int sampleCounts[] = {0, 1, 29, 30, sizeof(actual.chunk.storage151c)};
    unsigned char expected[sizeof(actual)];
    for (unsigned int i = 0; i < sizeof(recordCounts)/sizeof(recordCounts[0]); ++i)
        for (unsigned int j = 0; j < sizeof(sampleCounts)/sizeof(sampleCounts[0]); ++j)
        {
            actual.chunk.recordEnd = actual.chunk.records + recordCounts[i];
            actual.chunk.cursor18a0 = actual.chunk.storage151c + sampleCounts[j];
            memcpy(expected, &actual, sizeof(actual));
            assert(GetReplayInputSampleBytes(&actual.chunk) == sampleCounts[j]);
            assert(GetReplayInputRecordCount(&actual.chunk) == recordCounts[i]);
            assert(GetReplayInputRecordBytes(&actual.chunk) == recordCounts[i] * 6);
            assert(GetReplayInputTotalBytes(&actual.chunk) == recordCounts[i] * 6 + sampleCounts[j]);
            assert(!memcmp(expected, &actual, sizeof(actual)));
        }

    GuardedCursor cursor;
    cursor.before = 0x11223344u;
    cursor.after = 0x88776655u;
    const unsigned int words[] = {0, 1, 0x7fffffffu, 0x80000000u, 0xffffffffu};
    for (unsigned int i = 0; i < sizeof(words)/sizeof(words[0]); ++i)
        for (unsigned int j = 0; j < sizeof(words)/sizeof(words[0]); ++j)
        {
            cursor.cursor.frame = words[i];
            cursor.cursor.offset = words[j];
            cursor.cursor.savedFrame = 0x12345678u;
            cursor.cursor.savedOffset = 0x87654321u;
            cursor.cursor.unknown010 = 0xdeadbeefu;
            cursor.cursor.unknown014 = 0xa5a5a5a5u;
            unsigned char snapshot[sizeof(cursor)];
            memcpy(snapshot, &cursor, sizeof(cursor));
            ReplayFrameCursorView *fields = reinterpret_cast<ReplayFrameCursorView *>(snapshot + offsetof(GuardedCursor, cursor));
            fields->savedFrame = words[i];
            fields->savedOffset = words[j];
            fields->unknown014 = 0;
            SaveReplayFrameCursor(&cursor.cursor);
            assert(!memcmp(snapshot, &cursor, sizeof(cursor)));
            fields->unknown014 = ~0u;
            SaveReplayFrameCursorBeforeStart(&cursor.cursor);
            assert(!memcmp(snapshot, &cursor, sizeof(cursor)));
        }
    return 0;
}
