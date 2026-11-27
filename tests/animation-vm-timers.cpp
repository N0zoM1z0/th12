#include "AnimationVmTimers.hpp"
#include <assert.h>
#include <limits.h>
#include <string.h>

float g_AnimationTimeScale = 1.0f;

int main()
{
    AnimationVectorTweenTimeView tween;
    memset(&tween, 0xcc, sizeof(tween));
    tween.time.flags = 0xa4;
    ResetAnimationVectorTweenTime(&tween);
    assert(tween.time.current == 0 && tween.time.previous == -1);
    assert(tween.time.fraction == 0.0f);
    assert(tween.time.scale == &g_AnimationTimeScale && tween.time.flags == 0xa5);
    for (unsigned int i = 0; i < sizeof(tween.values); ++i)
        assert(tween.values[i] == 0xcc);

    float alternateScale = 2.0f;
    tween.time.scale = &alternateScale;
    tween.time.current = 17;
    tween.time.fraction = 17.5f;
    ResetAnimationVectorTweenTime(&tween);
    assert(tween.time.current == 0 && tween.time.previous == -1);
    assert(tween.time.fraction == 0.0f && tween.time.flags == 0xa5);
    assert(tween.time.scale == &alternateScale);

    StageTimerView timer = {9, 11, 14.25f, &alternateScale, 0xa5};
    SubtractStageTimerFrames(&timer, 5);
    assert(timer.previous == 11 && timer.current == 4 && timer.fraction == 4.25f);
    assert(timer.scale == &alternateScale && timer.flags == 0xa5);

    const int inputs[] = {0, 1, -1, INT_MAX, INT_MIN};
    const float expected[] = {0.0f, -1.0f, 1.0f, -2147483648.0f, -2147483648.0f};
    for (unsigned int i = 0; i < sizeof(inputs) / sizeof(inputs[0]); ++i)
    {
        timer.current = 7;
        timer.fraction = 0.0f;
        timer.scale = &g_AnimationTimeScale;
        SubtractStageTimerFrames(&timer, inputs[i]);
        assert(timer.previous == 7 && timer.fraction == expected[i]);
        assert(timer.current == static_cast<int>(expected[i]));
    }
    return 0;
}
