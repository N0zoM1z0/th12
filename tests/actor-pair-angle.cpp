#include "SecondaryActorPairAngle.hpp"
#include "SecondaryActorPairLength.hpp"
#include "SecondaryMotion.hpp"
#include <assert.h>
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
}

int main()
{
    SecondaryMotionPair pair = {1.0f, 1.0f};
    assert(Bits(SecondaryActorPairAngle(&pair)) == 0x3f490fdb);
    pair.x = -1.0f;
    assert(Bits(SecondaryActorPairAngle(&pair)) == 0x4016cbe4);
    pair.y = -1.0f;
    assert(Bits(SecondaryActorPairAngle(&pair)) == 0xc016cbe4);
    pair.x = 1.0f;
    assert(Bits(SecondaryActorPairAngle(&pair)) == 0xbf490fdb);

    pair.y = FromBits(0x80000000);
    assert(Bits(SecondaryActorPairAngle(&pair)) == 0x80000000);
    pair.x = -1.0f;
    assert(Bits(SecondaryActorPairAngle(&pair)) == 0xc0490fdb);
    pair.y = 0.0f;
    assert(Bits(SecondaryActorPairAngle(&pair)) == 0x40490fdb);
    pair.x = FromBits(0x80000000);
    pair.y = FromBits(0x80000000);
    assert(Bits(SecondaryActorPairAngle(&pair)) == 0xc0490fdb);
    assert(Bits(pair.x) == 0x80000000 && Bits(pair.y) == 0x80000000);

    pair.x = FromBits(0x7fc00001);
    pair.y = 1.0f;
    float result = SecondaryActorPairAngle(&pair);
    assert(result != result);

    pair.x = 3.0f;
    pair.y = -4.0f;
    assert(Bits(SecondaryActorPairLength(&pair)) == 0x40a00000);
    assert(pair.x == 3.0f && pair.y == -4.0f);
    pair.x = FromBits(0x80000000);
    pair.y = FromBits(0x80000000);
    assert(Bits(SecondaryActorPairLength(&pair)) == 0);
    assert(Bits(pair.x) == 0x80000000 && Bits(pair.y) == 0x80000000);

    // The squared sum is rounded to float before taking its square root.
    // A double-only hypot-style implementation would not return these values.
    pair.x = 1.0e-23f;
    pair.y = 0.0f;
    assert(Bits(SecondaryActorPairLength(&pair)) == 0);
    pair.x = 1.0e20f;
    assert(Bits(SecondaryActorPairLength(&pair)) == 0x7f800000);
    pair.x = FromBits(0x7fc00001);
    pair.y = 1.0f;
    result = SecondaryActorPairLength(&pair);
    assert(result != result);
    return 0;
}
