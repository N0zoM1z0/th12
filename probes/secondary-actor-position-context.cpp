#include "SecondaryActorPosition.hpp"
#include "SecondaryMotion.hpp"

extern "C" void __stdcall SecondaryActorPositionProbe(int kind,
    SecondaryActorConstructionState *state, SecondaryMotionView *motion)
{
    if (kind)
        UpdateSecondaryActorPosition(state);
    else
        ComposeSecondaryMotion(motion);
}
