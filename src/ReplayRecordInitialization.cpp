#include "ReplayRecordInitialization.hpp"

ReplayStartupStageView *__stdcall InitializeReplayStageRecord(ReplayStartupStageView *stage)
{
    memset(stage, 0, sizeof(*stage));
    return stage;
}

ReplayStartupPayloadView *__stdcall InitializeReplayPayloadRecord(ReplayStartupPayloadView *payload)
{
    payload->settings.Initialize();
    memset(payload, 0, sizeof(*payload));
    return payload;
}

ReplayStartupMetadataView *__stdcall InitializeReplayMetadataRecord(ReplayStartupMetadataView *metadata)
{
    memset(metadata, 0, sizeof(*metadata));
    metadata->signature = 0x72323174u;
    metadata->version = 4;
    metadata->flags10 = 0x100;
    return metadata;
}

ReplayInputChunkView *__stdcall InitializeReplayInputChunk(ReplayInputChunkView *chunk)
{
    memset(chunk, 0, sizeof(*chunk));
    chunk->cursor18a0 = chunk->storage151c;
    ReplayInputRecordView **recordCursor = &chunk->recordEnd;
    *recordCursor = chunk->records;
    chunk->link.value = chunk;
    chunk->link.next = 0;
    chunk->link.previous = 0;
    return chunk;
}
