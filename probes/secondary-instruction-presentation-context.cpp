#include "SecondaryInstructionPresentation.hpp"
#include "Random.hpp"
#include <new>

// Independent logical inputs for complete instruction presentation owners.
// The diagnostic address-anchor image is never executed as a game.
extern "C" float __stdcall SecondaryInstructionPresentationProbe(int operation,
    MainRuntimeView *runtime, int index, VmBindingBlockView *mesh,
    ActorInstructionAngle *angle, SecondaryMotionView *motion, float value,
    RandomStateView *random)
{
    switch (operation)
    {
    case 0: SelectActorInstructionCamera(runtime, index); break;
    case 1: if (mesh) DeleteActorInstructionMesh(mesh); break;
    case 2: new (angle) ActorInstructionAngle(value); break;
    case 3: SetActorInstructionMotionAngle(motion, value); break;
    case 4: return ActorInstructionRandomAngle();
    case 5: return static_cast<float>(RandomNext32(random));
    }
    return value;
}
