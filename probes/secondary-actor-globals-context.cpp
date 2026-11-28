#include "SecondaryActorGlobals.hpp"
#include "AnimationVmArguments.hpp"

// Real independent value/pointer inputs retain every native virtual body and
// its actual geometry/RNG dependencies. This address-anchor image is not run.
extern "C" int __stdcall SecondaryActorGlobalsProbe(int operation,
    SecondaryActorConstructionView *actor,int reference,void *output,
    AnimationVmArgumentView *vm,float value)
{
    switch(operation)
    {
    case 0: return actor->SecondaryActorConstructionView::ReadGlobalInt(reference);
    case 1: *static_cast<float *>(output)=actor->SecondaryActorConstructionView::ReadGlobalFloat(reference);return 0;
    case 2: *static_cast<int **>(output)=actor->SecondaryActorConstructionView::GlobalIntPointer(reference);return 0;
    case 3: *static_cast<float **>(output)=actor->SecondaryActorConstructionView::GlobalFloatPointer(reference);return 0;
    // The existing real ANM caller selects either canonical random state. It
    // prevents specialization of the shared RNG helpers to this actor's state.
    case 4: *static_cast<double *>(output)=ReadAnimationFloatArgument(vm,value);return 0;
    case 5: return ReadAnimationIntArgument(vm,reference);
    }
    return 0;
}
