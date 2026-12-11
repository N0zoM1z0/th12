#pragma once

struct TitleSceneView;
struct ReplayRecordingWorkspacePrefixView;

int __stdcall HasTitleAnimationSlot(int slot, TitleSceneView *scene);
void __cdecl ReleaseTitleAuxiliaryDocument();
int __cdecl ReadGameplaySceneFrame();
int __stdcall ReadTitleStoredClearFlag(ReplayRecordingWorkspacePrefixView *workspace, int index);
