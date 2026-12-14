#include "SecondaryMotionStep.hpp"

extern "C" float __stdcall SecondaryMotionProbe(int kind, SecondaryMotionView *motion,
    SecondaryMotionPair *output, const SecondaryMotionPair *input, float first, float second);

extern "C" float __stdcall SecondaryMotionStepProbe(int kind, SecondaryMotionView *motion,
    SecondaryMotionPair *output, const SecondaryMotionPair *input, float first, float second)
{
    if (kind == 7)
    {
        AdvanceAndComposeSecondaryMotion(motion);
        return motion->position.x;
    }
    return SecondaryMotionProbe(kind, motion, output, input, first, second);
}
