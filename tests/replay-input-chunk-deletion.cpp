#include "ReplayInputChunkDeletion.hpp"
#include <assert.h>
#include <stdlib.h>
#include <new>

namespace
{
struct Guarded
{
    unsigned int before;
    unsigned char bytes[sizeof(ReplayInputChunkView)];
    unsigned int after;
};
Guarded *allocation;
ReplayInputChunkView *expectedAddress;
ReplayLinkView<ReplayInputChunkView> *expectedPrevious, *expectedNext;
unsigned char shadow[sizeof(ReplayInputChunkView)];
unsigned int released;
}

void operator delete(void *pointer)
{
    if (pointer == expectedAddress && allocation)
    {
        assert(allocation->before == 0x12345678u);
        assert(allocation->after == 0x87654321u);
        assert(!memcmp(pointer, shadow, sizeof(shadow)));
        if (expectedPrevious)
            assert(expectedPrevious->next == expectedNext);
        if (expectedNext)
            assert(expectedNext->previous == expectedPrevious);
        ++released;
        Guarded *storage = allocation;
        allocation = 0;
        free(storage);
    }
    else
        free(pointer);
}

int main()
{
    for (unsigned int mask = 0; mask < 4; ++mask)
    {
        allocation = static_cast<Guarded *>(malloc(sizeof(Guarded)));
        assert(allocation);
        allocation->before = 0x12345678u;
        allocation->after = 0x87654321u;
        ReplayInputChunkView *chunk = new(allocation->bytes) ReplayInputChunkView;
        expectedAddress = chunk;
        const size_t address = reinterpret_cast<size_t>(chunk);
        ReplayLinkView<ReplayInputChunkView> previous = {chunk, &chunk->link, 0};
        ReplayLinkView<ReplayInputChunkView> next = {chunk, 0, &chunk->link};
        chunk->records[0].input = 0xffff;
        chunk->records[899].word4 = 0xbeef;
        chunk->storage151c[0] = 0x5a;
        chunk->recordEnd = chunk->records + 900;
        chunk->cursor18a0 = chunk->storage151c + 30;
        expectedPrevious = chunk->link.previous = mask & 1 ? &previous : 0;
        expectedNext = chunk->link.next = mask & 2 ? &next : 0;
        memcpy(shadow, chunk, sizeof(shadow));
        memset(shadow + offsetof(ReplayInputChunkView, link)
            + offsetof(ReplayLinkView<ReplayInputChunkView>, next), 0, 2 * sizeof(void *));
        assert(reinterpret_cast<size_t>(DeleteReplayInputChunk(chunk)) == address);
        assert(!allocation && released == mask + 1);
        assert(previous.previous == 0 && next.next == 0);
        assert(reinterpret_cast<size_t>(previous.value) == address);
        assert(reinterpret_cast<size_t>(next.value) == address);
        expectedAddress = 0;
    }
    return 0;
}
