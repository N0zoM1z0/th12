#include "SecondaryAngleInPlace.hpp"
#include "AngleMath.hpp"

SecondaryAngleValue *__stdcall SubtractNormalizedSecondaryAngle(SecondaryAngleValue *value, float offset)
{
    offset = static_cast<float>(static_cast<double>(value->angle) - offset);
    value->angle = NormalizeAngle(offset);
    return value;
}

SecondaryAngleValue *__stdcall AddNormalizedSecondaryAngle(SecondaryAngleValue *value, float offset)
{
    offset = static_cast<float>(static_cast<double>(value->angle) + offset);
    value->angle = NormalizeAngle(offset);
    return value;
}
