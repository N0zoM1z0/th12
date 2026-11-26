#pragma once
#include "EndingSceneLifetime.hpp"
#include "TitleSceneLifetime.hpp"
#include "ReplaySessionLifetime.hpp"

struct SecondaryDialogueSessionView;
struct GameplaySceneView;
extern SecondaryDialogueSessionView *g_SecondaryDialogueSession;
extern GameplaySceneView *g_GameplayScene;
extern unsigned int g_RuntimeSceneLoading;

// Reviewed stack-argument/RET4 boundaries; these two bodies remain open.
void __stdcall DestroyRuntimeSession(SecondaryDialogueSessionView *);
void __stdcall DestroyGameplayScene(GameplaySceneView *);
void __cdecl ReleaseRuntimeSceneOwners();
