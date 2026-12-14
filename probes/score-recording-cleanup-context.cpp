#include "ScoreRecordingCleanup.hpp"

extern "C" ReplayRecordingWorkspacePrefixView *__stdcall ScoreRecordingCleanupProbe(
    ReplayRecordingWorkspacePrefixView *workspace, int operation)
{
    if (operation == 0)
        ReleaseScoreRecordingBuffers(workspace);
    else if (operation == 1)
        DestroyScoreRecordingWorkspace();
    else
        return DeleteScoreRecordingWorkspace(workspace);
    return 0;
}
