#include "SecondaryActorInstructionHooks.hpp"

// Independent ECX state and selected actual callback; non-runnable diagnostic.
extern "C" int __stdcall SecondaryActorInstructionHooksProbe(
    SecondaryActorConstructionState *state,int operation)
{
    SecondaryActorConstructionState::InstructionHook hook;
    if(operation==0) hook=&SecondaryActorConstructionState::PullNearbyRecords;
    else if(operation==1) hook=&SecondaryActorConstructionState::PublishHookScore;
    else hook=&SecondaryActorConstructionState::TrackRecordScale;
    return (state->*hook)();
}
