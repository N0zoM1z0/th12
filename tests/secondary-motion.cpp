#include "SecondaryMotion.hpp"
#include "SecondaryMotionStep.hpp"
#include "SecondaryActorConstruction.hpp"
#include "AngleMath.hpp"
#include <assert.h>
#include <math.h>
#include <string.h>

typedef char ConstructionMotionAgreement[
    (sizeof(SecondaryMotionView) == sizeof(SecondaryConstructionMotion) &&
     offsetof(SecondaryConstructionMotion, velocity) == 0x0c &&
     offsetof(SecondaryConstructionMotion, flags) == 0x30) ? 1 : -1];

namespace
{
bool Near(float first, float second)
{
    return fabs(static_cast<double>(first) - second) < 0.00001;
}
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
    struct GuardedMotion { unsigned int before; SecondaryMotionView motion; unsigned int after; };
    GuardedMotion guarded;
    memset(&guarded, 0, sizeof(guarded));
    guarded.before = 0xa5a5a5a5;
    guarded.after = 0x5a5a5a5a;
    SecondaryMotionView &motion = guarded.motion;
    motion.flags = 0x80;
    motion.position.x = -1.231f;
    motion.position.y = 1.239f;
    motion.position.z = 9.25f;
    QuantizeSecondaryMotionPosition(&motion);
    assert(motion.position.x == -1.24f && motion.position.y == 1.23f);
    assert(motion.position.z == 9.25f && motion.flags == 0x80);

    motion.position.x = -1.231f;
    motion.position.y = 1.239f;
    motion.velocity.x = 0.25f;
    motion.velocity.y = -0.5f;
    motion.velocity.z = 0.75f;
    ComposeSecondaryMotion(&motion);
    assert(motion.position.x == -0.99f && motion.position.y == 0.73f);
    assert(motion.position.z == 10.0f);
    // Recomposition quantizes Cartesian coordinates without adding velocity.
    motion.position.x = 1.239f;
    motion.position.y = -1.231f;
    motion.position.z = -2.0f;
    RecomposeSecondaryMotion(&motion);
    assert(motion.position.x == 1.23f && motion.position.y == -1.24f);
    assert(motion.position.z == -2.0f);

    motion.angle = 0.0f;
    motion.speed = 2.0f;
    AdvanceSecondaryMotion(&motion);
    assert(motion.velocity.x == 2.0f && motion.velocity.y == 0.0f);
    assert(motion.velocity.z == 0.0f && motion.flags == 0x80);

    motion.flags = 0x81;
    motion.radius = 3.0f;
    motion.radialVelocity = 0.5f;
    motion.angle = 0.25f;
    motion.speed = 0.5f;
    motion.velocity.x = 11.0f;
    AdvanceSecondaryMotion(&motion);
    assert(motion.radius == 3.5f && motion.angle == 0.75f);
    assert(motion.velocity.x == 11.0f && motion.flags == 0x81);
    // One bounded normalization cannot finish this input; TH12 invokes two.
    assert(NormalizeAngle(300.0f) > 3.1415927f);
    motion.angle = 300.0f;
    motion.speed = 0.0f;
    AdvanceSecondaryMotion(&motion);
    assert(motion.angle >= -3.1415927f && motion.angle <= 3.1415927f);

    motion.flags = 1;
    motion.angle = 0.0f;
    motion.radius = 3.0f;
    motion.velocity.x = 1.0f;
    motion.velocity.y = 2.0f;
    motion.velocity.z = FromBits(0x80000000);
    ComposeSecondaryMotion(&motion);
    assert(motion.position.x == 4.0f && motion.position.y == 2.0f);
    // Native polar composition adds a double positive zero to the Z center.
    assert(Bits(motion.position.z) == 0);
    motion.flags = 3;
    motion.tilt = 0.0f;
    motion.ellipseRatio = 2.0f;
    RecomposeSecondaryMotion(&motion);
    assert(motion.position.x == 7.0f && motion.position.y == 2.0f);
    motion.angle = 4.0f;
    RecomposeSecondaryMotion(&motion);
    assert(motion.position.x == -2.93f && motion.position.y == -0.28f);

