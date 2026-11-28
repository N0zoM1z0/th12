// Actual creator reaches the startup; independent chain registrations keep
// the registration services general. The callbacks are reached through their
// chain fields. This diagnostic address-anchor image is never run.
#include "GameplaySceneLifetime.hpp"
#include "ChainRegistration.hpp"
GameplaySceneView *__cdecl CreateGameplayScene();
extern "C" int __stdcall ChainRegistrationProbe(ChainElement *a, int priorityA,
    ChainElement *b, int priorityB, int draw);
extern "C" int __stdcall GameplaySceneStartupProbe(ChainElement *a, int priorityA,
    ChainElement *b, int priorityB, int draw)
{
    if (!a) return CreateGameplayScene() != 0;
    return ChainRegistrationProbe(a, priorityA, b, priorityB, draw);
}
