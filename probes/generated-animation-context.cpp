#include "GeneratedAnimation.hpp"

extern "C" int __stdcall GeneratedAnimationProbe(int operation,
    GeneratedAnimationVmView *vm, AnimationVmPolarPair *point,
    GeneratedAnimationPolarPair *generatedPoint, float angle, float radius)
{
    switch (operation)
    {
    case 0: return CreateGeneratedAnimation(vm);
    case 1: return vm->UpdateGeneratedVertices();
    case 2: return vm->DrawGeneratedVertices();
    case 3: point->SetPolar(angle, radius); break;
    case 4: generatedPoint->SetPolar(angle, radius); break;
    }
    return 0;
}
