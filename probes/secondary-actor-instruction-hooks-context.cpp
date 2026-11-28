#include "SecondaryActorInstructionHooks.hpp"
#include "AnimationVmBindings.hpp"

// Independent ECX state and selected actual callback; non-runnable diagnostic.
extern "C" int __stdcall SecondaryActorInstructionHooksProbe(
    SecondaryActorConstructionState *state,int operation,RenderBatchView *renderer,unsigned int id)
{
    // Retain the real lookup input contract instead of specializing its receiver
    // to the callback's sole global renderer. No production ABI is annotated.
    if(operation==3) return reinterpret_cast<int>(FindAnimationVmById(renderer,AnimationVmId(id)));
    SecondaryActorConstructionState::InstructionHook hook;
    if(operation==0) hook=&SecondaryActorConstructionState::PullNearbyRecords;
    else if(operation==1) hook=&SecondaryActorConstructionState::PublishHookScore;
    else hook=&SecondaryActorConstructionState::TrackRecordScale;
    return (state->*hook)();
}
