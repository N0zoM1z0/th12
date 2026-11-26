#include "SecondaryMotion.hpp"

// Compile-only dynamic producer. No game globals or replacement callees.
extern "C" float __stdcall SecondaryMotionProbe(int kind, SecondaryMotionView *motion,
    SecondaryMotionPair *output, const SecondaryMotionPair *input, float first, float second)
{
    switch (kind)
    {
    case 0: AdvanceSecondaryMotion(motion); break;
    case 1: ComposeSecondaryMotion(motion); break;
    case 2: RecomposeSecondaryMotion(motion); break;
    case 3: QuantizeSecondaryMotionPosition(motion); break;
    case 4: RotateSecondaryMotionPair(output, input, first); break;
    case 5: output->SetPolar(first, second); break;
    case 6: return SecondaryMotionAngleDifference(first, second);
    }
    return motion->position.x;
}
