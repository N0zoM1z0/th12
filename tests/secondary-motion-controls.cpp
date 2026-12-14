#include "SecondaryMotionControls.hpp"
#include <assert.h>
#include <string.h>

int main()
{
    const unsigned int values[] = {0, 0x80000000u, 0x3fc00000u, 0xbfc00000u,
        0x7f800000u, 0xff800000u, 0x7fc12345u};
    for (unsigned int i = 0; i < sizeof(values) / sizeof(values[0]); ++i)
    {
        SecondaryMotionView motion, expected;
        memset(&motion, 0xa5, sizeof(motion));
        memcpy(&expected, &motion, sizeof(motion));
        float value;
        memcpy(&value, &values[i], sizeof(value));
        SetSecondaryMotionRadialVelocity(&motion, value);
        memcpy(&expected.radialVelocity, &values[i], sizeof(value));
        assert(!memcmp(&motion, &expected, sizeof(motion)));
        SetSecondaryMotionRadius(&motion, value);
        memcpy(&expected.radius, &values[i], sizeof(value));
        assert(!memcmp(&motion, &expected, sizeof(motion)));
        SetSecondaryMotionSpeed(&motion, value);
        memcpy(&expected.speed, &values[i], sizeof(value));
        assert(!memcmp(&motion, &expected, sizeof(motion)));
    }
    for (unsigned int bit = 0; bit < 32; ++bit)
    {
        SecondaryMotionView motion, expected;
        memset(&motion, 0xa5, sizeof(motion));
        motion.flags = 1u << bit;
        memcpy(&expected, &motion, sizeof(motion));
        expected.flags |= 1u;
        EnableSecondaryMotionRadialMode(&motion);
        assert(!memcmp(&motion, &expected, sizeof(motion)));
        EnableSecondaryMotionRadialMode(&motion);
        assert(!memcmp(&motion, &expected, sizeof(motion)));
    }
    struct RadiusCase { float start, delta, expected; };
    const RadiusCase cases[] = {{2.5f, -4.0f, -1.5f}, {-2.0f, 4.0f, 2.0f},
        {16777216.0f, 1.0f, 16777216.0f}, {16777216.0f, 2.0f, 16777218.0f},
        {-16777216.0f, -1.0f, -16777216.0f}};
    for (unsigned int i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i)
    {
        SecondaryMotionView motion, expected;
        memset(&motion, 0xa5, sizeof(motion));
        motion.radius = cases[i].start;
        memcpy(&expected, &motion, sizeof(motion));
        expected.radius = cases[i].expected;
        AddSecondaryMotionRadius(&motion, cases[i].delta);
        assert(!memcmp(&motion, &expected, sizeof(motion)));
    }
    const unsigned int words[] = {0x80000000u, 0x7fa12345u, 0xff800000u};
    CameraVector vector;
    memcpy(&vector, words, sizeof(vector));
    SecondaryMotionView motion, expected;
    memset(&motion, 0xa5, sizeof(motion));
    memcpy(&expected, &motion, sizeof(motion));
    memcpy(&expected.velocity, words, sizeof(vector));
    SetSecondaryMotionVelocityVector(&motion, &vector);
    assert(!memcmp(&motion, &expected, sizeof(motion)));
    SetSecondaryMotionVelocityVector(&motion, &motion.velocity);
    assert(!memcmp(&motion, &expected, sizeof(motion)));
    SetSecondaryMotionVelocityVector(&motion, &motion.position);
    memcpy(&expected.velocity, &expected.position, sizeof(vector));
    assert(!memcmp(&motion, &expected, sizeof(motion)));
    for (unsigned int bit = 0; bit < 32; ++bit)
    {
        motion.flags = (1u << bit) | 3u;
        memcpy(&expected, &motion, sizeof(motion));
        expected.flags &= ~3u;
        ClearSecondaryMotionPolarFlags(&motion);
        assert(!memcmp(&motion, &expected, sizeof(motion)));
        ClearSecondaryMotionPolarFlags(&motion);
        assert(!memcmp(&motion, &expected, sizeof(motion)));
    }
    return 0;
}
