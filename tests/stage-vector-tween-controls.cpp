#include "StageVectorTweenControls.hpp"
#include <assert.h>
#include <limits.h>
#include <string.h>

namespace
{
typedef void (__stdcall *VectorSetter)(StageVectorTween *, const CameraVector *);
const VectorSetter setters[] = { SetStageVectorTweenInitial, SetStageVectorTweenTarget,
    SetStageVectorTweenControl1, SetStageVectorTweenControl2 };
struct GuardedTween { unsigned int before; StageVectorTween tween; unsigned int after; };
}

int main()
{
    const unsigned int words[][3] = {
        {0, 0x80000000u, 0x3f800000u},
        {0x7fc12345u, 0xffc23456u, 0x7f800000u},
        {0x00000001u, 0xff800000u, 0xdeadbeefu},
        {0x3f123456u, 0x40000000u, 0xbf800000u}
    };
    for (unsigned int target = 0; target < 4; ++target)
        for (unsigned int source = 0; source < 4; ++source)
        {
            GuardedTween actual, expected;
            memset(&actual, 0xa5, sizeof(actual));
            memcpy(&actual.tween.initial, words, sizeof(words));
            memcpy(&expected, &actual, sizeof(actual));
            CameraVector *slots[] = {&actual.tween.initial, &actual.tween.target,
                &actual.tween.control1, &actual.tween.control2};
            memcpy(reinterpret_cast<unsigned char *>(&expected.tween) + target * 12,
                words[source], 12);
            setters[target](&actual.tween, slots[source]);
            assert(!memcmp(&actual, &expected, sizeof(actual)));
            CameraVector external;
            memcpy(&external, words[(source + 1) % 4], 12);
            memcpy(reinterpret_cast<unsigned char *>(&expected.tween) + target * 12,
                &external, 12);
            setters[target](&actual.tween, &external);
            assert(!memcmp(&actual, &expected, sizeof(actual)));
            assert(!memcmp(&external, words[(source + 1) % 4], 12));
        }
    const int values[] = {INT_MIN, -1, 0, 1, 60, INT_MAX};
    for (unsigned int i = 0; i < sizeof(values)/sizeof(values[0]); ++i)
        for (unsigned int j = 0; j < sizeof(values)/sizeof(values[0]); ++j)
        {
            GuardedTween actual, expected;
            memset(&actual, 0x5a, sizeof(actual));
            memcpy(&expected, &actual, sizeof(actual));
            SetStageVectorTweenDuration(&actual.tween, values[i]);
            expected.tween.duration = values[i];
            assert(GetStageVectorTweenDuration(&actual.tween) == values[i]);
            assert(!memcmp(&actual, &expected, sizeof(actual)));
            SetStageVectorTweenMode(&actual.tween, values[j]);
            expected.tween.mode = values[j];
            assert(!memcmp(&actual, &expected, sizeof(actual)));
        }
    return 0;
}
