#include "StageFogTweenControls.hpp"
#include <assert.h>
#include <limits.h>
#include <string.h>

int main()
{
    StageFogTween tween, expected;
    const int values[] = {INT_MIN, -1, 0, 1, 7, INT_MAX};
    for (unsigned int i = 0; i < sizeof(values) / sizeof(values[0]); ++i)
    {
        for (unsigned int j = 0; j < sizeof(values) / sizeof(values[0]); ++j)
        {
            memset(&tween, 0xa5, sizeof(tween));
            tween.duration = values[i];
            tween.mode = values[j];
            memcpy(&expected, &tween, sizeof(tween));
            assert(GetStageFogTweenDuration(&tween) == values[i]);
            assert(memcmp(&tween, &expected, sizeof(tween)) == 0);
            SetStageFogTweenMode(&tween, values[i]);
            expected.mode = values[i];
            assert(memcmp(&tween, &expected, sizeof(tween)) == 0);
            SetStageFogTweenDuration(&tween, values[j]);
            expected.duration = values[j];
            assert(GetStageFogTweenDuration(&tween) == values[j]);
            assert(memcmp(&tween, &expected, sizeof(tween)) == 0);
            ClearStageFogTweenDuration(&tween);
            expected.duration = 0;
            assert(GetStageFogTweenDuration(&tween) == 0);
            assert(memcmp(&tween, &expected, sizeof(tween)) == 0);
            ClearStageFogTweenDuration(&tween);
            assert(memcmp(&tween, &expected, sizeof(tween)) == 0);
        }
    }
    return 0;
}
