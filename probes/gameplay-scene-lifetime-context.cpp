#include "GameplaySceneLifetime.hpp"
#include "AsciiSceneLifetime.hpp"
#include "RuntimeSceneOwners.hpp"
#include <new>

// Independent borrowed lifetime inputs; diagnostic anchor images are not run.
extern "C" void __stdcall GameplaySceneLifetimeProbe(GameplaySceneView *gameplay,
    AsciiSceneView *ascii, int operation)
{
    if (operation == 0) ReleaseRuntimeSceneOwners();
    else if (operation == 1) gameplay->~GameplaySceneView();
    else if (operation == 2) ReleaseGameplayDocuments();
    else if (operation == 3) new (ascii) AsciiSceneView;
    else if (operation == 4) ascii->~AsciiSceneView();
    else if (operation == 5) delete ascii;
    else CreateGameplayScene();
}
