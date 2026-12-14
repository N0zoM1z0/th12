#include "ReplayRecordInitialization.hpp"

extern "C" void *__stdcall ReplayRecordInitializationProbe(int operation,
    ReplayStartupStageView *stage, ReplayStartupPayloadView *payload,
    ReplayStartupMetadataView *metadata, ReplayInputChunkView *chunk,
    ReplaySettingsSnapshotView *settings)
{
    switch (operation)
    {
    case 0: return InitializeReplayStageRecord(stage);
    case 1: return InitializeReplayPayloadRecord(payload);
    case 2: return InitializeReplayMetadataRecord(metadata);
    case 3: return InitializeReplayInputChunk(chunk);
    default: settings->Initialize(); return settings;
    }
}
