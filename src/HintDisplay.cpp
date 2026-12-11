#include "HintDisplay.hpp"
#include "SecondaryActorInstructionSetup.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "GameplaySceneLoading.hpp"
#include "SceneAnimationFactory.hpp"
#include "SceneAnimationVm.hpp"
#include "AnimationVmBindings.hpp"
#include "AnimationVmExecutionState.hpp"
#include "SecondaryReferenceState.hpp"
#include "MainRuntime.hpp"
#include <math.h>
#include <new>

namespace
{
__forceinline int CurrentHintBase()
{
    return reinterpret_cast<ActorInstructionSettingsView *>(&g_SessionSettings)->value;
}
__forceinline SceneAnimationVmView *FindHintVmInline(unsigned int id)
{
    if (id)
    {
        SceneVmRegistryView *renderer = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
        for (SceneVmNodeView *node = renderer->first; node; node = node->next)
            if (node->vm->id == id) return node->vm;
        for (SceneVmNodeView *node = renderer->second; node; node = node->next)
            if (node->vm->id == id) return node->vm;
    }
    return 0;
}
__forceinline void ReleaseHintVm(unsigned int &id)
{
    SceneAnimationVmView *vm = FindHintVmInline(id);
    if (vm)
    {
        AnimationBindingVmView *binding = reinterpret_cast<AnimationBindingVmView *>(vm);
        binding->flags |= 0x10000000;
        if (!binding->marker018)
            for (AnimationBindingNodeView *node = binding->related; node; node = node->next)
                node->vm->flags |= 0x10000000;
    }
    id = 0;
}
__forceinline AnimationVmId PublishHintVm(SceneAnimationFileView *file, int script, const HintDataView *hint)
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    ++file->unknown130;
    SceneAnimationVmView *vm = AllocateSceneAnimationVm();
    vm->flags2 |= 1;
    vm->layer = 23;
    vm->offset.x = static_cast<float>(hint->x + 32.0 + 192.0);
    vm->offset.y = static_cast<float>(hint->y + 16.0);
    vm->offset.z = hint->z;
    file->BindScript(vm, script);
    AnimationVmId id = PublishSceneVmPrimaryBack(vm);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
    return id;
}
__forceinline SceneAnimationVmView *FindHintVm(unsigned int &id)
{
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(g_RenderBatch, AnimationVmId(id)));
    if (!vm) id = 0;
    return vm;
}
__forceinline void SetHintTextSize(SceneAnimationVmView *vm, unsigned char size)
{
    vm->unknown498[5] = size;
    vm->unknown498[4] = size;
}
__forceinline void SetHintAlpha(SceneAnimationVmView *vm, unsigned char alpha)
{
    reinterpret_cast<unsigned char *>(&vm->color)[3] = alpha;
}
}

