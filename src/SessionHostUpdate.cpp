#include "SessionHostUpdate.hpp"
#include "AnimationSpriteBinding.hpp"
#include "ReplayEndMenu.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SceneAnimationFactory.hpp"
#include "SceneTransitionCreation.hpp"
#include "SecondaryActorConstruction.hpp"
#include "SecondaryReferenceState.hpp"
#include "SessionHostEvents.hpp"
#include "SessionHostState.hpp"
#include "SessionRetainedAnimationConstruction.hpp"
#include "SoundEffectEnqueue.hpp"
#include "StageTween.hpp"
#include <math.h>
#include <new>

namespace
{
struct HostUpdateFields
{
    unsigned char unknown000[0x6cc0];
    StageTimerView elapsed;
    unsigned char unknown6cd4[0x14];
    float displayedRatio, targetRatio;
    int lifeRemaining;
    int markers;
    struct { float value; int index; } pairs[4];
    unsigned char unknown6d18[0x34];
    int finishFrames;
};
struct HostUpdateSettings
{
    unsigned char unknown000[0x78];
    int markerStyle;
};
typedef char HostUpdateLayout[(
    offsetof(HostUpdateFields, elapsed) == 0x6cc0 &&
    offsetof(HostUpdateFields, displayedRatio) == 0x6ce8 &&
    offsetof(HostUpdateFields, markers) == 0x6cf4 &&
    offsetof(HostUpdateFields, pairs) == 0x6cf8 &&
    offsetof(HostUpdateFields, finishFrames) == 0x6d4c &&
    sizeof(HostUpdateFields) == sizeof(SessionHostStorageView)) ? 1 : -1];

__forceinline void AdvanceDisplayedTime(StageTimerView &time)
{
    const int current = time.current;
    time.previous = current;
    if (*time.scale > static_cast<double>(0.99f) && *time.scale < 1.01f)
    {
        time.current = static_cast<int>(static_cast<unsigned int>(current) + 1);
        time.fraction = static_cast<float>(time.fraction + 1.0);
    }
    else
    {
        const float fraction = *time.scale + time.fraction;
        time.fraction = fraction;
        time.current = static_cast<int>(fraction);
    }
}

__forceinline void TickVm(SceneAnimationVmView *vm)
{
    ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(vm));
}

__forceinline void RetireVmSlot(unsigned int &slot)
{
    // A retirement marks the VM and eligible related VMs before clearing the
    // ID. The search uses the renderer live at each slot, not one cached list.
    const unsigned int id = slot;
    if (id)
    {
        RenderBatchView *const volatile &renderer = g_RenderBatch;
        SceneAnimationVmView *vm = 0;
        for (SceneVmNodeView *node = reinterpret_cast<SceneVmRegistryView *>(renderer)->first;
             node; node = node->next)
            if (node->vm->id == id) { vm = node->vm; break; }
        if (!vm)
            for (SceneVmNodeView *node = reinterpret_cast<SceneVmRegistryView *>(renderer)->second;
                 node; node = node->next)
                if (node->vm->id == id) { vm = node->vm; break; }
        if (vm)
        {
            AnimationBindingVmView *bound = reinterpret_cast<AnimationBindingVmView *>(vm);
            bound->flags |= 0x10000000;
            if (!bound->marker018)
                for (AnimationBindingNodeView *node = bound->related; node; node = node->next)
                    node->vm->flags |= 0x10000000;
        }
    }
    slot = 0;
}

__forceinline void AdjustLifeDisplay(SceneAnimationVmView &vm, unsigned int &flags,
    int scaledLife, int high, int middle, int low)
{
    const unsigned int phase = (flags >> 1) & 3;
    if (phase == 0)
    {
        if (scaledLife < high) { vm.Notify(7); flags = (flags & ~4u) | 2; }
    }
    else if (phase == 1)
    {
        if (scaledLife < middle) { vm.Notify(8); flags = (flags & ~2u) | 4; }
    }
    else if (phase == 2)
    {
        if (scaledLife < low) { vm.Notify(9); flags |= 6; }
    }
    else if (scaledLife > low)
    {
        vm.Notify(10); flags &= ~6u;
    }
}
}

