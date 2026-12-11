#pragma once
#include "MainRuntime.hpp"

struct SecondaryDialogueSessionView;
struct EndingSceneView;
SecondaryDialogueSessionView *__stdcall CreateSecondarySession(int mode);
// Observed ending factory, its initializer is still an open source owner.
EndingSceneView *__cdecl CreateEndingScene();
int __stdcall AdvanceRuntimeMode(MainRuntimeView *runtime);
