#include "ActorPopupDrawing.hpp"
#include "AnimationDrawingViews.hpp"
#include "SecondaryReferenceState.hpp"
#include "MainRuntime.hpp"

namespace
{
struct PopupRuntimeView
{
    unsigned char unknown000[0x200];
    unsigned int renderFlags;
    unsigned char unknown204[0x990 - 0x204];
    int fogEnabled;
};
inline void BindPopupSprite(AnimationDrawVmView *vm, AnimationSpriteView *sprite)
{
    vm->sprite = sprite;
    vm->corners[0].u = vm->corners[2].u = sprite->u0;
    vm->corners[1].u = vm->corners[3].u = sprite->u1;
    vm->corners[0].v = vm->corners[1].v = sprite->v0;
    vm->corners[2].v = vm->corners[3].v = sprite->v1;
}
inline CameraVector *Corner(int index)
{
    return reinterpret_cast<CameraVector *>(&g_AnimationQuad[index].x);
}
}

int __stdcall DrawActorInstructionPopups(ActorPopupDrawingOwner *owner)
{
    PopupRuntimeView &runtime = *reinterpret_cast<PopupRuntimeView *>(&g_MainRuntime);
    if (!(runtime.renderFlags & 4) && runtime.fogEnabled)
    {
        FlushRenderBatch(g_RenderBatch);
        IDirect3DDevice9 *device = static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice);
        runtime.fogEnabled = 0;
        device->SetRenderState(D3DRS_FOGENABLE, FALSE);
    }
    AnimationDrawVmView *vm = reinterpret_cast<AnimationDrawVmView *>(&owner->vm);
    SecondaryReferenceStateView *reference =
        reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences);
    for (int index = 0; index < 13; ++index)
    {
        ActorInstructionPopup &popup = owner->popups[index];
        if (!popup.active) continue;
        float spacing = popup.time.current < 8 ?
            static_cast<float>(8.0 / popup.time.fraction) : 8.0f;
        vm->offset.x = popup.position.x - popup.digitCount * spacing * 0.5 + 32.0 + 192.0;
        vm->offset.y = popup.position.y + 16.0;
        vm->color.value = popup.value018;
        float dx = reference->position.x - popup.position.x;
        float dy = reference->position.y - popup.position.y;
        int distance = static_cast<int>(dx * dx + dy * dy);
        int alpha;
        if (distance > 16384) alpha = 208;
        else if (distance > 4096) alpha = (distance - 4096) * 160 / 12288 + 48;
        else alpha = 48;
        int count = popup.digitCount;
        if (!count) continue;
        for (int digitIndex = count - 1; digitIndex >= 0; --digitIndex)
        {
            unsigned char digit = popup.digits[digitIndex];
            if (popup.time.current >= 52 && digit != 10)
            {
                if (popup.time.current < 56)
                    BindPopupSprite(vm, &owner->file->sprites[digit + 207]);
                else
                    BindPopupSprite(vm, &owner->file->sprites[digit + 217]);
            }
            else
                BindPopupSprite(vm, &owner->file->sprites[digit + 196]);
            vm->color.bytes.alpha = static_cast<unsigned char>(alpha);
            vm->width = vm->sprite->width;
            vm->flags |= 8;
            BuildAnimationVmQuad(reinterpret_cast<AnimationVmView *>(&owner->vm),
                Corner(0), Corner(1), Corner(2), Corner(3));
            reinterpret_cast<AnimationVmDrawRendererView *>(g_RenderBatch)->DrawAnimationVm(
                reinterpret_cast<AnimationVmView *>(&owner->vm), 1);
            vm->offset.x += spacing;
        }
        reference = reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences);
    }
    return 1;
}
