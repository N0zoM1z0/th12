#include "ReplayIndependentControls.hpp"
#include "MainRuntime.hpp"
#include <assert.h>

MainRuntimeView g_MainRuntime;
RandomStateView g_TextRandomState;
char g_TitleReplayUserName[5];

int main()
{
    ReplaySessionView *session = reinterpret_cast<ReplaySessionView *>(malloc(sizeof(ReplaySessionView)));
    assert(session);
    memset(session, 0xa5, sizeof(*session));
    unsigned char *storage = reinterpret_cast<unsigned char *>(session);
    const char patterns[][4] = {{'U','S','E','R'}, {0,'B',0,'D'}, {-1,0x7f,1,2}};
    for (unsigned int i = 0; i < sizeof(patterns)/sizeof(patterns[0]); ++i)
    {
        memcpy(storage+0x1e7, patterns[i], 4);
        unsigned char expected[sizeof(*session)];
        memcpy(expected, session, sizeof(expected));
        memset(g_TitleReplayUserName, 0xff, sizeof(g_TitleReplayUserName));
        assert(GetReplayUserName(session) == g_TitleReplayUserName);
        assert(!memcmp(g_TitleReplayUserName, patterns[i], 4));
        assert(!g_TitleReplayUserName[4]);
        assert(!memcmp(expected, session, sizeof(expected)));
    }
    free(session);

    const unsigned int flags[] = {0, 1, 0x80000000u, 0xffffffffu, 0x12345678u};
    for (unsigned int i=0; i<sizeof(flags)/sizeof(flags[0]); ++i)
    {
        memset(&g_MainRuntime, 0xa5, sizeof(g_MainRuntime));
        memcpy(reinterpret_cast<unsigned char *>(&g_MainRuntime)+0x564, flags+i, 4);
        MainRuntimeView saved = g_MainRuntime;
        assert(static_cast<unsigned int>(GetReplayRuntimeFlags()) == flags[i]);
        assert(!memcmp(&saved, &g_MainRuntime, sizeof(saved)));
        g_TextRandomState.seed = static_cast<unsigned short>(flags[i]);
        g_TextRandomState.unknown02 = 0xcafe;
        g_TextRandomState.calls = flags[i];
        assert(GetReplayRandomSeed() == static_cast<unsigned short>(flags[i]));
        ResetReplayRandomCalls();
        assert(g_TextRandomState.seed == static_cast<unsigned short>(flags[i]));
        assert(g_TextRandomState.unknown02 == 0xcafe && g_TextRandomState.calls == 0);
    }

    for (unsigned int mask=0; mask<4; ++mask)
    {
        ReplayInputChunkView chunk;
        ReplayLinkView<ReplayInputChunkView> previous = {&chunk, &chunk.link, 0};
        ReplayLinkView<ReplayInputChunkView> next = {&chunk, 0, &chunk.link};
        chunk.link.previous = mask & 1 ? &previous : 0;
        chunk.link.next = mask & 2 ? &next : 0;
        unsigned char shadow[sizeof(chunk)];
        memcpy(shadow, &chunk, sizeof(shadow));
        memset(shadow+0x18a8, 0, 8);
        UnlinkReplayInputChunk(&chunk);
        assert(!memcmp(shadow, &chunk, sizeof(shadow)));
        assert(previous.next == (mask & 1 ? (mask & 2 ? &next : 0) : &chunk.link));
        assert(next.previous == (mask & 2 ? (mask & 1 ? &previous : 0) : &chunk.link));
        assert(previous.value == &chunk && next.value == &chunk);
        UnlinkReplayInputChunk(&chunk);
        assert(!memcmp(shadow, &chunk, sizeof(shadow)));
    }
    return 0;
}
