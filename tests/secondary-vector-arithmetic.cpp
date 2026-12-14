#include "SecondaryVectorArithmetic.hpp"
#include <assert.h>
#include <string.h>

static unsigned int Bits(float value)
{
    unsigned int bits;
    memcpy(&bits, &value, sizeof(bits));
    return bits;
}

int main()
{
    const CameraVector source = {2.0f, -4.0f, 0.5f};
    const float factors[] = {0.5f, -2.0f, 0.0f, -0.0f, 1.0f};
    for (unsigned int i = 0; i < sizeof(factors) / sizeof(factors[0]); ++i)
    {
        CameraVector result, alias = source;
        float factor = factors[i];
        assert(ScaleCameraVector(&result, &source, factor) == &result);
        assert(Bits(result.x) == Bits(source.x * factor));
        assert(Bits(result.y) == Bits(source.y * factor));
        assert(Bits(result.z) == Bits(source.z * factor));
        assert(ScaleCameraVector(&alias, &alias, factor) == &alias);
        assert(memcmp(&alias, &result, sizeof(alias)) == 0);
        assert(source.x == 2.0f && source.y == -4.0f && source.z == 0.5f);
    }
    const SecondaryMotionPair pairs[] = {{3.0f, 4.0f}, {-3.0f, -4.0f},
        {0.0f, -0.0f}, {4097.0f, 1.0f}, {1.0f, -4097.0f}};
    const float expected[] = {25.0f, 25.0f, 0.0f, 16785410.0f, 16785410.0f};
    for (unsigned int i = 0; i < sizeof(pairs) / sizeof(pairs[0]); ++i)
        assert(Bits(SecondaryMotionPairLengthSquared(&pairs[i])) == Bits(expected[i]));
    return 0;
}