int __stdcall PublishReadyHints(HintListLink *first, HintDisplayOwnerView *owner)
{
    for (HintListLink *node = first; node;)
    {
        HintListLink *next = node->next;
        HintDataView *hint = node->data;
        if (!hint->base || hint->base == CurrentHintBase())
            hint->count = static_cast<int>(static_cast<unsigned int>(hint->count) - 1u);
        if (hint->count > 0)
        {
            node = next;
            continue;
        }
        ReleaseHintVm(owner->ids[owner->cursor]);
        hint->y = static_cast<float>(hint->scale * 8.0 + hint->y);
        SceneAnimationFileView *file = reinterpret_cast<SceneAnimationFileView *>(
            reinterpret_cast<GameplayLoaderRuntimeView *>(&g_MainRuntime)->textFile);
        SceneAnimationVmView *vm;
        AnimationFloatPair initial, target;
        if (hint->scale <= 1.0f)
        {
            AnimationVmId id = PublishHintVm(file, owner->cursor + 4, hint);
            owner->ids[owner->cursor] = id.value;
            unsigned int &slot = owner->ids[owner->cursor];
            vm = FindHintVmInline(slot);
            if (!vm) slot = 0;
            SetHintTextSize(vm, 15);
            target.x = static_cast<float>(hint->scale * 1.5);
            target.y = 0.0f;
            initial.x = hint->scale;
            initial.y = hint->scale;
        }
        else if (hint->scale <= 2.0f)
        {
            AnimationVmId id = PublishHintVm(file, owner->cursor + 14, hint);
            owner->ids[owner->cursor] = id.value;
            vm = FindHintVm(owner->ids[owner->cursor]);
            SetHintTextSize(vm, static_cast<unsigned char>(hint->scale * 15.0));
            double half = hint->scale * 0.5;
            target.x = static_cast<float>(half * 1.5);
            target.y = 0.0f;
            initial.x = static_cast<float>(half);
            initial.y = initial.x;
        }
        else
        {
            AnimationVmId id = PublishHintVm(file, owner->cursor + 14, hint);
            owner->ids[owner->cursor] = id.value;
            vm = FindHintVm(owner->ids[owner->cursor]);
            SetHintTextSize(vm, 30);
            double half = hint->scale * 0.5;
            target.x = static_cast<float>(half * 1.5);
            target.y = 0.0f;
            initial.x = static_cast<float>(half);
            initial.y = initial.x;
        }
        ConfigureAnimationScaleTween(reinterpret_cast<AnimationVmTweenSetupView *>(vm), 8, 4, &initial, &target);
        switch (hint->align)
        {
        case 0:
            owner->positions[owner->cursor] = vm->offset;
            owner->widths[owner->cursor] = hint->textWidth;
            vm->FormatCenteredText(0xffffff, 0, 0, 0, hint->text);
            break;
        case 1:
            owner->positions[owner->cursor] = vm->offset;
            owner->positions[owner->cursor].x = static_cast<float>(
                hint->textWidth * 0.5 + owner->positions[owner->cursor].x);
            owner->widths[owner->cursor] = hint->textWidth;
            vm->FormatPositionedText(0, 0xffffff, 0, 0, 0, hint->text);
            vm->flags.value = (vm->flags.value & ~0x100000u) | 0x80000u;
            break;
        case 2:
            owner->positions[owner->cursor] = vm->offset;
            owner->positions[owner->cursor].x = static_cast<float>(
                owner->positions[owner->cursor].x - hint->textWidth * 0.5);
            owner->widths[owner->cursor] = hint->textWidth;
            vm->FormatRightAlignedText(0xffffff, 0, 0, 0, hint->text);
            vm->flags.value = (vm->flags.value & ~0x80000u) | 0x100000u;
            break;
        }
        vm->color = hint->color;
        SetHintAlpha(vm, 0);
        AnimationVmExecutionView *execution = reinterpret_cast<AnimationVmExecutionView *>(vm);
        execution->integers[0] = hint->time;
        execution->integers[1] = hint->channels.alpha;
        owner->cursor = (owner->cursor + 1) % 10;
        if (hint->link.next) hint->link.next->previous = hint->link.previous;
        if (hint->link.previous) hint->link.previous->next = hint->link.next;
        hint->link.next = 0;
        hint->link.previous = 0;
        operator delete(hint);
        node = next;
    }
    return 0;
}

int __stdcall UpdateHintDisplay(HintDisplayOwnerView *owner)
{
    if (owner->previousBase != CurrentHintBase()) owner->baseElapsed = 0;
    PublishReadyHints(owner->primary[g_StageVariant].next, owner);
    SecondaryReferenceStateView *references = reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences);
    float x = static_cast<float>(references->position.x + 32.0 + 192.0);
    float y = static_cast<float>(references->position.y + 16.0);
    for (int slot = 0; slot < 10; ++slot)
    {
        SceneAnimationVmView *vm = FindHintVmInline(owner->ids[slot]);
        if (!vm)
        {
            owner->ids[slot] = 0;
            continue;
        }
        AnimationVmExecutionView *execution = reinterpret_cast<AnimationVmExecutionView *>(vm);
        if (execution->alphaTween.duration) continue;
        float dx = static_cast<float>(fabs(static_cast<float>(x - owner->positions[slot].x)));
        float dy = static_cast<float>(fabs(static_cast<float>(y - owner->positions[slot].y)));
        double halfWidth = owner->widths[slot] * 0.5;
        float height = vm->height * vm->scaleY;
        double halfHeight = height * 0.5;
        int alpha = execution->integers[1];
        unsigned char selected;
        if (dx < halfWidth && dy < halfHeight)
            selected = static_cast<unsigned char>(alpha) >> 2;
        else if (dx < halfWidth + 32.0 && dy < halfHeight)
            selected = static_cast<unsigned char>(alpha - (halfWidth + 32.0 - dx) * (alpha * 3 / 4) * 0.03125);
        else if (dx < halfWidth && dy < halfHeight + 32.0)
            selected = static_cast<unsigned char>(alpha - (halfHeight + 32.0 - dy) * (alpha * 3 / 4) * 0.03125);
        else selected = static_cast<unsigned char>(alpha);
        SetHintAlpha(vm, selected);
    }
    ++owner->elapsed;
    ++owner->baseElapsed;
    return 1;
}

int __fastcall HintDisplayUpdateCallback(void *context)
{
    return UpdateHintDisplay(static_cast<HintDisplayOwnerView *>(context));
}
