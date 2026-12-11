#pragma once
#include "EndingSceneLifetime.hpp"

EndingSceneView *__cdecl CreateEndingScene();
int __stdcall InitializeEndingScene(EndingSceneView *self);
int __stdcall UpdateEndingScene(EndingSceneView *self);
int __fastcall EndingSceneUpdateCallback(void *context);
int __fastcall EndingSceneDrawCallback(void *context);

// Complete native boundary 411420; script interpreter remains open.
int __stdcall UpdateEndingScript(EndingSceneAnimationsView *self);
