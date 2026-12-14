#include "RenderBatchCursor.hpp"
#include <assert.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

namespace
{
void CheckRenderer(const RenderBatchView *renderer, const RenderBatchView *expected)
{
    assert(!memcmp(renderer, expected, sizeof(*renderer)));
}

void CursorExamples()
{
    RenderBatchView *renderer = static_cast<RenderBatchView *>(malloc(sizeof(RenderBatchView)));
    RenderBatchView *expected = static_cast<RenderBatchView *>(malloc(sizeof(RenderBatchView)));
    assert(renderer && expected);
    const unsigned int starts[] = {0, 6, 30, 0x20000 - 18};
    const unsigned int counts[] = {0, 1, 123, UINT_MAX};
    for (unsigned int i = 0; i < sizeof(starts)/sizeof(starts[0]); ++i)
    {
        memset(renderer, 0xa5, sizeof(*renderer));
        renderer->batchStart = renderer->vertices + starts[i];
        renderer->nextVertex = renderer->batchStart;
        renderer->quadCount = counts[i];
        memcpy(expected, renderer, sizeof(*renderer));
        for (int j = 0; j < 3; ++j)
        {
            RenderVertex *previous = expected->nextVertex;
            assert(ReserveRenderQuad(renderer) == previous);
            ++expected->quadCount;
            expected->nextVertex += 6;
            CheckRenderer(renderer, expected);
        }
        for (int j = 0; j < 3; ++j)
        {
            UndoRenderQuadReservation(renderer);
            --expected->quadCount;
            expected->nextVertex -= 6;
            CheckRenderer(renderer, expected);
        }
    }
    free(expected);
    free(renderer);
}

void ColorExamples()
{
    // Use raw storage, as the real VM pool does; no unrelated constructor.
    unsigned int vmWords[sizeof(SceneAnimationVmView) / sizeof(unsigned int)];
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(vmWords);
    RenderVertex actual[10], expected[10];
    const int counts[] = {INT_MIN, -1, 0, 1, 2, 6, 8};
    const unsigned int colors[] = {0, 0x01020304, 0xff123456, 0xffffffff};
    for (unsigned int i = 0; i < sizeof(counts)/sizeof(counts[0]); ++i)
        for (unsigned int j = 0; j < sizeof(colors)/sizeof(colors[0]); ++j)
        {
            memset(vmWords, 0x5a, sizeof(vmWords));
            vm->color = colors[j];
            unsigned int before[sizeof(vmWords)/sizeof(vmWords[0])];
            memcpy(before, vmWords, sizeof(before));
            memset(actual, 0xa5, sizeof(actual));
            memcpy(expected, actual, sizeof(actual));
            for (int k = 0; k < counts[i]; ++k)
                expected[k+1].color = colors[j];
            assert(FillSceneAnimationVertexColors(vm, actual+1, counts[i]) == 0);
            assert(!memcmp(actual, expected, sizeof(actual)));
            assert(!memcmp(vmWords, before, sizeof(before)));
        }
    // Nonpositive counts do not dereference either argument.
    assert(!FillSceneAnimationVertexColors(0, 0, 0));
    assert(!FillSceneAnimationVertexColors(0, 0, -1));
}
}
int main()
{
    CursorExamples();
    ColorExamples();
    return 0;
}
