#include "RuntimeSessionRelease.hpp"
#include <new>

// Observed no-input cdecl owner 422770: clears the scene-loading flag, then
// destroys and frees the current secondary dialogue session when one exists.
// The nominal original class/member identity and authorship remain unknown.
void __cdecl ReleaseSecondarySession()
{
    g_RuntimeSceneLoading=0;
    SecondaryDialogueSessionView *session=g_SecondaryDialogueSession;
    if(session)
    {
        DestroyRuntimeSession(session);
        operator delete(session);
    }
}
