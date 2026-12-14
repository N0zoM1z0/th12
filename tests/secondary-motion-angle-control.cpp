#include "SecondaryMotionAngleControl.hpp"
#include "AngleMath.hpp"
#include <assert.h>
#include <string.h>

int main()
{
    struct Case { float angle, delta; };
    const Case cases[] = {{0.5f, 0.25f}, {-0.5f, -0.25f}, {3.0f, 1.0f},
        {-3.0f, -1.0f}, {1000.0f, 1.0f}, {-1000.0f, -1.0f},
        {16777216.0f, 1.0f}, {-16777216.0f, -1.0f}, {0.0f, -0.0f}};
    for (unsigned int i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i)
    {
        SecondaryMotionView motion, expected;
        memset(&motion, 0xa5, sizeof(motion));
        motion.angle = cases[i].angle;
        memcpy(&expected, &motion, sizeof(motion));
        const float sum = static_cast<float>(static_cast<double>(cases[i].angle) + cases[i].delta);
        expected.angle = NormalizeAngle(sum);
        AddSecondaryMotionAngle(&motion, cases[i].delta);
        assert(!memcmp(&motion, &expected, sizeof(motion)));
    }
    const unsigned int words[] = {0x7fc12345u, 0xffc23456u};
    for (unsigned int i = 0; i < sizeof(words) / sizeof(words[0]); ++i)
    {
        SecondaryMotionView motion, expected;
        memset(&motion, 0xa5, sizeof(motion));
        memcpy(&motion.angle, &words[i], sizeof(float));
        memcpy(&expected, &motion, sizeof(motion));
        AddSecondaryMotionAngle(&motion, 1.0f);
        assert(!memcmp(&motion, &expected, sizeof(motion)));
    }
    return 0;
}
