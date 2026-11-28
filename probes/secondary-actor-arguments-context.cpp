#include "SecondaryActorConstruction.hpp"
#include "SecondaryScriptValues.hpp"

// Independent actual state/VM/index/value inputs retain both bridge and generic
// service contracts. This diagnostic address-anchor executable is never run.
extern "C" int __stdcall SecondaryActorArgumentsProbe(int operation,
    SecondaryActorConstructionState *state,SecondaryVm *vm,int index,
    int integer,float real,void *output)
{
    switch(operation)
    {
    case 0: return state->ReadIntArgument(index);
    case 1: *static_cast<int **>(output)=state->IntDestination();return 0;
    case 2: *static_cast<float *>(output)=state->ReadFloatArgument(index);return 0;
    case 3: *static_cast<float **>(output)=state->FloatDestination(index);return 0;
    case 4: return state->ResolveIntArgument(index,integer);
    case 5: *static_cast<float *>(output)=state->ResolveFloatArgument(index,real);return 0;
    case 6: return ReadSecondaryIntArgument(vm,index);
    case 7: return ReadSecondaryIntReference(vm,integer);
    case 8: *static_cast<float *>(output)=ReadSecondaryFloatArgument(vm,index);return 0;
    case 9: *static_cast<float *>(output)=ReadSecondaryFloatReference(vm,real);return 0;
    case 10: *static_cast<int **>(output)=SecondaryIntDestination(vm);return 0;
    case 11: *static_cast<float **>(output)=SecondaryFloatDestination(vm,index);return 0;
    }
    return 0;
}
