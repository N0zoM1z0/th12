#include "SecondaryAngleValues.hpp"

extern "C" SecondaryAngleValue *__stdcall SecondaryAngleValuesProbe(int operation,
    SecondaryAngleValue *result, const SecondaryAngleValue *source, float angle)
{
    if (operation) return OffsetNormalizedSecondaryAngle(result, source, angle);
    return SetNormalizedSecondaryAngle(result, angle);
}
