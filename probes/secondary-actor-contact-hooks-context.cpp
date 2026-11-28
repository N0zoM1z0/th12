#include "SecondaryActorInstructionHooks.hpp"

extern "C" int __stdcall SecondaryActorContactHooksProbe(
    SecondaryActorConstructionState *state,int operation)
{
    SecondaryActorConstructionState::InstructionHook hook=operation ?
        &SecondaryActorConstructionState::CheckHookContact : &SecondaryActorConstructionState::ComputeRingDamage;
    return (state->*hook)();
}
