#pragma once
#include "EndingSceneLifetime.hpp"
#include "TitleSceneLifetime.hpp"
#include "ReplaySessionLifetime.hpp"

struct SecondaryDialogueSessionView;
struct GameplaySceneView;
extern SecondaryDialogueSessionView *g_SecondaryDialogueSession;
extern GameplaySceneView *g_GameplayScene;
extern unsigned int g_RuntimeSceneLoading;

// The complete session cleanup body is maintained in RuntimeSessionLifetime.cpp.
void __stdcall DestroyRuntimeSession(SecondaryDialogueSessionView *);
void __cdecl ReleaseRuntimeSceneOwners();
