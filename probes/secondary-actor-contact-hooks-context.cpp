#include "SecondaryActorInstructionHooks.hpp"
#include "AnimationVmBindings.hpp"

extern "C" int __stdcall SecondaryActorContactHooksProbe(
    SecondaryActorConstructionState *state,int operation,RenderBatchView *renderer,unsigned int id)
{
    // Retain the real lookup input contract instead of specializing its receiver
    // to the callback's sole global renderer. No production ABI is annotated.
    if(operation==3) return reinterpret_cast<int>(FindAnimationVmById(renderer,AnimationVmId(id)));
    SecondaryActorConstructionState::InstructionHook hook=operation ?
        &SecondaryActorConstructionState::CheckHookContact : &SecondaryActorConstructionState::ComputeRingDamage;
    return (state->*hook)();
}
