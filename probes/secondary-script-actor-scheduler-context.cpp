#include "SecondaryMasterScheduling.hpp"

// Retain the actor state's two native scheduler calls and the actual interpreter.
// The linked comparison graph is not a runnable game.
extern "C" int __stdcall ActorSchedulerProbe(SecondaryActorStateView *actor)
{
    return UpdateSecondaryActorState(actor);
}
