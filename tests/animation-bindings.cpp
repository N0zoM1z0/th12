#include "AnimationVmBindings.hpp"
#include "AnimationVmOffsetById.hpp"
#include "AnimationVmSpriteById.hpp"
#include "AnimationSpriteBinding.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

RenderBatchView *g_RenderBatch;

int main()
{
    assert(FindAnimationVmById(0, AnimationVmId(0)) == 0);
    AnimationBindingListsView *lists = static_cast<AnimationBindingListsView *>(
        calloc(1, sizeof(AnimationBindingListsView)));
    assert(lists != 0);
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(lists);
    AnimationBindingVmView first, duplicate, second, child, grandchild;
    memset(&first, 0, sizeof(first));
    memset(&duplicate, 0, sizeof(duplicate));
    memset(&second, 0, sizeof(second));
    memset(&child, 0, sizeof(child));
    memset(&grandchild, 0, sizeof(grandchild));
    first.id = duplicate.id = 7;
    second.id = 0x80000001;
    AnimationBindingNodeView n0 = { &first, 0 }, n1 = { &duplicate, 0 },
        n2 = { &second, 0 }, related = { &child, 0 }, nested = { &grandchild, 0 };
    n1.next = &n2;
    lists->first = &n0;
    lists->second = &n1;
    first.related = &related;
    child.related = &nested;
    AnimationVmView *vm = reinterpret_cast<AnimationVmView *>(&first);
    assert(FindAnimationVmById(g_RenderBatch, AnimationVmId(7)) == vm);
    assert(FindAnimationVmById(g_RenderBatch, AnimationVmId(second.id)) ==
        reinterpret_cast<AnimationVmView *>(&second));
    assert(FindAnimationVmById(g_RenderBatch, AnimationVmId(99)) == 0);
    unsigned int id = 7;
    assert(ClearMissingAnimationId(&id) == vm && id == 7);
    assert(ValidateSecondaryAnimationId(&id) == 1 && id == 7);
    id = 99;
    assert(ClearMissingAnimationId(&id) == 0 && id == 0);
    id = 99;
    assert(ValidateSecondaryAnimationId(&id) == 0 && id == 0);

    first.flags = 0x20;
    child.flags = 0x40;
    ReleaseSecondaryAnimation(AnimationVmId(7));
    assert(first.flags == 0x10000020 && child.flags == 0x10000040);
    assert(grandchild.flags == 0 && duplicate.flags == 0);
    first.marker018 = &first;
    first.flags = child.flags = 0;
    ReleaseSecondaryAnimation(AnimationVmId(7));
    assert(first.flags == 0x10000000 && child.flags == 0);
    ReleaseSecondaryAnimation(AnimationVmId(99));

    first.marker018 = 0;
    child.offset.x = 71; child.offset.y = 72; child.offset.z = 73;
    CameraVector position = { 1.5f, 2.5f, 3.5f };
    CopyAnimationVmOffsetA(AnimationVmId(7), &position);
    assert(first.offset.x == 1.5f && first.offset.y == 2.5f && first.offset.z == 3.5f);
    position.x = -5;
    CopyAnimationVmOffsetB(AnimationVmId(7), &position);
    assert(first.offset.x == -5 && first.offset.z == 3.5f);
    position.x = 1.5f;
    PositionSecondaryAnimation(AnimationVmId(7), &position);
    assert(first.offset.x == 225.5f && first.offset.y == 18.5f && first.offset.z == 3.5f);
    position.x = -224; position.y = -16; position.z = -2;
    PositionSecondaryAnimationVm(vm, &position);
    assert(first.offset.x == 0 && first.offset.y == 0 && first.offset.z == -2);
    assert(child.offset.x == 71 && child.offset.y == 72 && child.offset.z == 73);
    assert(GetAnimationVmOffset(g_RenderBatch, AnimationVmId(7)) == &first.offset);
    GetAnimationVmOffset(g_RenderBatch, AnimationVmId(7))->x = 17;
    assert(first.offset.x == 17 && child.offset.x == 71);
    assert(GetAnimationVmOffset(g_RenderBatch, AnimationVmId(99)) == 0);
    assert(GetAnimationVmOffset(0, AnimationVmId(0)) == 0);
    // Failed lookup must return before reading a position pointer.
    CopyAnimationVmOffsetA(AnimationVmId(99), 0);
    CopyAnimationVmOffsetB(AnimationVmId(99), 0);
    PositionSecondaryAnimation(AnimationVmId(99), 0);
    // ID-slot variants do not mutate the ID on lookup failure.
    id = 7;
    CameraVector byId = { -3, 12, 6 };
    CopyAnimationVmOffsetFromId(&id, &byId);
    assert(id == 7 && first.offset.x == -3 && first.offset.y == 12 && first.offset.z == 6);
    assert(duplicate.offset.x == 0 && child.offset.x == 71);
    id = 99;
    CopyAnimationVmOffsetFromId(&id, 0);
    BindAnimationVmSpriteFromId(&id, 1);
    assert(id == 99);
    id = 0;
    CopyAnimationVmOffsetFromId(&id, 0);
    BindAnimationVmSpriteFromId(&id, 1);
    assert(id == 0);

    AnimationDocumentView document = { 0 };
    AnimationChunkHeaderView data = { 0 };
    AnimationSpriteView sprites[2] = { 0 };
    document.data = &data;
    document.sprites = sprites;
    document.spriteCount = 2;
    sprites[1].width = 64;
    sprites[1].height = 32;
    sprites[1].textureWidth = 128;
    sprites[1].textureHeight = 64;
    sprites[1].scaleX = sprites[1].scaleY = 1;
    sprites[1].u0 = 0.25f; sprites[1].u1 = 0.75f;
    sprites[1].v0 = 0.125f; sprites[1].v1 = 0.625f;
    AnimationSpriteBindingVmView *binding = reinterpret_cast<AnimationSpriteBindingVmView *>(&first);
    binding->file = &document;
    id = 7;
    BindAnimationVmSpriteFromId(&id, 1);
    assert(id == 7 && binding->file == &document && binding->sprite == &sprites[1] && binding->spriteId == 1);
    assert(binding->width == 64 && binding->height == 32);
    assert(binding->corners[0].u == 0.25f && binding->corners[2].u == 0.25f);
    assert(binding->corners[1].u == 0.75f && binding->corners[3].u == 0.75f);
    assert(binding->corners[0].v == 0.125f && binding->corners[3].v == 0.625f);
    assert(binding->transform._11 == 0.25f && binding->transform._22 == 0.125f);
    assert(binding->textureTransform._11 == 0.5f && binding->textureTransform._22 == 0.5f);
    assert(memcmp(&binding->transform, &binding->savedTransform, sizeof(D3DMATRIX)) == 0);
    document.busy = 1;
    BindAnimationVmSpriteFromId(&id, 0);
    assert(binding->spriteId == 1 && binding->sprite == &sprites[1] && id == 7);
    document.busy = 0;
    document.data = 0;
    BindAnimationVmSpriteFromId(&id, 0);
    assert(binding->spriteId == 1 && binding->sprite == &sprites[1] && id == 7);
    free(lists);
    return 0;
}