    // Both polar modes publish a new position without touching the center.
    // In particular, the center's negative zero survives even when the new Z is +0.
    const unsigned int centerZ[] = {0x80000000, 0, 0x3fc00000, 0xc0000000};
    for (unsigned int mode = 1; mode <= 3; mode += 2)
    {
        for (unsigned int i = 0; i < sizeof(centerZ) / sizeof(centerZ[0]); ++i)
        {
            SecondaryMotionView sample = {0};
            sample.flags = 0x80 | mode;
            sample.radius = 3.0f;
            sample.ellipseRatio = 2.0f;
            sample.position.x = -9.0f;
            sample.position.y = -8.0f;
            sample.position.z = -7.0f;
            sample.velocity.x = 1.0f;
            sample.velocity.y = 2.0f;
            sample.velocity.z = FromBits(centerZ[i]);
            SecondaryMotionView expected = sample;
            expected.position.x = mode == 1 ? 4.0f : 7.0f;
            expected.position.y = 2.0f;
            expected.position.z = FromBits(centerZ[i] == 0x80000000 ? 0 : centerZ[i]);
            RecomposeSecondaryMotion(&sample);
            assert(!memcmp(&sample, &expected, sizeof(sample)));
        }
    }

    SecondaryMotionPair input = { 2.0f, 3.0f }, output;
    RotateSecondaryMotionPair(&output, &input, 0.0f);
    assert(output.x == 2.0f && output.y == 3.0f);
    RotateSecondaryMotionPair(&output, &input, 1.57079637f);
    assert(Near(output.x, -3.0f) && Near(output.y, 2.0f));
    // The native helper rereads input.x after storing output.x. Aliasing is
    // observable; do not replace it with an implicitly alias-safe matrix API.
    RotateSecondaryMotionPair(&input, &input, 1.57079637f);
    assert(Near(input.x, -3.0f) && Near(input.y, -3.0f));
    output.SetPolar(1.57079637f, -2.0f);
    assert(Near(output.x, 0.0f) && Near(output.y, -2.0f));
    output.SetPolar(0.2f, 3.0f);
    // Rounding cos(0.2f) to float before multiplication instead gives 403C2C3C.
    assert(Bits(output.x) == 0x403c2c3b);

    const float pi = 3.1415927f;
    assert(SecondaryMotionAngleDifference(pi, 0.0f) == pi);
    assert(SecondaryMotionAngleDifference(-pi, 0.0f) == -pi);
    assert(Near(SecondaryMotionAngleDifference(4.0f, 0.0f), -2.2831855f));
    assert(Near(SecondaryMotionAngleDifference(0.0f, 4.0f), 2.2831855f));
    // This owner applies one turn correction, not repeated normalization.
    assert(SecondaryMotionAngleDifference(20.0f, 0.0f) > pi);
    float nan = FromBits(0x7fc00001);
    float result = SecondaryMotionAngleDifference(nan, 1.0f);
    assert(result != result);
    assert(guarded.before == 0xa5a5a5a5 && guarded.after == 0x5a5a5a5a);
    // The complete step advances velocity/angle first, then composes and quantizes.
    for (unsigned int mode = 0; mode < 4; ++mode)
    {
        SecondaryMotionView actual = {0}, expected;
        actual.position.x = -1.231f; actual.position.y = 1.239f; actual.position.z = 9.25f;
        actual.velocity.x = 1.0f; actual.velocity.y = 2.0f; actual.velocity.z = 3.0f;
        actual.speed = 0.5f; actual.angle = 0.25f; actual.radius = 3.0f;
        actual.radialVelocity = 0.5f; actual.tilt = 0.125f; actual.ellipseRatio = 2.0f;
        actual.flags = 0x80 | mode;
        expected = actual;
        AdvanceSecondaryMotion(&expected);
        ComposeSecondaryMotion(&expected);
        AdvanceAndComposeSecondaryMotion(&actual);
        assert(!memcmp(&actual, &expected, sizeof(actual)));
    }
    return 0;
}
