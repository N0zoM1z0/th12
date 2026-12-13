#include "AnimationStripTexture.hpp"
#include <assert.h>
#include <string.h>

namespace
{
void CheckStrip(bool alongV, int count, bool reverse)
{
    AnimationDrawVmView vm;
    memset(&vm, 0, sizeof(vm));
    vm.offsetU = 0.25f;
    vm.offsetV = -0.5f;
    vm.corners[0].u = 0.125f;
    vm.corners[1].u = 0.875f;
    vm.corners[0].v = reverse ? 1.0f : 0.0f;
    vm.corners[2].v = reverse ? 0.0f : 1.0f;
    vm.color.value = 0x91234567;

    RenderVertex vertices[12], before[12];
    memset(vertices, 0x5a, sizeof(vertices));
    for (int i = 0; i < 12; ++i)
    {
        vertices[i].x = i * 2.0f;
        vertices[i].y = -i * 3.0f;
        vertices[i].z = i * 0.125f;
    }
    memcpy(before, vertices, sizeof(before));
    int result = alongV ? FillAnimationStripAlongV(&vm, vertices, count)
                        : FillAnimationStripAlongU(&vm, vertices, count);
    if (count < 3)
    {
        assert(result == -1 && !memcmp(vertices, before, sizeof(vertices)));
        return;
    }
    assert(result == 0);
    // Independent row/column indexing: odd vertex counts have one more
    // point on the first side. Both sides use the same longitudinal step.
    const int segments = (count + 1) / 2 - 1;
    float step = (reverse ? -1.0f : 1.0f) / segments;
    for (int i = 0; i < count; ++i)
    {
        float longitudinal = (reverse ? 0.0f : 1.0f) +
            (alongV ? -0.5f : 0.25f);
        for (int k = 0; k < i / 2; ++k) longitudinal -= step;
        float transverse = (i & 1 ? 0.875f : 0.125f) +
            (alongV ? 0.25f : -0.5f);
        assert(vertices[i].u == (alongV ? transverse : longitudinal));
        assert(vertices[i].v == (alongV ? longitudinal : transverse));
        assert(vertices[i].rhw == 1.0f && vertices[i].color == 0x91234567);
        assert(vertices[i].x == before[i].x && vertices[i].y == before[i].y &&
            vertices[i].z == before[i].z);
    }
    assert(!memcmp(vertices + count, before + count, (12 - count) * sizeof(RenderVertex)));
}
}

int main()
{
    for (int direction = 0; direction < 2; ++direction)
    {
        for (int count = -1; count <= 10; ++count)
        {
            CheckStrip(direction != 0, count, false);
            CheckStrip(direction != 0, count, true);
        }
    }
    assert(FillAnimationStripAlongU(NULL, NULL, 2) == -1);
    assert(FillAnimationStripAlongV(NULL, NULL, 2) == -1);
    return 0;
}
