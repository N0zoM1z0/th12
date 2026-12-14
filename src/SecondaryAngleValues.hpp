#pragma once

// Independent single-float angle owners; nominal class identity is unknown.
struct SecondaryAngleValue
{
    float angle;
};
SecondaryAngleValue *__stdcall SetNormalizedSecondaryAngle(SecondaryAngleValue *result, float angle);
SecondaryAngleValue *__stdcall OffsetNormalizedSecondaryAngle(SecondaryAngleValue *result, const SecondaryAngleValue *source, float offset);
