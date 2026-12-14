#include "AnimationVmPositionQueries.hpp"
#include "SceneAnimationVm.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

RenderBatchView *g_RenderBatch;

namespace
{
unsigned int Word(float value)
{
    unsigned int word;
    memcpy(&word, &value, sizeof(word));
    return word;
}

void CheckOffset(const SceneAnimationVmView &vm, const CameraVector &expected)
{
    assert(!memcmp(&vm.offset, &expected, sizeof(expected)));
}
}

int main()
{
    AnimationBindingListsView *lists = static_cast<AnimationBindingListsView *>(calloc(1, sizeof(AnimationBindingListsView)));
    SceneAnimationVmView *vms = static_cast<SceneAnimationVmView *>(calloc(4, sizeof(SceneAnimationVmView)));
    SceneAnimationVmView *expected = static_cast<SceneAnimationVmView *>(malloc(4 * sizeof(SceneAnimationVmView)));
    assert(lists && vms && expected);
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(lists);
    for (int i = 0; i < 4; ++i)
    {
        vms[i].id = i + 1;
        vms[i].scriptId = static_cast<short>(10 + i);
        vms[i].updateNode.vm = &vms[i];
        vms[i].drawNode.vm = &vms[i];
        memset(&vms[i].offset, 0xa5, sizeof(CameraVector));
    }
    lists->first = reinterpret_cast<AnimationBindingNodeView *>(&vms[0].updateNode);
    lists->second = reinterpret_cast<AnimationBindingNodeView *>(&vms[2].updateNode);
    vms[0].updateNode.next = &vms[1].updateNode;
    vms[2].updateNode.next = &vms[3].updateNode;
    vms[0].drawNode.next = &vms[1].drawNode;
    vms[1].drawNode.next = &vms[2].drawNode;
    memcpy(expected, vms, 4 * sizeof(SceneAnimationVmView));

    const unsigned int raw[3] = {0x80000000u, 0x7fc12345u, 0x00000001u};
    CameraVector value;
    memcpy(&value, raw, sizeof(value));
    for (unsigned int id = 1; id <= 4; ++id)
    {
        CopyAnimationVmOffsetFromIdB(&id, &value);
        memcpy(&expected[id-1].offset, raw, sizeof(value));
        assert(!memcmp(expected, vms, 4 * sizeof(SceneAnimationVmView)));
        CopyAnimationVmOffsetFromIdB(&id, &vms[id-1].offset);
        assert(!memcmp(expected, vms, 4 * sizeof(SceneAnimationVmView)));
        assert(!memcmp(raw, &value, sizeof(value)));
    }
    unsigned int id = 0;
    CopyAnimationVmOffsetFromIdB(&id, 0);
    id = 99;
    CopyAnimationVmOffsetFromIdB(&id, 0);
    assert(id == 99 && !memcmp(expected, vms, 4 * sizeof(SceneAnimationVmView)));
    // First registry list wins when the second has a duplicate ID.
    vms[2].id = expected[2].id = 1;
    CameraVector changed = {3.25f, -7.5f, -0.0f};
    id = 1;
    CopyAnimationVmOffsetFromIdB(&id, &changed);
    expected[0].offset = changed;
    assert(!memcmp(expected, vms, 4 * sizeof(SceneAnimationVmView)));
    vms[2].id = expected[2].id = 3;

    const CameraVector inputs[] = {{1.25f, -7.5f, -0.0f},
        {16777216.0f, -16777216.0f, 0.0f}, {-224.0f, -16.0f, 13.0f}};
    for (int i = 0; i < 3; ++i)
    {
        CameraVector result = {static_cast<float>(inputs[i].x + 32.0 + 192.0),
            static_cast<float>(inputs[i].y + 16.0), inputs[i].z};
        PositionSecondaryAnimationVmB(reinterpret_cast<AnimationVmView *>(&vms[i]), &inputs[i]);
        expected[i].offset = result;
        CheckOffset(vms[i], result);
        assert(Word(vms[i].offset.z) == Word(inputs[i].z));
        assert(!memcmp(expected, vms, 4 * sizeof(SceneAnimationVmView)));
        result.x = static_cast<float>(result.x + 32.0 + 192.0);
        result.y = static_cast<float>(result.y + 16.0);
        PositionSecondaryAnimationVmB(reinterpret_cast<AnimationVmView *>(&vms[i]), &vms[i].offset);
        expected[i].offset = result;
        assert(!memcmp(expected, vms, 4 * sizeof(SceneAnimationVmView)));
    }

    id = 1;
    assert(FindRelatedAnimationVmFromId(&id, 10) == &vms[0]);
    assert(FindRelatedAnimationVmFromId(&id, 11) == &vms[1]);
    assert(FindRelatedAnimationVmFromId(&id, 12) == &vms[2]);
    assert(FindRelatedAnimationVmFromId(&id, -1) == &vms[1]);
    assert(!FindRelatedAnimationVmFromId(&id, 99));
    assert(id == 1);
    id = 3;
    assert(FindRelatedAnimationVmFromId(&id, 12) == &vms[2]);
    assert(!FindRelatedAnimationVmFromId(&id, -1));
    assert(id == 3);
    assert(!memcmp(expected, vms, 4 * sizeof(SceneAnimationVmView)));
    // The native missing-root path invokes the related-list owner with
    // null; it is not a supported execution path for these source tests.
    free(expected);
    free(vms);
    free(lists);
    return 0;
}
