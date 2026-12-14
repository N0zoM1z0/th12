#pragma once
#include "GameplaySceneLifetime.hpp"

// Standalone native cleanup owners over the established workspace prefix.
void __stdcall ReleaseScoreRecordingBuffers(ReplayRecordingWorkspacePrefixView *workspace);
void __cdecl DestroyScoreRecordingWorkspace();
ReplayRecordingWorkspacePrefixView *__stdcall DeleteScoreRecordingWorkspace(
    ReplayRecordingWorkspacePrefixView *workspace);
