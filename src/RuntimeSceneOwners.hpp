#pragma once
#include "EndingSceneLifetime.hpp"
#include "TitleSceneLifetime.hpp"

struct SecondaryDialogueSessionView;
struct GameplaySceneView;
struct ReplaySessionView;
extern SecondaryDialogueSessionView *g_SecondaryDialogueSession;
extern GameplaySceneView *g_GameplayScene;
extern ReplaySessionView *g_ReplaySession;
extern unsigned int g_RuntimeSceneLoading;

// Reviewed stack-argument/RET4 boundaries; these three bodies remain open.
void __stdcall DestroyRuntimeSession(SecondaryDialogueSessionView *);
void __stdcall DestroyGameplayScene(GameplaySceneView *);
void __stdcall DestroyReplaySession(ReplaySessionView *);
void __cdecl ReleaseRuntimeSceneOwners();
