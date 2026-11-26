#include "RuntimeSceneOwners.hpp"
#include "GameplaySceneLifetime.hpp"
#include "RuntimeSessionLifetime.hpp"
#include <new>

void __cdecl ReleaseRuntimeSceneOwners()
{
    g_RuntimeSceneLoading = 0;
    SecondaryDialogueSessionView *session = g_SecondaryDialogueSession;
    if (session) { DestroyRuntimeSession(session); operator delete(session); }
    TitleSceneView *title = g_TitleScene;
    if (title) delete title;
    GameplaySceneView *gameplay = g_GameplayScene;
    if (gameplay) delete gameplay;
    EndingSceneView *ending = g_EndingScene;
    if (ending) delete ending;
    ReplaySessionView *replay = g_ReplaySession;
    if (replay) delete replay;
}
