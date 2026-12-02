#pragma once

// Provisional incomplete projection of the secondary dialogue session owner;
// its complete view stays in RuntimeSessionLifetime.hpp.
struct SecondaryDialogueSessionView;

extern SecondaryDialogueSessionView *g_SecondaryDialogueSession;
extern unsigned int g_RuntimeSceneLoading;

void __stdcall DestroyRuntimeSession(SecondaryDialogueSessionView *);
void __cdecl ReleaseSecondarySession();
