#include "SecondaryItemDrawing.hpp"
#include "AnimationVmPositionTweenSetup.hpp"
#include "SecondaryGrazeValue.hpp"
#include "StageSceneDrawing.hpp"
#include <assert.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

CameraVector g_AnimationExternalVector = { 7.0f, -3.0f, 2.0f };
float g_AnimationTimeScale = 1.0f;
RenderBatchView *g_RenderBatch;

namespace
{
SecondaryItemPoolView *pool;
SceneAnimationVmView *expectedDraws[4];
int expectedIndex[4];
int drawCount;

void SetRecord(int index, int state, unsigned int flags, float x, float y, float z)
{
    SecondaryItemView &item = pool->records[index];
    item.state = state;
    item.primaryVm.flags.value = flags;
    item.position.x = x; item.position.y = y; item.position.z = z;
    item.primaryVm.position.x = -100.0f;
    item.secondaryVm.position.x = -200.0f;
    item.secondaryVm.color = 0x11223344u;
    item.unknown9b8 = 9;
}
void ExpectVector(const CameraVector &v, float x, float y, float z)
{
    assert(v.x == x && v.y == y && v.z == z);
}
void TestDrawing()
{
    // Only the reviewed storage fields are exercised, not pool construction.
    pool = static_cast<SecondaryItemPoolView *>(calloc(1, sizeof(SecondaryItemPoolView)));
    assert(pool);
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(pool);
    SetRecord(0, 1, 1, 12.0f, 10.0f, 3.0f);
    SetRecord(1, 1, 1, -5.0f, -12.0f, 4.0f);
    SetRecord(2, 0, 1, 0.0f, 0.0f, 0.0f);
    SetRecord(3, 1, 0, 0.0f, 0.0f, 0.0f);
    SetRecord(2646, 1, 1, 3.0f, -8.0f, 5.0f);
    SetRecord(2647, 1, 1, 6.0f, 0.0f, 7.0f);
    SetRecord(2648, 1, 1, 8.0f, 9.0f, 10.0f);
    SetRecord(2663, 1, 1, 1.0f, 2.0f, 3.0f);
    expectedDraws[0] = &pool->records[0].primaryVm; expectedIndex[0] = 0;
    expectedDraws[1] = &pool->records[1].secondaryVm; expectedIndex[1] = 1;
    expectedDraws[2] = &pool->records[2646].primaryVm; expectedIndex[2] = 2646;
    expectedDraws[3] = &pool->records[2647].primaryVm; expectedIndex[3] = 2647;
    drawCount = 0;
    assert(DrawSecondaryItemPool(pool) == 1 && drawCount == 4);
    ExpectVector(pool->records[0].primaryVm.position, 236.0f, 26.0f, 3.0f);
    ExpectVector(pool->records[0].secondaryVm.position, 236.0f, 26.0f, 3.0f);
    ExpectVector(pool->records[1].primaryVm.position, 219.0f, 4.0f, 4.0f);
    ExpectVector(pool->records[1].secondaryVm.position, 219.0f, 24.0f, 4.0f);
    // -4 * (1/32) * 255 truncates to -31; the native low byte is 225.
    assert(pool->records[1].secondaryVm.color == 0xe1223344u);
    assert(pool->records[0].unknown9b8 == 0 && pool->records[1].unknown9b8 == 1);
    assert(pool->records[2646].unknown9b8 == 0 && pool->records[2647].unknown9b8 == 0);
    const int skipped[] = {2, 3, 2648, 2663};
    for (int i = 0; i < 4; ++i)
    {
        const SecondaryItemView &item = pool->records[skipped[i]];
        assert(item.primaryVm.position.x == -100.0f && item.secondaryVm.position.x == -200.0f);
        assert(item.secondaryVm.color == 0x11223344u && item.unknown9b8 == 9);
    }
    free(pool);
    pool = 0;
}
void TestTween()
{
    AnimationVmExecutionView *vm = static_cast<AnimationVmExecutionView *>(calloc(1, sizeof(AnimationVmExecutionView)));
    assert(vm);
    StageVectorTween &tween = vm->positionTween;
    vm->position.x = 9.0f; vm->position.y = 11.0f; vm->position.z = 13.0f;
    CameraVector target = {-1.0f, 2.0f, -3.0f};
    tween.time.flags = 0x80;
    tween.time.current = 27; tween.time.previous = 26; tween.time.fraction = 27.5f;
    ConfigureAnimationPositionTween(vm, -7, 255, &vm->position, &target);
    ExpectVector(tween.initial, 9.0f, 11.0f, 13.0f);
    ExpectVector(tween.target, -1.0f, 2.0f, -3.0f);
    ExpectVector(tween.control1, 7.0f, -3.0f, 2.0f);
    ExpectVector(tween.control2, 7.0f, -3.0f, 2.0f);
    assert(tween.duration == -7 && tween.mode == 255);
    assert(tween.time.flags == 0x81 && tween.time.scale == &g_AnimationTimeScale);
    assert(tween.time.previous == -1 && !tween.time.current && !tween.time.fraction);
    ExpectVector(vm->position, 9.0f, 11.0f, 13.0f);
    float alternate = 0.5f;
    tween.time.scale = &alternate;
    unsigned int bits[] = {0x7fc12345u, 0x80000000u, 0x3f800000u};
    CameraVector initial;
    memcpy(&initial, bits, sizeof(initial));
    ConfigureAnimationPositionTween(vm, 4, 0, &initial, &target);
    assert(!memcmp(&tween.initial, bits, sizeof(bits)));
    assert(tween.duration == 4 && tween.mode == 0);
    assert(tween.time.flags == 0x81 && tween.time.scale == &alternate);
    assert(tween.time.previous == -1 && !tween.time.current && !tween.time.fraction);
    free(vm);
}
void TestValue()
{
    SecondaryGrazeSettingsView settings;
    memset(&settings, 0xa5, sizeof(settings));
    settings.value = 7; settings.limit = 1000;
    SecondaryGrazeSettingsView expected = settings;
    AddSecondaryGrazeValue(&settings, 1.25f); expected.value = 132;
    assert(!memcmp(&settings, &expected, sizeof(settings)));
    AddSecondaryGrazeValue(&settings, -0.125f); expected.value = 120;
    assert(!memcmp(&settings, &expected, sizeof(settings)));
    AddSecondaryGrazeValue(&settings, 10.0f); expected.value = 1000;
    assert(!memcmp(&settings, &expected, sizeof(settings)));
    settings.value = INT_MAX - 10; settings.limit = INT_MAX;
    AddSecondaryGrazeValue(&settings, 1.0f);
    assert(settings.value == INT_MIN + 89);
}
}

// Observation boundary only: the real renderer is not executed by this
// fixture. The comparison recipe retains its actual maintained source body.
int __stdcall DrawSceneAnimationVm(RenderBatchView *renderer, SceneAnimationVmView *vm)
{
    assert(renderer == g_RenderBatch && drawCount < 4);
    assert(vm == expectedDraws[drawCount]);
    assert(pool->records[expectedIndex[drawCount]].unknown9b8 == 9);
    ++drawCount;
    return -1;
}

int main()
{
    TestDrawing(); TestTween(); TestValue();
    return 0;
}
