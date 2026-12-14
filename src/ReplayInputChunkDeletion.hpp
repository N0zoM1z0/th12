#pragma once
#include "ReplaySessionLifetime.hpp"

// Non-null, independently emitted deleting owner. The return preserves the
// native storage identity; the returned address must not be dereferenced.
ReplayInputChunkView *__stdcall DeleteReplayInputChunk(ReplayInputChunkView *chunk);
