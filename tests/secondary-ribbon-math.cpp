#include "SecondaryRibbonMath.hpp"
#include <assert.h>
#include <math.h>
#include <string.h>

namespace
{
unsigned int Bits(float value)
{
    unsigned int result;
    memcpy(&result, &value, sizeof(result));
    return result;
}
float FromBits(unsigned int value)
{
    float result;
    memcpy(&result, &value, sizeof(result));
    return result;
}
typedef float (__stdcall *AngleFunction)(float, float);
void CheckAngle(AngleFunction difference)
{
    const float pi = 3.1415927f;
    assert(difference(pi, 0) == pi);
    assert(difference(-pi, 0) == -pi);
    // Equality must not take either correction branch; adjacent floats must.
    float above = FromBits(Bits(pi) + 1);
    assert(difference(above, 0) < 0);
    assert(difference(-above, 0) > 0);
    assert(difference(4, 1) == 3);
    assert(difference(1, 4) == -3);
    assert(fabs(difference(4, 0) + 2.2831855f) < 0.000001);
    assert(fabs(difference(0, 4) - 2.2831855f) < 0.000001);
    // Only one turn is removed, even when the output remains outside +/-pi.
    assert(difference(20, 0) > pi);
    assert(difference(0, 20) < -pi);
    assert(Bits(difference(FromBits(0x80000000), 0)) == 0x80000000);
    assert(Bits(difference(0, FromBits(0x80000000))) == 0);
    float nan = FromBits(0x7fc00001);
    float result = difference(nan, 1);
    assert(result != result);
    result = difference(1, nan);
    assert(result != result);
    float infinity = FromBits(0x7f800000);
    assert(difference(infinity, 1) == infinity);
    assert(difference(1, infinity) == -infinity);
}
}

int main()
{
    CheckAngle(SecondaryRibbonSegmentAngleDifference);
    CheckAngle(SecondaryRibbonReflectionAngleDifference);
    struct GuardedPair
    {
        unsigned int before;
        SecondaryRibbonPair pair;
        unsigned int after;
    } guarded;
    guarded.before = 0xa5a5a5a5;
    guarded.after = 0x5a5a5a5a;
    guarded.pair.SetPolar(0.0f, 3.0f);
    assert(guarded.pair.x == 3 && guarded.pair.y == 0);
    guarded.pair.SetPolar(1.57079637f, -2.0f);
    assert(fabs(guarded.pair.x) < 0.00001);
    assert(fabs(guarded.pair.y + 2) < 0.00001);
    guarded.pair.SetPolar(0.2f, 3.0f);
    // Multiplication precedes the final float rounding.
    assert(Bits(guarded.pair.x) == 0x403c2c3b);
    guarded.pair.SetPolar(FromBits(0x80000000), 3.0f);
    assert(Bits(guarded.pair.y) == 0x80000000);
    guarded.pair.SetPolar(0.0f, FromBits(0x80000000));
    assert(Bits(guarded.pair.x) == 0x80000000);
    assert(Bits(guarded.pair.y) == 0x80000000);
    guarded.pair.SetPolar(FromBits(0x7fc00001), 1);
    assert(guarded.pair.x != guarded.pair.x);
    assert(guarded.pair.y != guarded.pair.y);
    assert(guarded.before == 0xa5a5a5a5 && guarded.after == 0x5a5a5a5a);
    return 0;
}
