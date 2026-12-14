#include "SecondaryAngleValues.hpp"
#include "AngleMath.hpp"

SecondaryAngleValue *__stdcall SetNormalizedSecondaryAngle(SecondaryAngleValue *result, float angle)
{
    result->angle = NormalizeAngle(angle);
    return result;
}

SecondaryAngleValue *__stdcall OffsetNormalizedSecondaryAngle(SecondaryAngleValue *result, const SecondaryAngleValue *source, float offset)
{
    double previous = source->angle;
    offset = static_cast<float>(previous + offset);
    result->angle = NormalizeAngle(offset);
    return result;
}
