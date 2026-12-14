#include "SecondaryAngleInPlace.hpp"

extern "C" SecondaryAngleValue *__stdcall SecondaryAngleInPlaceProbe(int operation,
    SecondaryAngleValue *value, float offset)
{
    if (operation)
        return AddNormalizedSecondaryAngle(value, offset);
    return SubtractNormalizedSecondaryAngle(value, offset);
}
