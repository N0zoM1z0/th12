#include "SecondaryVectorArithmetic.hpp"

extern "C" CameraVector *__stdcall SecondaryVectorArithmeticProbe(int operation,
    CameraVector *result, const CameraVector *source, const SecondaryMotionPair *pair, float factor)
{
    if (operation)
        return ScaleCameraVector(result, source, factor);
    result->x = SecondaryMotionPairLengthSquared(pair);
    return result;
}
