#include "SecondaryActorInstructionHooks.hpp"

extern "C" int __stdcall SecondaryActorLaserHooksProbe(
    SecondaryActorConstructionState *state,int operation)
{
    SecondaryActorConstructionState::InstructionHook hook;
    if(operation==0) hook=&SecondaryActorConstructionState::SplitLaserRecords;
    else if(operation==1) hook=&SecondaryActorConstructionState::CreateLinesFromRecords;
    else hook=&SecondaryActorConstructionState::ScatterLaserRecords;
    return (state->*hook)();
}
