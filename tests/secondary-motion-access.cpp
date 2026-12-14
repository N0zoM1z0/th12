#include "SecondaryMotionAccess.hpp"
#include <assert.h>
#include <string.h>

namespace
{
struct GuardedMotion { unsigned int before; SecondaryMotionView motion; unsigned int after; };
unsigned int Word(float value)
{
    unsigned int word;
    memcpy(&word, &value, sizeof(word));
    return word;
}
}

int main()
{
    const unsigned int values[] = {0, 0x80000000u, 0x3f800000u, 0xbf800000u,
        0x00000001u, 0x7f800000u, 0xff800000u, 0x7fc12345u, 0xffc23456u};
    for (unsigned int i = 0; i < sizeof(values)/sizeof(values[0]); ++i)
    {
        GuardedMotion actual, expected;
        memset(&actual, 0xa5, sizeof(actual));
        memcpy(&actual.motion.speed, &values[i], 4);
        memcpy(&expected, &actual, sizeof(actual));
        assert(Word(GetSecondaryMotionSpeed(&actual.motion)) == values[i]);
        float *angle = GetSecondaryMotionAngleAddress(&actual.motion);
        assert(angle == &actual.motion.angle);
        assert(!memcmp(&actual, &expected, sizeof(actual)));
        memcpy(angle, &values[i], 4);
        memcpy(&expected.motion.angle, &values[i], 4);
        assert(!memcmp(&actual, &expected, sizeof(actual)));

        unsigned int words[3] = {values[i], values[(i+1)%9], values[(i+2)%9]};
        CameraVector input;
        memcpy(&input, words, sizeof(input));
        CopySecondaryMotionVelocity(&actual.motion, &input);
        memcpy(&expected.motion.velocity, words, sizeof(input));
        assert(!memcmp(&actual, &expected, sizeof(actual)));
        assert(!memcmp(&input, words, sizeof(input)));
        CopySecondaryMotionVelocity(&actual.motion, &actual.motion.velocity);
        assert(!memcmp(&actual, &expected, sizeof(actual)));

        memcpy(&actual.motion.position, words, sizeof(input));
        memcpy(&expected.motion.position, words, sizeof(input));
        memset(&actual.motion.velocity, 0x5a, sizeof(input));
        CopySecondaryMotionVelocity(&actual.motion, &actual.motion.position);
        assert(!memcmp(&actual, &expected, sizeof(actual)));
    }
    return 0;
}
