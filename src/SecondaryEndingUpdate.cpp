#include "SecondaryEndingUpdate.hpp"
#include "SecondaryEndingSpawn.hpp"
#include "SecondaryEndingController.hpp"
#include "SessionOwner4534Initialization.hpp"
#include "SessionValueAnimationEvents.hpp"
#include "SessionValueQueue.hpp"
#include "SecondaryMasterLifecycle.hpp"
#include "AnimationVmEvents.hpp"
#include "SoundEffectEnqueue.hpp"
#include "StageTween.hpp"

int __cdecl HasSecondaryMasterSlot();

namespace
{
typedef char EndingUpdateFields[(
    offsetof(SoundManagerQueueView, unknown1988) + 54 * sizeof(SoundEffectRuntimeView) +
        offsetof(SoundEffectRuntimeView, buffer) == 0x1e98 &&
    offsetof(SceneAnimationVmView, drawNode) == 0x10 &&
    offsetof(SceneAnimationVmView, rotation) == 0x24 &&
    offsetof(SceneAnimationVmView, flags) == 0x47c) ? 1 : -1];

__forceinline SessionValueQueueView &Values()
{
    return *reinterpret_cast<SessionValueQueueView *>(reinterpret_cast<unsigned char *>(&g_SessionSettings) + 0xc);
}
__forceinline bool ActorIsLive(unsigned int id)
{
    if (id)
        for (SecondaryMasterActorNodeView *node = g_SecondaryMaster->first; node; node = node->next)
        {
            SecondaryActorConstructionView *actor = reinterpret_cast<SecondaryActorConstructionView *>(node->actor);
            if (actor->unknown27b4 == id) return true;
        }
    return false;
}
__forceinline SceneAnimationVmView *FindMarker(SecondaryEndingControllerView *self, RenderBatchView *renderer)
{
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(renderer, AnimationVmId(self->animationId)));
    if (!vm) self->animationId = 0;
    return vm;
}
}

__declspec(noinline) int UpdateSecondaryEndingController(SecondaryEndingControllerView *self)
{
    if (self->secondaryActorId)
    {
        const int flashFrame = self->time.current % 16;
        if (flashFrame == 1) RefreshSessionValueAnimationSpriteBank(1);
        else if (flashFrame == 9) RefreshSessionValueAnimationSpriteBank(0);

        if (!ActorIsLive(self->secondaryActorId))
        {
            self->secondaryActorId = 0;
            self->actor = 0;
            Values().values[2] = 0;
            Values().values[1] = 0;
            Values().values[0] = 0;
            Values().count = 0;
            Values().phase = 0;
            self->unknown02c = 0;
            RequestSoundEffectStop(54);
            RefreshSessionValueAnimationEvents(static_cast<SessionHostStorageView *>(g_SessionOwner43e4), -1);
            ReleaseSecondaryAnimation(AnimationVmId(self->animationId));
            self->animationId = 0;
            SignalSecondaryAnimationEvent(AnimationVmId(self->unknown040), 1);
            SignalSecondaryAnimationEvent(AnimationVmId(self->notificationVmId), 1);
            AdvanceStageTimer(&self->time);
            return 1;
        }

        if (static_cast<SessionHostStorageView *>(g_SessionOwner43e4)->animations)
            self->actor->state.counter.flags |= 2;
        const int frame = self->time.current;
        const int trigger = self->countdownEndFrame - 300;
        if (frame == trigger || HasSecondaryMasterSlot())
            *reinterpret_cast<int *>(self->actor->state.unknown23c) = 999;
        else if (frame < trigger)
            *reinterpret_cast<int *>(self->actor->state.unknown23c) = -999;

        SoundEffectRuntimeView *effects = reinterpret_cast<SoundEffectRuntimeView *>(g_SoundManagerQueue.unknown1988);
        effects[54].buffer->SetPan(static_cast<LONG>(self->actor->state.world.position.x * 1000.0 / 192.0));
        RenderBatchView *renderer = g_RenderBatch;
        SceneAnimationVmView *marker = FindMarker(self, renderer);
        const CameraVector &position = self->actor->state.world.position;
        marker->offset.x = static_cast<float>(position.x + 32.0 + 192.0);
        marker->offset.y = static_cast<float>(position.y + 16.0);
        marker->offset.z = position.z;
        marker = FindMarker(self, renderer);
        SceneVmNodeView *node = &marker->drawNode;
        for (; node; node = node->next)
            if (node->vm->scriptId == 206) break;
        SceneAnimationVmView *indicator = node ? node->vm : 0;
        indicator->flags.value |= 4;
        indicator->rotation.x = static_cast<float>(self->factor * static_cast<double>(6.2831855f));
    }
    else if (Values().phase == 3 && Values().reset >= 0)
    {
        BeginSecondaryEndingController(self, Values().lastMatch);
    }
    if (self->notificationDuration > 0) --self->notificationDuration;
    AdvanceStageTimer(&self->time);
    return 1;
}

int __fastcall SessionOwner4534UpdateCallback(void *context)
{
    return UpdateSecondaryEndingController(static_cast<SecondaryEndingControllerView *>(context));
}
