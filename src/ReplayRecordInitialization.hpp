#pragma once
#include "ReplayStartup.hpp"

// Independently emitted native initialization owners. Storage is supplied
// by the caller; no new allocation or record-size assumption is introduced.
ReplayStartupStageView *__stdcall InitializeReplayStageRecord(ReplayStartupStageView *stage);
ReplayStartupPayloadView *__stdcall InitializeReplayPayloadRecord(ReplayStartupPayloadView *payload);
ReplayStartupMetadataView *__stdcall InitializeReplayMetadataRecord(ReplayStartupMetadataView *metadata);
ReplayInputChunkView *__stdcall InitializeReplayInputChunk(ReplayInputChunkView *chunk);
