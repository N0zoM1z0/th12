#include "ReplayRecordInitialization.hpp"
#include <assert.h>
#include <string.h>

JoystickBindingsView g_JoystickBindings;

namespace
{
template<class T> struct Guarded
{
    unsigned int before;
    T value;
    unsigned int after;
};

template<class T> void Fill(Guarded<T> &record, unsigned char pattern)
{
    record.before = 0x12345678u;
    record.after = 0x87654321u;
    memset(&record.value, pattern, sizeof(T));
}

template<class T> void CheckGuards(const Guarded<T> &record)
{
    assert(record.before == 0x12345678u);
    assert(record.after == 0x87654321u);
}

template<class T> void CheckZero(const T &value)
{
    unsigned char expected[sizeof(T)] = {0};
    assert(!memcmp(&value, expected, sizeof(T)));
}
}

int main()
{
    Guarded<ReplayStartupStageView> stage;
    Guarded<ReplayStartupPayloadView> payload;
    Guarded<ReplayStartupMetadataView> metadata;
    Guarded<ReplayInputChunkView> chunk;
    const unsigned char patterns[] = {0, 0xa5, 0xff};

    for (unsigned int i=0; i<sizeof(patterns); ++i)
    {
        memset(&g_JoystickBindings, patterns[i], sizeof(g_JoystickBindings));
        JoystickBindingsView bindings = g_JoystickBindings;
        Fill(stage, patterns[i]);
        Fill(payload, patterns[i]);
        Fill(metadata, patterns[i]);
        Fill(chunk, patterns[i]);

        assert(InitializeReplayStageRecord(&stage.value) == &stage.value);
        CheckZero(stage.value);
        assert(InitializeReplayPayloadRecord(&payload.value) == &payload.value);
        CheckZero(payload.value);
        assert(!memcmp(&g_JoystickBindings, &bindings, sizeof(bindings)));

        assert(InitializeReplayMetadataRecord(&metadata.value) == &metadata.value);
        unsigned char expectedMetadata[sizeof(metadata.value)] = {0};
        const unsigned int signature = 0x72323174u, flags = 0x100u;
        const unsigned short version = 4;
        memcpy(expectedMetadata, &signature, 4);
        memcpy(expectedMetadata+4, &version, 2);
        memcpy(expectedMetadata+0x10, &flags, 4);
        assert(!memcmp(expectedMetadata, &metadata.value, sizeof(metadata.value)));

        assert(InitializeReplayInputChunk(&chunk.value) == &chunk.value);
        unsigned char expectedChunk[sizeof(chunk.value)] = {0};
        ReplayInputRecordView *recordEnd = chunk.value.records;
        unsigned char *sampleCursor = chunk.value.storage151c;
        ReplayInputChunkView *self = &chunk.value;
        memcpy(expectedChunk+0x1518, &recordEnd, sizeof(recordEnd));
        memcpy(expectedChunk+0x18a0, &sampleCursor, sizeof(sampleCursor));
        memcpy(expectedChunk+0x18a4, &self, sizeof(self));
        assert(!memcmp(expectedChunk, &chunk.value, sizeof(chunk.value)));

        CheckGuards(stage);
        CheckGuards(payload);
        CheckGuards(metadata);
        CheckGuards(chunk);
    }
    return 0;
}
