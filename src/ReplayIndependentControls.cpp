#include "ReplayIndependentControls.hpp"
#include "MainRuntime.hpp"

extern char g_TitleReplayUserName[5];
extern RandomStateView g_TextRandomState;

namespace
{
struct ReplayUserNameView
{
    unsigned char unknown000[0x1e7];
    char name[4];
};
struct ReplayRuntimeFlagsView
{
    unsigned char unknown000[0x564];
    int flags;
};
}

char *__stdcall GetReplayUserName(const ReplaySessionView *replay)
{
    const ReplayUserNameView &view = *reinterpret_cast<const ReplayUserNameView *>(replay);
    memcpy(g_TitleReplayUserName, view.name, sizeof(view.name));
    g_TitleReplayUserName[4] = 0;
    return g_TitleReplayUserName;
}

int __cdecl GetReplayRuntimeFlags()
{
    return reinterpret_cast<const ReplayRuntimeFlagsView *>(&g_MainRuntime)->flags;
}

void __cdecl ResetReplayRandomCalls()
{
    g_TextRandomState.calls = 0;
}

unsigned short __cdecl GetReplayRandomSeed()
{
    return g_TextRandomState.seed;
}

void __stdcall UnlinkReplayInputChunk(ReplayInputChunkView *chunk)
{
    ReplayLinkView<ReplayInputChunkView> &link = chunk->link;
    if (link.next) link.next->previous = link.previous;
    if (link.previous) link.previous->next = link.next;
    link.previous = link.next = 0;
}
