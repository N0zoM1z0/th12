#include "SceneRendererControls.hpp"
#include "StageSceneObjects.hpp"
#include "SceneRendererConstruction.hpp"
#include "StageScript.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

RenderBatchView *g_RenderBatch;
float g_AnimationTimeScale;
typedef char RenderControlLayout[
    (offsetof(StageLayerRenderFlagView, enabled) == 0x4b5644 &&
     offsetof(StageRenderTintView, tint) == 0x88ed4c &&
     offsetof(StageRenderTintView, enabled) == 0x88ed50) ? 1 : -1];

int main()
{
    const size_t size = sizeof(SceneRendererView);
    unsigned char *actual = static_cast<unsigned char *>(malloc(size));
    unsigned char *expected = static_cast<unsigned char *>(malloc(size));
    assert(actual && expected);
    memset(actual, 0xa5, size); memcpy(expected, actual, size);
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(actual);
    EnableSceneLayerRenderFlag();
    reinterpret_cast<StageLayerRenderFlagView *>(expected)->enabled = 1;
    assert(!memcmp(actual, expected, size));
    EnableSceneRendererTint(0x12345678u);
    StageRenderTintView *tint = reinterpret_cast<StageRenderTintView *>(expected);
    tint->enabled = 1; tint->tint = 0x12345678u;
    assert(!memcmp(actual, expected, size));
    EnableSceneRendererTint(0);
    tint->tint = 0;
    assert(!memcmp(actual, expected, size));
    const unsigned int inputs[] = {0x3f800000u, 0x80000000u, 0x40000000u, 0xbf000000u, 0x7fc12345u};
    for (unsigned int i = 0; i < sizeof(inputs) / sizeof(inputs[0]); ++i)
    {
        float value; memcpy(&value, &inputs[i], 4);
        SetSharedAnimationTimeScale(value);
        unsigned int bits; memcpy(&bits, &g_AnimationTimeScale, 4);
        assert(bits == inputs[i]);
        assert(!memcmp(actual, expected, size));
    }
    free(expected); free(actual);
    return 0;
}
