#include "RuntimeSessionLifetime.hpp"
#include "RuntimeSceneOwners.hpp"

// Independent logical inputs; diagnostic address-anchor PEs are not run.
extern "C" void __stdcall RuntimeSessionLifetimeProbe(SecondaryDialogueSessionView *session,
    SessionSettingsPrefixView *settings, float x, float y, int operation)
{
    if (operation == 0) DestroyRuntimeSession(session);
    else if (operation == 1) settings->RegisterContinue();
    else if (operation == 2) ShowSessionTransitionOverlay(x, y);
    else if (operation == 3) StopSessionSoundEffects();
    else ReleaseRuntimeSceneOwners();
}
