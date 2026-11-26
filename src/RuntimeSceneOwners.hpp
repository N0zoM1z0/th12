#pragma once
#include "EndingSceneLifetime.hpp"

struct SecondaryDialogueSessionView;
struct TitleSceneView;
struct GameplaySceneView;
struct ReplaySessionView;
extern SecondaryDialogueSessionView *g_SecondaryDialogueSession;
extern TitleSceneView *g_TitleScene;
extern GameplaySceneView *g_GameplayScene;
extern ReplaySessionView *g_ReplaySession;
extern unsigned int g_RuntimeSceneLoading;

// Reviewed stack-argument/RET4 boundaries; these four bodies remain open.
void __stdcall DestroyRuntimeSession(SecondaryDialogueSessionView *);
void __stdcall DestroyTitleScene(TitleSceneView *);
void __stdcall DestroyGameplayScene(GameplaySceneView *);
void __stdcall DestroyReplaySession(ReplaySessionView *);
void __cdecl ReleaseRuntimeSceneOwners();
