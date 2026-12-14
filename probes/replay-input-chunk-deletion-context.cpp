#include "ReplayInputChunkDeletion.hpp"

extern "C" ReplayInputChunkView *__stdcall ReplayInputChunkDeletionProbe(ReplayInputChunkView *chunk)
{
    return DeleteReplayInputChunk(chunk);
}
