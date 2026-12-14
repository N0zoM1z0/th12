#include "ReplayInputChunkDeletion.hpp"
#include <new>

ReplayInputChunkView *__stdcall DeleteReplayInputChunk(ReplayInputChunkView *chunk)
{
    chunk->~ReplayInputChunkView();
    ::operator delete(chunk);
    return chunk;
}
