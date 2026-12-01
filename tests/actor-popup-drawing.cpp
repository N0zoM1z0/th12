#include "ActorPopupDrawing.hpp"
#include "AnimationDrawingViews.hpp"
#include "SecondaryReferenceState.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int __fastcall ActorPopupDrawingCallback(void *context);

MainRuntimeView g_MainRuntime;
RenderBatchView *g_RenderBatch;
RenderVertex g_AnimationQuad[4];
SecondaryActorReferencesView *g_SecondaryActorReferences;
namespace
{
ActorPopupDrawingOwner *owner;
AnimationSpriteView sprites[256];
AnimationDocumentView file;
SecondaryReferenceStateView reference, alternate;
int draws, geometryCalls, expectedCount;
int spriteIds[4], alphas[4];
float positions[4];
bool changeReference;
void Prepare(int slot, int age, float elapsed, int count, float distance)
{
    memset(owner, 0, sizeof(*owner));
    memset(&owner->vm, 0xa5, sizeof(owner->vm));
    owner->file = &file; owner->nextPopup = 7;
    ActorInstructionPopup &popup = owner->popups[slot];
    popup.active = 1; popup.digitCount = static_cast<unsigned char>(count);
    popup.time.current = age; popup.time.fraction = elapsed;
    popup.position.x = 5; popup.position.y = 7; popup.position.z = 91;
    popup.value018 = 0x12abcdef;
    AnimationDrawVmView *vm = reinterpret_cast<AnimationDrawVmView *>(&owner->vm);
    vm->offset.z = -0.0f;
    reference.position.x = 5 + distance; reference.position.y = 7;
    g_SecondaryActorReferences = reinterpret_cast<SecondaryActorReferencesView *>(&reference);
    draws = geometryCalls = 0; changeReference = false;
}
void Run(bool callback = false)
{
    ActorInstructionPopup saved[13]; memcpy(saved, owner->popups, sizeof(saved));
    assert((callback ? ActorPopupDrawingCallback(owner) : DrawActorInstructionPopups(owner)) == 1);
    assert(draws == expectedCount && geometryCalls == expectedCount);
    assert(!memcmp(saved, owner->popups, sizeof(saved)));
    assert(owner->file == &file && owner->nextPopup == 7);
    unsigned int z;
    memcpy(&z, &reinterpret_cast<AnimationDrawVmView *>(&owner->vm)->offset.z, 4);
    assert(z == 0x80000000);
}
}

// Explicit geometry/submission fixtures. The actual popup source performs
// selection, UV binding, color/distance and live state reads, but this driver
// neither executes the lower renderer nor the native D3D fog-enable path.
void __stdcall BuildAnimationVmQuad(AnimationVmView *vm, CameraVector *first,
    CameraVector *second, CameraVector *third, CameraVector *fourth)
{
    assert(vm == reinterpret_cast<AnimationVmView *>(&owner->vm));
    assert(first == reinterpret_cast<CameraVector *>(&g_AnimationQuad[0].x));
    assert(second == reinterpret_cast<CameraVector *>(&g_AnimationQuad[1].x));
    assert(third == reinterpret_cast<CameraVector *>(&g_AnimationQuad[2].x));
    assert(fourth == reinterpret_cast<CameraVector *>(&g_AnimationQuad[3].x));
    assert(geometryCalls == draws); ++geometryCalls;
}
int AnimationVmDrawRendererView::DrawAnimationVm(AnimationVmView *raw, unsigned char flags)
{
    assert(this == reinterpret_cast<AnimationVmDrawRendererView *>(g_RenderBatch));
    assert(flags == 1 && geometryCalls == draws + 1 && draws < expectedCount);
    AnimationDrawVmView *vm = reinterpret_cast<AnimationDrawVmView *>(raw);
    AnimationSpriteView *sprite = &sprites[spriteIds[draws]];
    assert(vm->sprite == sprite && vm->width == sprite->width);
    assert(vm->corners[0].u == sprite->u0 && vm->corners[2].u == sprite->u0);
    assert(vm->corners[1].u == sprite->u1 && vm->corners[3].u == sprite->u1);
    assert(vm->corners[0].v == sprite->v0 && vm->corners[1].v == sprite->v0);
    assert(vm->corners[2].v == sprite->v1 && vm->corners[3].v == sprite->v1);
    assert(vm->color.value == (static_cast<unsigned int>(alphas[draws]) << 24 | 0xabcdef));
    assert(vm->offset.x == positions[draws] && vm->offset.y == 23 && (vm->flags & 8));
    ++draws;
    if (changeReference)
    {
        changeReference = false;
        g_SecondaryActorReferences = reinterpret_cast<SecondaryActorReferencesView *>(&alternate);
    }
    return 0; // Native caller also ignores the lower renderer's result.
}
void __stdcall FlushRenderBatch(RenderBatchView *) { assert(false); }

int main()
{
    _set_abort_behavior(0, _CALL_REPORTFAULT);
    owner = static_cast<ActorPopupDrawingOwner *>(malloc(sizeof(*owner)));
    g_RenderBatch = static_cast<RenderBatchView *>(malloc(sizeof(*g_RenderBatch)));
    assert(owner && g_RenderBatch);
    // Mask4 bypasses fog state; do not read beyond the bounded runtime fixture.
    *reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x200) = 4;
    file.sprites = sprites;
    for (int i = 0; i < 256; ++i)
    {
        sprites[i].u0 = i + 0.125f; sprites[i].u1 = i + 0.25f;
        sprites[i].v0 = i + 0.5f; sprites[i].v1 = i + 0.75f; sprites[i].width = i + 1.0f;
    }
    Prepare(12, 8, 0, 3, 0);
    owner->popups[12].digits[0] = 3; owner->popups[12].digits[1] = 2;
    owner->popups[12].digits[2] = 1;
    expectedCount = 3;
    spriteIds[0] = 197; spriteIds[1] = 198; spriteIds[2] = 199;
    positions[0] = 217; positions[1] = 225; positions[2] = 233;
    alphas[0] = alphas[1] = alphas[2] = 48; Run();

    Prepare(10, 4, 2, 2, 64);
    owner->popups[10].digits[0] = 0; owner->popups[10].digits[1] = 4;
    expectedCount = 2; spriteIds[0] = 200; spriteIds[1] = 196;
    positions[0] = 225; positions[1] = 229; Run();

    Prepare(0, 52, 0, 2, 100);
    owner->popups[0].digits[0] = 10; owner->popups[0].digits[1] = 9;
    spriteIds[0] = 216; spriteIds[1] = 206;
    positions[0] = 221; positions[1] = 229;
    alphas[0] = alphas[1] = 124; Run();

    Prepare(11, 56, 0, 2, 128);
    owner->popups[11].digits[0] = 10; owner->popups[11].digits[1] = 9;
    spriteIds[0] = 226; spriteIds[1] = 206;
    alphas[0] = alphas[1] = 208; Run();

    Prepare(0, 8, 0, 1, 0);
    expectedCount = 2;
    owner->popups[12] = owner->popups[0];
    alternate.position.x = 134; alternate.position.y = 7;
    changeReference = true; spriteIds[0] = spriteIds[1] = 196;
    positions[0] = positions[1] = 225;
    alphas[0] = 48; alphas[1] = 208; Run(true);

    Prepare(12, 8, 0, 0, 0); expectedCount = 0; Run();
    owner->popups[12].active = 0; Run();
    free(g_RenderBatch); free(owner);
    puts("Actor popup drawing source examples passed");
    return 0;
}