__declspec(noinline) int __stdcall UpdateSessionHost(SessionHostStorageView *host)
{
    HostUpdateFields &fields = *reinterpret_cast<HostUpdateFields *>(host);
    SessionHostEventFieldsView &effect = *reinterpret_cast<SessionHostEventFieldsView *>(host);
    SessionHostLoadedFieldsView &digits = *reinterpret_cast<SessionHostLoadedFieldsView *>(host);
    if (host->flags & 0x200)
        AdvanceStageTimer(&host->time);
    if (host->flags & 0x10)
    {
        fields.finishFrames = static_cast<int>(static_cast<unsigned int>(fields.finishFrames) + 1);
        if (fields.finishFrames == 180)
        {
            SceneTransitionView *transition = new SceneTransitionView;
            if (transition)
            {
                memset(transition, 0, sizeof(*transition));
                transition->flags |= 2;
                InitializeSceneTransition(transition, 5, 200, 0, 0, 0, 70);
            }
        }
        if (fields.finishFrames >= 380)
        {
            if (*reinterpret_cast<const int *>(g_SecondaryDialogueSession->unknown010 + 0x64))
                ShowReplayEndMenu();
            else
                reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->mode =
                    g_MainRuntime.flags & 0x2000 ? 2 : 15;
        }
    }
    if (effect.effectActive && !FindAnimationVmById(g_RenderBatch, AnimationVmId(effect.effectId)))
    {
        effect.effectId = 0;
        effect.effectActive = 0;
    }

    for (int i = 0; i < 8; ++i) TickVm(&host->primaryVms[i]);
    for (int i = 0; i < 8; ++i) TickVm(&host->secondaryVms[i]);
    for (int i = 0; i < 2; ++i) TickVm(&host->pairedVms[i]);
    for (int i = 0; i < 4; ++i) TickVm(&host->auxiliaryVms[i]);

    const SecondaryReferenceStateView *reference =
        reinterpret_cast<const SecondaryReferenceStateView *>(g_SecondaryActorReferences);
    if (!(host->flags & 1))
    {
        if (reference && reference->position.y > 416.0 && reference->position.x < -64.0f)
        {
            for (int i = 0; i < 4; ++i) host->auxiliaryVms[i].Notify(3);
            host->flags |= 1;
            reference = reinterpret_cast<const SecondaryReferenceStateView *>(g_SecondaryActorReferences);
        }
    }
    else if (reference && (reference->position.y < 400.0 || reference->position.x > -64.0f))
    {
        for (int i = 0; i < 4; ++i) host->auxiliaryVms[i].Notify(2);
        host->flags &= ~1u;
        reference = reinterpret_cast<const SecondaryReferenceStateView *>(g_SecondaryActorReferences);
    }

    SecondaryMasterView *master = g_SecondaryMaster;
    const int seconds = digits.stateIndex0;
    if (master && seconds >= 0 && master->slot01c && !(master->flags & 1) && !host->animations)
    {
        if (seconds < digits.stateIndex1)
        {
            if (seconds < 5)
            {
                host->pairedVms[0].Notify(9);
                host->pairedVms[1].Notify(9);
                QueueMenuSound(0, 12);
            }
            else if (seconds < 10)
            {
                host->pairedVms[0].Notify(8);
                host->pairedVms[1].Notify(8);
                QueueMenuSound(0, 11);
            }
        }
        else if (seconds > digits.stateIndex1)
        {
            host->pairedVms[0].Notify(7);
            host->pairedVms[1].Notify(7);
        }
        if (digits.stateIndex0 != digits.stateIndex1)
        {
            SceneAnimationVmView &tens = host->pairedVms[0];
            SceneAnimationVmView &ones = host->pairedVms[1];
            if (tens.file)
                BindAnimationSprite(tens.file, digits.stateIndex0 / 10 + 0xf3,
                    reinterpret_cast<AnimationVmView *>(&tens));
            if (ones.file)
                BindAnimationSprite(ones.file, digits.stateIndex0 % 10 + 0xf3,
                    reinterpret_cast<AnimationVmView *>(&ones));
        }
        digits.stateIndex1 = digits.stateIndex0;
        master = g_SecondaryMaster;
        reference = reinterpret_cast<const SecondaryReferenceStateView *>(g_SecondaryActorReferences);
    }

    if (master && master->slot01c && !(master->flags & 1) && !host->animations)
    {
        SecondaryActorConstructionView *actor = reinterpret_cast<SecondaryActorConstructionView *>(master->slot01c);
        const int remaining = actor->state.counter.value;
        fields.lifeRemaining = remaining;
        fields.targetRatio = static_cast<float>(static_cast<double>(remaining) / actor->state.counter.unknown004);
        if (fields.displayedRatio < fields.targetRatio)
            fields.displayedRatio = static_cast<float>(fields.displayedRatio + static_cast<double>(0.025f));
        if (fields.targetRatio < fields.displayedRatio)
            fields.displayedRatio = fields.targetRatio;

        if (host->flags & 8)
        {
            if (reference->position.y >= 80.0f || reference->position.x > 0.0f)
            {
                for (int i = 0; i < fields.markers; ++i)
                    SignalSecondaryAnimationEvent(AnimationVmId(host->resetWords[i]), 2);
                SignalSecondaryAnimationEvent(AnimationVmId(host->transitionId), 2);
                host->flags &= ~8u;
            }
        }
        else if (reference->position.y <= 64.0f && reference->position.x < -64.0f)
        {
            for (int i = 0; i < fields.markers; ++i)
                SignalSecondaryAnimationEvent(AnimationVmId(host->resetWords[i]), 3);
            SignalSecondaryAnimationEvent(AnimationVmId(host->transitionId), 3);
            host->flags |= 8u;
        }

        if (!host->transitionId)
        {
            const volatile int &style = reinterpret_cast<const HostUpdateSettings *>(&g_SessionSettings)->markerStyle;
            int script = 118;
            switch (g_StageVariant)
            {
            case 1: if (style < 24) goto updateMarkerSlots; break;
            case 2: if (style < 24) goto updateMarkerSlots; script = 119; break;
            case 3: if (style < 24) goto updateMarkerSlots; script = 120; break;
            case 4: if (style < 24) goto updateMarkerSlots; script = 121; break;
            case 5: if (style >= 24) script = 122; break;
            case 6: if (style < 24) goto updateMarkerSlots; script = 123; break;
            case 7: script = style >= 24 ? 124 : 119; break;
            }
            host->transitionId = CreateSceneAnimationVmId(host->attachedFile, script, 23, 0, 0).value;
        }
    updateMarkerSlots:
        for (int i = 0; i < 10; ++i)
        {
            unsigned int &id = host->resetWords[i];
            if (i < fields.markers)
            {
                if (!id) id = CreateSceneAnimationVmId(host->attachedFile, i + 53, 23, 0, 0).value;
            }
            else if (id)
            {
                SignalSecondaryAnimationEvent(AnimationVmId(id), 1);
                id = 0;
            }
        }
    }
    else
    {
        if (host->transitionId)
        {
            SignalSecondaryAnimationEvent(AnimationVmId(host->transitionId), 1);
            host->transitionId = 0;
        }
        fields.displayedRatio = 0.0f;
        fields.pairs[0].value = 0.0f;
        fields.pairs[1].value = 0.0f;
        fields.pairs[2].value = 0.0f;
        fields.pairs[3].value = 0.0f;
    }

    SessionRetainedAnimationStorageView *child =
        reinterpret_cast<SessionRetainedAnimationStorageView *>(host->animations);
    if (child)
    {
        if (!ExecuteSessionRetainedAnimation(child))
            AdvanceDisplayedTime(child->firstTime);
        else
        {
            // The interpreter may replace the child; retirement uses the
            // republished slot, whereas a successful tick advances the capture.
            SessionRetentionAnimationsPrefixView *retired = host->animations;
            if (retired)
            {
                RetireVmSlot(retired->animationIds[0]);
                RetireVmSlot(retired->animationIds[1]);
                RetireVmSlot(retired->animationIds[2]);
                RetireVmSlot(retired->animationIds[3]);
                RetireVmSlot(retired->animationIds[4]);
                RetireVmSlot(retired->animationIds[5]);
                RetireVmSlot(retired->animationIds[6]);
                RetireVmSlot(retired->animationIds[7]);
                operator delete(retired);
            }
            host->animations = 0;
        }
    }

    master = g_SecondaryMaster;
    if (master && master->slot01c)
    {
        SecondaryActorConstructionView *actor = reinterpret_cast<SecondaryActorConstructionView *>(master->slot01c);
        if (!(actor->state.flags & 0x21))
        {
            SceneAnimationVmView &vm = host->finalVm;
            if (g_StageDistortionGate->flags & 1)
                AdjustLifeDisplay(vm, host->flags, actor->state.counter.unknown008, 2000, 1000, 400);
            else
                AdjustLifeDisplay(vm, host->flags, actor->state.counter.unknown008, 700, 400, 200);
            TickVm(&vm);
            vm.offset.x = static_cast<float>(actor->state.world.position.x + 32.0 + 192.0);
            vm.offset.y = 480.0f;
            reference = reinterpret_cast<const SecondaryReferenceStateView *>(g_SecondaryActorReferences);
            const float delta = actor->state.world.position.x - reference->position.x;
            const float distance = fabsf(delta);
            unsigned char alpha = 255;
            if (!(distance >= 64.0f))
                alpha = static_cast<unsigned char>(64u - static_cast<int>(distance * -191.0 * 0.015625));
            if (actor->state.world.position.x < -192.0f || actor->state.world.position.x > 192.0f)
                alpha = 0;
            reinterpret_cast<unsigned char *>(&vm.color)[3] = alpha;
        }
    }
    AdvanceDisplayedTime(fields.elapsed);
    return 1;
}

int __fastcall SessionHostUpdateCallback(void *context)
{
    return UpdateSessionHost(static_cast<SessionHostStorageView *>(context));
}
