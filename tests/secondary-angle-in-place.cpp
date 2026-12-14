#include "SecondaryAngleInPlace.hpp"
#include "AngleMath.hpp"
#include <assert.h>
#include <string.h>

struct GuardedAngle { unsigned int before; SecondaryAngleValue value; unsigned int after; };
static unsigned int Bits(float value)
{
    unsigned int bits;
    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

int main()
{
    struct Case { float angle, offset; };
    const Case cases[] = {{3.0f, 1.0f}, {-3.0f, -1.0f}, {0.5f, -0.25f},
        {16777216.0f, 1.0f}, {-16777216.0f, -1.0f},
        {-0.0f, -0.0f}, {0.0f, -0.0f}, {6.2831855f, 3.1415927f},
        {1000.0f, 100.0f}, {-1000.0f, -100.0f}};
    for (unsigned int i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i)
    {
        GuardedAngle angle;
        memset(&angle, 0xa5, sizeof(angle));
        angle.value.angle = cases[i].angle;
        float expected = NormalizeAngle(static_cast<float>(static_cast<double>(cases[i].angle) + cases[i].offset));
        assert(AddNormalizedSecondaryAngle(&angle.value, cases[i].offset) == &angle.value);
        assert(Bits(angle.value.angle) == Bits(expected));
        angle.value.angle = cases[i].angle;
        expected = NormalizeAngle(static_cast<float>(static_cast<double>(cases[i].angle) - cases[i].offset));
        assert(SubtractNormalizedSecondaryAngle(&angle.value, cases[i].offset) == &angle.value);
        assert(Bits(angle.value.angle) == Bits(expected));
        assert(angle.before == 0xa5a5a5a5u && angle.after == 0xa5a5a5a5u);
    }
    return 0;
}
