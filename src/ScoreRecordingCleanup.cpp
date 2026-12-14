#include "ScoreRecordingCleanup.hpp"
#include <stdlib.h>
#include <new>

namespace
{
inline void ReleaseBuffers(ReplayRecordingWorkspacePrefixView *workspace)
{
    if (workspace->header)
    {
        free(workspace->header);
        workspace->header = 0;
    }
    if (workspace->payload)
    {
        free(workspace->payload);
        workspace->payload = 0;
    }
}
}

void __stdcall ReleaseScoreRecordingBuffers(ReplayRecordingWorkspacePrefixView *workspace)
{
    ReleaseBuffers(workspace);
}

void __cdecl DestroyScoreRecordingWorkspace()
{
    ReplayRecordingWorkspacePrefixView *workspace = g_ReplayRecordingWorkspace;
    if (workspace)
    {
        ReleaseBuffers(workspace);
        ::operator delete(workspace);
    }
    g_ReplayRecordingWorkspace = 0;
}

ReplayRecordingWorkspacePrefixView *__stdcall DeleteScoreRecordingWorkspace(
    ReplayRecordingWorkspacePrefixView *workspace)
{
    ReleaseBuffers(workspace);
    ::operator delete(workspace);
    return workspace;
}
