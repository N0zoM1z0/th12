#include "SecondaryAngleValues.hpp"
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
    const unsigned int inputs[] = {0, 0x80000000u, 0x3f800000u, 0xbf800000u,
        0x40800000u, 0xc0800000u, 0x447a0000u, 0x7fc12345u, 0xffc23456u};
    for (unsigned int i = 0; i < sizeof(inputs) / sizeof(inputs[0]); ++i)
    {
        GuardedAngle result;
        memset(&result, 0xa5, sizeof(result));
        float angle;
        memcpy(&angle, &inputs[i], sizeof(angle));
        assert(SetNormalizedSecondaryAngle(&result.value, angle) == &result.value);
        assert(Bits(result.value.angle) == Bits(NormalizeAngle(angle)));
        assert(result.before == 0xa5a5a5a5u && result.after == 0xa5a5a5a5u);
    }
    struct Case { float angle, delta; };
    const Case cases[] = {{3.0f, 1.0f}, {-3.0f, -1.0f}, {0.5f, -0.25f},
        {16777216.0f, 1.0f}, {-16777216.0f, -1.0f}, {-0.0f, -0.0f}};
    for (unsigned int i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i)
    {
        GuardedAngle source, result;
        memset(&source, 0x5a, sizeof(source)); memset(&result, 0xa5, sizeof(result));
        source.value.angle = cases[i].angle;
        float rounded = static_cast<float>(static_cast<double>(cases[i].angle) + cases[i].delta);
        float expected = NormalizeAngle(rounded);
        assert(OffsetNormalizedSecondaryAngle(&result.value, &source.value, cases[i].delta) == &result.value);
        assert(Bits(result.value.angle) == Bits(expected));
        assert(Bits(source.value.angle) == Bits(cases[i].angle));
        assert(OffsetNormalizedSecondaryAngle(&source.value, &source.value, cases[i].delta) == &source.value);
        assert(Bits(source.value.angle) == Bits(expected));
        assert(source.before == 0x5a5a5a5au && source.after == 0x5a5a5a5au);
        assert(result.before == 0xa5a5a5a5u && result.after == 0xa5a5a5a5u);
    }
    return 0;
}
