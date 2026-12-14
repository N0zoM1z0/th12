#include "StagePresentationControl.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

RenderBatchView *g_RenderBatch;

int main()
{
    const size_t bytes = sizeof(StageSceneStorageView);
    unsigned char *storage = static_cast<unsigned char *>(malloc(bytes));
    unsigned char *expected = static_cast<unsigned char *>(malloc(bytes));
    assert(storage && expected);
    memset(storage, 0xa5, bytes);
    StageSceneStorageView *stage = reinterpret_cast<StageSceneStorageView *>(storage);
    StagePresentationControlView &fields = *reinterpret_cast<StagePresentationControlView *>(stage);
    StagePresentationControlView &want = *reinterpret_cast<StagePresentationControlView *>(expected);
    const unsigned int rawFirst[3] = {0x80000000u, 0x7fc12345u, 0x3f800000u};
    const unsigned int rawSecond[3] = {0x40400000u, 0xff800000u, 0xbf800000u};
    CameraVector first, second;
    memcpy(&first, rawFirst, sizeof(first));
    memcpy(&second, rawSecond, sizeof(second));
    memcpy(expected, storage, bytes);
    want.accent = 1;
    memcpy(&want.accentFirst, &first, sizeof(first));
    memcpy(&want.accentSecond, &second, sizeof(second));
    SetStagePresentationAccentVectors(stage, &first, &second);
    assert(memcmp(storage, expected, bytes) == 0);
    // The second input is read after the first vector is published.
    SetStagePresentationAccentVectors(stage, &second, &fields.accentFirst);
    memcpy(&want.accentFirst, &second, sizeof(second));
    memcpy(&want.accentSecond, &second, sizeof(second));
    assert(memcmp(storage, expected, bytes) == 0);
    BeginStagePresentationCount(stage);
    want.drawCount = 1;
    assert(memcmp(storage, expected, bytes) == 0);

    AnimationBindingListsView *lists = static_cast<AnimationBindingListsView *>(calloc(1, sizeof(*lists)));
    assert(lists);
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(lists);
    AnimationBindingVmView primary, secondary, child, protectedChild;
    memset(&primary, 0, sizeof(primary)); memset(&secondary, 0, sizeof(secondary));
    memset(&child, 0, sizeof(child)); memset(&protectedChild, 0, sizeof(protectedChild));
    primary.id = 11; secondary.id = 22;
    primary.flags = 0x40; secondary.flags = 0x80; child.flags = 2; protectedChild.flags = 4;
    AnimationBindingNodeView childNode = {&child, 0};
    AnimationBindingNodeView protectedNode = {&protectedChild, 0};
    AnimationBindingNodeView primaryNode = {&primary, 0}, secondaryNode = {&secondary, 0};
    primary.related = &childNode;
    secondary.related = &protectedNode;
    secondary.marker018 = &secondary;
    lists->first = &primaryNode; lists->second = &secondaryNode;
    fields.retainedAnimationIds[0] = want.retainedAnimationIds[0] = 11;
    fields.retainedAnimationIds[1] = want.retainedAnimationIds[1] = 22;
    EndStagePresentationCount(stage);
    want.drawCount = 0;
    assert(memcmp(storage, expected, bytes) == 0);
    assert(primary.flags == 0x10000040 && secondary.flags == 0x10000080);
    assert(child.flags == 0x10000002 && protectedChild.flags == 4);
    // Missing first ID must not prevent release of the second one.
    fields.retainedAnimationIds[0] = want.retainedAnimationIds[0] = 99;
    secondary.flags = 0x80;
    BeginStagePresentationCount(stage);
    EndStagePresentationCount(stage);
    assert(memcmp(storage, expected, bytes) == 0 && secondary.flags == 0x10000080);
    free(lists); free(expected); free(storage);
    return 0;
}
